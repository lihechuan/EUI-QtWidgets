#include <QDir>
#include <QFile>
#include <QTest>
#include <QWindow>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "ERate.h"
#include "style/ETheme.h"

class ObservedRate : public EUI::ERate
{
public:
    using EUI::ERate::ERate;

    QJsonArray trace;

protected:
    bool event(QEvent *event) override
    {
        const auto type = event->type();
        QJsonObject row{{"type", int(type)}, {"beforeHover", hoverValue()}};
        if (type == QEvent::MouseMove || type == QEvent::MouseButtonPress || type == QEvent::MouseButtonRelease)
        {
            const auto point = static_cast<QMouseEvent *>(event)->localPos();
            row.insert("x", point.x());
            row.insert("y", point.y());
        }
        if (type == QEvent::Enter)
        {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
            const auto point = static_cast<QEnterEvent *>(event)->position();
#else
            const auto point = static_cast<QEnterEvent *>(event)->localPos();
#endif
            row.insert("x", point.x());
            row.insert("y", point.y());
        }
        const bool result = EUI::ERate::event(event);
        if (type == QEvent::Enter || type == QEvent::Leave || type == QEvent::MouseMove ||
            type == QEvent::MouseButtonPress || type == QEvent::MouseButtonRelease)
        {
            row.insert("afterHover", hoverValue());
            trace.append(row);
        }
        return result;
    }
};

