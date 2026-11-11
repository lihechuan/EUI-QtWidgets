#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <memory>
#include <QJSValue>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QJsonObject>
#include <QJsonParseError>
#include <QScrollArea>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QAnimationDriver>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "EText.h"
#include "ETour.h"
#include "EButton.h"
#include "EInput.h"
#include "style/ETheme.h"

namespace
{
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
QString json(const QVariant &value)
{
    return QString::fromUtf8(
               QJsonDocument(QJsonObject{{"value", QJsonValue::fromVariant(value)}}).toJson(QJsonDocument::Compact))
        .mid(9)
        .chopped(1);
}
QJsonArray rectJson(const QRectF &rect)
{
    return {rect.x(), rect.y(), rect.width(), rect.height()};
}
QImage capture(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Tour software renderer unavailable");
    QImage result(view.size() * view.devicePixelRatio(), QImage::Format_ARGB32_Premultiplied);
    result.setDevicePixelRatio(view.devicePixelRatio());
    result.fill(Qt::transparent);
    auto *previous = renderer->currentPaintDevice();
    renderer->setCurrentPaintDevice(&result);
    renderer->markDirty();
    window->context->endSync();
    window->renderSceneGraph(view.size());
    renderer->setCurrentPaintDevice(previous);
    return result;
#else
    const auto result = view.grabWindow();
    if (result.isNull())
        qFatal("Tour window capture failed");
    return result;
#endif
}
QString focusName(QObject *object)
{
    if (!object)
        return QString();
    const auto name = object->objectName();
    const auto text = object->property("text").toString();
    return name == "tourClose" || name.isEmpty() && (text == "Close" || text == QString::fromUtf8("关闭")) ? "close"
                                                                                                           : name;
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
QQuickItem *findCard(QQuickItem *item)
{
    if (!item)
        return nullptr;
    if (item->property("header").isValid() && item->property("shadow").isValid())
        return item;
    for (auto *child : item->childItems())
        if (auto *found = findCard(child))
            return found;
    return nullptr;
}
QQuickItem *findVisual(QQuickItem *item, const QString &name)
{
    if (!item)
        return nullptr;
    if (item->objectName() == name)
        return item;
    for (auto *child : item->childItems())
        if (auto *found = findVisual(child, name))
            return found;
    return nullptr;
}
QJsonObject imageDifference(const QImage &reference, const QImage &native)
{
    if (reference.size() != native.size())
        qFatal("Capture dimensions differ: reference %dx%d, native %dx%d",
               reference.width(),
               reference.height(),
               native.width(),
               native.height());
    int different = 0;
    int maximum   = 0;
    for (int y = 0; y < reference.height(); ++y)
        for (int x = 0; x < reference.width(); ++x)
        {
            const auto a = reference.pixelColor(x, y);
            const auto b = native.pixelColor(x, y);
            if (a == b)
                continue;
            ++different;
            maximum =
                qMax(maximum,
                     qMax(qAbs(a.alpha() - b.alpha()),
                          qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())))));
        }
    return {{"differentPixels", different}, {"maxDelta", maximum}};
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
        qFatal("tour_parity imports output [filter]");
    EUI::ETheme::instance()->apply();
    const auto overrideObject = [](const char *name)
    {
        const auto input = qgetenv(name);
        if (input.isEmpty())
            return QJsonObject();
        QJsonParseError error;
        const auto document = QJsonDocument::fromJson(input, &error);
        if (error.error != QJsonParseError::NoError || !document.isObject())
            qFatal("Invalid object in %s", name);
        return document.object();
    };
    const auto gapOverride    = overrideObject("EUI_TOUR_GAP_JSON");
    const auto scrollOverride = overrideObject("EUI_TOUR_STEP_SCROLL_JSON");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QStringList variants{"default",
                         "no-target",
                         "primary",
                         "no-mask",
                         "no-arrow",
                         "no-close",
                         "custom-mask",
                         "gap",
                         "gap-fractional",
                         "long-title",
                         "long-description",
                         "empty-title",
                         "empty-description",
                         "chinese",
                         "target-move",
                         "ancestor-move",
                         "target-resize",
                         "target-resize-base",
                         "owner-resize",
                         "target-delete",
                         "step-next",
                         "step-previous",
                         "step-final",
                         "go-invalid",
                         "disabled",
                         "click-next",
                         "click-previous",
                         "click-target-blocked",
                         "click-target-allowed",
                         "click-target-base",
                         "click-outside",
                         "escape",
                         "escape-disabled",
                         "tab-focus",
                         "tab-twice",
                         "tab-cycle",
                         "tab-back",
                         "keyboard-next",
                         "custom-focus-input",
                         "focus-return",
                         "button-props",
                         "step-overrides",
                         "custom-header",
                         "custom-description",
                         "custom-indicators"};
    for (const QString placement : {"top",
                                    "top-start",
                                    "top-end",
                                    "bottom",
                                    "bottom-start",
                                    "bottom-end",
                                    "left",
                                    "left-start",
                                    "left-end",
                                    "right",
                                    "right-start",
                                    "right-end"})
        variants.append("placement-" + placement);
    variants.append({"scroll-center", "scroll-start", "scroll-end", "scroll-nearest", "scroll-disabled"});
    for (int time : {0, 16, 32, 64, 96, 128, 180, 240})
        variants.append(QString("scroll-smooth-%1ms").arg(time));
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const auto &variant : variants)
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light", variant);
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const bool scrolling = variant.startsWith("scroll-");
            const bool smooth    = variant.startsWith("scroll-smooth-");
            const int frameTime  = smooth ? variant.mid(14).chopped(2).toInt() : -1;
            QQuickView view;
            view.setOpacity(0);
            auto *qmlEngine = view.engine();
            view.setFlag(Qt::Tool);
            qmlEngine->addImportPath(QString::fromLocal8Bit(argv[1]));
            const QString title = variant == "empty-title" ? QString()
                                  : variant == "chinese"   ? QString::fromUtf8("创建项目")
                                  : variant == "long-title"
                                      ? QString("A long heading wraps onto another line inside the tour card")
                                      : QString("Create project");
            const QString description =
                variant == "empty-description" ? QString()
                : variant == "chinese"         ? QString::fromUtf8("从这里开始工作，继续探索组件。")
                : variant == "long-description"
                    ? QString("This longer description wraps across several lines so that the card layout, spacing and "
                              "resulting placement can be compared exactly.")
                    : QString("Start your work here.");
            const QString placement = variant.startsWith("placement-") ? variant.mid(10) : "bottom";
            const QString target    = variant == "no-target" ? "null" : "tourTargetButton";
            QString extras;
            QVariantMap first{{"title", title}, {"description", description}};
            if (!scrollOverride.isEmpty())
                first.insert("scrollIntoViewOptions", scrollOverride.value("value").toVariant());
            if (variant == "button-props")
            {
                first.insert("nextButtonProps", QVariantMap{{"text", "Continue"}, {"size", 0}, {"styleType", 2}});
                first.insert("prevButtonProps", QVariantMap{{"visible", false}});
            }
            if (variant == "step-overrides")
            {
                first.insert("type", "primary");
                first.insert("mask", false);
                first.insert("showArrow", false);
                first.insert("showClose", false);
                first.insert("placement", "right-start");
            }
            if (variant == "custom-header")
                extras += "headerDelegate:EText{text:'Guide: Create project';color:'#409eff'} ";
            if (variant == "custom-description")
                extras += "descriptionDelegate:EText{text:'Custom description';color:'#67c23a'} ";
            if (variant == "custom-focus-input")
                extras += "descriptionDelegate:EInput{objectName:'tourInput';text:'Edit'} ";
            if (variant == "custom-indicators")
                extras += "indicatorsDelegate:EText{text:(parent.current+1)+' / '+parent.total;color:'#67c23a'} ";
            if (!gapOverride.isEmpty())
                extras += "Component.onCompleted:gap=" + json(gapOverride.toVariantMap()) + ";";
            const QString alignment = variant == "scroll-start"     ? "start"
                                      : variant == "scroll-end"     ? "end"
                                      : variant == "scroll-nearest" ? "nearest"
                                                                    : "center";
            if (scrolling)
                extras +=
                    QString("scrollIntoView:%1;scrollIntoViewOptions:({block:'%2',inline:'nearest',behavior:'%3'});")
                        .arg(variant == "scroll-disabled" ? "false" : "true", alignment, smooth ? "smooth" : "auto");
            const qreal gapOffset = variant == "gap" ? 8 : variant == "gap-fractional" ? 6.5 : 6;
            const qreal gapRadius = variant == "gap" ? 12 : variant == "gap-fractional" ? 4.5 : 4;
            QQmlComponent component(qmlEngine);
            const QString source =
                QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:800;height:600;color:'%1';"
                        "property int targetClicks:0;Component.onCompleted:{ETheme.setDark(%2);ELocale.language='%3'}"
                        "%16"
                        "ETour{objectName:'reference';placement:'%4';type:'%5';mask:%6;showArrow:%7;showClose:%8;"
                        "targetAreaClickable:%9;closeOnPressEscape:%10;gap:({offset:%11,radius:%12});%13"
                        "steps:[Object.assign(%14,{target:%15}),{title:'Ready',description:'Continue exploring the "
                        "components.'}]}}")
                    .arg(dark ? "#141414" : "white", dark ? "true" : "false", variant == "chinese" ? "zh" : "en")
                    .arg(placement,
                         variant == "primary" ? "primary" : "default",
                         variant == "no-mask" ? "false" : "true",
                         variant == "no-arrow" ? "false" : "true",
                         variant == "no-close" ? "false" : "true",
                         variant == "click-target-allowed" ? "true" : "false",
                         variant == "escape-disabled" ? "false" : "true")
                    .arg(gapOffset)
                    .arg(gapRadius)
                    .arg((variant == "custom-mask" ? QString("maskColor:'#B30B1423';") : QString()) + extras,
                         json(first),
                         target)
                    .arg(scrolling
                             ? "Flickable{objectName:'tourScroll';x:80;y:60;width:320;height:200;clip:true;"
                               "contentWidth:900;contentHeight:1000;"
                               "EButton{id:tourTargetButton;objectName:'tourTarget';x:600;y:750;width:120;height:32;"
                               "text:'Action'}}"
                             : "Item{objectName:'targetParent';x:300;y:180;width:250;height:150;EButton{id:"
                               "tourTargetButton;objectName:'tourTarget';"
                               "x:20;y:20;width:120;height:32;text:'Action';onClicked:parent.parent.targetClicks++}}");
            component.setData(source.toUtf8(), QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            auto *reference = root->findChild<QObject *>("reference");
            if (!reference)
                qFatal("Missing reference tour");
            view.setContent(QUrl(), &component, root);
            view.resize(800, 600);
            view.show();
            QWidget owner;
            owner.setAttribute(Qt::WA_ShowWithoutActivating);
            owner.setWindowFlag(Qt::Tool);
            owner.setWindowOpacity(0);
            owner.setWindowFlag(Qt::WindowDoesNotAcceptFocus);
            owner.setAutoFillBackground(true);
            owner.resize(800, 600);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
            owner.setPalette(palette);
            QWidget targetParent(&owner);
            targetParent.setGeometry(300, 180, 250, 150);
            QScrollArea scroll(&owner);
            scroll.setGeometry(80, 60, 320, 200);
            scroll.setFrameShape(QFrame::NoFrame);
            scroll.setStyleSheet("QScrollArea{border:0;background:transparent;}");
            scroll.setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll.setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll.viewport()->setAutoFillBackground(false);
            auto *scrollContent = new QWidget;
            scrollContent->resize(900, 1000);
            scrollContent->setAutoFillBackground(false);
            scroll.setWidget(scrollContent);
            scrollContent->setAutoFillBackground(false);
            scroll.setVisible(scrolling);
            targetParent.setVisible(!scrolling);
            QPointer<EUI::EButton> nativeTarget = new EUI::EButton("Action", scrolling ? scrollContent : &targetParent);
            nativeTarget->setObjectName("tourTarget");
            nativeTarget->setGeometry(scrolling ? QRect(600, 750, 120, 32) : QRect(20, 20, 120, 32));
            EUI::ETour tour(&owner);
            tour.setLocale(QLocale(variant == "chinese" ? QLocale::Chinese : QLocale::English));
            tour.setPlacement(placement);
            tour.setType(variant == "primary" ? "primary" : "default");
            tour.setMask(variant != "no-mask");
            tour.setShowArrow(variant != "no-arrow");
            tour.setShowClose(variant != "no-close");
            tour.setTargetAreaClickable(variant == "click-target-allowed");
            tour.setCloseOnPressEscape(variant != "escape-disabled");
            tour.setGap({{"offset", gapOffset}, {"radius", gapRadius}});
            if (!gapOverride.isEmpty())
                tour.setGap(gapOverride.toVariantMap());
            if (scrolling)
            {
                tour.setScrollIntoView(variant != "scroll-disabled");
                tour.setScrollIntoViewOptions(
                    {{"block", alignment}, {"inline", "nearest"}, {"behavior", smooth ? "smooth" : "auto"}});
            }
            if (variant == "custom-mask")
                tour.setMaskColor(QColor("#B30B1423"));
            if (variant != "no-target")
                first.insert("target", QVariant::fromValue<QObject *>(nativeTarget));
            tour.setSteps(
                {first, QVariantMap{{"title", "Ready"}, {"description", "Continue exploring the components."}}});
            if (variant == "custom-header")
                tour.setHeaderFactory(
                    [](const QVariantMap &step, QWidget *parent)
                    {
                        auto *label = new EUI::EText("Guide: " + step.value("title").toString(), parent);
                        label->setColor(QColor("#409eff"));
                        return label;
                    });
            if (variant == "custom-description")
                tour.setDescriptionFactory(
                    [](const QVariantMap &, QWidget *parent)
                    {
                        auto *label = new EUI::EText("Custom description", parent);
                        label->setColor(QColor("#67c23a"));
                        return label;
                    });
            if (variant == "custom-focus-input")
                tour.setDescriptionFactory(
                    [](const QVariantMap &, QWidget *parent)
                    {
                        auto *input = new EUI::EInput(parent);
                        input->setObjectName("tourInput");
                        input->setText("Edit");
                        return input;
                    });
            if (variant == "custom-indicators")
                tour.setIndicatorsFactory(
                    [](int current, int total, QWidget *parent)
                    {
                        auto *label = new EUI::EText(QString("%1 / %2").arg(current + 1).arg(total), parent);
                        label->setColor(QColor("#67c23a"));
                        return label;
                    });
            QSignalSpy referenceChanged(reference, SIGNAL(changed(int)));
            QSignalSpy referenceFinished(reference, SIGNAL(finished()));
            QSignalSpy nativeChanged(&tour, &EUI::ETour::changed);
            QSignalSpy nativeFinished(&tour, &EUI::ETour::finished);
            QSignalSpy nativeClicks(nativeTarget, &EUI::EButton::clicked);
            owner.show();
            QTest::qWait(40);
            QApplication::setActiveWindow(&owner);
            if (view.size() != owner.size())
                view.resize(owner.size());
            QTest::mouseMove(&view, QPoint(4, 4));
            QEvent leave(QEvent::Leave);
            QApplication::sendEvent(&view, &leave);
            std::unique_ptr<ManualDriver> driver;
            if (smooth)
            {
                driver = std::make_unique<ManualDriver>();
                driver->install();
            }
            const auto call = [&](const QString &expression)
            {
                QQmlExpression action(qmlContext(reference), reference, expression);
                const auto result = action.evaluate();
                if (action.hasError())
                    qFatal("%s", qPrintable(action.error().toString()));
                return result;
            };
            if (variant == "disabled" || variant == "click-target-base" || variant == "target-resize-base")
            {
                reference->setProperty("enabled", false);
                tour.setEnabled(false);
            }
            bool referenceInitialTargetFocus = true;
            if (variant == "focus-return")
            {
                view.requestActivate();
                QTest::qWait(3);
                root->findChild<QQuickItem *>("tourTarget")->forceActiveFocus(Qt::OtherFocusReason);
                referenceInitialTargetFocus = root->findChild<QQuickItem *>("tourTarget")->hasActiveFocus();
                nativeTarget->setFocus(Qt::OtherFocusReason);
            }
            QVariant referenceResult = call("start()");
            QVariant nativeResult    = tour.start();
            if (driver)
            {
                QApplication::processEvents();
                driver->advanceBy(0);
                for (int elapsed = 0; elapsed < frameTime;)
                {
                    const int step = qMin(16, frameTime - elapsed);
                    driver->advanceBy(step);
                    elapsed += step;
                    QApplication::processEvents();
                }
            }
            else
                QTest::qWait(220);
            auto *referenceContent =
                qobject_cast<QQuickItem *>(qvariant_cast<QObject *>(reference->property("contentItem")));
            auto *referenceCard = findCard(referenceContent);
            auto *nativeCard    = tour.findChild<QWidget *>("tourCard");
            if (!referenceContent || !referenceCard || !nativeCard)
                qFatal("Missing actual tour card");
            if (variant == "target-move")
            {
                root->findChild<QQuickItem *>("tourTarget")->setPosition(QPointF(67, 83));
                nativeTarget->move(67, 83);
            }
            if (variant == "ancestor-move")
            {
                root->findChild<QQuickItem *>("targetParent")->setPosition(QPointF(180, 290));
                targetParent.move(180, 290);
            }
            if (variant.startsWith("target-resize"))
            {
                root->findChild<QQuickItem *>("tourTarget")->setSize(QSizeF(181, 45));
                nativeTarget->resize(181, 45);
            }
            if (variant == "owner-resize")
            {
                root->setProperty("width", 690);
                root->setProperty("height", 470);
                view.resize(690, 470);
                owner.resize(690, 470);
            }
            if (variant == "target-delete")
            {
                delete root->findChild<QQuickItem *>("tourTarget");
                delete nativeTarget.data();
            }
            if (variant == "step-next" || variant == "step-final" || variant == "step-previous" ||
                variant == "click-previous")
            {
                referenceResult = call("next()");
                nativeResult    = tour.next();
                if (variant == "step-final")
                {
                    referenceResult = call("next()");
                    nativeResult    = tour.next();
                }
                if (variant == "step-previous")
                {
                    referenceResult = call("previous()");
                    nativeResult    = tour.previous();
                }
            }
            if (variant == "go-invalid")
            {
                referenceResult = call("goTo(-1)");
                nativeResult    = tour.goTo(-1);
            }
            capture(view);
            QPoint navigationPoint;
            if (variant == "click-next" || variant == "click-previous")
            {
                const QString objectName = variant == "click-next" ? "tourNext" : "tourPrevious";
                auto *originalButton     = findVisual(referenceContent, objectName);
                auto *nativeButton       = tour.findChild<QWidget *>(objectName);
                if (!originalButton || !nativeButton)
                    qFatal("Missing actual navigation button");
                navigationPoint =
                    originalButton->mapToScene(QPointF(originalButton->width() / 2, originalButton->height() / 2))
                        .toPoint();
            }
            const auto sendInput = [&](QWindow *window)
            {
                if (variant == "click-next" || variant == "click-previous")
                    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, navigationPoint);
                if (variant.startsWith("click-target"))
                    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, QPoint(380, 216));
                if (variant == "click-outside")
                    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, QPoint(20, 20));
                if (variant.startsWith("escape") || variant == "focus-return")
                    QTest::keyClick(window, Qt::Key_Escape);
                if (variant.startsWith("tab-") || variant == "keyboard-next" || variant == "custom-focus-input")
                {
                    const int count = variant == "tab-cycle" ? 3 : variant == "tab-twice" ? 2 : 1;
                    for (int index = 0; index < count; ++index)
                        QTest::keyClick(window, Qt::Key_Tab);
                    if (variant == "tab-back")
                        QTest::keyClick(window, Qt::Key_Backtab);
                    if (variant == "keyboard-next" || variant == "custom-focus-input")
                        QTest::keyClick(window, variant == "keyboard-next" ? Qt::Key_Space : Qt::Key_X);
                }
            };
            const bool inputCase = variant.startsWith("click-") || variant.startsWith("escape") ||
                                   variant.startsWith("tab-") || variant == "keyboard-next" ||
                                   variant == "custom-focus-input" || variant == "focus-return";
            if (inputCase)
            {
                view.requestActivate();
                QTest::qWait(3);
                sendInput(&view);
            }
            QTest::qWait(120);
            const auto original           = capture(view).convertToFormat(QImage::Format_ARGB32);
            const auto referenceFocusRole = focusName(view.activeFocusItem());
            const auto referenceFocusName = view.activeFocusItem() ? view.activeFocusItem()->objectName() : QString();
            if (inputCase)
            {
                QApplication::setActiveWindow(&owner);
                sendInput(owner.windowHandle());
                QTest::qWait(120);
            }
            const auto native = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            auto result       = imageDifference(original, native);
            const QRectF referenceCardRect(referenceCard->mapToScene(QPointF()), referenceCard->size());
            const QRectF nativeCardRect   = tour.property("cardPosition").isValid()
                                                ? QRectF(tour.property("cardPosition").toPointF(), nativeCard->size())
                                                : QRectF(nativeCard->mapTo(&owner, QPoint()), nativeCard->size());
            const auto referenceHighlight = reference->property("highlight").toRectF();
            const auto nativeHighlight    = tour.property("highlight").isValid() ? tour.property("highlight").toRectF()
                                                                                 : QRectF(tour.highlightRect());
            const bool geometryMatched    = !reference->property("visible").toBool() && !tour.isVisible() ||
                                         referenceCardRect == nativeCardRect && referenceHighlight == nativeHighlight;
            const auto expectedCardPosition = referenceCardRect.topLeft();
            const QPoint expectedWidgetPosition(qFloor(float(expectedCardPosition.x())),
                                                qFloor(float(expectedCardPosition.y())));
            const bool widgetGeometryMatched =
                !tour.isVisible() ||
                nativeCard->pos() == expectedWidgetPosition && tour.highlightRect() == referenceHighlight.toRect();
            const bool signalsMatched = signalArguments(referenceChanged) == signalArguments(nativeChanged) &&
                                        referenceFinished.count() == nativeFinished.count();
            const bool stateMatched = referenceResult == nativeResult &&
                                      reference->property("currentStep").toInt() == tour.current() &&
                                      reference->property("stepCount").toInt() == tour.stepCount() &&
                                      reference->property("finalStep").toBool() == tour.finalStep() &&
                                      reference->property("visible").toBool() == tour.isVisible() &&
                                      root->property("targetClicks").toInt() == nativeClicks.count();
            auto *originalScroll = scrolling ? root->findChild<QQuickItem *>("tourScroll") : nullptr;
            const auto rawScroll = scroll.property("tourScrollPosition");
            const qreal nativeScrollX =
                rawScroll.isValid() ? rawScroll.toPointF().x() : scroll.horizontalScrollBar()->value();
            const qreal nativeScrollY =
                rawScroll.isValid() ? rawScroll.toPointF().y() : scroll.verticalScrollBar()->value();
            const bool scrollMatched =
                !scrolling || qAbs(originalScroll->property("contentX").toReal() - nativeScrollX) < 1e-9 &&
                                  qAbs(originalScroll->property("contentY").toReal() - nativeScrollY) < 1e-9;
            const bool propertiesMatched =
                reference->property("mask").toBool() == tour.mask() &&
                reference->property("type").toString() == tour.type() &&
                reference->property("showArrow").toBool() == tour.showArrow() &&
                reference->property("showClose").toBool() == tour.showClose() &&
                reference->property("placement").toString() == tour.placement() &&
                reference->property("closeOnPressEscape").toBool() == tour.closeOnPressEscape() &&
                reference->property("scrollIntoView").toBool() == tour.scrollIntoView() &&
                reference->property("targetAreaClickable").toBool() == tour.targetAreaClickable() &&
                valueOf(reference->property("gap")).toMap() == tour.gap() &&
                valueOf(reference->property("scrollIntoViewOptions")).toMap() == tour.scrollIntoViewOptions() &&
                reference->property("maskColor").value<QColor>() == tour.maskColor();
            const bool derivedMatched =
                reference->property("effectiveType") == tour.property("effectiveType") &&
                reference->property("effectiveMask") == tour.property("effectiveMask") &&
                reference->property("effectivePlacement") == tour.property("effectivePlacement") &&
                valueOf(reference->property("nextButtonProps")) == tour.property("nextButtonProps") &&
                valueOf(reference->property("previousButtonProps")) == tour.property("previousButtonProps") &&
                reference->property("gapOffset") == tour.property("gapOffset") &&
                reference->property("gapRadius") == tour.property("gapRadius") &&
                valueOf(reference->property("effectiveScrollOptions")) == tour.property("effectiveScrollOptions") &&
                reference->property("targetPosition") == tour.property("targetPosition") &&
                reference->property("highlight") == tour.property("highlight") &&
                reference->property("cardPosition") == tour.property("cardPosition");
            const bool focusMatched = !(variant.startsWith("tab-") || variant == "keyboard-next" ||
                                        variant == "custom-focus-input" || variant == "focus-return") ||
                                      referenceFocusRole == focusName(owner.focusWidget());
            const auto *referenceInput =
                variant == "custom-focus-input" ? findVisual(referenceContent, "tourInput") : nullptr;
            const auto *nativeInput = tour.findChild<EUI::EInput *>("tourInput");
            const bool inputMatched =
                variant != "custom-focus-input" ||
                referenceInput && nativeInput && referenceInput->property("text").toString() == nativeInput->text();
            const bool matched = result.value("differentPixels").toInt() == 0 && geometryMatched && signalsMatched &&
                                 stateMatched && scrollMatched && propertiesMatched && focusMatched && inputMatched &&
                                 derivedMatched && referenceInitialTargetFocus && widgetGeometryMatched;
            result.insert("case", name);
            result.insert("matched", matched);
            result.insert("geometryMatched", geometryMatched);
            result.insert("widgetGeometryMatched", widgetGeometryMatched);
            result.insert("gapInput", gapOverride);
            result.insert("scrollInput", scrollOverride);
            result.insert("signalsMatched", signalsMatched);
            result.insert("stateMatched", stateMatched);
            result.insert("propertiesMatched", propertiesMatched);
            result.insert("scrollMatched", scrollMatched);
            result.insert("focusMatched", focusMatched);
            result.insert("inputMatched", inputMatched);
            result.insert("derivedMatched", derivedMatched);
            result.insert("referenceFocusRole", referenceFocusRole);
            result.insert("referenceInitialTargetFocus", referenceInitialTargetFocus);
            result.insert("nativeFocusRole", focusName(owner.focusWidget()));
            result.insert("referenceCard", rectJson(referenceCardRect));
            result.insert("nativeCard", rectJson(nativeCardRect));
            result.insert("referenceHighlight", rectJson(referenceHighlight));
            result.insert("nativeHighlight", rectJson(nativeHighlight));
            result.insert("referenceCurrent", reference->property("currentStep").toInt());
            result.insert("nativeCurrent", tour.current());
            result.insert("referenceResult", QJsonValue::fromVariant(referenceResult));
            result.insert("nativeResult", QJsonValue::fromVariant(nativeResult));
            result.insert("referenceVisible", reference->property("visible").toBool());
            result.insert("nativeVisible", tour.isVisible());
            result.insert("referenceChanged", signalArguments(referenceChanged));
            result.insert("nativeChanged", signalArguments(nativeChanged));
            result.insert("referenceFinished", referenceFinished.count());
            result.insert("nativeFinished", nativeFinished.count());
            result.insert("referenceTargetClicks", root->property("targetClicks").toInt());
            result.insert("nativeTargetClicks", nativeClicks.count());
            result.insert("referenceFocus", referenceFocusName);
            result.insert("nativeFocus", owner.focusWidget() ? owner.focusWidget()->objectName() : QString());
            if (scrolling)
            {
                result.insert("referenceScrollX", originalScroll->property("contentX").toReal());
                result.insert("referenceScrollY", originalScroll->property("contentY").toReal());
                result.insert("nativeScrollX", nativeScrollX);
                result.insert("nativeScrollY", nativeScrollY);
                result.insert("frameTime", frameTime);
            }
            samples.append(result);
            failures += !matched;
            if (!matched || qEnvironmentVariableIsSet("EUI_SAVE_IMAGES"))
            {
                original.save(output.filePath(name + "-reference.png"));
                native.save(output.filePath(name + "-widgets.png"));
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
