#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QFontInfo>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QTextBlock>
#include <QJsonObject>
#include <QTextCursor>
#include <QApplication>
#include <QQmlProperty>
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QTextDocument>
#include <QQmlExpression>
#include <QTextCharFormat>
#include <QInputMethodEvent>
#include <QQuickTextDocument>
#include <QQuickItemGrabResult>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

#include "style/ETheme.h"
#ifdef EUI_LABELS_BASELINE
#include "../../build/labels-before/BaselineFormControls.h"
#else
#include "EInput.h"
#include "ELabel.h"
#include "EIftaLabel.h"
#include "EFloatLabel.h"
#endif

static QImage capture(QQuickView &view)
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    auto *window = QQuickWindowPrivate::get(&view);
    window->polishItems();
    window->syncSceneGraph();
    auto *renderer = static_cast<QSGSoftwareRenderer *>(window->renderer);
    if (!renderer)
        qFatal("Text area software renderer unavailable");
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
    auto image = view.grabWindow();
    if (image.isNull())
        qFatal("Label window capture failed");
    image.setDevicePixelRatio(view.devicePixelRatio());
    return image;
#endif
}

static QVariant evaluate(QObject *object, const QString &expression)
{
    QQmlExpression call(qmlContext(object), object, expression);
    const auto value = call.evaluate();
    if (call.hasError())
        qFatal("%s", qPrintable(call.error().toString()));
    return value;
}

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
    QApplication::setCursorFlashTime(0);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen" || !QFontMetrics(app.font()).inFont(QChar('A')))
        qFatal("labels_timeline imports output; offscreen and working font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray frames;
    int failures = 0, referenceChanges = 0, nativeChanges = 0;
    for (const QString &scenario : {QString("focus-in"),
                                    QString("focus-out"),
                                    QString("fill"),
                                    QString("clear"),
                                    QString("fixed"),
                                    QString("retarget")})
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData(
            "import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:352;height:192;focus:true;color:'white';"
            "EFloatLabel{id:control;objectName:'reference';x:20;y:40;width:220;text:'Account';"
            "EInput{id:field;objectName:'field';width:parent.width}}"
            "EInput{id:other;objectName:'other';x:20;y:130;width:220;text:'Other'}}",
            QUrl());
        auto *scene = component.create();
        if (!scene)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, scene);
        view.resize(352, 192);
        view.show();
        auto *reference = scene->findChild<QQuickItem *>("reference");
        auto *field     = scene->findChild<QQuickItem *>("field");
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.setAttribute(Qt::WA_ShowWithoutActivating);
        owner.setAutoFillBackground(true);
        auto palette = owner.palette();
        palette.setColor(QPalette::Window, Qt::white);
        owner.setPalette(palette);
        owner.resize(352, 192);
        EUI::EFloatLabel native(&owner);
        native.setLabel("Account");
        auto *nativeField = new EUI::EInput;
        native.setControl(nativeField);
        native.setGeometry(20, 40, 220, native.sizeHint().height());
        auto *other = new EUI::EInput(&owner);
        other->setText("Other");
        other->setGeometry(20, 130, 220, 32);
        owner.show();
        QTest::qWait(30);
        view.resize(352, 192);
        QApplication::setActiveWindow(&owner);
        if (scenario == "focus-out")
        {
            nativeField->setFocus();
            evaluate(field, "forceActiveFocus()");
        }
        else
        {
            nativeField->clearFocus();
            evaluate(scene, "forceActiveFocus()");
        }
        if (scenario == "clear")
        {
            field->setProperty("text", "Value");
            nativeField->setText("Value");
        }
        QTest::qWait(180);
        if (scenario == "focus-in")
        {
            nativeField->setFocus();
            evaluate(field, "forceActiveFocus()");
        }
        if (scenario == "focus-out")
        {
            nativeField->clearFocus();
            evaluate(scene, "forceActiveFocus()");
        }
        if (scenario == "fill" || scenario == "clear")
        {
            field->setProperty("text", scenario == "fill" ? "Value" : "");
            nativeField->setText(scenario == "fill" ? "Value" : "");
        }
        if (scenario == "fixed")
        {
            reference->setProperty("fixed", true);
            native.setFixed(true);
        }
        if (scenario == "retarget")
        {
            evaluate(reference, "target=other");
            native.setTarget(other);
        }
        QElapsedTimer clock;
        clock.start();
        QImage previousReference, previousNative;
        for (int time : {0, 30, 60, 90, 120, 180})
        {
            const int remaining = time - int(clock.elapsed());
            if (remaining > 0)
                QTest::qWait(remaining);
            const auto captureStarted = clock.elapsed();
            const auto expected       = capture(view).convertToFormat(QImage::Format_ARGB32);
            const auto actual         = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            const auto captureEnded   = clock.elapsed();
            if (expected.size() != actual.size() || expected.devicePixelRatio() != actual.devicePixelRatio())
                qFatal("Label timeline physical sizes/DPR differ");
            int different = 0, maximum = 0;
            for (int y = 0; y < actual.height(); ++y)
                for (int x = 0; x < actual.width(); ++x)
                {
                    const auto a = expected.pixelColor(x, y), b = actual.pixelColor(x, y);
                    const int delta = qMax(
                        qAbs(a.alpha() - b.alpha()),
                        qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))));
                    different += delta != 0;
                    maximum = qMax(maximum, delta);
                }
            referenceChanges += time && previousReference != expected;
            nativeChanges += time && previousNative != actual;
            auto *nativeLabel          = native.findChild<EUI::ELabel *>();
            QQuickItem *referenceLabel = nullptr;
            for (auto *item : reference->findChildren<QQuickItem *>())
                if (QString(item->metaObject()->className()).startsWith("ELabel_QMLTYPE"))
                    referenceLabel = item;
            const bool state  = reference->property("raised").toBool() == native.raised();
            const bool passed = state && !different;
            failures += !passed;
            frames.append(QJsonObject{
                {"case", scenario},
                {"time", time},
                {"passed", passed},
                {"statePassed", state},
                {"captureStarted", double(captureStarted)},
                {"captureEnded", double(captureEnded)},
                {"differentPixels", different},
                {"maxRgbaDelta", maximum},
                {"referenceY", referenceLabel ? referenceLabel->y() : 0},
                {"widgetsY", nativeLabel->y()},
                {"referencePixelSize",
                 referenceLabel ? QQmlProperty::read(referenceLabel, "font").value<QFont>().pixelSize() : 0},
                {"widgetsPixelSize", nativeLabel->font().pixelSize()}});
            const auto stem = scenario + "-" + QString::number(time);
            expected.save(output.filePath(stem + "-reference.png"));
            actual.save(output.filePath(stem + "-widgets.png"));
            previousReference = expected;
            previousNative    = actual;
        }
    }
    const bool animated = referenceChanges >= 6 && nativeChanges >= 6;
    failures += !animated;
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"dpr", app.devicePixelRatio()},
                                           {"frames", frames},
                                           {"total", frames.size() + 1},
                                           {"failures", failures},
                                           {"referenceChanges", referenceChanges},
                                           {"widgetsChanges", nativeChanges},
                                           {"animated", animated}})
                     .toJson());
    return failures ? 1 : 0;
}
