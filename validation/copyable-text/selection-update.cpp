#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QJsonObject>
#include <QApplication>
#include <QQuickWindow>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickRenderControl>

#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen" || !QFontMetrics(app.font()).inFont(QChar('R')))
        qFatal("Usage: copyable_selection_update imports output [native-window]; isolated offscreen platform and working font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQmlEngine engine;
    QQuickRenderControl control;
    QQuickWindow window(&control);
    engine.addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(&engine);
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:420;height:200;color:'white';"
                      "ECopyableText{objectName:'text';x:30;y:20;width:260;height:100;text:'Read-only text has stable rendering'}}", QUrl());
    auto *scene = static_cast<QQuickItem *>(component.create());
    if (!scene) qFatal("%s", qPrintable(component.errorString()));
    scene->setParentItem(window.contentItem());
    scene->setParent(window.contentItem());
    window.resize(420, 200);
    window.setFlag(Qt::Tool);
    window.setFlag(Qt::WindowDoesNotAcceptFocus);
    window.setOpacity(0);
    const bool nativeWindow = argc > 3 && QByteArray(argv[3]) == "native-window";
    if (nativeWindow)
        window.create();
    control.initialize(nullptr);
    if (nativeWindow)
        window.show();
    auto *text = scene->findChild<QQuickItem *>("text");
    QJsonArray samples;
    QImage selected;
    int failures = 0;
    const auto capture = [&](const QString &name)
    {
        control.polishItems();
        const auto image = control.grab();
        image.save(output.filePath(name + ".png"));
        int blue = 0;
        for (int y = 0; y < image.height(); ++y)
            for (int x = 0; x < image.width(); ++x)
                blue += image.pixelColor(x, y) == QColor("#409eff");
        const bool hasSelection = name == "initial" || (blue > 0 && text->property("selectedText").toString() == "only text");
        const bool dimensions = image.size() == scene->size().toSize() * app.devicePixelRatio()
                                && image.devicePixelRatio() == app.devicePixelRatio();
        const bool stable = name == "initial" || name == "selected" || image == selected;
        failures += !hasSelection || !dimensions || !stable;
        samples.append(QJsonObject{{"case", name}, {"selection", text->property("selectedText").toString()},
                                   {"bluePixels", blue}, {"width", image.width()}, {"height", image.height()},
                                   {"windowWidth", window.width()}, {"windowHeight", window.height()},
                                   {"imageDpr", image.devicePixelRatio()}, {"windowDpr", window.effectiveDevicePixelRatio()},
                                   {"dimensionsPassed", dimensions}, {"selectionPassed", hasSelection}, {"stable", stable}});
        if (name == "selected")
            selected = image;
    };
    capture("initial");
    QQmlExpression select(qmlContext(text), text, "select(5,14)");
    select.evaluate();
    if (select.hasError()) qFatal("%s", qPrintable(select.error().toString()));
    capture("selected");
    QTest::qWait(250);
    capture("waited");
    text->update();
    capture("update");
    text->setWidth(261);
    text->setWidth(260);
    capture("resize");
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()}, {"expectedDpr", app.devicePixelRatio()},
                                           {"nativeWindow", nativeWindow}, {"samples", samples}, {"failures", failures}}).toJson());
    return failures ? 1 : 0;
}
