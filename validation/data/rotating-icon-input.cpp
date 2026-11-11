#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QVariantAnimation>
#include <private/qquickanimation_p.h>

#include "ERectangle.h"
#include "ERotatingIcon.h"

class RotatingInputArea : public QWidget
{
public:
    explicit RotatingInputArea(QWidget *parent) : QWidget(parent) {}

protected:
    void mousePressEvent(QMouseEvent *event) override { event->accept(); }
    void mouseReleaseEvent(QMouseEvent *event) override
    {
        const auto position = event->localPos();
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        if (QRectF(QPointF(), size()).contains(position))
#else
        if (position.x() >= 0 && position.y() >= 0 && position.x() < width() && position.y() < height())
#endif
            ++clicks;
        event->accept();
    }

public:
    int clicks = 0;
};
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("rotating_icon_input imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (int time : {0, 125, 250, 500, 750})
        for (const QString variant : {"plain",
                                      "origin-zero",
                                      "covered",
                                      "disabled",
                                      "nested",
                                      "nested-after",
                                      "hide-between",
                                      "disable-between",
                                      "release-outside",
                                      "rectangle-overflow",
                                      "native-clip",
                                      "transparent",
                                      "masked",
                                      "rotating-parent",
                                      "edges"})
            for (const QPointF probe : variant == "edges" ? QList<QPointF>{QPointF(-.75, 10),
                                                                           QPointF(-.25, 10),
                                                                           QPointF(.25, 10),
                                                                           QPointF(.75, 10),
                                                                           QPointF(29.25, 10),
                                                                           QPointF(29.75, 10),
                                                                           QPointF(30.25, 10),
                                                                           QPointF(15, -.25),
                                                                           QPointF(15, .25),
                                                                           QPointF(15, 19.75),
                                                                           QPointF(15, 20.25)}
                                                          : QList<QPointF>{QPointF(15, 10)})
            {
                if ((argc > 3 && variant != QString::fromLocal8Bit(argv[3])) ||
                    (argc > 4 && time != QByteArray(argv[4]).toInt()))
                    continue;
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString(
                        "import EUI 1.0\nimport QtQuick 2.15\nItem{id:root;width:360;height:280;property int clicks:0;"
                        "%3ERotatingIcon{objectName:'tested';x:100;y:100;width:80;height:50;duration:1000;%1"
                        "Rectangle{objectName:'area';x:70;y:35;width:30;height:20;color:'#ffd060';"
                        "MouseArea{anchors.fill:parent;enabled:%2;onClicked:root.clicks++}}}%4}")
                        .arg(variant == "origin-zero" ? "originX:0;originY:0;" : "")
                        .arg(variant == "disabled" ? "false" : "true")
                        .arg(variant.startsWith("nested")      ? "ERectangle{anchors.fill:parent;"
                             : variant == "rectangle-overflow" ? "ERectangle{x:0;y:0;width:130;height:110;"
                             : variant == "native-clip"        ? "Item{width:130;height:110;clip:true;"
                             : variant == "rotating-parent"
                                 ? "ERotatingIcon{objectName:'outer';width:360;height:280;duration:1000;"
                                 : "")
                        .arg(variant.startsWith("nested") || variant == "rectangle-overflow" ||
                                     variant == "native-clip" || variant == "rotating-parent"
                                 ? "}"
                                 : "")
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                auto *reference = root->findChild<QQuickItem *>("tested");
                auto *area      = root->findChild<QQuickItem *>("area");
                auto *clock     = reference->findChild<QQuickAbstractAnimation *>();
                view.setContent(QUrl(), &component, root);
                view.resize(360, 280);
                view.show();
                view.resize(360, 280);
                QWidget owner;
                owner.setAttribute(Qt::WA_ShowWithoutActivating);
                owner.setWindowFlag(Qt::Tool);
                owner.setWindowFlag(Qt::WindowDoesNotAcceptFocus);
                owner.setWindowOpacity(0);
                owner.resize(360, 280);
                QScopedPointer<QWidget> host;
                if (variant == "rotating-parent")
                {
                    host.reset(new EUI::ERotatingIcon(&owner));
                    host->setGeometry(owner.rect());
                }
                if (variant.startsWith("nested") || variant == "rectangle-overflow" || variant == "native-clip")
                {
                    host.reset(variant == "native-clip" ? new QWidget(&owner) : new EUI::ERectangle(&owner));
                    host->setGeometry(variant.startsWith("nested") ? owner.rect() : QRect(0, 0, 130, 110));
                    if (variant == "nested")
                    {
                        auto *seed = new QWidget(host.data());
                        seed->setGeometry(0, 0, 1, 1);
                        owner.show();
                        QTest::qWait(20);
                    }
                }
                EUI::ERotatingIcon icon(host ? host.data() : &owner);
                icon.setGeometry(100, 100, 80, 50);
                icon.setDuration(1000);
                if (variant == "origin-zero")
                    icon.setOrigin(QPointF());
                RotatingInputArea nativeArea(&icon);
                nativeArea.setGeometry(70, 35, 30, 20);
                nativeArea.setEnabled(variant != "disabled");
                if (variant == "transparent")
                {
                    area->setEnabled(false);
                    nativeArea.setAttribute(Qt::WA_TransparentForMouseEvents);
                }
                if (variant == "masked")
                {
                    area->setVisible(false);
                    nativeArea.setMask(QRegion(0, 0, 5, 5));
                }
                icon.show();
                nativeArea.show();
                owner.show();
                QTest::qWait(20);
                reference->setProperty("running", true);
                icon.setRunning(true);
                clock->pause();
                auto *nativeClock = icon.findChild<QVariantAnimation *>();
                if (!nativeClock)
                    qFatal("Missing native rotation clock");
                nativeClock->pause();
                clock->setCurrentTime(time);
                nativeClock->setCurrentTime(time);
                if (variant == "rotating-parent")
                {
                    auto *outer = root->findChild<QQuickItem *>("outer");
                    outer->setProperty("running", true);
                    auto *outerClock =
                        outer->findChild<QQuickAbstractAnimation *>(QString(), Qt::FindDirectChildrenOnly);
                    outerClock->pause();
                    outerClock->setCurrentTime(time / 2);
                    auto *nativeOuter = static_cast<EUI::ERotatingIcon *>(host.data());
                    nativeOuter->setDuration(1000);
                    nativeOuter->setRunning(true);
                    auto *nativeOuterClock =
                        nativeOuter->findChild<QVariantAnimation *>(QString(), Qt::FindDirectChildrenOnly);
                    nativeOuterClock->pause();
                    nativeOuterClock->setCurrentTime(time / 2);
                }
                const QPoint point = area->mapToScene(probe).toPoint();
                QScopedPointer<QQmlComponent> coverComponent;
                QScopedPointer<QObject> cover;
                QScopedPointer<RotatingInputArea> nativeCover;
                if (variant == "covered")
                {
                    coverComponent.reset(new QQmlComponent(view.engine()));
                    coverComponent->setData(
                        "import QtQuick 2.15\nRectangle{width:40;height:40;color:'red';MouseArea{anchors.fill:parent}}",
                        QUrl());
                    cover.reset(coverComponent->create());
                    auto *coverItem = static_cast<QQuickItem *>(cover.data());
                    coverItem->setPosition(point - QPoint(20, 20));
                    coverItem->setParentItem(static_cast<QQuickItem *>(root));
                    nativeCover.reset(new RotatingInputArea(&owner));
                    nativeCover->setGeometry(QRect(point - QPoint(20, 20), QSize(40, 40)));
                    nativeCover->show();
                }
                QTest::qWait(10);
                if (variant.endsWith("-between") || variant == "release-outside")
                {
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, point, 5);
                    QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, point, 5);
                    if (variant == "hide-between")
                    {
                        area->setVisible(false);
                        nativeArea.hide();
                    }
                    else if (variant == "disable-between")
                    {
                        area->setEnabled(false);
                        nativeArea.setEnabled(false);
                    }
                    const QPoint released = variant == "release-outside" ? QPoint(20, 20) : point;
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, released, 5);
                    QTest::mouseRelease(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, released, 5);
                }
                else
                {
                    QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point, 5);
                    QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, point, 5);
                }
                QTest::qWait(5);
                const int expected = root->property("clicks").toInt();
                const bool matched = expected == nativeArea.clicks;
                const auto name    = QString("%1-%2").arg(variant).arg(time) +
                                  (variant == "edges" ? QString("-x%1-y%2").arg(probe.x()).arg(probe.y()) : QString());
                samples.append(QJsonObject{
                    {"case", name}, {"matched", matched}, {"reference", expected}, {"widgets", nativeArea.clicks}});
                failures += !matched;
                reference->setProperty("running", false);
                icon.setRunning(false);
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rotating input report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
