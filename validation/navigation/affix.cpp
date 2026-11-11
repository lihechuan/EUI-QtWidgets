#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QJsonObject>
#include <QScrollArea>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

#include "EAffix.h"
#include "style/ETheme.h"

class AffixContent : public QWidget
{
public:
    explicit AffixContent(QWidget *parent = nullptr);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *) override;
};
AffixContent::AffixContent(QWidget *parent) : QWidget(parent)
{
}
QSize AffixContent::sizeHint() const
{
    return QSize(100, 40);
}
void AffixContent::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor("#e6a23c"));
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: affix_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures        = 0;
    const bool expanded = qEnvironmentVariableIsSet("EUI_AFFIX_EXPANDED");
    for (bool dark : {false, true})
        for (bool bottom : {false, true})
            for (bool teleported : {false, true})
            {
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15;import EUI "
                            "1.0;Rectangle{id:root;width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';"
                            "Component.onCompleted:ETheme.setDark(%1);Flickable{id:scroll;objectName:'scroll';x:100;y:"
                            "100;width:300;height:200;clip:true;contentWidth:600;contentHeight:900;EAffix{objectName:'"
                            "reference';x:40;y:%2;width:100;height:40;offset:12;position:%3;target:scroll;appendTo:"
                            "root;teleported:%4;Rectangle{objectName:'content';implicitWidth:100;implicitHeight:40;"
                            "width:100;height:40;color:'#e6a23c'}}}}")
                        .arg(dark ? "true" : "false")
                        .arg(bottom ? 400 : 120)
                        .arg(bottom ? "EPlacement.Bottom" : "EPlacement.Top")
                        .arg(teleported ? "true" : "false")
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(800, 600);
                view.show();
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(800, 600);
                owner.show();
                QScrollArea scroll(&owner);
                scroll.setFrameShape(QFrame::NoFrame);
                scroll.setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
                scroll.setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
                scroll.setStyleSheet("background:transparent;");
                scroll.setGeometry(100, 100, 300, 200);
                auto *body = new QWidget;
                body->resize(600, 900);
                scroll.setWidget(body);
                scroll.show();
                auto *affix = new EUI::EAffix(body);
                affix->setGeometry(40, bottom ? 400 : 120, 100, 40);
                affix->setOffset(12);
                affix->setPosition(bottom ? Qt::BottomEdge : Qt::TopEdge);
                affix->setTeleported(teleported);
                affix->setAppendTo(&owner);
                affix->setTarget(&scroll);
                auto *content = new AffixContent;
                content->setFixedSize(100, 40);
                affix->addWidget(content);
                affix->show();
                auto *reference        = root->findChild<QQuickItem *>("reference");
                auto *referenceScroll  = root->findChild<QQuickItem *>("scroll");
                auto *referenceContent = root->findChild<QQuickItem *>("content");
                if (!reference || !referenceScroll || !referenceContent)
                    qFatal("Reference affix missing");
                if (expanded)
                {
                    reference->setSize(QSizeF(150, 60));
                    affix->resize(150, 60);
                }
                QTest::qWait(50);
                QSignalSpy originalScrolled(reference, SIGNAL(scrolled(qreal, bool)));
                QSignalSpy widgetsScrolled(affix, &EUI::EAffix::scrolled);
                for (int left : {0, 50, 150})
                    for (int top : {0, 100, 150, 300, 450})
                    {
                        const QString name = QString("%1-%2-%3-%4-%5")
                                                 .arg(dark ? "dark" : "light")
                                                 .arg(bottom ? "bottom" : "top")
                                                 .arg(teleported ? "teleported" : "inline")
                                                 .arg(left)
                                                 .arg(top);
                        if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                            continue;
                        referenceScroll->setProperty("contentX", left);
                        referenceScroll->setProperty("contentY", top);
                        scroll.horizontalScrollBar()->setValue(left);
                        scroll.verticalScrollBar()->setValue(top);
                        QTest::qWait(20);
                        auto capture = view.contentItem()->grabToImage();
                        QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                        if (capture->image().isNull() && !ready.wait(1000))
                            qFatal("Reference capture timed out");
                        auto original = capture->image().convertToFormat(QImage::Format_ARGB32);
                        auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                        int different = 0;
                        int largest   = 0;
                        for (int y = 0; y < original.height(); ++y)
                            for (int x = 0; x < original.width(); ++x)
                            {
                                const auto before = original.pixelColor(x, y);
                                const auto after  = actual.pixelColor(x, y);
                                const int delta   = qMax(
                                    qAbs(before.red() - after.red()),
                                    qMax(qAbs(before.green() - after.green()), qAbs(before.blue() - after.blue())));
                                different += delta > 0;
                                largest = qMax(largest, delta);
                            }
                        const QRect originalArea(referenceContent->mapToScene(QPointF()).toPoint(),
                                                 referenceContent->size().toSize());
                        const QRect actualArea(content->mapTo(&owner, QPoint()), content->size());
                        const bool sameFixed   = reference->property("fixed").toBool() == affix->fixed();
                        const bool sameNatural = reference->implicitWidth() == affix->sizeHint().width() &&
                                                 reference->implicitHeight() == affix->sizeHint().height();
                        const bool sameSignals = originalScrolled.size() == widgetsScrolled.size();
                        const bool matched =
                            different == 0 && originalArea == actualArea && sameFixed && sameNatural && sameSignals;
                        failures += !matched;
                        original.save(output.filePath(name + "-reference.png"));
                        actual.save(output.filePath(name + "-widgets.png"));
                        samples.append(QJsonObject{{"case", name},
                                                   {"differentPixels", different},
                                                   {"largestDelta", largest},
                                                   {"sameFixed", sameFixed},
                                                   {"sameNatural", sameNatural},
                                                   {"sameSignals", sameSignals},
                                                   {"referenceX", originalArea.x()},
                                                   {"referenceY", originalArea.y()},
                                                   {"widgetsX", actualArea.x()},
                                                   {"widgetsY", actualArea.y()},
                                                   {"matched", matched}});
                    }
            }
    if (qEnvironmentVariableIsSet("EUI_AFFIX_LIFECYCLE"))
        for (bool teleported : {false, true})
        {
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(800, 600);
            owner.show();
            auto *area = new QScrollArea(&owner);
            area->setGeometry(100, 100, 300, 200);
            area->setWidget(new QWidget);
            area->widget()->resize(600, 900);
            area->show();
            EUI::EAffix affix(&owner);
            affix.setGeometry(140, 50, 100, 40);
            affix.setAppendTo(&owner);
            affix.setTeleported(teleported);
            affix.setTarget(area);
            QPointer<AffixContent> content = new AffixContent;
            affix.addWidget(content);
            affix.show();
            QTest::qWait(20);
            const bool before = affix.fixed() && content;
            delete area;
            app.processEvents();
            const bool matched =
                before && content && !affix.fixed() && content->isVisible() && affix.sizeHint() == QSize(100, 40);
            failures += !matched;
            samples.append(QJsonObject{{"case", QString("target-destroyed-%1").arg(teleported)},
                                       {"matched", matched},
                                       {"contentSurvives", bool(content)},
                                       {"fixed", affix.fixed()}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "affix failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
