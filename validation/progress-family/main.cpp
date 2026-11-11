#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QtWidgets>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>
#include <private/qquickbehavior_p.h>
#include <private/qquickanimation_p.h>
#include <private/qabstractanimationjob_p.h>

#include "style/ETheme.h"
#include "controls/basic/EBasic.h"
#include "controls/layout/ELayout.h"
#include "controls/form/EFormControls.h"

#define private public
#include "controls/data/EData.h"
#undef private

namespace
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
class ReferenceRenderControl : public QQuickRenderControl
{
public:
    explicit ReferenceRenderControl(QWindow *window) : m_window(window) {}

    QWindow *renderWindow(QPoint *offset) override
    {
        if (offset)
            *offset = QPoint();
        return m_window;
    }

private:
    QWindow *m_window;
};
#endif
class ManualDriver : public QAnimationDriver
{
public:
    qint64 elapsed() const override { return m_time; }
    void advanceBy(int interval)
    {
        m_time += interval;
        advanceAnimation();
    }

private:
    qint64 m_time = 0;
};
QList<QQuickAbstractAnimation *> clocks(QObject *object)
{
    auto result = object->findChildren<QQuickAbstractAnimation *>();
    for (auto *behavior : object->findChildren<QQuickBehavior *>())
        if (behavior->animation() && !result.contains(behavior->animation()))
            result.append(behavior->animation());
    if (auto *item = qobject_cast<QQuickItem *>(object))
        for (auto *child : item->childItems())
            for (auto *clock : clocks(child))
                if (!result.contains(clock))
                    result.append(clock);
    return result;
}
QQuickItem *canvasItem(QQuickItem *item)
{
    if (item->inherits("QQuickCanvasItem"))
        return item;
    for (auto *child : item->childItems())
        if (auto *canvas = canvasItem(child))
            return canvas;
    return nullptr;
}
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("progress_family_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const QString componentName : {"EProgress", "ECircleProgress"})
        for (bool dark : {false, true})
            for (const QString variant : {"default",
                                          "empty",
                                          "full",
                                          "negative",
                                          "overflow",
                                          "nan",
                                          "infinity",
                                          "decimal",
                                          "value",
                                          "percentage-precedence",
                                          "text",
                                          "inside",
                                          "custom",
                                          "custom-resized",
                                          "custom-show",
                                          "custom-hidden",
                                          "custom-inside",
                                          "custom-inside-no-text",
                                          "format",
                                          "empty-stops",
                                          "clear-stops",
                                          "clear-function",
                                          "duplicate-stops",
                                          "success",
                                          "warning",
                                          "exception",
                                          "color",
                                          "alpha",
                                          "stops",
                                          "invalid-stops",
                                          "color-function",
                                          "disabled",
                                          "hover",
                                          "pressed",
                                          "keyboard",
                                          "hidden",
                                          "butt",
                                          "square",
                                          "invalid-cap",
                                          "thick",
                                          "zero-stroke",
                                          "negative-stroke",
                                          "oversized-stroke",
                                          "odd",
                                          "narrow",
                                          "resize",
                                          "theme-change",
                                          "striped",
                                          "flow",
                                          "striped-empty",
                                          "indeterminate",
                                          "phase-hide",
                                          "phase-disabled",
                                          "dashboard",
                                          "counterclockwise",
                                          "start-angle",
                                          "no-background",
                                          "value-animation",
                                          "percentage-animation",
                                          "retarget"})
            {
                const QString name = QString("%1-%2-%3").arg(componentName, dark ? "dark" : "light", variant);
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                const bool circle = componentName == "ECircleProgress";
                if (circle &&
                        QStringList{
                            "inside", "custom-inside", "custom-inside-no-text", "striped", "striped-empty", "flow"}
                            .contains(variant) ||
                    !circle &&
                        QStringList{"dashboard", "counterclockwise", "start-angle", "no-background"}.contains(variant))
                    continue;
                ManualDriver driver;
                driver.install();
                const bool phase =
                    QStringList{"flow", "indeterminate", "phase-hide", "phase-disabled"}.contains(variant);
                const bool animation = variant.endsWith("animation") || variant == "retarget";
                const bool custom    = variant.startsWith("custom");
                const bool text =
                    QStringList{"text", "inside", "format", "custom-show", "custom-hidden", "custom-inside"}.contains(
                        variant);
                QSize extent(circle ? 126 : 240, circle ? 126 : 6);
                if (variant == "inside" || variant == "custom-inside")
                    extent.setHeight(20);
                if (variant == "odd")
                    extent = QSize(circle ? 127 : 241, circle ? 123 : 7);
                if (variant == "narrow")
                    extent = QSize(17, circle ? 35 : 6);
                int stroke = variant == "thick"              ? 18
                             : variant == "zero-stroke"      ? 0
                             : variant == "negative-stroke"  ? -4
                             : variant == "oversized-stroke" ? 180
                                                             : 6;
                if (!circle && (variant.contains("stroke") || variant == "thick"))
                    extent.setHeight(qMax(0, stroke));
                qreal percentage = variant == "empty" || variant == "striped-empty" ? 0
                                   : variant == "full"                              ? 100
                                   : variant == "negative"                          ? -4
                                   : variant == "overflow"                          ? 150
                                   : variant == "decimal"                           ? 33.37
                                                                                    : 65;
                QString settings = QString("x:30;y:30;width:%1;height:%2;strokeWidth:%3;duration:1000;")
                                       .arg(extent.width())
                                       .arg(extent.height())
                                       .arg(stroke);
                if (variant == "value" || animation)
                    settings += "value:0.2;";
                else if (variant == "percentage-precedence")
                    settings += "value:0.2;percentage:65;";
                else
                    settings += "percentage:" +
                                (variant == "nan"        ? QString("NaN")
                                 : variant == "infinity" ? QString("Infinity")
                                                         : QString::number(percentage)) +
                                ";";
                if (text)
                    settings += "showText:true;";
                if (variant == "inside" || variant == "custom-inside" || variant == "custom-inside-no-text")
                    settings += "textInside:true;";
                if (custom)
                    settings += variant == "custom-hidden"
                                    ? "Rectangle{width:31;height:13;color:'#f0a020';visible:false}"
                                    : "Rectangle{width:31;height:13;color:'#f0a020'}";
                if (variant == "format")
                    settings += "format:function(p){return 'done '+p.toFixed(1)};";
                if (QStringList{"success", "warning", "exception"}.contains(variant))
                    settings += "status:'" + variant + "';";
                if (variant == "color" || variant == "alpha")
                    settings += "color:'" + QString(variant == "color" ? "#c14158" : "#806080c0") + "';";
                if (variant == "stops")
                    settings += "color:[{percentage:80,color:'#20a060'},{percentage:20,color:'#d05020'}];";
                if (variant == "empty-stops" || variant == "clear-stops" || variant == "clear-function")
                    settings += "color:[];";
                if (variant == "duplicate-stops")
                    settings += "color:[{percentage:65,color:'#d05020'},{percentage:65,color:'#20a060'}];";
                if (variant == "invalid-stops")
                    settings += "color:[null,{percentage:NaN,color:'red'},{percentage:70,color:'#20a060'}];";
                if (variant == "color-function")
                    settings += "color:function(p){return p>50?'#d05020':'#20a060'};";
                if (variant == "disabled")
                    settings += "enabled:false;";
                if (variant == "hidden")
                    settings += "visible:false;";
                if (QStringList{"butt", "square", "invalid-cap"}.contains(variant))
                    settings += "strokeLinecap:'" + QString(variant == "invalid-cap" ? "invalid" : variant) + "';";
                if (variant == "striped" || variant == "striped-empty" || variant == "flow")
                    settings += "striped:true;";
                if (variant == "flow")
                    settings += "stripedFlow:true;";
                if (phase && variant != "flow")
                    settings += "indeterminate:true;";
                if (variant == "dashboard")
                    settings += "dashboard:true;";
                if (variant == "counterclockwise")
                    settings += "clockwise:false;";
                if (variant == "start-angle")
                    settings += "startAngle:-35;";
                if (variant == "no-background")
                    settings += "showBackground:false;";
                EUI::ETheme::instance()->setDark(dark);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                QQmlEngine referenceEngine;
                QWindow renderHost;
                renderHost.setFlag(Qt::Tool);
                renderHost.setFlag(Qt::WindowDoesNotAcceptFocus);
                renderHost.setScreen(QGuiApplication::primaryScreen());
                renderHost.resize(360, 256);
                renderHost.show();
                ReferenceRenderControl rendering(&renderHost);
                QQuickWindow view(&rendering);
                auto *engine = &referenceEngine;
#else
                QQuickView view;
                auto *engine = view.engine();
#endif
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
                view.setOpacity(0);
#endif
                engine->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(engine);
                component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:360;height:256;"
                                          "color:'%1';Component.onCompleted:ETheme.setDark(%2);"
                                          "%3{objectName:'tested';%4}}")
                                      .arg(dark ? "#141414" : "white", dark ? "true" : "false", componentName, settings)
                                      .toUtf8(),
                                  QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                auto *reference = root->findChild<QQuickItem *>("tested");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                auto *rootItem = qobject_cast<QQuickItem *>(root);
                rootItem->setParent(view.contentItem());
                rootItem->setParentItem(view.contentItem());
                rendering.initialize(nullptr);
#else
                view.setContent(QUrl(), &component, root);
#endif
                view.resize(360, 256);
                view.show();
                EUI::EContainer owner;
                delete owner.contentLayout();
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAutoFillBackground(true);
                owner.resize(360, 256);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
                owner.setPalette(palette);
                EUI::EProgress linear(&owner);
                EUI::ECircleProgress circular(&owner);
                QWidget *widget = circle ? static_cast<QWidget *>(&circular) : &linear;
                (circle ? static_cast<QWidget *>(&linear) : &circular)->hide();
                widget->setGeometry(QRect(QPoint(30, 30), extent));
                qreal initial = variant == "value" || animation ? .2 : percentage / 100;
                if (variant == "nan")
                    initial = qQNaN();
                if (variant == "infinity")
                    initial = qInf();
                if (circle)
                {
                    circular.setValue(initial);
                    circular.setDuration(1000);
                    circular.setStrokeWidth(stroke);
                    circular.setShowText(text);
                    circular.setIndeterminate(phase);
                    circular.setDashboard(variant == "dashboard");
                    circular.setClockwise(variant != "counterclockwise");
                    circular.setShowBackground(variant != "no-background");
                    if (variant == "start-angle")
                        circular.setStartAngle(-35);
                }
                else
                {
                    linear.setProgress(initial);
                    linear.setDuration(1000);
                    linear.setStrokeWidth(stroke);
                    linear.setTextVisible(text);
                    linear.setTextInside(variant == "inside" || variant == "custom-inside" ||
                                         variant == "custom-inside-no-text");
                    linear.setStriped(variant == "striped" || variant == "striped-empty" || variant == "flow");
                    linear.setStripedFlow(variant == "flow");
                    linear.setIndeterminate(phase && variant != "flow");
                }
                if (custom)
                {
                    auto *child = new QWidget;
                    if (variant == "custom-resized")
                        child->resize(31, 13);
                    else
                        child->setFixedSize(31, 13);
                    child->setAutoFillBackground(true);
                    auto p = child->palette();
                    p.setColor(QPalette::Window, QColor("#f0a020"));
                    child->setPalette(p);
                    circle ? circular.setTextWidget(child) : linear.setTextWidget(child);
                    if (variant == "custom-hidden")
                        child->hide();
                }
                if (variant == "format")
                {
                    const auto format = [](qreal p) { return "done " + QString::number(p, 'f', 1); };
                    circle ? circular.setFormat(format) : linear.setFormat(format);
                }
                if (QStringList{"success", "warning", "exception"}.contains(variant))
                    circle ? circular.setStatus(variant) : linear.setStatus(variant);
                if (variant == "color" || variant == "alpha")
                {
                    const QColor color(variant == "color" ? "#c14158" : "#806080c0");
                    circle ? circular.setColor(color) : linear.setColor(color);
                }
                if (variant == "stops" || variant == "invalid-stops")
                {
                    QVariantList stops{QVariantMap{{"percentage", 80}, {"color", "#20a060"}},
                                       QVariantMap{{"percentage", 20}, {"color", "#d05020"}}};
                    if (variant == "invalid-stops")
                        stops = {QVariant(),
                                 QVariantMap{{"percentage", qQNaN()}, {"color", "red"}},
                                 QVariantMap{{"percentage", 70}, {"color", "#20a060"}}};
                    circle ? circular.setColorStops(stops) : linear.setColorStops(stops);
                }
                if (variant == "empty-stops" || variant == "clear-stops" || variant == "clear-function")
                {
                    if (variant != "empty-stops")
                        circle ? circular.setColor(QColor("#c14158")) : linear.setColor(QColor("#c14158"));
                    if (variant == "clear-function")
                        circle ? circular.setColorFunction({}) : linear.setColorFunction({});
                    else
                        circle ? circular.setColorStops({}) : linear.setColorStops({});
                }
                if (variant == "duplicate-stops")
                {
                    const QVariantList stops{QVariantMap{{"percentage", 65}, {"color", "#d05020"}},
                                             QVariantMap{{"percentage", 65}, {"color", "#20a060"}}};
                    circle ? circular.setColorStops(stops) : linear.setColorStops(stops);
                }
                if (variant == "color-function")
                {
                    const auto color = [](qreal p) { return QColor(p > 50 ? "#d05020" : "#20a060"); };
                    circle ? circular.setColorFunction(color) : linear.setColorFunction(color);
                }
                if (QStringList{"butt", "square", "invalid-cap"}.contains(variant))
                {
                    QString cap = variant == "invalid-cap" ? "invalid" : variant;
                    circle ? circular.setStrokeLinecap(cap) : linear.setStrokeLinecap(cap);
                }
                widget->setEnabled(variant != "disabled");
                owner.show();
                widget->setVisible(variant != "hidden");
                bool lifecycle = (circle ? circular.m_timer.isActive() : linear.m_timer.isActive()) == phase;
                linear.m_timer.stop();
                circular.m_timer.stop();
                QTest::qWait(30);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                if (view.size() != QSize(360, 256))
                    view.resize(360, 256);
                if (rendering.grab().isNull())
                    qFatal("Initial reference rendering failed");
#endif
                driver.advanceBy(250);
                if (phase)
                {
                    qreal initialPhase = 0;
                    for (auto *clock : clocks(reference))
                        if (clock->property("property").toString() == "phase")
                            if (auto *target = clock->property("target").value<QObject *>())
                                initialPhase = target->property("phase").toReal();
                    linear.m_phase         = initialPhase;
                    circular.m_phase       = initialPhase;
                    circular.m_canvasDirty = true;
                    widget->update();
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                    if (rendering.grab().isNull())
                        qFatal("Initial phase rendering failed");
#else
                    auto synchronized = view.contentItem()->grabToImage();
                    QSignalSpy rendered(synchronized.data(), &QQuickItemGrabResult::ready);
                    if (synchronized->image().isNull() && !rendered.wait(1000))
                        qFatal("Initial phase capture timeout");
#endif
                    if (owner.grab().isNull())
                        qFatal("Initial widgets phase rendering failed");
                }
                if (variant == "hover" || variant == "pressed")
                {
                    QTest::mouseMove(&view, QPoint(30, 30) + widget->rect().center());
                    QTest::mouseMove(widget, widget->rect().center());
                    if (variant == "pressed")
                    {
                        QTest::mousePress(
                            &view, Qt::LeftButton, Qt::NoModifier, QPoint(30, 30) + widget->rect().center());
                        QTest::mousePress(widget, Qt::LeftButton, Qt::NoModifier, widget->rect().center());
                    }
                }
                if (variant == "keyboard")
                {
                    QTest::keyClick(&view, Qt::Key_Right);
                    QTest::keyClick(&view, Qt::Key_Up);
                    QTest::keyClick(&view, Qt::Key_Space);
                    QTest::keyClick(widget, Qt::Key_Right);
                    QTest::keyClick(widget, Qt::Key_Up);
                    QTest::keyClick(widget, Qt::Key_Space);
                }
                if (variant == "resize")
                {
                    reference->setSize(QSizeF(181, circle ? 97 : 9));
                    widget->resize(181, circle ? 97 : 9);
                }
                if (variant == "theme-change")
                {
                    QQmlExpression expression(
                        qmlContext(reference), reference, QString("ETheme.setDark(%1)").arg(dark ? "false" : "true"));
                    expression.evaluate();
                    EUI::ETheme::instance()->setDark(!dark);
                }
                if (variant == "resize")
                {
                    QTest::qWait(230);
                    driver.advanceBy(250);
                }
                auto referenceClocks = clocks(reference);
                for (auto *clock : referenceClocks)
                    if (!animation && clock->qtAnimation() && clock->qtAnimation()->isRunning())
                        clock->qtAnimation()->pause();
                linear.m_timer.stop();
                circular.m_timer.stop();
                if (variant == "phase-hide" || variant == "phase-disabled")
                {
                    for (auto *clock : referenceClocks)
                        if (clock->property("property").toString() == "phase")
                            clock->setCurrentTime(400);
                    if (circle)
                        circular.m_phase = .4;
                    else
                        linear.m_phase = .4;
                    reference->setProperty(variant == "phase-hide" ? "visible" : "enabled", false);
                    variant == "phase-hide" ? widget->hide() : widget->setEnabled(false);
                    reference->setProperty(variant == "phase-hide" ? "visible" : "enabled", true);
                    variant == "phase-hide" ? widget->show() : widget->setEnabled(true);
                    lifecycle = lifecycle && (circle ? circular.m_timer.isActive() : linear.m_timer.isActive());
                    linear.m_timer.stop();
                    circular.m_timer.stop();
                    for (auto *clock : referenceClocks)
                        if (clock->qtAnimation() && clock->qtAnimation()->isRunning())
                            clock->qtAnimation()->pause();
                }
                if (animation)
                {
                    QQmlExpression change(qmlContext(reference),
                                          reference,
                                          variant == "percentage-animation" ? "percentage=85" : "value=0.85");
                    change.evaluate();
                    if (circle)
                        variant == "percentage-animation" ? circular.setPercentage(85) : circular.setValue(.85);
                    else
                        variant == "percentage-animation" ? linear.setPercentage(85) : linear.setProgress(.85);
                    QCoreApplication::processEvents();
                }
                const QList<int> times = variant.startsWith("phase-") ? QList<int>{0}
                                         : phase                      ? QList<int>{0, 125, 500, 875}
                                         : animation                  ? QList<int>{0, 50, 100, 150, 200}
                                                                      : QList<int>{-1};
                int previousTime       = 0;
                for (int time : times)
                {
                    if (time >= 0)
                    {
                        for (auto *clock : referenceClocks)
                            if (clock->qtAnimation() && clock->qtAnimation()->isPaused())
                                clock->qtAnimation()->setCurrentTime(time);
                        if (animation)
                            driver.advanceBy(time - previousTime);
                        previousTime = time;
                        if (phase && variant != "phase-hide" && variant != "phase-disabled")
                        {
                            linear.m_phase         = time / 1000.;
                            circular.m_phase       = time / 1000.;
                            circular.m_canvasDirty = true;
                        }
                        if (variant == "retarget" && time == 100)
                        {
                            QQmlExpression change(qmlContext(reference), reference, "value=0.4");
                            change.evaluate();
                            circle ? circular.setValue(.4) : linear.setProgress(.4);
                            QCoreApplication::processEvents();
                        }
                        widget->update();
                    }
                    QTest::qWait(10);
                    QImage original;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                    original = rendering.grab();
                    if (original.isNull())
                        qFatal("Reference window capture failed");
#else
                    auto capture = view.contentItem()->grabToImage();
                    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                    if (capture->image().isNull() && !ready.wait(1000))
                        qFatal("Capture timeout: %s", qPrintable(name));
                    original = capture->image();
#endif
                    original    = original.convertToFormat(QImage::Format_ARGB32);
                    auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    if (original.size() != actual.size())
                        qFatal("Capture size mismatch: %dx%d / %dx%d (reference DPR %g, widgets DPR %g)",
                               original.width(),
                               original.height(),
                               actual.width(),
                               actual.height(),
                               view.effectiveDevicePixelRatio(),
                               owner.devicePixelRatioF());
                    int difference = 0, maximum = 0;
                    for (int y = 0; y < original.height(); ++y)
                    {
                        const auto *expectedPixels = reinterpret_cast<const QRgb *>(original.constScanLine(y));
                        const auto *pixels         = reinterpret_cast<const QRgb *>(actual.constScanLine(y));
                        for (int x = 0; x < original.width(); ++x)
                        {
                            const auto a = expectedPixels[x], b = pixels[x];
                            if (a == b)
                                continue;
                            const int delta = qMax(qAbs(qAlpha(a) - qAlpha(b)),
                                                   qMax(qAbs(qRed(a) - qRed(b)),
                                                        qMax(qAbs(qGreen(a) - qGreen(b)), qAbs(qBlue(a) - qBlue(b)))));
                            ++difference;
                            maximum = qMax(maximum, delta);
                        }
                    }
                    const qreal expected  = reference->property("normalizedValue").toReal();
                    const qreal value     = circle ? circular.value() : linear.progress();
                    const QString display = circle ? circular.displayText() : linear.displayText();
                    qreal expectedPhase   = -1;
                    for (auto *clock : referenceClocks)
                        if (clock->property("property").toString() == "phase")
                            if (auto *target = clock->property("target").value<QObject *>())
                                expectedPhase = target->property("phase").toReal();
                    const bool state = lifecycle && qAbs(expected - value) < .00001 &&
                                       display == reference->property("displayText").toString() &&
                                       widget->sizeHint() == QSize(qRound(reference->implicitWidth()),
                                                                   qRound(reference->implicitHeight()));
                    int referenceTextPixels = 0, widgetsTextPixels = 0;
                    if (variant == "text")
                        for (auto *child : reference->childItems())
                            if (child->property("text").toString() == display && child->isVisible())
                            {
                                const auto area =
                                    child->mapRectToItem(qobject_cast<QQuickItem *>(root), child->boundingRect());
                                const auto dpr        = owner.devicePixelRatioF();
                                const auto background = QColor(dark ? "#141414" : "white");
                                for (int y = qCeil(area.top() * dpr); y < qFloor(area.bottom() * dpr); ++y)
                                    for (int x = qCeil(area.left() * dpr); x < qFloor(area.right() * dpr); ++x)
                                    {
                                        referenceTextPixels += original.pixelColor(x, y) != background;
                                        widgetsTextPixels += actual.pixelColor(x, y) != background;
                                    }
                            }
                    const bool textVisible = variant != "text" || referenceTextPixels > 0 && widgetsTextPixels > 0;
                    const bool matched     = state && !difference && textVisible;
                    failures += !matched;
                    const auto frame = name + QString("-%1").arg(time);
                    samples.append(QJsonObject{{"case", frame},
                                               {"matched", matched},
                                               {"stateMatched", state},
                                               {"textVisible", textVisible},
                                               {"referenceTextPixels", referenceTextPixels},
                                               {"widgetsTextPixels", widgetsTextPixels},
                                               {"lifecycleMatched", lifecycle},
                                               {"differentPixels", difference},
                                               {"maxDelta", maximum},
                                               {"referenceValue", expected},
                                               {"widgetsValue", value},
                                               {"referenceText", reference->property("displayText").toString()},
                                               {"widgetsText", display}});
                    auto sample = samples.last().toObject();
                    sample.insert("referencePhase", expectedPhase);
                    sample.insert("widgetsPhase", circle ? circular.m_phase : linear.m_phase);
                    samples[samples.size() - 1] = sample;
                    if (!matched || qEnvironmentVariableIsSet("EUI_SAVE_IMAGES"))
                    {
                        original.save(output.filePath(frame + "-reference.png"));
                        actual.save(output.filePath(frame + "-widgets.png"));
                    }
                    if (qEnvironmentVariableIsSet("EUI_SAVE_RAW"))
                    {
                        if (auto *canvas = canvasItem(reference))
                        {
                            bool saved = false;
                            QMetaObject::invokeMethod(canvas,
                                                      "save",
                                                      Q_RETURN_ARG(bool, saved),
                                                      Q_ARG(QString, output.filePath(frame + "-reference-raw.png")));
                        }
                        (circle ? circular.m_canvas : linear.m_stripeCanvas[0])
                            .save(output.filePath(frame + "-widgets-raw.png"));
                    }
                }
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"fontDirectory", qEnvironmentVariable("QT_QPA_FONTDIR")},
                                           {"fontDpi", qEnvironmentVariable("QT_FONT_DPI")},
                                           {"dpr", app.devicePixelRatio()},
                                           {"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples}})
                     .toJson());
    qInfo() << samples.size() << "checks," << failures << "failures";
    return failures ? 1 : 0;
}
