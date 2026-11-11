#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QGraphicsEffect>
#include <QAbstractAnimation>
#include <QGraphicsOpacityEffect>

#include "EUI.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("eui_rectangle_safety output mode");
    QDir output(QString::fromLocal8Bit(argv[1]));
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir().mkpath(output.absolutePath());
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(320, 180);
    QPointer<EUI::ERectangle> rectangle = new EUI::ERectangle(&owner);
    rectangle->setGeometry(20, 20, 80, 40);
    QPointer<EUI::ERectangle> child = new EUI::ERectangle(rectangle);
    child->setGeometry(60, 20, 50, 40);
    owner.show();
    QTest::qWait(30);
    QPointer<QGraphicsEffect> effect = rectangle->graphicsEffect();
    if (!effect)
        qFatal("Missing rectangle overflow effect");
    bool matched = false;
    if (mode == "delete")
    {
        delete rectangle.data();
        QTest::qWait(10);
        matched = !rectangle && !child && !effect;
    }
    else if (mode == "effect-delete")
    {
        delete effect.data();
        QTest::qWait(30);
        matched = rectangle && rectangle->graphicsEffect() && rectangle->graphicsEffect() != effect;
    }
    else if (mode == "remove-child" || mode == "move-inside" || mode == "hide-child")
    {
        if (mode == "remove-child")
            delete child.data();
        else if (mode == "move-inside")
            child->setGeometry(10, 5, 20, 10);
        else
            child->hide();
        QTest::qWait(30);
        matched = rectangle && !rectangle->graphicsEffect();
    }
    else if (mode == "release-delete" || mode == "release-reenter")
    {
        QObject::connect(effect,
                         &QObject::destroyed,
                         &owner,
                         [&]
                         {
                             if (mode == "release-delete")
                                 delete rectangle.data();
                             else
                                 child->setGeometry(60, 20, 50, 40);
                         });
        child->setGeometry(10, 5, 20, 10);
        QTest::qWait(30);
        matched = mode == "release-delete" ? !rectangle && !child
                                           : rectangle && rectangle->graphicsEffect() && child->pos() == QPoint(60, 20);
    }
    else if (mode == "foreign-effect")
    {
        auto *foreign = new QGraphicsOpacityEffect(rectangle);
        foreign->setOpacity(.7);
        rectangle->setGraphicsEffect(foreign);
        child->resize(60, 60);
        QTest::qWait(30);
        matched = rectangle->graphicsEffect() == foreign && foreign->opacity() == .7;
    }
    else if (mode == "foreign-remove")
    {
        auto *foreign = new QGraphicsOpacityEffect(rectangle);
        rectangle->setGraphicsEffect(foreign);
        QTest::qWait(30);
        rectangle->setGraphicsEffect(nullptr);
        QTest::qWait(30);
        matched = rectangle && rectangle->graphicsEffect();
    }
    else if (mode == "reparent")
    {
        auto *parent = new EUI::ERectangle(&owner);
        parent->setGeometry(120, 20, 80, 40);
        parent->show();
        child->setParent(parent);
        child->show();
        QTest::qWait(30);
        matched =
            rectangle && !rectangle->graphicsEffect() && parent->graphicsEffect() && child->parentWidget() == parent;
    }
    else if (mode == "animation")
    {
        QPointer<QAbstractAnimation> animation = EUI::EAnimation::play(rectangle, "fadeIn", 100);
        matched                                = animation && rectangle->graphicsEffect() != effect;
        if (animation)
        {
            animation->pause();
            animation->setCurrentTime(50);
            owner.grab();
            EUI::EAnimation::stop(rectangle);
            QTest::qWait(30);
            matched = matched && rectangle && rectangle->graphicsEffect();
        }
    }
    else
        qFatal("Unknown rectangle safety mode");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rectangle safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}}).toJson());
    return matched ? 0 : 1;
}
