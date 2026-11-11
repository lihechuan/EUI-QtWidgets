#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <functional>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QGraphicsOpacityEffect>

#include "EParallaxView.h"

class Callback : public QObject
{
protected:
    bool eventFilter(QObject *, QEvent *event) override
    {
        if (event->type() == QEvent::Move && action)
        {
            const auto run = action;
            action         = {};
            run();
        }
        return false;
    }

public:
    std::function<void()> action;
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("parallax_safety output mode");
    QDir output(QString::fromLocal8Bit(argv[1]));
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir().mkpath(output.absolutePath());
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(400, 280);
    QPointer<EUI::EParallaxView> view = new EUI::EParallaxView(&owner);
    view->setGeometry(20, 20, 320, 180);
    if (mode != "clear-empty")
    {
        auto *body = new QWidget;
        body->setFixedSize(320, 564);
        view->setWidget(body);
    }
    QPointer<QWidget> background = new QWidget;
    view->setBackgroundWidget(background);
    owner.show();
    QTest::qWait(20);
    bool matched = false;
    if (mode == "clear-empty" || mode == "clear")
    {
        QPointer<QWidget> layer = background->parentWidget();
        view->setBackgroundWidget(nullptr);
        matched = !view->backgroundWidget() && layer && layer->isHidden();
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = matched && !background && !layer;
    }
    else if (mode == "repeat")
    {
        auto *layer = background->parentWidget();
        view->setBackgroundWidget(background);
        matched = view->backgroundWidget() == background && background->parentWidget() == layer &&
                  view->findChildren<QWidget *>("parallaxBackgroundLayer").size() == 1;
    }
    else if (mode == "invalid")
    {
        view->setSpeed(qQNaN());
        view->setSpeed(qInf());
        view->setBackgroundWidget(view);
        view->setBackgroundWidget(view->viewport());
        view->setBackgroundWidget(view->widget());
        view->setBackgroundWidget(&owner);
        view->setBackgroundWidget(background->parentWidget());
        matched = view->speed() == .35 && view->backgroundWidget() == background;
    }
    else if (mode == "background-delete")
    {
        delete background.data();
        view->setSpeed(.65);
        matched = !view->backgroundWidget();
    }
    else if (mode == "foreign-effect")
    {
        auto *effect = new QGraphicsOpacityEffect(background);
        effect->setOpacity(.7);
        background->setGraphicsEffect(effect);
        view->setSpeed(.65);
        matched = background->graphicsEffect() == effect && effect->opacity() == .7;
    }
    else if (mode == "layer-delete")
    {
        auto *layer = new QWidget(&owner);
        view->addLayer(layer);
        delete layer;
        view->setScrollTop(41);
        matched = view->scrollTop() == 41;
    }
    else if (mode == "move-delete" || mode == "move-reenter" || mode == "move-add" || mode == "move-layer-delete")
    {
        QWidget moving(&owner);
        QWidget added(&owner);
        moving.setGeometry(10, 10, 20, 20);
        added.setGeometry(30, 10, 20, 20);
        moving.show();
        added.show();
        view->setScrollTop(40);
        QTest::qWait(10);
        Callback callback;
        moving.installEventFilter(&callback);
        QPointer<QWidget> extra = new QWidget(&owner);
        extra->show();
        view->addLayer(extra, 1);
        callback.action = [&]
        {
            if (mode == "move-delete")
            {
                extra->move(100, 100);
                delete view.data();
            }
            else if (mode == "move-reenter")
                view->setSpeed(.65);
            else if (mode == "move-add")
                view->addLayer(&added, .5);
            else
                delete extra.data();
        };
        view->addLayer(&moving, .5);
        matched = mode == "move-delete"    ? !view && extra->pos() == QPoint(100, 100)
                  : mode == "move-add"     ? view && added.y() == 30
                  : mode == "move-reenter" ? view && view->speed() == .65
                                           : view && !extra;
    }
    else
        qFatal("Unknown parallax safety mode");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write parallax safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
