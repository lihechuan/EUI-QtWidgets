#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QJSValue>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QJsonObject>
#include <QWheelEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QAnimationDriver>
#include <QVariantAnimation>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>
#include <QtQuick/private/qquickflickable_p_p.h>
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QtGui/private/qeventpoint_p.h>
#endif

#include "EText.h"
#include "EButton.h"
#include "EOrgChart.h"
#include "style/ETheme.h"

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
QVariant valueOf(const QVariant &value)
{
    return value.userType() == qMetaTypeId<QJSValue>() ? value.value<QJSValue>().toVariant() : value;
}
void dragMouse(QWidget *target, const QPoint &position, int delay = 16)
{
    QTest::qWait(delay);
    QTest::lastMouseTimestamp += delay;
    QMouseEvent event(QEvent::MouseMove,
                      position,
                      position,
                      target->mapToGlobal(position),
                      Qt::NoButton,
                      Qt::LeftButton,
                      Qt::NoModifier);
    event.setTimestamp(++QTest::lastMouseTimestamp);
    QApplication::sendEvent(target, &event);
}
QJsonArray signalArguments(const QSignalSpy &spy)
{
    QJsonArray result;
    for (const auto &arguments : spy)
    {
        QJsonArray row;
        for (const auto &argument : arguments)
            row.append(QJsonValue::fromVariant(valueOf(argument)));
        result.append(row);
    }
    return result;
}
QVariantMap node(const QVariant &key, const QString &label, const QVariantList &children = {})
{
    QVariantMap result{{"key", key}, {"label", label}};
    if (!children.isEmpty())
        result.insert("children", children);
    return result;
}
QVariant modelFor(const QString &variant)
{
    if (variant == "empty")
        return QVariantList{};
    if (variant == "scalar")
        return 17;
    if (variant == "single")
        return QVariantList{node("team", "Team")};
    if (variant == "zero-label-width")
        return QVariantList{node("team", "R")};
    if (variant == "forest")
        return QVariantList{node("a", "A", {node("a1", "A1"), node("a2", "A2")}), node("b", "B"), node("c", "C")};
    if (variant == "duplicate")
        return QVariantList{node("team", "Team", {node("same", "A"), node("same", "B")})};
    if (variant == "invalid")
        return QVariantList{node("team", "Team", {QVariant(), 17, "bad"})};
    if (variant == "invalid-root")
        return QVariantList{QVariant(), node("a", "A")};
    if (variant == "implicit-keys")
        return QVariantList{QVariantMap{
            {"label", "Team"}, {"children", QVariantList{QVariantMap{{"label", "A"}}, QVariantMap{{"label", "B"}}}}}};
    if (variant == "numeric-type-duplicate")
        return QVariantList{node(1, "One", {node(1., "Duplicate")})};
    if (variant == "collapsed-invalid-checkbox")
        return QVariantList{node("team", "Team", {QVariant(), 17, "bad"})};
    if (variant == "numeric-keys" || variant == "numeric-double-select")
        return QVariantList{node(1, "One", {node(2, "Two"), node("2", "String Two"), node(false, "False")})};
    if (variant == "falsy-labels")
        return QVariantList{
            QVariantMap{{"key", "team"},
                        {"label", ""},
                        {"text", "Fallback"},
                        {"children",
                         QVariantList{QVariantMap{{"key", "zero"}, {"label", 0}, {"text", "Zero"}},
                                      QVariantMap{{"key", "false"}, {"label", false}, {"text", "False"}},
                                      QVariantMap{{"key", "null"}, {"label", QVariant()}, {"text", "Null"}}}}}};
    if (variant == "wide" || variant == "scroll-horizontal" || variant == "scroll-edge" ||
        variant == "inertia-horizontal" || variant.startsWith("handle-drag-horizontal") ||
        variant == "viewport-drag-horizontal" || variant == "drag-inertia-horizontal")
    {
        QVariantList children;
        for (int i = 0; i < 8; ++i)
            children.append(node(QString::number(i), "Node " + QString::number(i)));
        return QVariantList{node("team", "Team", children)};
    }
    if (variant == "deep" || variant == "too-deep" || variant == "collapsed-deep-checkbox" ||
        variant == "scroll-vertical" || variant == "wheel-scroll" || variant.startsWith("inertia") ||
        variant.startsWith("viewport-drag") || variant.startsWith("drag-inertia") || variant == "drag-pause-return" ||
        variant.startsWith("handle-drag-vertical") || variant == "pixel-wheel")
    {
        QVariantMap root = node("last", "Last");
        for (int i = 0; i < (variant == "too-deep" || variant == "collapsed-deep-checkbox" ? 130 : 7); ++i)
            root = node(QString::number(i), "Node " + QString::number(i), {root});
        return QVariantList{root};
    }
    auto root = node(
        "team",
        (variant == "chinese" || variant.endsWith("-chinese")) ? QString::fromUtf8("产品团队") : "Product team",
        {node("design", (variant == "chinese" || variant.endsWith("-chinese")) ? QString::fromUtf8("设计") : "Design"),
         node("dev",
              (variant == "chinese" || variant.endsWith("-chinese")) ? QString::fromUtf8("研发") : "Development",
              {node("qa",
                    (variant == "chinese" || variant.endsWith("-chinese")) ? QString::fromUtf8("质量保障")
                                                                           : "Quality assurance")})});
    if (variant == "node-disabled" || variant == "disabled-select" || variant == "falsy-disabled")
    {
        auto children = root.value("children").toList();
        auto disabled = children[1].toMap();
        disabled.insert("disabled",
                        variant == "falsy-disabled" ? QVariant(QVariantMap{{"value", false}}) : QVariant(true));
        children[1] = disabled;
        root.insert("children", children);
    }
    if (variant == "long-label")
        root.insert("label", "A very long node title that must elide at the card boundary");
    return variant == "object-model" ? QVariant(root) : QVariant(QVariantList{root});
}
QString json(const QVariant &value)
{
    return QString::fromUtf8(
               QJsonDocument(QJsonObject{{"value", QJsonValue::fromVariant(value)}}).toJson(QJsonDocument::Compact))
        .mid(9)
        .chopped(1);
}
QQuickItem *flickable(QQuickItem *item)
{
    for (auto *child : item->childItems())
        if (child->inherits("QQuickFlickable"))
            return child;
    return nullptr;
}
QQuickItem *referenceNode(QQuickItem *item, const QVariant &key)
{
    if (item->property("entry").isValid() &&
        valueOf(item->property("entry")).toMap().value("key").toString() == key.toString())
        return item;
    for (auto *child : item->childItems())
        if (auto *found = referenceNode(child, key))
            return found;
    return nullptr;
}
EUI::EButton *nativeNode(EUI::EOrgChart &chart, const QVariant &key)
{
    for (auto *button : chart.findChildren<EUI::EButton *>("orgChartNode"))
        if (button->isVisible() && button->property("nodeKey").toString() == key.toString())
            return button;
    return nullptr;
}
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("org_chart_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString variant : {"default",
                                      "object-model",
                                      "empty",
                                      "single",
                                      "forest",
                                      "duplicate",
                                      "invalid",
                                      "invalid-root",
                                      "scalar",
                                      "implicit-keys",
                                      "numeric-keys",
                                      "numeric-double-select",
                                      "falsy-labels",
                                      "wide",
                                      "deep",
                                      "too-deep",
                                      "chinese",
                                      "long-label",
                                      "node-disabled",
                                      "disabled",
                                      "hidden",
                                      "selected",
                                      "collapsed",
                                      "select",
                                      "reselect",
                                      "multiple",
                                      "checkbox",
                                      "none",
                                      "invalid-mode",
                                      "disabled-select",
                                      "unknown-select",
                                      "toggle",
                                      "toggle-twice",
                                      "unknown-toggle",
                                      "mouse-select",
                                      "mouse-toggle",
                                      "hover",
                                      "pressed",
                                      "keyboard-node",
                                      "node-width",
                                      "zero-label-width",
                                      "node-height",
                                      "horizontal-gap",
                                      "vertical-gap",
                                      "zero-node",
                                      "negative-gap",
                                      "fractional",
                                      "resize",
                                      "replace",
                                      "clear",
                                      "theme-change",
                                      "narrow",
                                      "short",
                                      "custom",
                                      "checkbox-on",
                                      "checkbox-off",
                                      "multiple-on",
                                      "numeric-type-duplicate",
                                      "falsy-disabled",
                                      "collapsed-invalid-checkbox",
                                      "collapsed-deep-checkbox",
                                      "scroll-horizontal",
                                      "scroll-vertical",
                                      "scroll-edge",
                                      "wheel-scroll",
                                      "inertia",
                                      "inertia-horizontal",
                                      "inertia-retarget",
                                      "inertia-reverse",
                                      "inertia-stop",
                                      "inertia-end-bound",
                                      "inertia-tiny-bound",
                                      "handle-drag-horizontal",
                                      "handle-drag-vertical",
                                      "viewport-drag-vertical",
                                      "viewport-drag-horizontal",
                                      "viewport-drag-over-top",
                                      "viewport-drag-disabled",
                                      "pixel-wheel",
                                      "drag-inertia-vertical",
                                      "drag-inertia-horizontal",
                                      "drag-inertia-over-top",
                                      "drag-pause-return",
                                      "gallery-1",
                                      "gallery-2",
                                      "gallery-3",
                                      "gallery-4",
                                      "gallery-5",
                                      "gallery-1-chinese",
                                      "gallery-2-chinese",
                                      "gallery-3-chinese",
                                      "gallery-4-chinese",
                                      "gallery-5-chinese",
                                      "handle-drag-horizontal-middle35",
                                      "handle-drag-horizontal-middle65",
                                      "handle-drag-vertical-middle35",
                                      "handle-drag-vertical-middle65"})
            for (int frameTime :
                 (variant.startsWith("inertia") || variant.startsWith("drag-inertia") || variant == "drag-pause-return")
                     ? QList<int>{0, 16, 32, 64, 96, 128, 192, 256, 384, 416, 512, 640, 900}
                     : QList<int>{-1})
            {
                const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant) +
                                     (frameTime < 0 ? QString() : QString("-%1ms").arg(frameTime));
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                std::unique_ptr<ManualDriver> driver;
                if (frameTime >= 0)
                {
                    driver = std::make_unique<ManualDriver>();
                    driver->install();
                }
                EUI::ETheme::instance()->setDark(dark);
                auto model = modelFor(variant);
                QSize extent(600, 320);
                if (variant.startsWith("gallery-"))
                    extent = QSize(700, 270);
                if (variant == "narrow" || variant == "scroll-edge")
                    extent.setWidth(220);
                if (variant == "short" || variant == "scroll-edge")
                    extent.setHeight(110);
                if (variant == "inertia-tiny-bound")
                    extent.setHeight(40);
                qreal nodeWidth     = variant == "node-width"         ? 110
                                      : variant == "zero-label-width" ? 30
                                      : variant == "zero-node"        ? 0
                                      : variant == "fractional"       ? 149.5
                                                                      : 150;
                qreal nodeHeight    = variant == "node-height"  ? 72
                                      : variant == "zero-node"  ? 0
                                      : variant == "fractional" ? 55.5
                                                                : 56;
                qreal horizontalGap = variant == "horizontal-gap" ? 44
                                      : variant == "negative-gap" ? -10
                                      : variant == "fractional"   ? 19.5
                                                                  : 20;
                qreal verticalGap   = variant == "vertical-gap"   ? 24
                                      : variant == "negative-gap" ? -10
                                      : variant == "fractional"   ? 47.5
                                                                  : 48;
                const QString mode  = (variant.startsWith("multiple") || variant.startsWith("gallery-3")) ? "multiple"
                                      : (variant.contains("checkbox") || variant.startsWith("gallery-4")) ? "checkbox"
                                      : variant == "none"                                                 ? "none"
                                      : variant == "invalid-mode"                                         ? "invalid"
                                                                                                          : "single";
                const QVariantList selected  = (variant == "selected" || variant.startsWith("gallery-3"))
                                                   ? QVariantList{"design", "qa"}
                                               : variant == "checkbox-off" ? QVariantList{"dev", "qa"}
                                                                           : QVariantList{};
                const QVariantList collapsed = (variant == "collapsed" || variant.startsWith("gallery-2"))
                                                   ? QVariantList{"dev"}
                                               : variant == "collapsed-invalid-checkbox" ? QVariantList{"team"}
                                               : variant == "collapsed-deep-checkbox"    ? QVariantList{"129"}
                                                                                         : QVariantList{};
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                QQmlEngine referenceEngine;
                QWindow renderHost;
                renderHost.setFlag(Qt::Tool);
                renderHost.setFlag(Qt::WindowDoesNotAcceptFocus);
                renderHost.setScreen(QGuiApplication::primaryScreen());
                renderHost.resize(800, 448);
                renderHost.show();
                ReferenceRenderControl rendering(&renderHost);
                QQuickWindow view(&rendering);
                auto *engine = &referenceEngine;