QJsonObject snapshot(QObject *root)
{
    QVariant result;
    if (!QMetaObject::invokeMethod(root, "snapshot", Q_RETURN_ARG(QVariant, result)))
        qFatal("Cannot query reference rate input");
    return QJsonDocument::fromJson(result.toString().toUtf8()).object();
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QV4_FORCE_INTERPRETER", "1");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    QApplication::setDoubleClickInterval(1);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || !QFontMetrics(app.font()).inFont(QChar('H')))
        qFatal("rate_input imports output [reference|widgets] [filter]");
    const QString backend = argc > 3 ? QString::fromLocal8Bit(argv[3]) : "both";
    if (backend != "both" && backend != "reference" && backend != "widgets")
        qFatal("Unknown rate input backend");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const QString variant : {"default",
                                  "half",
                                  "clearable",
                                  "readonly",
                                  "disabled",
                                  "spacing",
                                  "narrow",
                                  "short",
                                  "zero-width",
                                  "zero-height",
                                  "negative-spacing"})
        for (const QString action : {"click-first",
                                     "click-half",
                                     "click-repeat",
                                     "hover",
                                     "hover-first",
                                     "hover-within",
                                     "leave",
                                     "right-button",
                                     "release-only",
                                     "press-outside",
                                     "press-leave",
                                     "press-other",
                                     "drag-gap",
                                     "key-left",
                                     "key-right",
                                     "key-up",
                                     "key-down",
                                     "key-space"})
        {
            const auto name = variant + "-" + action;
            if (argc > 4 && !name.contains(QString::fromLocal8Bit(argv[4])))
                continue;
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(R"QML(import EUI 1.0
import QtQuick 2.15
Item {
    id: scene
    property var events: []
    property var traces: []
    width: 400
    height: 150
    function snapshot() {
        return JSON.stringify({value: rate.value, score: rate.currentScore, events: events})
    }
    function resetEvents() { events = [] }
    function trace() { return JSON.stringify({events: traces}) }
    function observe(area) {
                const observer = Qt.createQmlObject('import QtQuick 2.15; Connections {'
                    + 'target: null; function record(kind) { scene.traces.push({kind: kind,'
                    + 'starX: target.parent.x, x: target.mouseX, y: target.mouseY, inside: target.containsMouse,'
                    + 'pressed: target.pressed, hover: rate.hoverValue}) }'
                    + 'function onEntered() { record("enter") }'
                    + 'function onExited() { record("exit") }'
                    + 'function onPressed(mouse) { record("press") }'
                    + 'function onReleased(mouse) { record("release") }'
                    + 'function onPositionChanged(mouse) { record("move") } }', area)
                observer.target = area
    }
    ERate {
        id: rate
        objectName: "rate"
        x: 20
        y: 20
        value: 2
        onValueChanged: scene.events.push(["value", value])
        onRated: function(nextValue) { scene.events.push(["rated", nextValue]) }
    }
})QML",
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            auto *reference = root->findChild<QQuickItem *>("rate");
            view.setContent(QUrl(), &component, root);
            view.resize(400, 150);
            if (backend != "widgets")
                view.show();
            view.resize(400, 150);
            QWidget owner;
            owner.setAttribute(Qt::WA_ShowWithoutActivating);
            owner.setWindowFlag(Qt::Tool);
            owner.setWindowFlag(Qt::WindowDoesNotAcceptFocus);
            owner.setWindowOpacity(0);
            owner.resize(400, 150);
            ObservedRate rate(&owner);
            rate.setValue(2);
            if (variant == "half")
            {
                reference->setProperty("allowHalf", true);
                rate.setAllowHalf(true);
            }
            if (variant == "clearable")
            {
                reference->setProperty("clearable", true);
                rate.setClearable(true);
            }
            if (variant == "readonly")
            {
                reference->setProperty("readOnly", true);
                rate.setReadOnly(true);
            }
            if (variant == "disabled")
            {
                reference->setProperty("enabled", false);
                rate.setEnabled(false);
            }
            if (variant == "spacing")
            {
                reference->setProperty("spacing", 0);
                rate.setSpacing(0);
            }
            if (variant == "negative-spacing")
            {
                reference->setProperty("spacing", -2);
                rate.setSpacing(-2);
            }
            rate.setGeometry(QRect(QPoint(20, 20), rate.sizeHint()));
            if (variant == "narrow" || variant == "zero-width")
            {
                const int width = variant == "narrow" ? 10 : 0;
                rate.resize(width, rate.height());
                reference->setWidth(width);
            }
            if (variant == "short" || variant == "zero-height")
            {
                const int height = variant == "short" ? 8 : 0;
                rate.resize(rate.width(), height);
                reference->setHeight(height);
            }
            if (backend != "reference")
            {
                owner.show();
                rate.show();
            }
            QTest::qWait(8);
            if (backend != "reference")
                owner.grab();
            if (!QMetaObject::invokeMethod(root, "resetEvents"))
                qFatal("Cannot clear rate input notifications");
            QList<QQuickItem *> items{qobject_cast<QQuickItem *>(root)};
            for (int index = 0; index < items.size(); ++index)
            {
                auto *item = items[index];
                items.append(item->childItems());
                if (item->metaObject()->indexOfProperty("containsMouse") >= 0)
                    if (!QMetaObject::invokeMethod(root, "observe", Q_ARG(QVariant, QVariant::fromValue(item))))
                        qFatal("Cannot observe rate input events");
            }
            QJsonArray events;
            QObject::connect(&rate,
                             &EUI::ERate::valueChanged,
                             [&] {
                                 events.append(QJsonArray{"value", rate.value()});
                             });
            QObject::connect(&rate, &EUI::ERate::rated, [&] { events.append(QJsonArray{"rated", rate.value()}); });
            const int stride = variant == "spacing" ? 20 : variant == "negative-spacing" ? 18 : 26;
            const QPoint point(20 + stride + 4, 36), outside(350, 130), other(20 + 3 * stride + 4, 36);
            QJsonObject original, native;
            for (QWindow *window : {static_cast<QWindow *>(&view), owner.windowHandle()})
            {
                if (backend == "reference" && window != &view || backend == "widgets" && window == &view)
                    continue;
                QTest::mouseMove(window, outside, 5);
                QTest::qWait(5);
                if (action.startsWith("key"))
                {
                    if (window == &view)
                    {
                        view.requestActivate();
                        QTest::qWait(3);
                        reference->forceActiveFocus();
                        if (variant != "disabled" && !reference->hasActiveFocus())
                            qFatal("Rate reference did not receive keyboard focus");
                    }
                    else
                    {
                        QApplication::setActiveWindow(&owner);
                        rate.setFocus();
                    }
                    const auto key = action == "key-left"    ? Qt::Key_Left
                                     : action == "key-right" ? Qt::Key_Right
                                     : action == "key-up"    ? Qt::Key_Up
                                     : action == "key-down"  ? Qt::Key_Down
                                                             : Qt::Key_Space;
                    QTest::keyClick(window, key, Qt::NoModifier, 5);
                }
                else if (action == "hover" || action == "leave" || action == "hover-first" || action == "hover-within")
                {
                    const auto at = action == "hover-first" || action == "hover-within" ? QPoint(24, 36) : point;
                    QTest::mouseMove(window, at, 5);
                    if (action == "hover-within")
                        QTest::mouseMove(window, at + QPoint(1, 0), 5);
                    if (action == "leave")
                        QTest::mouseMove(window, outside, 5);
                }
                else if (action == "release-only")
                {
                    QTest::mouseMove(window, point, 5);
                    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, point, 5);
                }
                else if (action.startsWith("press") || action == "drag-gap")
                {
                    const auto from = action == "press-outside" ? outside : point;
                    const auto end  = action == "press-leave"   ? outside
                                      : action == "press-other" ? other
                                      : action == "drag-gap"    ? QPoint(20 + stride + 23, 36)
                                                                : point;
                    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, from, 5);
                    QTest::mouseMove(window, end, 5);
                    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, end, 5);
                }
                else
                {
                    const QPoint at   = action == "click-first" ? QPoint(24, 36) : point;
                    const auto button = action == "right-button" ? Qt::RightButton : Qt::LeftButton;
                    QTest::mouseClick(window, button, Qt::NoModifier, at, 5);
                    if (action == "click-repeat")
                        QTest::mouseClick(window, button, Qt::NoModifier, at, 5);
                }
                QCoreApplication::processEvents();
                if (window == &view)
                    original = snapshot(root);
                else
                    native = QJsonObject{{"value", rate.value()}, {"score", rate.currentScore()}, {"events", events}};
            }
            const bool matched = backend != "both" || original == native;
            QVariant trace;
            if (!QMetaObject::invokeMethod(root, "trace", Q_RETURN_ARG(QVariant, trace)))
                qFatal("Cannot read rate input trace");
            failures += !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"reference", original},
                                       {"widgets", native},
                                       {"referenceTrace", QJsonDocument::fromJson(trace.toString().toUtf8()).object()},
                                       {"widgetsTrace", rate.trace}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rate input report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples}})
                     .toJson());
    return failures ? 1 : 0;
}
