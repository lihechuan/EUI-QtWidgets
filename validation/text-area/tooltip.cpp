#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QFocusEvent>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickItemGrabResult>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "EToolTip.h"
#include "style/ETheme.h"
#ifdef EUI_TEXT_AREA_BASELINE
#include "../../build/text-area-before/BaselineFormControls.h"
#else
#include "ETextArea.h"
#endif

static QImage capture(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Text area timeline renderer unavailable");
    QImage image(view.size() * view.devicePixelRatio(), QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(view.devicePixelRatio());
    image.fill(Qt::transparent);
    auto *previous = renderer->currentPaintDevice();
    renderer->setCurrentPaintDevice(&image);
    renderer->markDirty();
    window->context->endSync();
    window->renderSceneGraph(view.size());
    renderer->setCurrentPaintDevice(previous);
    return image;
#else
    auto grab = view.contentItem()->grabToImage();
    QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
    if (grab->image().isNull() && !ready.wait(1500))
        qFatal("Text area timeline capture failed");
    return grab->image();
#endif
}

static void evaluate(QObject *object, const QString &expression)
{
    QQmlExpression call(qmlContext(object), object, expression);
    call.evaluate();
    if (call.hasError())
        qFatal("%s", qPrintable(call.error().toString()));
}

class FocusRecorder : public QObject
{
public:
    bool eventFilter(QObject *object, QEvent *event) override
    {
        if (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut ||
            event->type() == QEvent::WindowActivate || event->type() == QEvent::WindowDeactivate ||
            object->objectName() == "inputValidationTooltip" &&
                (event->type() == QEvent::Show || event->type() == QEvent::Hide))
        {
            const auto name = [](QObject *target)
            { return target ? QString(target->metaObject()->className()) + ":" + target->objectName() : QString(); };
            const int reason = event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut
                                   ? int(static_cast<QFocusEvent *>(event)->reason())
                                   : -1;
            events.append(QJsonObject{{"target", name(object)},
                                      {"type", int(event->type())},
                                      {"reason", reason},
                                      {"activeWindow", name(QApplication::activeWindow())},
                                      {"focusWindow", name(QGuiApplication::focusWindow())},
                                      {"focusWidget", name(QApplication::focusWidget())}});
        }
        return false;
    }

    QJsonArray events;
};

int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    FocusRecorder recorder;
    app.installEventFilter(&recorder);
    QApplication::setCursorFlashTime(0);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen" || !QFontMetrics(app.font()).inFont(QChar('H')))
        qFatal("text_area_tooltip imports output; offscreen and working font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:500;height:300;focus:true;color:'white';"
                      "ETextArea{objectName:'reference';x:80;y:100;width:220;text:'Hello EUI'}}",
                      QUrl());
    auto *scene = component.create();
    if (!scene)
        qFatal("%s", qPrintable(component.errorString()));
    view.setContent(QUrl(), &component, scene);
    view.resize(500, 300);
    view.show();
    auto *reference = scene->findChild<QQuickItem *>("reference");
    auto *tooltip   = reference->findChild<QObject *>("inputValidationTooltip");
    if (!tooltip)
        qFatal("Original TextArea tooltip unavailable");
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.setAttribute(Qt::WA_ShowWithoutActivating);
    owner.setAutoFillBackground(true);
    auto palette = owner.palette();
    palette.setColor(QPalette::Window, Qt::white);
    owner.setPalette(palette);
    owner.resize(500, 300);
    EUI::ETextArea area(&owner);
    area.setGeometry(80, 100, 220, area.sizeHint().height());
    area.setPlainText("Hello EUI");
    owner.show();
    QTest::qWait(30);
    view.resize(500, 300);
    QApplication::setActiveWindow(&owner);
    area.setFocus();
    evaluate(reference, "forceActiveFocus()");
    reference->setProperty("validationState", 3);
    reference->setProperty("validationMessage", "Validation failed");
    area.setValidationState(3);
    area.setValidationMessage("Validation failed");
    QJsonArray checks;
    int failures     = 0;
    const auto state = [&](const QString &name)
    {
        auto *native        = area.findChild<EUI::EToolTip *>("inputValidationTooltip");
        const bool expected = tooltip->property("visible").toBool();
        const bool actual   = native && native->isVisible();
        const bool passed   = expected == actual;
        failures += !passed;
        checks.append(QJsonObject{{"case", name},
                                  {"passed", passed},
                                  {"referenceVisible", expected},
                                  {"widgetsVisible", actual},
                                  {"referenceFocus", reference->hasActiveFocus()},
                                  {"widgetsFocus", area.hasFocus()},
                                  {"referenceOpened", tooltip->property("opened").toBool()},
                                  {"referenceWidth", tooltip->property("width").toReal()},
                                  {"referenceHeight", tooltip->property("height").toReal()},
                                  {"widgetsWidth", native ? native->width() : 0},
                                  {"widgetsHeight", native ? native->height() : 0}});
    };
    state("delay-0");
    QTest::qWait(150);
    state("delay-150");
    QTest::qWait(200);
    state("delay-350");
    QTest::qWait(200);
    state("settled-550");
    const auto original = capture(view);
    auto actual         = owner.grab().toImage();
    auto *native        = area.findChild<EUI::EToolTip *>("inputValidationTooltip");
    if (native && native->isVisible())
    {
        QPainter painter(&actual);
        painter.drawPixmap(owner.mapFromGlobal(native->mapToGlobal(QPoint())), native->grab());
    }
    original.save(output.filePath("visible-reference.png"));
    actual.save(output.filePath("visible-widgets.png"));
    reference->setProperty("validationState", 1);
    area.setValidationState(1);
    QTest::qWait(150);
    state("success-hidden");
    reference->setProperty("validationState", 0);
    area.setValidationState(0);
    state("none-hidden");
    reference->setProperty("validationState", 2);
    area.setValidationState(2);
    QTest::qWait(350);
    state("warning-visible");
    reference->setProperty("enabled", false);
    area.setEnabled(false);
    QTest::qWait(150);
    state("disabled-hidden");
    reference->setProperty("enabled", true);
    area.setEnabled(true);
    QApplication::setActiveWindow(&owner);
    area.setFocus();
    evaluate(reference, "forceActiveFocus()");
    reference->setProperty("validationMessage", "");
    area.setValidationMessage("");
    QTest::qWait(350);
    state("empty-message-hidden");
    reference->setProperty("validationMessage", "Validation failed");
    area.setValidationMessage("Validation failed");
    reference->setProperty("validateEvent", false);
    area.setValidateEvent(false);
    QTest::qWait(350);
    state("validateEvent-false-visible");
    reference->setProperty("readOnly", true);
    area.setReadOnly(true);
    QTest::qWait(350);
    state("readonly-visible");
    area.clearFocus();
    evaluate(scene, "forceActiveFocus()");
    QTest::qWait(150);
    state("focus-out-hidden");
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                         {"dpr", app.devicePixelRatio()},
                                         {"events", recorder.events},
                                         {"checks", checks},
                                         {"total", checks.size()},
                                         {"failures", failures}})
                   .toJson());
    return failures ? 1 : 0;
}
