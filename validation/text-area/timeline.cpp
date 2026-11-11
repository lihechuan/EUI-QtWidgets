#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickItemGrabResult>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <private/qquickwindow_p.h>
#include <private/qsgsoftwarerenderer_p.h>
#endif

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
    QApplication::setCursorFlashTime(400);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen" || !QFontMetrics(app.font()).inFont(QChar('H')))
        qFatal("text_area_timeline imports output; offscreen and working font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:300;height:180;focus:true;color:'white';"
                      "ETextArea{objectName:'reference';x:20;y:20;width:220;text:'Hello EUI'}}",
                      QUrl());
    auto *scene = component.create();
    if (!scene)
        qFatal("%s", qPrintable(component.errorString()));
    view.setContent(QUrl(), &component, scene);
    view.resize(300, 180);
    view.show();
    auto *reference = scene->findChild<QQuickItem *>("reference");
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.setAttribute(Qt::WA_ShowWithoutActivating);
    owner.setAutoFillBackground(true);
    auto palette = owner.palette();
    palette.setColor(QPalette::Window, Qt::white);
    owner.setPalette(palette);
    owner.resize(300, 180);
    EUI::ETextArea area(&owner);
    area.setGeometry(20, 20, 220, area.sizeHint().height());
    area.setPlainText("Hello EUI");
    owner.show();
    QTest::qWait(30);
    if (view.size() != QSize(300, 180))
        view.resize(300, 180);
    QApplication::setActiveWindow(&owner);
    area.setFocus();
    QQmlExpression focus(qmlContext(reference), reference, "forceActiveFocus()");
    focus.evaluate();
    if (focus.hasError())
        qFatal("%s", qPrintable(focus.error().toString()));
    QJsonArray frames;
    QImage previousReference, previousWidgets;
    int failures = 0, referenceChanges = 0, widgetsChanges = 0;
    QElapsedTimer clock;
    clock.start();
    for (int elapsed : {0, 100, 250, 450, 650})
    {
        const int remaining = elapsed - int(clock.elapsed());
        if (remaining > 0)
            QTest::qWait(remaining);
        const auto captureStarted = clock.elapsed();
        const auto original       = capture(view).convertToFormat(QImage::Format_ARGB32);
        const auto actual         = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
        const auto captureEnded   = clock.elapsed();
        if (original.size() != actual.size() || original.devicePixelRatio() != actual.devicePixelRatio())
            qFatal("Text area timeline physical dimensions/DPR differ");
        int different = 0, maximum = 0;
        for (int y = 0; y < actual.height(); ++y)
            for (int x = 0; x < actual.width(); ++x)
            {
                const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                const int delta =
                    qMax(qAbs(a.alpha() - b.alpha()),
                         qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))));
                different += delta > 1;
                maximum = qMax(maximum, delta);
            }
        referenceChanges += elapsed && original != previousReference;
        widgetsChanges += elapsed && actual != previousWidgets;
        const bool state = area.hasFocus() && reference->hasActiveFocus() &&
                           area.toPlainText() == reference->property("text").toString();
        const bool passed = !different && state;
        failures += !passed;
        frames.append(QJsonObject{{"time", elapsed},
                                  {"passed", passed},
                                  {"differentPixels", different},
                                  {"maxRgbaDelta", maximum},
                                  {"captureStarted", double(captureStarted)},
                                  {"captureEnded", double(captureEnded)},
                                  {"statePassed", state}});
        original.save(output.filePath(QString("time-%1-reference.png").arg(elapsed)));
        actual.save(output.filePath(QString("time-%1-widgets.png").arg(elapsed)));
        previousReference = original;
        previousWidgets   = actual;
    }
    const bool animated = referenceChanges >= 2 && widgetsChanges >= 2;
    failures += !animated;
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                         {"dpr", app.devicePixelRatio()},
                                         {"frames", frames},
                                         {"referenceChanges", referenceChanges},
                                         {"widgetsChanges", widgetsChanges},
                                         {"animated", animated},
                                         {"total", frames.size() + 1},
                                         {"failures", failures}})
                   .toJson());
    return failures ? 1 : 0;
}