#else
                QQuickView view;
                view.setOpacity(0);
                auto *engine = view.engine();
#endif
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                engine->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(engine);
                const QString delegate = (variant == "custom" || variant.startsWith("gallery-5"))
                                             ? "nodeDelegate:EText{anchors.centerIn:parent;text:'★ '+parent.node.label}"
                                             : "";
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:800;height:448;color:'%1';"
                            "Component.onCompleted:ETheme.setDark(%2);EOrgChart{objectName:'tested';x:24;y:24;width:%3;"
                            "height:%4;"
                            "model:%5;nodeWidth:%6;nodeHeight:%7;horizontalGap:%8;verticalGap:%9;selectionMode:'%10';"
                            "selectedKeys:%11;collapsedKeys:%12;%13}}")
                        .arg(dark ? "#141414" : "white", dark ? "true" : "false")
                        .arg(extent.width())
                        .arg(extent.height())
                        .arg(json(model))
                        .arg(nodeWidth)
                        .arg(nodeHeight)
                        .arg(horizontalGap)
                        .arg(verticalGap)
                        .arg(mode, json(selected), json(collapsed), delegate)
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
                view.resize(800, 448);
                view.show();
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAutoFillBackground(true);
                owner.resize(800, 448);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
                owner.setPalette(palette);
                EUI::EOrgChart widget(&owner);
                widget.setGeometry(QRect(QPoint(24, 24), extent));
                widget.setModel(model);
                widget.setNodeWidth(nodeWidth);
                widget.setNodeHeight(nodeHeight);
                widget.setHorizontalGap(horizontalGap);
                widget.setVerticalGap(verticalGap);
                widget.setSelectionMode(mode);
                widget.setSelectedKeys(selected);
                widget.setCollapsedKeys(collapsed);
                if ((variant == "custom" || variant.startsWith("gallery-5")))
                    widget.setNodeFactory(
                        [](const QVariantMap &node, bool, QWidget *parent)
                        {
                            auto *label =
                                new EUI::EText(QString::fromUtf8("★ ") + node.value("label").toString(), parent);
                            label->setAttribute(Qt::WA_TransparentForMouseEvents);
                            label->setAlignment(Qt::AlignLeft | Qt::AlignTop);
                            return label;
                        });
                if (variant == "disabled" || variant == "viewport-drag-disabled")
                {
                    reference->setEnabled(false);
                    widget.setEnabled(false);
                }
                if (variant == "hidden")
                    reference->setVisible(false);
                QSignalSpy clickedOriginal(reference, SIGNAL(nodeClicked(QVariant)));
                QSignalSpy selectedOriginal(reference, SIGNAL(selectionChanged(QVariant)));
                QSignalSpy toggledOriginal(reference, SIGNAL(toggled(QVariant, bool)));
                QSignalSpy clickedNative(&widget, &EUI::EOrgChart::nodeClicked);
                QSignalSpy selectedNative(&widget, &EUI::EOrgChart::selectionChanged);
                QSignalSpy toggledNative(&widget, &EUI::EOrgChart::toggled);
                owner.show();
                widget.setVisible(variant != "hidden");
                QTest::qWait(30);
                if (view.size() != QSize(800, 448))
                    view.resize(800, 448);
                QTest::mouseMove(&view, QPoint(4, 4));
                if (!driver)
                {
                    // Setup hover animations must not register before the manual input clock starts.
                    QEvent leave(QEvent::Leave);
                    QApplication::sendEvent(&view, &leave);
                }
                const auto call = [&](const QString &expression)
                {
                    QQmlExpression action(qmlContext(reference), reference, expression);
                    const auto result = action.evaluate();
                    if (action.hasError())
                        qFatal("%s", qPrintable(action.error().toString()));
                    return result;
                };
                QVariant originalResult, nativeResult;
                if (QStringList{"select",
                                "reselect",
                                "multiple",
                                "checkbox",
                                "none",
                                "invalid-mode",
                                "disabled-select",
                                "unknown-select",
                                "numeric-double-select",
                                "checkbox-on",
                                "checkbox-off",
                                "multiple-on",
                                "collapsed-invalid-checkbox",
                                "collapsed-deep-checkbox"}
                        .contains(variant))
                {
                    const QVariant key = variant == "unknown-select"               ? QVariant("missing")
                                         : variant == "numeric-double-select"      ? QVariant(2.)
                                         : variant == "collapsed-invalid-checkbox" ? QVariant("team")
                                         : variant == "collapsed-deep-checkbox"    ? QVariant("129")
                                                                                   : QVariant("dev");
                    originalResult     = call("select(" + json(key) + ")");
                    nativeResult       = widget.select(key);
                    if (variant == "reselect" || variant == "multiple" || variant == "checkbox")
                    {
                        originalResult = call("select(" + json(key) + ")");
                        nativeResult   = widget.select(key);
                    }
                }
                if (variant == "toggle" || variant == "toggle-twice" || variant == "unknown-toggle")
                {
                    const QString key = variant == "unknown-toggle" ? "missing" : "dev";
                    originalResult    = call("toggle('" + key + "')");
                    nativeResult      = widget.toggle(key);
                    if (variant == "toggle-twice")
                    {
                        originalResult = call("toggle('" + key + "')");
                        nativeResult   = widget.toggle(key);
                    }
                }
                if (variant == "resize")
                {
                    reference->setSize(QSizeF(400, 250));
                    widget.resize(400, 250);
                }
                if (variant == "replace" || variant == "clear")
                {
                    model = variant == "clear" ? QVariant(QVariantList{})
                                               : QVariant(QVariantList{node("changed", "Changed")});
                    reference->setProperty("model", model);
                    widget.setModel(model);
                }
                if (variant == "theme-change")
                {
                    call(QString("ETheme.setDark(%1)").arg(dark ? "false" : "true"));
                    EUI::ETheme::instance()->setDark(!dark);
                }
                if (variant.startsWith("scroll-"))
                {
                    auto *originalView = flickable(reference);
                    const int x        = variant == "scroll-horizontal" ? 170
                                         : variant == "scroll-edge"
                                             ? qRound(originalView->property("contentWidth").toReal() - originalView->width())
                                             : 0;
                    const int y =
                        variant == "scroll-vertical" ? 200
                        : variant == "scroll-edge"
                            ? qRound(originalView->property("contentHeight").toReal() - originalView->height())
                            : 0;
                    originalView->setProperty("contentX", x);
                    originalView->setProperty("contentY", y);
                    widget.horizontalScrollBar()->setValue(x);
                    widget.verticalScrollBar()->setValue(y);
                }
                if (variant.contains("bound"))
                {
                    auto *originalView = flickable(reference);
                    originalView->setProperty(
                        "contentY", originalView->property("contentHeight").toReal() - originalView->height() - 10);
                    widget.verticalScrollBar()->setValue(widget.verticalScrollBar()->maximum() - 10);
                }
                if (variant == "wheel-scroll" || variant.startsWith("inertia"))
                {
                    if (driver)
                        QQuickFlickablePrivate::get(qobject_cast<QQuickFlickable *>(flickable(reference)))
                            ->timeline.setSyncMode(QQuickTimeLine::GlobalSync);
                    const QPointF position(200, variant == "inertia-tiny-bound" ? 40 : 160);
                    QWheelEvent originalWheel(position,
                                              view.mapToGlobal(position.toPoint()),
                                              QPoint(),
                                              variant == "inertia-horizontal" ? QPoint(-120, 0) : QPoint(0, -120),
                                              Qt::NoButton,
                                              Qt::NoModifier,
                                              Qt::NoScrollPhase,
                                              false);
                    QWheelEvent nativeWheel(position - QPointF(24, 24),
                                            owner.mapToGlobal(position.toPoint()),
                                            QPoint(),
                                            variant == "inertia-horizontal" ? QPoint(-120, 0) : QPoint(0, -120),
                                            Qt::NoButton,
                                            Qt::NoModifier,
                                            Qt::NoScrollPhase,
                                            false);
                    originalWheel.setTimestamp(1000);
                    nativeWheel.setTimestamp(1000);
                    QApplication::sendEvent(
                        variant == "inertia-tiny-bound" ? static_cast<QObject *>(flickable(reference)) : &view,
                        &originalWheel);
                    QApplication::sendEvent(widget.viewport(), &nativeWheel);
                }
                if (QStringList{"mouse-select", "mouse-toggle", "hover", "pressed", "keyboard-node"}.contains(variant))
                {
                    auto *originalButton = referenceNode(reference, "dev");
                    auto *nativeButton   = nativeNode(widget, "dev");
                    if (!originalButton || !nativeButton)
                        qFatal("Missing actual organization node");
                    QPoint point =
                        originalButton->mapToScene(QPointF(originalButton->width() / 2, originalButton->height() / 2))
                            .toPoint();
                    if (variant == "mouse-toggle")
                    {
                        point = originalButton
                                    ->mapToScene(QPointF(originalButton->width() / 2, originalButton->height() + 6))
                                    .toPoint();
                        for (auto *button : widget.findChildren<EUI::EButton *>("orgChartToggle"))
                            if (button->isVisible() && button->geometry().center().x() >= nativeButton->x() &&
                                button->geometry().center().x() <= nativeButton->geometry().right())
                                nativeButton = button;
                    }
                    QTest::mouseMove(&view, point);
                    QTest::mouseMove(nativeButton, nativeButton->rect().center());
                    if (variant == "mouse-select" || variant == "mouse-toggle")
                    {
                        QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, point);
                        QTest::mouseClick(nativeButton, Qt::LeftButton, Qt::NoModifier, nativeButton->rect().center());
                    }
                    if (variant == "pressed")
                    {
                        QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, point);
                        QTest::mousePress(nativeButton, Qt::LeftButton, Qt::NoModifier, nativeButton->rect().center());
                    }
                    if (variant == "keyboard-node")
                    {
                        originalButton->forceActiveFocus(Qt::TabFocusReason);
                        nativeButton->setFocus(Qt::TabFocusReason);
                        QTest::keyClick(&view, Qt::Key_Space);
                        QTest::keyClick(nativeButton, Qt::Key_Space);
                    }
                }
                if (variant.startsWith("handle-drag"))
                {
                    const auto orientation  = variant.contains("horizontal") ? Qt::Horizontal : Qt::Vertical;
                    QQuickItem *originalBar = nullptr;
                    QScrollBar *nativeBar   = nullptr;
                    for (auto *child : flickable(reference)->childItems())
                        if (child->inherits("QQuickScrollBar") && child->property("orientation").toInt() == orientation)
                            originalBar = child;
                    for (auto *bar :
                         widget.viewport()->findChildren<QScrollBar *>(QString(), Qt::FindDirectChildrenOnly))
                        if (bar->orientation() == orientation && bar->isVisible())
                            nativeBar = bar;
                    if (!originalBar || !nativeBar)
                        qFatal("Missing actual scroll handle");
                    const auto *content =
                        qobject_cast<QQuickItem *>(qvariant_cast<QObject *>(originalBar->property("contentItem")));
                    const auto start =
                        content->mapToScene(QPointF(content->width() / 2, content->height() / 2)).toPoint();
                    const qreal ratio       = variant.endsWith("35") ? .35 : variant.endsWith("65") ? .65 : 1.2;
                    const QPoint endLocal   = orientation == Qt::Vertical
                                                  ? QPoint(8, qRound(originalBar->height() * ratio))
                                                  : QPoint(qRound(originalBar->width() * ratio), 8);
                    const auto end          = originalBar->mapToScene(endLocal).toPoint();
                    const QPoint startLocal = originalBar->mapFromScene(start).toPoint();
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, start);
                    QTest::mousePress(nativeBar, Qt::LeftButton, Qt::NoModifier, startLocal);
                    QTest::mouseMove(&view, end, 20);
                    dragMouse(nativeBar, endLocal, 20);
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, end);
                    QTest::mouseRelease(nativeBar, Qt::LeftButton, Qt::NoModifier, endLocal);
                    QTest::mouseMove(&view, QPoint(700, 400));
                    QTest::mouseMove(widget.viewport(), QPoint(700, 400));
                }
                if (variant.startsWith("viewport-drag") || variant.startsWith("drag-inertia") ||
                    variant == "drag-pause-return")
                {
                    if (driver)
                        QQuickFlickablePrivate::get(qobject_cast<QQuickFlickable *>(flickable(reference)))
                            ->timeline.setSyncMode(QQuickTimeLine::GlobalSync);
                    const QPointF start(100, 200);
                    const bool horizontal = variant.endsWith("horizontal");
                    const bool overTop    = variant == "viewport-drag-over-top" || variant == "drag-inertia-over-top" ||
                                         variant == "drag-pause-return";
                    if (!driver)
                    {
                        QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, start.toPoint());
                        QTest::mousePress(
                            widget.viewport(), Qt::LeftButton, Qt::NoModifier, (start - QPointF(24, 24)).toPoint());
                        for (int distance : {15, 30, 60, 100})
                        {
                            const auto displacement =
                                horizontal ? QPointF(-distance, 0) : QPointF(0, overTop ? distance : -distance);
                            QTest::mouseMove(&view, (start + displacement).toPoint(), 16);
                            dragMouse(widget.viewport(), (start + displacement - QPointF(24, 24)).toPoint(), 16);
                        }
                    }
                    else
                    {
                        const auto pressGlobal = QPointF(view.mapToGlobal(start.toPoint()));
                        QPointF last           = start;
                        ulong previousTime     = 1000;
                        const auto mouse       = [&](QEvent::Type type, const QPointF &point, ulong timestamp)
                        {
                            const bool released = type == QEvent::MouseButtonRelease;
                            const auto button   = type == QEvent::MouseMove ? Qt::NoButton : Qt::LeftButton;
                            const auto buttons  = released ? Qt::NoButton : Qt::LeftButton;
                            const auto local    = point - QPointF(24, 24);
                            QMouseEvent original(
                                type, local, point, view.mapToGlobal(point.toPoint()), button, buttons, Qt::NoModifier);
                            QMouseEvent native(type,
                                               local,
                                               local,
                                               owner.mapToGlobal(point.toPoint()),
                                               button,
                                               buttons,
                                               Qt::NoModifier);
                            original.setTimestamp(timestamp);
                            native.setTimestamp(timestamp);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
                            auto &originalPoint = original.point(0);
                            QMutableEventPoint::setGlobalPressPosition(originalPoint, pressGlobal);
                            QMutableEventPoint::setPressTimestamp(originalPoint, 1000);
                            QMutableEventPoint::setGlobalLastPosition(originalPoint, view.mapToGlobal(last.toPoint()));
                            if (type == QEvent::MouseMove)
                                QMutableEventPoint::setVelocity(
                                    originalPoint, QVector2D((point - last) * 1000 / (timestamp - previousTime)));
                            if (QQuickFlickablePrivate::get(qobject_cast<QQuickFlickable *>(flickable(reference)))
                                    ->stealMouse)
                                original.setExclusiveGrabber(originalPoint, flickable(reference));

#endif
                            QApplication::sendEvent(flickable(reference), &original);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
                            if (released)
                            {
                                original.setExclusiveGrabber(original.point(0), nullptr);
                                QEvent leave(QEvent::Leave);
                                QApplication::sendEvent(&view, &leave);
                            }
#endif
                            QApplication::sendEvent(widget.viewport(), &native);
                            last         = point;
                            previousTime = timestamp;
                        };
                        mouse(QEvent::MouseButtonPress, start, 1000);

                        int tick = 1;
                        for (int distance : {15, 30, 60, 100})
                            mouse(QEvent::MouseMove,
                                  start +
                                      (horizontal ? QPointF(-distance, 0) : QPointF(0, overTop ? distance : -distance)),
                                  1000 + 16 * tick++);

                        driver->advanceBy(0);
                        QCoreApplication::processEvents();

                        mouse(QEvent::MouseButtonRelease, last, variant == "drag-pause-return" ? 1200 : 1065);
                    }
                }
                if (variant == "pixel-wheel")
                {
                    const QPointF point(100, 200);
                    int tick = 0;
                    for (const QPoint delta : {QPoint(), QPoint(0, -20), QPoint(0, -30), QPoint(0, -40), QPoint()})
                    {
                        const auto phase = tick == 0 ? Qt::ScrollBegin : tick == 4 ? Qt::ScrollEnd : Qt::ScrollUpdate;
                        QWheelEvent original(point,
                                             view.mapToGlobal(point.toPoint()),
                                             delta,
                                             QPoint(),
                                             Qt::NoButton,
                                             Qt::NoModifier,
                                             phase,
                                             false,
                                             Qt::MouseEventSynthesizedBySystem);
                        QWheelEvent native(point - QPointF(24, 24),
                                           owner.mapToGlobal(point.toPoint()),
                                           delta,
                                           QPoint(),
                                           Qt::NoButton,
                                           Qt::NoModifier,
                                           phase,
                                           false,
                                           Qt::MouseEventSynthesizedBySystem);
                        original.setTimestamp(1000 + tick * 16);
                        native.setTimestamp(1000 + tick++ * 16);
                        QApplication::sendEvent(flickable(reference), &original);
                        QApplication::sendEvent(widget.viewport(), &native);
                    }
                }
                if (driver)
                {
                    driver->advanceBy(0);
                    for (int elapsed = 0; elapsed < frameTime;)
                    {
                        const int step = qMin(16, frameTime - elapsed);
                        driver->advanceBy(step);
                        elapsed += step;
                        QCoreApplication::processEvents();
                        if (elapsed == 128 && (variant == "inertia-retarget" || variant == "inertia-reverse"))
                        {
                            const QPointF point(200, 160);
                            const QPoint delta(0, variant == "inertia-reverse" ? 120 : -120);
                            QWheelEvent originalWheel(point,
                                                      view.mapToGlobal(point.toPoint()),
                                                      QPoint(),
                                                      delta,
                                                      Qt::NoButton,
                                                      Qt::NoModifier,
                                                      Qt::NoScrollPhase,
                                                      false);
                            QWheelEvent nativeWheel(point - QPointF(24, 24),
                                                    owner.mapToGlobal(point.toPoint()),
                                                    QPoint(),
                                                    delta,
                                                    Qt::NoButton,
                                                    Qt::NoModifier,
                                                    Qt::NoScrollPhase,
                                                    false);
                            originalWheel.setTimestamp(1128);
                            nativeWheel.setTimestamp(1128);
                            QApplication::sendEvent(&view, &originalWheel);
                            QApplication::sendEvent(widget.viewport(), &nativeWheel);
                        }
                        if (elapsed == 128 && variant == "inertia-stop")
                        {
                            const QPoint point(40, 200);
                            QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, point);
                            QTest::mousePress(
                                widget.viewport(), Qt::LeftButton, Qt::NoModifier, point - QPoint(24, 24));
                        }
                    }
                }
                QTest::qWait(variant == "wheel-scroll" ? 1100 : driver ? 30 : 150);

                QImage original;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                original = rendering.grab();
