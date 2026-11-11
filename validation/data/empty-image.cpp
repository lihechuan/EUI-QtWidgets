#include <QDir>
#include <QFile>
#include <QTest>
#include <QBuffer>
#include <QTimer>
#include <QPainter>
#include <QTcpServer>
#include <QTcpSocket>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

#include "EEmpty.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: empty_image_parity original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QImage image(150, 90, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    {
        QPainter painter(&image);
        painter.fillRect(QRect(0, 0, 150, 90), QColor(224, 128, 80, 200));
        painter.fillRect(QRect(7, 13, 80, 50), QColor("#5080e0"));
        painter.fillRect(QRect(110, 25, 40, 65), QColor(80, 180, 110, 140));
    }
    QByteArray png;
    QBuffer buffer(&png);
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer, "PNG");
    image.save(output.filePath("source.png"));
    QImage slowImage(64, 128, QImage::Format_ARGB32);
    slowImage.fill(QColor("#60b080"));
    QByteArray slowPng;
    QBuffer slowBuffer(&slowPng);
    slowBuffer.open(QIODevice::WriteOnly);
    slowImage.save(&slowBuffer, "PNG");
    QFile svg(output.filePath("source.svg"));
    if (!svg.open(QIODevice::WriteOnly))
        qFatal("Cannot create SVG fixture");
    svg.write("<svg xmlns='http://www.w3.org/2000/svg' width='120' height='80'><rect width='120' height='80' "
              "fill='#e08050'/><circle cx='60' cy='40' r='30' fill='#5080e0'/></svg>");
    svg.close();
    QTcpServer server;
    if (!server.listen(QHostAddress::LocalHost))
        qFatal("Cannot start local image server");
    QObject::connect(
        &server,
        &QTcpServer::newConnection,
        &server,
        [&]
        {
            while (server.hasPendingConnections())
            {
                auto *socket = server.nextPendingConnection();
                QObject::connect(socket, &QTcpSocket::disconnected, socket, &QObject::deleteLater);
                QObject::connect(
                    socket,
                    &QTcpSocket::readyRead,
                    socket,
                    [&, socket]
                    {
                        if (socket->property("responded").toBool())
                            return;
                        const auto bytes = socket->property("request").toByteArray() + socket->readAll();
                        socket->setProperty("request", bytes);
                        if (!bytes.contains("\r\n\r\n"))
                            return;
                        socket->setProperty("responded", true);
                        const bool delayed  = bytes.startsWith("GET /slow");
                        const bool error    = bytes.startsWith("GET /error");
                        const bool portrait = bytes.startsWith("GET /portrait");
                        if (bytes.startsWith("GET /redirect"))
                        {
                            socket->write("HTTP/1.1 302 Found\r\nLocation: /portrait.png\r\nContent-Length: "
                                          "0\r\nConnection: close\r\n\r\n");
                            socket->disconnectFromHost();
                            return;
                        }
                        const QByteArray body = error ? QByteArray() : delayed || portrait ? slowPng : png;
                        QTimer::singleShot(
                            delayed ? 160 : 0,
                            socket,
                            [socket, body, error]
                            {
                                socket->write(error ? "HTTP/1.1 404 Not Found\r\n" : "HTTP/1.1 200 OK\r\n");
                                socket->write("Content-Type: image/png\r\nContent-Length: " +
                                              QByteArray::number(body.size()) + "\r\nConnection: close\r\n\r\n" + body);
                                socket->disconnectFromHost();
                            });
                    });
            }
        });
    const QString base   = QString("http://127.0.0.1:%1/").arg(server.serverPort());
    const QString data   = "data:image/png;base64," + QString::fromLatin1(png.toBase64());
    const QString local  = QUrl::fromLocalFile(output.absoluteFilePath("source.png")).toString();
    const QString vector = QUrl::fromLocalFile(output.absoluteFilePath("source.svg")).toString();
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int size : {40, 61, 88})
            for (const QString &sourceCase : {QString("empty"),
                                              QString("invalid"),
                                              QString("local"),
                                              QString("data"),
                                              QString("svg"),
                                              QString("http"),
                                              QString("slow"),
                                              QString("error"),
                                              QString("qrc"),
                                              QString("portrait"),
                                              QString("data-escaped"),
                                              QString("redirect")})
            {
                const QString name   = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(size).arg(sourceCase);
                const QString source = sourceCase == "empty"     ? ""
                                       : sourceCase == "invalid" ? local + ".missing"
                                       : sourceCase == "local"   ? local
                                       : sourceCase == "data"    ? data
                                       : sourceCase == "svg"     ? vector
                                       : sourceCase == "qrc"     ? "qrc:/eui/mark.svg"
                                       : sourceCase == "data-escaped"
                                           ? "data:image/png," + QString::fromLatin1(png.toPercentEncoding())
                                           : base + sourceCase + ".png";
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15;import EUI 1.0;Rectangle{width:340;height:260;"
                            "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1);"
                            "EEmpty{objectName:'reference';x:40;y:30;width:240;imageSize:%2;description:'No data'}}")
                        .arg(dark ? "true" : "false")
                        .arg(size)
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(340, 260);
                view.show();
                auto *reference            = root->findChild<QQuickItem *>("reference");
                QQuickItem *referenceImage = nullptr;
                for (auto *item : reference->findChildren<QQuickItem *>())
                    if (item->property("sourceSize").isValid() && item->objectName() != "eIconGraphic")
                        referenceImage = item;
                if (!referenceImage)
                    qFatal("Cannot find reference Image");
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(340, 260);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                EUI::EEmpty widget(&owner);
                widget.setDescription("No data");
                widget.setImageSize(size);
                widget.setFixedWidth(240);
                widget.move(40, 30);
                owner.show();
                widget.resize(widget.sizeHint());
                reference->setProperty("image", QUrl(source));
                widget.setImage(source);
                const auto sample = [&](const QString &phase)
                {
                    auto capture = view.contentItem()->grabToImage();
                    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                    if (capture->image().isNull() && !ready.wait(1000))
                        qFatal("Reference capture timed out");
                    const int height = qRound(reference->height());
                    const QImage original =
                        capture->image().copy(40, 30, 240, height).convertToFormat(QImage::Format_ARGB32);
                    const QImage actual =
                        owner.grab(QRect(40, 30, 240, height)).toImage().convertToFormat(QImage::Format_ARGB32);
                    int different = 0;
                    int maximum   = 0;
                    for (int y = 0; y < height; ++y)
                        for (int x = 0; x < 240; ++x)
                        {
                            const QColor a  = original.pixelColor(x, y);
                            const QColor b  = actual.pixelColor(x, y);
                            const int delta = qMax(qAbs(a.red() - b.red()),
                                                   qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                            different += delta > 1;
                            maximum = qMax(maximum, delta);
                        }
                    const int expectedStatus = phase == "cleared"                                 ? 0
                                               : phase == "failed-after-clear"                    ? 3
                                               : phase == "recovered"                             ? 1
                                               : sourceCase == "empty"                            ? 0
                                               : phase == "loading"                               ? 2
                                               : sourceCase == "invalid" || sourceCase == "error" ? 3
                                                                                                  : 1;
                    auto *loader             = widget.findChild<EUI::EImage *>();
                    const bool statusMatches = referenceImage->property("status").toInt() == expectedStatus && loader &&
                                               loader->status() == expectedStatus;
                    const bool matched = !different && widget.height() == height && statusMatches;
                    samples.append(QJsonObject{{"case", name + '-' + phase},
                                               {"matched", matched},
                                               {"differentPixels", different},
                                               {"maxDelta", maximum},
                                               {"referenceImageStatus", referenceImage->property("status").toInt()},
                                               {"statusMatches", statusMatches}});
                    failures += !matched;
                    original.save(output.filePath(name + '-' + phase + "-reference.png"));
                    actual.save(output.filePath(name + '-' + phase + "-widgets.png"));
                };
                if (sourceCase == "slow")
                {
                    QTest::qWait(30);
                    sample("loading");
                    reference->setProperty("image", QUrl(data));
                    widget.setImage(data);
                    QTest::qWait(220);
                    sample("replaced");
                }
                else
                {
                    for (int wait = 0; wait < 100 && referenceImage->property("status").toInt() == 2; ++wait)
                        QTest::qWait(10);
                    QTest::qWait(30);
                    sample("settled");
                }
                if (sourceCase == "local")
                {
                    reference->setProperty("image", QUrl());
                    widget.setImage("");
                    QTest::qWait(30);
                    sample("cleared");
                    reference->setProperty("image", QUrl(base + "error.png"));
                    widget.setImage(base + "error.png");
                    for (int wait = 0; wait < 100 && referenceImage->property("status").toInt() == 2; ++wait)
                        QTest::qWait(10);
                    QTest::qWait(30);
                    sample("failed-after-clear");
                    reference->setProperty("image", QUrl(data));
                    widget.setImage(data);
                    QTest::qWait(30);
                    sample("recovered");
                }
                if (sourceCase == "slow")
                {
                    QPointer<EUI::EEmpty> pending = new EUI::EEmpty;
                    pending->setAttribute(Qt::WA_DontShowOnScreen);
                    pending->setImage(base + "slow-destroy-" + name + ".png");
                    QPointer<EUI::EImage> loader = pending->findChild<EUI::EImage *>();
                    const bool loading           = loader && loader->status() == EUI::EImage::Loading;
                    delete pending.data();
                    QTest::qWait(180);
                    const bool matched = loading && !pending && !loader;
                    samples.append(QJsonObject{{"case", name + "-destroyed"}, {"matched", matched}});
                    failures += !matched;
                }
                view.hide();
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Empty images: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
