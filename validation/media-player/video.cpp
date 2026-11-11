#include <QDir>
#include <QFile>
#include <QTest>
#include <QFontInfo>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QVideoFrame>
#include <QApplication>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QVideoSink>
#else
#include <QVideoProbe>
#endif

#include "EMediaPlayer.h"
#include "style/ETheme.h"

static QImage frameImage(QVideoFrame frame)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return frame.toImage();
#else
    const auto format = QVideoFrame::imageFormatFromPixelFormat(frame.pixelFormat());
    if (format == QImage::Format_Invalid || !frame.map(QAbstractVideoBuffer::ReadOnly))
        return {};
    auto image = QImage(frame.bits(), frame.width(), frame.height(), frame.bytesPerLine(), format).copy();
    frame.unmap();
    return image;
#endif
}

int main(int argc, char **argv)
{
#ifdef Q_OS_WIN
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#endif
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    if (argc != 4)
        qFatal("Usage: media_player_video imports avi output");
    EUI::ETheme::instance()->apply();
    if (!QFontMetrics(app.font()).inFont(QChar('P')))
        qFatal("Media video probe requires working text glyphs");
    QDir output(QString::fromLocal8Bit(argv[3]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:560;height:360;color:'white';"
                      "EMediaPlayer{objectName:'reference';x:20;y:20;width:480;height:300;controlsVisible:false}}", QUrl());
    auto *scene = component.create();
    if (!scene)
        qFatal("%s", qPrintable(component.errorString()));
    view.setContent(QUrl(), &component, scene);
    view.resize(560, 360);
    view.show();
    auto *reference = scene->findChild<QObject *>("reference");
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.setAttribute(Qt::WA_ShowWithoutActivating);
    owner.setAutoFillBackground(true);
    owner.resize(560, 360);
    EUI::EMediaPlayer widget(&owner);
    widget.setGeometry(20, 20, 480, 300);
    widget.setControlsVisible(false);
    owner.show();
    QObject observer;
    QVideoFrame originalFrame, actualFrame;
    int originalFrames = 0, actualFrames = 0;
    bool originalProbe = false, actualProbe = false;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    auto *content = reference->property("contentItem").value<QQuickItem *>();
    auto *originalSink = qobject_cast<QVideoSink *>(content->property("videoSink").value<QObject *>());
    auto *actualSink = widget.findChild<QVideoWidget *>()->videoSink();
    if (originalSink)
    {
        originalProbe = true;
        QObject::connect(originalSink, &QVideoSink::videoFrameChanged, &observer,
                         [&](const QVideoFrame &frame) { if (frame.isValid()) { originalFrame = frame; ++originalFrames; } });
    }
    if (actualSink)
    {
        actualProbe = true;
        QObject::connect(actualSink, &QVideoSink::videoFrameChanged, &observer,
                         [&](const QVideoFrame &frame) { if (frame.isValid()) { actualFrame = frame; ++actualFrames; } });
    }
#else
    QVideoProbe originalVideo, actualVideo;
    originalProbe = originalVideo.setSource(reference->findChild<QMediaPlayer *>());
    actualProbe = actualVideo.setSource(widget.findChild<QMediaPlayer *>());
    QObject::connect(&originalVideo, &QVideoProbe::videoFrameProbed, &observer,
                     [&](const QVideoFrame &frame) { originalFrame = frame; ++originalFrames; });
    QObject::connect(&actualVideo, &QVideoProbe::videoFrameProbed, &observer,
                     [&](const QVideoFrame &frame) { actualFrame = frame; ++actualFrames; });
#endif
    const auto source = QUrl::fromLocalFile(QString::fromLocal8Bit(argv[2]));
    reference->setProperty("source", source);
    widget.setSource(source);
    QMetaObject::invokeMethod(reference, "play");
    widget.play();
    for (int n = 0; n < 50 && (originalFrames < 3 || actualFrames < 3); ++n)
        QTest::qWait(20);
    QMetaObject::invokeMethod(reference, "pause");
    widget.pause();
    QTest::qWait(100);
    auto original = frameImage(originalFrame).convertToFormat(QImage::Format_ARGB32);
    auto actual = frameImage(actualFrame).convertToFormat(QImage::Format_ARGB32);
    int frameDifference = -1;
    if (!original.isNull() && original.size() == actual.size())
    {
        frameDifference = 0;
        for (int y = 0; y < original.height(); ++y)
            for (int x = 0; x < original.width(); ++x)
                frameDifference += original.pixelColor(x, y) != actual.pixelColor(x, y);
        original.save(output.filePath("decoded-reference.png"));
        actual.save(output.filePath("decoded-widgets.png"));
    }
    QImage expectedSurface;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    {
        QQuickRenderControl rendering;
        QQuickWindow capture(&rendering);
        capture.resize(560, 360);
        auto *item = static_cast<QQuickItem *>(scene);
        item->setParentItem(capture.contentItem());
        rendering.initialize(nullptr);
        expectedSurface = rendering.grab();
        item->setParentItem(view.contentItem());
        rendering.invalidate();
    }
#else
    auto grab = view.contentItem()->grabToImage();
    QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
    if (grab->image().isNull())
        ready.wait(1500);
    expectedSurface = grab->image();
#endif
    auto actualSurface = owner.grab().toImage();
    expectedSurface.save(output.filePath("surface-reference.png"));
    actualSurface.save(output.filePath("surface-widgets.png"));
    const auto sample = [](const QImage &image)
    {
        return image.pixelColor(qRound(120 * image.width() / 560.), qRound(170 * image.height() / 360.));
    };
    const auto originalColor = sample(expectedSurface), actualColor = sample(actualSurface);
    const bool visible = originalColor.red() > 200 && originalColor.green() > 200 && originalColor.blue() < 30 &&
                         actualColor.red() > 200 && actualColor.green() > 200 && actualColor.blue() < 30;
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()}, {"fontFamily", QFontInfo(app.font()).family()},
                                           {"fontGlyphVerified", true}, {"dpr", view.devicePixelRatio()}, {"referenceProbe", originalProbe},
                                           {"widgetsProbe", actualProbe}, {"referenceFrames", originalFrames},
                                           {"widgetsFrames", actualFrames}, {"frameDifferentPixels", frameDifference},
                                           {"referenceDuration", reference->property("duration").toInt()},
                                           {"widgetsDuration", double(widget.duration())},
                                           {"referenceState", reference->property("playbackState").toInt()},
                                           {"widgetsState", widget.playbackState()},
                                           {"referenceSurfaceSample", originalColor.name()},
                                           {"widgetsSurfaceSample", actualColor.name()},
                                           {"surfaceShowsExpectedColorBars", visible}}).toJson());
    return frameDifference == 0 && visible ? 0 : 1;
}