#else
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Capture timeout");
                original                     = capture->image();
#endif
                original    = original.convertToFormat(QImage::Format_ARGB32);
                auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (original.size() != actual.size())
                    qFatal("Capture dimensions mismatch");
                int different = 0, maximum = 0;
                for (int y = 0; y < original.height(); ++y)
                {
                    const auto *a = reinterpret_cast<const QRgb *>(original.constScanLine(y));
                    const auto *b = reinterpret_cast<const QRgb *>(actual.constScanLine(y));
                    for (int x = 0; x < original.width(); ++x)
                        if (a[x] != b[x])
                        {
                            ++different;
                            maximum = qMax(
                                maximum,
                                qMax(qAbs(qAlpha(a[x]) - qAlpha(b[x])),
                                     qMax(qAbs(qRed(a[x]) - qRed(b[x])),
                                          qMax(qAbs(qGreen(a[x]) - qGreen(b[x])), qAbs(qBlue(a[x]) - qBlue(b[x]))))));
                        }
                }
                const auto referenceLayout = valueOf(reference->property("layout")).toMap();
                const auto nativeLayout    = widget.chartLayout();
                const bool layoutMatched =
                    QJsonObject::fromVariantMap(referenceLayout) == QJsonObject::fromVariantMap(nativeLayout);
                const auto *originalView   = flickable(reference);
                const qreal nativeContentX = widget.property("orgChartScrollX").isValid()
                                                 ? widget.property("orgChartScrollX").toReal()
                                                 : widget.horizontalScrollBar()->value();
                const qreal nativeContentY = widget.property("orgChartScrollY").isValid()
                                                 ? widget.property("orgChartScrollY").toReal()
                                                 : widget.verticalScrollBar()->value();
                const bool scrollMatched   = originalView &&
                                           qAbs(originalView->property("contentX").toReal() - nativeContentX) < 1e-5 &&
                                           qAbs(originalView->property("contentY").toReal() - nativeContentY) < 1e-5;
                const bool modelMatched = QJsonValue::fromVariant(widget.model()) ==
                                          QJsonValue::fromVariant(valueOf(reference->property("model")));
