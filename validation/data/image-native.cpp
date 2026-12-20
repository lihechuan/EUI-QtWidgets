#include <QFile>
#include <QTest>
#include <QImage>
#include <QTimer>
#include <limits>
#include <QThread>
#include <QRunnable>
#include <QSemaphore>
#include <QSignalSpy>
#include <QTcpServer>
#include <QTcpSocket>
#include <QScrollArea>
#include <QThreadPool>
#include <QApplication>
#include <QPixmapCache>
#include <QTemporaryDir>

#include "EUI.h"

#define CHECK(condition)                                                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(condition))                                                                                              \
            qFatal("Check failed at %d: " #condition, __LINE__);                                                       \
    } while (false)

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    using namespace EUI;
    const auto waitForStatus = [](EImage &image, int status)
    {
        for (int n = 0; n < 100 && image.status() != status; ++n)
            QTest::qWait(10);
        return image.status() == status;
    };
    QTemporaryDir images;
    QImage red(120, 60, QImage::Format_ARGB32);
    red.fill(Qt::red);
    const auto first = images.filePath("red.png"), second = images.filePath("blue.png");
    CHECK(red.save(first));
    QImage blue(60, 120, QImage::Format_ARGB32);
    blue.fill(Qt::blue);
    CHECK(blue.save(second));
    QFile file(first);
    CHECK(file.open(QIODevice::ReadOnly));
    const auto png = file.readAll();
    {
        auto *pool        = QThreadPool::globalInstance();
        const int threads = pool->maxThreadCount();
        pool->setMaxThreadCount(1);
        QSemaphore started, release;
        pool->start(QRunnable::create(
            [&]
            {
                started.release();
                release.acquire();
            }));
        CHECK(started.tryAcquire(1, 1000));
        EImage queued, cleared;
        QSignalSpy queuedLoaded(&queued, &EImage::loaded), clearedLoaded(&cleared, &EImage::loaded);
        QThread *deliveryThread = nullptr;
        QObject::connect(&queued, &EImage::loaded, &queued, [&] { deliveryThread = QThread::currentThread(); });
        CHECK(queued.setSource(first) && queued.status() == EImage::Loading);
        CHECK(queued.setSource(second) && queued.status() == EImage::Loading);
        CHECK(cleared.setSource(first) && cleared.setSource("") && cleared.status() == EImage::Null);
        auto *destroyed = new EImage;
        destroyed->setSource(first);
        delete destroyed;
        bool ticked = false;
        QTimer::singleShot(0, &app, [&] { ticked = true; });
        app.processEvents();
        CHECK(ticked && queued.status() == EImage::Loading && queuedLoaded.isEmpty());
        release.release();
        CHECK(pool->waitForDone(3000));
        pool->setMaxThreadCount(threads);
        CHECK(waitForStatus(queued, EImage::Ready) && queuedLoaded.size() == 1 && queued.image().size() == blue.size());
        CHECK(cleared.status() == EImage::Null && clearedLoaded.isEmpty() && deliveryThread == app.thread());
    }
    QPixmapCache::clear();
    EImage image;
    image.setAttribute(Qt::WA_DontShowOnScreen);
    image.resize(200, 160);
    CHECK(image.sizeHint() == QSize(200, 160) && image.status() == EImage::Null &&
          image.fillMode() == EImage::PreserveAspectFit);
    QSignalSpy loaded(&image, &EImage::loaded), errors(&image, &EImage::loadError);
    CHECK(image.setSource(first) && image.status() == EImage::Loading && loaded.isEmpty() && image.image().isNull());
    CHECK(waitForStatus(image, EImage::Ready) && loaded.count() == 1 && image.image().size() == red.size());
    EImage cached;
    CHECK(cached.setSource(first) && cached.status() == EImage::Ready && cached.image().size() == red.size());
    CHECK(image.setSource("data:image/png;base64," + QString::fromLatin1(png.toBase64())) &&
          image.status() == EImage::Loading);
    CHECK(waitForStatus(image, EImage::Ready));
    const QString escapedPng =
        "data:image/png;BASE64," + QString::fromLatin1(png.toBase64().toPercentEncoding()) + "#preview";
    CHECK(image.setSource(escapedPng) && waitForStatus(image, EImage::Ready));
    CHECK(image.image().size() == red.size());
    CHECK(image.setSource(images.filePath("absent.png")) && image.status() == EImage::Loading);
    CHECK(waitForStatus(image, EImage::Error) && errors.count() == 1);
    auto *placeholder = new EText("Loading");
    image.setPlaceholderWidget(placeholder);
    auto *error = new EText("Custom error");
    image.setErrorWidget(error);
    image.show();
    CHECK(!error->isHidden() && placeholder->isHidden());
    QPixmapCache::clear();
    CHECK(image.setSource(first) && error->isHidden() && !placeholder->isHidden());
    CHECK(waitForStatus(image, EImage::Ready) && placeholder->isHidden());
    image.setFillMode(EImage::PreserveAspectCrop);
    CHECK(image.grab().toImage().pixelColor(0, 0) == QColor(Qt::red));
    image.setFillMode(EImage::Tile);
    image.grab();
    image.setFillMode(EImage::Pad);
    image.grab();
    image.hide();
    EImage lazy;
    lazy.setAttribute(Qt::WA_DontShowOnScreen);
    lazy.setLazy(true);
    CHECK(lazy.setSource(first) && lazy.status() == EImage::Null);
    QPixmapCache::clear();
    lazy.loadNow();
    CHECK(lazy.status() == EImage::Loading && waitForStatus(lazy, EImage::Ready));
    lazy.setSource(second);
    CHECK(lazy.status() == EImage::Null);
    lazy.show();
    for (int n = 0; n < 30 && lazy.status() != EImage::Ready; ++n)
        QTest::qWait(10);
    CHECK(lazy.status() == EImage::Ready);
    lazy.hide();
    QWidget lazyHost;
    lazyHost.setAttribute(Qt::WA_DontShowOnScreen);
    lazyHost.resize(120, 120);
    auto *clipped = new EImage(&lazyHost);
    clipped->setLazy(true);
    clipped->setGeometry(0, 300, 100, 100);
    clipped->setSource(first);
    lazyHost.show();
    QTest::qWait(180);
    CHECK(clipped->status() == EImage::Null);
    clipped->move(0, 0);
    for (int n = 0; n < 30 && clipped->status() != EImage::Ready; ++n)
        QTest::qWait(10);
    CHECK(clipped->status() == EImage::Ready);
    lazyHost.hide();
    QTcpServer server;
    CHECK(server.listen(QHostAddress::LocalHost));
    const auto base = QString("http://127.0.0.1:%1").arg(server.serverPort());
    QObject::connect(&server,
                     &QTcpServer::newConnection,
                     &server,
                     [&]
                     {
                         while (auto *socket = server.nextPendingConnection())
                         {
                             QObject::connect(socket, &QTcpSocket::disconnected, socket, &QObject::deleteLater);
                             QObject::connect(socket,
                                              &QTcpSocket::readyRead,
                                              socket,
                                              [socket, png]
                                              {
                                                  const auto request = socket->readAll();
                                                  if (!request.contains("\r\n\r\n"))
                                                      return;
                                                  const bool good     = !request.contains("/bad");
                                                  const auto body     = good ? png : QByteArray("not an image");
                                                  const auto response = "HTTP/1.1 200 OK\r\nContent-Length: " +
                                                                        QByteArray::number(body.size()) +
                                                                        "\r\nConnection: close\r\n\r\n" + body;
                                                  auto finish = [socket, response]
                                                  {
                                                      socket->write(response);
                                                      socket->disconnectFromHost();
                                                  };
                                                  if (request.contains("/slow"))
                                                      QTimer::singleShot(100, socket, finish);
                                                  else
                                                      finish();
                                              });
                         }
                     });
    CHECK(image.setSource(base + "/good") && image.status() == EImage::Loading);
    for (int n = 0; n < 100 && image.status() == EImage::Loading; ++n)
        QTest::qWait(10);
    CHECK(image.status() == EImage::Ready);
    image.setSource(base + "/bad");
    for (int n = 0; n < 100 && image.status() == EImage::Loading; ++n)
        QTest::qWait(10);
    CHECK(image.status() == EImage::Error);
    image.setSource(base + "/slow");
    CHECK(image.setSource(second));
    QTest::qWait(150);
    CHECK(image.source() == second && image.image().size() == blue.size());
    EImage reentrant;
    bool swapped = false;
    QObject::connect(&reentrant,
                     &EImage::statusChanged,
                     &reentrant,
                     [&](int status)
                     {
                         if (status == EImage::Loading && !swapped)
                         {
                             swapped = true;
                             reentrant.setSource(second);
                         }
                     });
    CHECK(!reentrant.setSource(base + "/slow"));
    QTest::qWait(150);
    CHECK(reentrant.source() == second && reentrant.status() == EImage::Ready);
    auto *removed = new EImage;
    QObject::connect(removed, &EImage::statusChanged, removed, [removed](int) { delete removed; });
    CHECK(!removed->setSource(first));
    {
        QWidget host;
        host.setAttribute(Qt::WA_DontShowOnScreen);
        EImage thumbnail(&host);
        CHECK(thumbnail.setSource(first) && waitForStatus(thumbnail, EImage::Ready));
        thumbnail.setPreviewSrcList({first, second});
        auto *preview = thumbnail.viewer();
        QSignalSpy shown(preview, &EImageViewer::previewShown);
        host.show();
        app.processEvents();
        CHECK(!thumbnail.previewVisible() && shown.isEmpty());
        CHECK(thumbnail.openPreview(1) && thumbnail.previewVisible() && shown.count() == 1);
        thumbnail.closePreview();
        host.hide();
        host.show();
        CHECK(!thumbnail.previewVisible() && shown.count() == 1);
    }
    EImageViewer viewer;
    viewer.setAttribute(Qt::WA_DontShowOnScreen);
    CHECK(viewer.scale() == 1 && viewer.rotation() == 0 && viewer.infinite());
    viewer.setUrlList({first, second});
    viewer.setInitialIndex(1);
    CHECK(viewer.openPreview() && viewer.isVisible() && viewer.currentIndex() == 1);
    CHECK(viewer.setActiveItem(2) && viewer.currentIndex() == 0);
    viewer.setInfinite(false);
    CHECK(!viewer.setActiveItem(-1) && viewer.currentIndex() == 0);
    viewer.setMinScale(.5);
    viewer.setMaxScale(2);
    CHECK(viewer.zoomPreview(100) && viewer.scale() == 2);
    CHECK(viewer.zoomPreview(.001) && viewer.scale() == .5);
    CHECK(!viewer.zoomPreview(-1) && !viewer.zoomPreview(std::numeric_limits<double>::quiet_NaN()));
    CHECK(viewer.rotatePreview(450) && viewer.rotation() == 90 &&
          !viewer.rotatePreview(std::numeric_limits<double>::infinity()));
    CHECK(viewer.flipPreview() && viewer.flippedHorizontal() && viewer.flipPreview(true) && viewer.flippedVertical());
    viewer.resetPreview();
    CHECK(viewer.scale() == 1 && viewer.rotation() == 0 && !viewer.flippedHorizontal() && !viewer.flippedVertical());
    viewer.setShowThumbnails(true);
    int thumbnailCount = 0;
    for (const auto *thumbnail : viewer.findChildren<EImage *>())
        thumbnailCount += thumbnail->property("previewThumbnail").toBool();
    CHECK(viewer.showThumbnails() && thumbnailCount == 2);
    viewer.setShowProgress(false);
    viewer.setHideOnClickModal(false);
    viewer.setCloseOnPressEscape(false);
    QTest::keyClick(&viewer, Qt::Key_Escape);
    CHECK(viewer.isVisible());
    QTest::keyClick(&viewer, Qt::Key_Right);
    CHECK(viewer.currentIndex() == 1);
    QTest::keyClick(&viewer, Qt::Key_R);
    CHECK(viewer.rotation() == 90);
    CHECK(!viewer.grab().isNull());
    viewer.setCloseOnPressEscape(true);
    QTest::keyClick(&viewer, Qt::Key_Escape);
    CHECK(!viewer.isVisible());
    QSignalSpy saved(&viewer, &EImageViewer::downloaded), failed(&viewer, &EImageViewer::downloadFailed);
    CHECK(viewer.downloadPreview(images.filePath("copy.png")) && saved.count() == 1 && !viewer.downloadBusy());
    QFile copied(images.filePath("copy.png"));
    CHECK(copied.open(QIODevice::ReadOnly));
    QFile original(second);
    CHECK(original.open(QIODevice::ReadOnly));
    CHECK(copied.readAll() == original.readAll());
    {
        EImageViewer dataViewer;
        QSignalSpy downloaded(&dataViewer, &EImageViewer::downloaded);
        QSignalSpy rejected(&dataViewer, &EImageViewer::downloadFailed);
        QFile output(images.filePath("preview.bin"));
        dataViewer.setUrlList({escapedPng});
        CHECK(dataViewer.downloadPreview(output.fileName()) && output.open(QIODevice::ReadOnly));
        CHECK(output.readAll() == png);
        output.close();
        for (const auto &payload : {"YQ", "YWI", "Y%20%09%0A%0C%0DQ=="})
        {
            dataViewer.setUrlList({QStringLiteral("data:;base64,") + payload});
            CHECK(dataViewer.downloadPreview(output.fileName()) && output.open(QIODevice::ReadOnly));
            CHECK(output.readAll() == (QByteArray(payload) == "YWI" ? "ab" : "a"));
            output.close();
        }
        dataViewer.setUrlList({"data:application/octet-stream,%00%FF+,%23#section"});
        CHECK(dataViewer.downloadPreview(output.fileName()) && output.open(QIODevice::ReadOnly));
        const auto binary = QByteArray::fromHex("00ff2b2c23");
        CHECK(output.readAll() == binary);
        output.close();
        for (const auto &invalid : {"data:image/png;base64,invalid!",
                                    "data:image/png;base64,YQ=",
                                    "data:image/png;base64",
                                    "data:;base64,Y",
                                    "data:;base64,YQ===",
                                    "data:;base64,AA==AAAA",
                                    "data:;base64,Y%0BQ=="})
        {
            dataViewer.setUrlList({invalid});
            CHECK(!dataViewer.downloadPreview(output.fileName()) && !dataViewer.downloadBusy());
            CHECK(output.open(QIODevice::ReadOnly) && output.readAll() == binary);
            output.close();
        }
        CHECK(downloaded.count() == 5 && rejected.count() == 7);
        dataViewer.setUrlList({"data:,replacement"});
        const auto destination = QUrl::fromLocalFile(output.fileName()).toString();
        for (const auto &suffix : {"?version=2", "#copy"})
        {
            CHECK(!dataViewer.downloadPreview(destination + suffix) && !dataViewer.downloadBusy());
            CHECK(output.open(QIODevice::ReadOnly) && output.readAll() == binary);
            output.close();
        }
        CHECK(downloaded.count() == 5 && rejected.count() == 9);
        QFile escaped(images.filePath("copy #1.png"));
        CHECK(dataViewer.downloadPreview(QUrl::fromLocalFile(escaped.fileName()).toString()));
        CHECK(escaped.open(QIODevice::ReadOnly) && escaped.readAll() == "replacement");
        dataViewer.setUrlList({"data:;base64,"});
        CHECK(dataViewer.downloadPreview(output.fileName()) && output.size() == 0);
    }
    viewer.setUrlList({base + "/good"});
    CHECK(viewer.downloadPreview(images.filePath("remote.png")) && viewer.downloadBusy() &&
          !viewer.downloadPreview(images.filePath("duplicate.png")));
    for (int n = 0; n < 100 && viewer.downloadBusy(); ++n)
        QTest::qWait(10);
    CHECK(!viewer.downloadBusy() && saved.count() == 2);
    CHECK(viewer.downloadPreview(images.filePath("absent/path.png")));
    for (int n = 0; n < 100 && viewer.downloadBusy(); ++n)
        QTest::qWait(10);
    CHECK(failed.count() == 1);
    viewer.setAllowDownload(false);
    CHECK(!viewer.downloadPreview(images.filePath("disabled.png")));
    viewer.setAllowDownload(true);
    CHECK(!viewer.downloadPreview("https://example.com/file"));
    viewer.setUrlList({first, second});
    auto *customViewer = new EText("Custom image");
    viewer.setViewerWidget(customViewer);
    viewer.setToolbarWidget(new EButton("Custom tools"));
    CHECK(viewer.openPreview(1));
    CHECK(customViewer->property("currentIndex").toInt() == 1);
    viewer.grab();
    viewer.setViewerWidget(nullptr);
    viewer.setToolbarWidget(nullptr);
    viewer.close();
    image.setSource(first);
    CHECK(waitForStatus(image, EImage::Ready));
    CHECK(!image.openPreview());
    image.setPreview(true);
    image.viewer()->setAttribute(Qt::WA_DontShowOnScreen);
    CHECK(image.openPreview() && image.viewer()->isVisible());
    image.closePreview();
    image.setPreview(false);
    image.setPreviewSrcList({first, second});
    CHECK(image.openPreview(1) && image.viewer()->currentIndex() == 1);
    image.closePreview();
    image.setEnabled(false);
    CHECK(!image.openPreview());

    qInfo("Image, preview, lazy loading, transforms, downloads and reentrancy checks passed");
    return 0;
}
