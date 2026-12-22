#include <QDir>
#include <QTimer>
#include <QApplication>
#include <QCommandLineParser>

#include "ExampleWindow.h"
#include "ExampleCatalog.h"
#include "ExampleUpdater.h"

int main(int argc, char **argv)
{
#if defined(Q_OS_WIN) && QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    // Keep Qt 5's synthesized DemiBold for Windows fonts without a semibold face.
    const auto platform = qgetenv("QT_QPA_PLATFORM");
    if (platform.isEmpty() || platform == "windows")
        qputenv("QT_QPA_PLATFORM", "windows:fontengine=gdi");
#endif
#if !defined(Q_OS_WIN) || (defined(EUI_WITH_WEBENGINE) && QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
    QApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
#if defined(Q_OS_WIN) && defined(QT_OPENGL_DYNAMIC) && defined(QT_OPENGL_ES_2_ANGLE)
    // Repeated WebEngine view creation can crash desktop OpenGL drivers during gallery scrolling.
    if (qEnvironmentVariableIsEmpty("QT_OPENGL") && qEnvironmentVariable("QT_QPA_PLATFORM") != "offscreen")
    {
        QApplication::setAttribute(Qt::AA_UseOpenGLES);
        if (qEnvironmentVariableIsEmpty("QTWEBENGINE_CHROMIUM_FLAGS"))
            qputenv("QTWEBENGINE_CHROMIUM_FLAGS", "--disable-gpu");
    }
#endif
#endif
    if (qEnvironmentVariable("QT_QPA_PLATFORM") == "offscreen")
    {
        QApplication::setAttribute(Qt::AA_UseSoftwareOpenGL);
#ifdef Q_OS_WIN
        if (qEnvironmentVariableIsEmpty("QT_QPA_FONTDIR"))
            qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#endif
    }
    QApplication app(argc, argv);
    app.setApplicationName("EUI Qt Widgets Gallery");
    app.setApplicationVersion(EUI_VERSION);
    app.setStyle("Fusion");
    EUI::ETheme::instance()->apply();
    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addOption({"language", "Display language: zh or en", "language", "zh"});
    parser.addOption({"component", "Open a component or overview", "name", "overview"});
    parser.addOption({"dark", "Use the dark theme"});
    parser.addOption({"screenshot", "Save a screenshot without opening a visible window", "file"});
    parser.addOption({"render-all", "Render every component without opening a visible window", "directory"});
    parser.addOption({"update-result", "Update installation acknowledgement", "path"});
    parser.addOption({"update-failed", "Report an update rollback"});
    parser.process(app);
    EUI::ETheme::instance()->setDark(parser.isSet("dark"));
    installGalleryStyle();
    ExampleWindow window(parser.value("language") != "en");
    const auto component = parser.value("component");
    if (!component.isEmpty() && component.compare("overview", Qt::CaseInsensitive) != 0 &&
        !window.selectComponent(component))
        return 2;
    if (parser.isSet("render-all"))
    {
        window.renderAll(parser.value("render-all"));
        return 0;
    }
    if (parser.isSet("screenshot"))
    {
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.show();
        QTimer::singleShot(2000, &window, [&] { app.exit(window.grab().save(parser.value("screenshot")) ? 0 : 3); });
    }
    else
    {
        window.show();
        auto *updater = window.findChild<ExampleUpdater *>("galleryUpdater");
        if (updater && parser.isSet("update-failed"))
            updater->reportRollback();
        else if (updater && parser.isSet("update-result"))
        {
            const auto result = parser.value("update-result");
            QTimer::singleShot(0, updater, [updater, result] { updater->confirmReady(result); });
        }
    }
    return app.exec();
}