#ifndef EUI_ORGCHART_BASELINE
                const bool propertiesMatched =
                    widget.nodeWidth() == reference->property("nodeWidth").toReal() &&
                    widget.nodeHeight() == reference->property("nodeHeight").toReal() &&
                    widget.horizontalGap() == reference->property("horizontalGap").toReal() &&
                    widget.verticalGap() == reference->property("verticalGap").toReal();
#else
                const bool propertiesMatched = true;
#endif
                const bool sizeMatched =
                    widget.size() == QSize(qRound(reference->width()), qRound(reference->height()));
                const bool stateMatched =
                    sizeMatched && scrollMatched && modelMatched && propertiesMatched &&
                    widget.errorString() == reference->property("errorString").toString() &&
                    QJsonArray::fromVariantList(widget.selectedKeys()) ==
                        QJsonArray::fromVariantList(valueOf(reference->property("selectedKeys")).toList()) &&
                    QJsonArray::fromVariantList(widget.collapsedKeys()) ==
                        QJsonArray::fromVariantList(valueOf(reference->property("collapsedKeys")).toList()) &&
                    widget.selectionMode() == reference->property("selectionMode").toString() &&
                    widget.sizeHint() ==
                        QSize(qRound(reference->implicitWidth()), qRound(reference->implicitHeight())) &&
                    originalResult == nativeResult;
                const bool signalsMatched = signalArguments(clickedOriginal) == signalArguments(clickedNative) &&
                                            signalArguments(selectedOriginal) == signalArguments(selectedNative) &&
                                            signalArguments(toggledOriginal) == signalArguments(toggledNative);
                int originalText = 0, nativeText = 0;
                if (variant == "default")
                {
                    const auto dpr       = owner.devicePixelRatioF();
                    const auto positions = referenceLayout.value("nodes").toList();
                    const auto rootNode  = positions.first().toMap();
                    const qreal x        = 24 + rootNode.value("x").toReal() +
                                    qMax(qreal(12), (extent.width() - referenceLayout.value("width").toReal()) / 2);
                    const qreal y = 24 + 8;
                    for (int yy = qCeil((y + 18) * dpr); yy < qFloor((y + 38) * dpr); ++yy)
                        for (int xx = qCeil((x + 20) * dpr); xx < qFloor((x + 130) * dpr); ++xx)
                        {
                            const auto a = original.pixelColor(xx, yy), b = actual.pixelColor(xx, yy);
                            originalText += dark ? a.lightness() > 130 : a.lightness() < 180;
                            nativeText += dark ? b.lightness() > 130 : b.lightness() < 180;
                        }
                }
                const bool glyphs = variant != "default" || originalText > 0 && nativeText > 0;
                QJsonArray referenceOpacities, nativeOpacities;
                for (auto *child : originalView->childItems())
                    if (child->inherits("QQuickScrollBar"))
                    {
                        const auto *content =
                            qobject_cast<QQuickItem *>(qvariant_cast<QObject *>(child->property("contentItem")));
                        referenceOpacities.append(
                            QJsonObject{{"orientation", child->property("orientation").toInt()},
                                        {"opacity", content->opacity()},
                                        {"size", child->property("size").toReal()},
                                        {"visualSize", child->property("visualSize").toReal()},
                                        {"visualPosition", child->property("visualPosition").toReal()}});
                    }
                for (auto *clock : widget.findChildren<QVariantAnimation *>("euiScrollHandleOpacity"))
                    nativeOpacities.append(QJsonObject{{"time", clock->currentTime()},
                                                       {"opacity", clock->currentValue().toReal()},
                                                       {"state", int(clock->state())}});
                const bool matched = !different && layoutMatched && stateMatched && signalsMatched && glyphs;
                failures += !matched;
                samples.append(
                    QJsonObject{{"case", name},
                                {"matched", matched},
                                {"differentPixels", different},
                                {"maxDelta", maximum},
                                {"layoutMatched", layoutMatched},
                                {"stateMatched", stateMatched},
                                {"signalsMatched", signalsMatched},
                                {"modelMatched", modelMatched},
                                {"propertiesMatched", propertiesMatched},
                                {"scrollMatched", scrollMatched},
                                {"scrollPositionTolerance", 1e-5},
                                {"sizeMatched", sizeMatched},
                                {"referenceWidth", reference->width()},
                                {"referenceHeight", reference->height()},
                                {"nativeWidth", widget.width()},
                                {"nativeHeight", widget.height()},
                                {"referenceContentX", originalView->property("contentX").toReal()},
                                {"referenceContentY", originalView->property("contentY").toReal()},
                                {"nativeContentX", nativeContentX},
                                {"nativeContentY", nativeContentY},
                                {"referenceOpacities", referenceOpacities},
                                {"nativeOpacities", nativeOpacities},
                                {"referenceMoving", originalView->property("moving").toBool()},
                                {"nativeMoving", widget.property("euiScrollActive").toBool()},
                                {"glyphsVisible", glyphs},
                                {"originalTextPixels", originalText},
                                {"nativeTextPixels", nativeText},
                                {"referenceLayout", QJsonObject::fromVariantMap(referenceLayout)},
                                {"nativeLayout", QJsonObject::fromVariantMap(nativeLayout)},
                                {"referenceSelected",
                                 QJsonArray::fromVariantList(valueOf(reference->property("selectedKeys")).toList())},
                                {"nativeSelected", QJsonArray::fromVariantList(widget.selectedKeys())},
                                {"referenceClicks", clickedOriginal.size()},
                                {"nativeClicks", clickedNative.size()},
                                {"referenceSelections", selectedOriginal.size()},
                                {"nativeSelections", selectedNative.size()},
                                {"referenceToggles", toggledOriginal.size()},
                                {"nativeToggles", toggledNative.size()}});
                if (!matched || qEnvironmentVariableIsSet("EUI_SAVE_IMAGES"))
                {
                    original.save(output.filePath(name + "-reference.png"));
                    actual.save(output.filePath(name + "-widgets.png"));
                }
                if (variant.startsWith("viewport-drag"))
                {
                    const QPointF point = variant.endsWith("horizontal")        ? QPointF(0, 200)
                                          : variant == "viewport-drag-over-top" ? QPointF(100, 300)
                                                                                : QPointF(100, 100);
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, point.toPoint(), 150);
                    QTest::mouseRelease(
                        widget.viewport(), Qt::LeftButton, Qt::NoModifier, (point - QPointF(24, 24)).toPoint(), 150);
                }
                if (variant == "inertia-stop" && frameTime >= 128)
                {
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(40, 200));
                    QTest::mouseRelease(widget.viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(16, 176));
                }
                if (variant == "pressed")
                {
                    auto *button     = referenceNode(reference, "dev");
                    const auto point = button->mapToScene(QPointF(button->width() / 2, button->height() / 2)).toPoint();
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, point);
                    auto *native = nativeNode(widget, "dev");
                    QTest::mouseRelease(native, Qt::LeftButton, Qt::NoModifier, native->rect().center());
                }
            }
    if (samples.isEmpty())
        qFatal("No matching cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"dpr", app.devicePixelRatio()},
                                           {"fontDirectory", qEnvironmentVariable("QT_QPA_FONTDIR")},
                                           {"fontDpi", qEnvironmentVariable("QT_FONT_DPI")},
                                           {"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples}})
                     .toJson());
    qInfo() << samples.size() << "checks," << failures << "failures";
    return failures ? 1 : 0;
}
