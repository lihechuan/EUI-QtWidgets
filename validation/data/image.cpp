#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QTcpServer>
#include <QTcpSocket>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QVariantAnimation>
#include <QQuickItemGrabResult>

#include "EImage.h"
#include "ELoading.h"
#include "style/ETheme.h"

class ImageSlot : public QWidget
{
protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor(96, 176, 128, 140));
    }
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: image_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QImage sourceImage(150, 90, QImage::Format_ARGB32_Premultiplied);
    sourceImage.fill(QColor(224, 128, 80, 200));
    {
        QPainter painter(&sourceImage);
        painter.fillRect(QRect(7, 13, 80, 50), QColor("#5080e0"));
        painter.fillRect(QRect(110, 25, 40, 65), QColor(80, 180, 110, 140));
    }
    const QString imageKind = qEnvironmentVariable("EUI_IMAGE_KIND");
    if (imageKind == "small")
        sourceImage = sourceImage.scaled(7, 3);
    else if (imageKind == "portrait")
        sourceImage = sourceImage.scaled(64, 128);
    sourceImage.save(output.filePath("source.png"));
    QString source = QUrl::fromLocalFile(output.absoluteFilePath("source.png")).toString();
    if (imageKind == "svg")
    {
        QFile svg(output.filePath("source.svg"));
        if (!svg.open(QIODevice::WriteOnly))
            qFatal("Cannot create SVG fixture");
        svg.write("<svg xmlns='http://www.w3.org/2000/svg' width='120' height='80'><rect width='120' height='80' "
                  "fill='#e08050'/><circle cx='60' cy='40' r='30' fill='#5080e0'/></svg>");
        svg.close();
        source = QUrl::fromLocalFile(svg.fileName()).toString();
    }
    QFile imageFile(output.filePath("source.png"));
    if (!imageFile.open(QIODevice::ReadOnly))
        qFatal("Cannot open fixture");
    const QByteArray png = imageFile.readAll();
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
                    [socket, png]
                    {
                        socket->readAll();
                        if (socket->property("responded").toBool())
                            return;
                        socket->setProperty("responded", true);
                        QTimer::singleShot(
                            3000,
                            socket,
                            [socket, png]
                            {
                                socket->write("HTTP/1.1 200 OK\r\nContent-Type: image/png\r\nContent-Length: " +
                                              QByteArray::number(png.size()) + "\r\nConnection: close\r\n\r\n" + png);
                                socket->disconnectFromHost();
                            });
                    });
            }
        });
    const bool contentGuards = qEnvironmentVariableIsSet("EUI_IMAGE_CONTENT_GUARDS");
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QSize &size : {QSize(200, 160), QSize(121, 91), QSize(61, 51)})
            for (bool enabled : {true, false})
                for (int fill = 0; fill <= 6; ++fill)
                    for (const QString &kind : {QString("loaded"),
                                                QString("empty"),
                                                QString("error"),
                                                QString("placeholder"),
                                                QString("custom-error"),
                                                QString("loading"),
                                                QString("loading-placeholder")})
                    {
                        if (contentGuards)
                            continue;
                        if (kind != "loaded" && (fill != 0 || !imageKind.isEmpty()))
                            continue;
                        const QString name = QString("%1-%2x%3-%4-%5-%6")
                                                 .arg(dark ? "dark" : "light")
                                                 .arg(size.width())
                                                 .arg(size.height())
                                                 .arg(enabled)
                                                 .arg(fill)
                                                 .arg(kind);
                        if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                            continue;
                        EUI::ETheme::instance()->setDark(dark);
                        QQuickView view;
                        view.setFlag(Qt::Tool);
                        view.setFlag(Qt::WindowDoesNotAcceptFocus);
                        view.setOpacity(0);
                        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                        QQmlComponent component(view.engine());
                        const QString delegate = (kind == "placeholder" || kind == "loading-placeholder")
                                                     ? "placeholderDelegate:Component{Rectangle{color:'#8c60b080'}}"
                                                 : kind == "custom-error"
                                                     ? "errorDelegate:Component{Rectangle{color:'#8c60b080'}}"
                                                     : "";
                        component.setData(
                            QString("import QtQuick 2.15;import EUI 1.0;Rectangle{width:320;height:240;"
                                    "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1);"
                                    "EImage{objectName:'reference';x:40;y:30;width:%2;height:%3;fillMode:%4;"
                                    "enabled:%5;errorText:'Failed to load';%6}}")
                                .arg(dark ? "true" : "false")
                                .arg(size.width())
                                .arg(size.height())
                                .arg(fill)
                                .arg(enabled ? "true" : "false", delegate)
                                .toUtf8(),
                            QUrl());
                        auto *root = component.create();
                        if (!root)
                            qFatal("%s", qPrintable(component.errorString()));
                        view.setContent(QUrl(), &component, root);
                        view.resize(320, 240);
                        view.show();
                        auto *reference = root->findChild<QQuickItem *>("reference");
                        QWidget owner;
                        owner.setAttribute(Qt::WA_DontShowOnScreen);
                        owner.resize(320, 240);
                        owner.setAutoFillBackground(true);
                        auto palette = owner.palette();
                        palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                        owner.setPalette(palette);
                        EUI::EImage widget(&owner);
                        widget.setGeometry(QRect(QPoint(40, 30), size));
                        widget.setEnabled(enabled);
                        widget.setFillMode(fill);
                        const QString errorText = qEnvironmentVariable("EUI_IMAGE_ERROR_TEXT", "Failed to load");
                        reference->setProperty("errorText", errorText);
                        widget.setErrorText(errorText);
                        if (qEnvironmentVariableIsSet("EUI_IMAGE_CUSTOM_FONT"))
                        {
                            auto font = widget.font();
                            font.setPixelSize(18);
                            font.setBold(true);
                            font.setItalic(true);
                            reference->setProperty("font", font);
                            widget.setFont(font);
                        }
                        if (kind == "placeholder" || kind == "loading-placeholder")
                            widget.setPlaceholderWidget(new ImageSlot);
                        if (kind == "custom-error")
                            widget.setErrorWidget(new ImageSlot);
                        QSignalSpy loaded(&widget, &EUI::EImage::loaded);
                        QSignalSpy error(&widget, &EUI::EImage::loadError);
                        QSignalSpy originalLoaded(reference, SIGNAL(loaded()));
                        QSignalSpy originalError(reference, SIGNAL(loadError()));
                        const int expected = kind.startsWith("loading")                  ? EUI::EImage::Loading
                                             : kind == "loaded"                          ? EUI::EImage::Ready
                                             : kind == "error" || kind == "custom-error" ? EUI::EImage::Error
                                                                                         : EUI::EImage::Null;
                        if (expected != EUI::EImage::Null)
                        {
                            const QString url =
                                expected == EUI::EImage::Loading
                                    ? QString("http://127.0.0.1:%1/%2.png").arg(server.serverPort()).arg(name)
                                    : source + (expected == EUI::EImage::Error ? ".missing" : "#" + name);
                            reference->setProperty("source", QUrl(url));
                            widget.setSource(url);
                        }
                        const int referenceImmediateStatus = reference->property("status").toInt();
                        const int nativeImmediateStatus    = widget.status();
                        owner.show();
                        for (int wait = 0; wait < 100 && (reference->property("status").toInt() != expected ||
                                                          widget.status() != expected);
                             ++wait)
                            QTest::qWait(10);
                        bool cacheMatched = true;
                        if (kind == "loaded" && qEnvironmentVariableIsSet("EUI_IMAGE_CACHE"))
                        {
                            const QString cachedSource = widget.source();
                            reference->setProperty("source", QUrl());
                            widget.setSource("");
                            reference->setProperty("source", QUrl(cachedSource));
                            widget.setSource(cachedSource);
                            const int cachedReference = reference->property("status").toInt();
                            cacheMatched              = cachedReference == widget.status();
                            qInfo("Cached image immediate status: reference=%d widgets=%d",
                                  cachedReference,
                                  widget.status());
                            for (int wait = 0; wait < 100 && (reference->property("status").toInt() != expected ||
                                                              widget.status() != expected);
                                 ++wait)
                                QTest::qWait(10);
                        }
                        bool referenceSpinner = false;
                        bool nativeSpinner    = false;
                        if (expected == EUI::EImage::Loading)
                        {
                            const int elapsed = qEnvironmentVariableIntValue("EUI_IMAGE_LOADING_TIME");
                            auto *content     = reference->property("contentItem").value<QQuickItem *>();
                            for (auto *item : content->childItems())
                                if (item->property("animPhase").isValid())
                                {
                                    referenceSpinner = item->isVisible();
                                    for (auto *child : item->findChildren<QObject *>())
                                    {
                                        if (child->inherits("QQuickNumberAnimation"))
                                            child->setProperty("running", false);
                                        if (child->property("cycleOffsetDeg").isValid())
                                        {
                                            child->setProperty("angle", qRound(elapsed * 360. / 1000));
                                            child->setProperty(
                                                "animPhase",
                                                QEasingCurve(QEasingCurve::OutQuad).valueForProgress(elapsed / 1000.));
                                            child->setProperty("cycleOffsetDeg", 0);
                                        }
                                    }
                                }
                            for (auto *loading :
                                 widget.findChildren<EUI::ELoading *>(QString(), Qt::FindDirectChildrenOnly))
                            {
                                nativeSpinner = loading->isVisibleTo(&widget);
                                for (const QString &animationName :
                                     {QString("loadingRotation"), QString("loadingSweep")})
                                    if (auto *animation = loading->findChild<QVariantAnimation *>(animationName))
                                    {
                                        animation->pause();
                                        animation->setCurrentTime(elapsed);
                                    }
                            }
                            QTest::qWait(30);
                        }
                        QTest::qWait(40);
                        auto capture = view.contentItem()->grabToImage();
                        if (!capture)
                            qFatal("Reference capture failed");
                        QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                        if (capture->image().isNull() && !ready.wait(1000))
                            qFatal("Reference capture timed out");
                        const QImage original =
                            capture->image().copy(QRect(QPoint(40, 30), size)).convertToFormat(QImage::Format_ARGB32);
                        const QImage actual =
                            owner.grab(QRect(QPoint(40, 30), size)).toImage().convertToFormat(QImage::Format_ARGB32);
                        int different    = 0;
                        int maximumDelta = 0;
                        for (int y = 0; y < size.height(); ++y)
                            for (int x = 0; x < size.width(); ++x)
                            {
                                const QColor a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                                const int delta = qMax(qAbs(a.red() - b.red()),
                                                       qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                                different += delta > 1;
                                maximumDelta = qMax(maximumDelta, delta);
                            }
                        const bool timingMatched = !qEnvironmentVariableIsSet("EUI_IMAGE_REQUIRE_ASYNC") ||
                                                   kind != "loaded" ||
                                                   (referenceImmediateStatus == EUI::EImage::Loading &&
                                                    nativeImmediateStatus == EUI::EImage::Loading);
                        const bool spinnerMatched =
                            expected != EUI::EImage::Loading ||
                            (referenceSpinner == (kind == "loading") && nativeSpinner == (kind == "loading"));
                        const bool matched = timingMatched && cacheMatched && spinnerMatched && !different &&
                                             reference->property("status").toInt() == expected &&
                                             widget.status() == expected && originalLoaded.count() == loaded.count() &&
                                             originalError.count() == error.count() &&
                                             widget.sizeHint() == QSize(200, 160);
                        failures += !matched;
                        samples.append(QJsonObject{{"case", name},
                                                   {"matched", matched},
                                                   {"differentPixels", different},
                                                   {"maxDelta", maximumDelta},
                                                   {"referenceStatus", reference->property("status").toInt()},
                                                   {"widgetsStatus", widget.status()},
                                                   {"referenceImmediateStatus", referenceImmediateStatus},
                                                   {"referenceSpinner", referenceSpinner},
                                                   {"widgetsSpinner", nativeSpinner},
                                                   {"widgetsImmediateStatus", nativeImmediateStatus},
                                                   {"referenceLoaded", originalLoaded.count()},
                                                   {"widgetsLoaded", loaded.count()},
                                                   {"referenceErrors", originalError.count()},
                                                   {"widgetsErrors", error.count()}});
                        original.save(output.filePath(name + "-reference.png"));
                        actual.save(output.filePath(name + "-widgets.png"));
                        view.hide();
                    }
    if (contentGuards)
    {
        const auto check = [&](const QString &name, bool matched)
        {
            samples.append(QJsonObject{{"case", name}, {"matched", matched}});
            failures += !matched;
            qInfo("Image contents %s: %s", qPrintable(name), matched ? "pass" : "FAIL");
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        EUI::EImage widget(&owner);
        auto *first = new ImageSlot;
        widget.setPlaceholderWidget(first);
        auto *nested = new ImageSlot;
        QObject::connect(first, &QObject::destroyed, &widget, [&] { widget.setPlaceholderWidget(nested); });
        QPointer<QWidget> candidate(new ImageSlot);
        widget.setPlaceholderWidget(candidate);
        check("placeholder-reentrant-replacement", !candidate && nested->isVisibleTo(&widget));
        if (!failures)
        {
            auto *grandchild = new ImageSlot;
            grandchild->setParent(nested);
            widget.setPlaceholderWidget(grandchild);
            check("nested-content-is-preserved", grandchild->isVisibleTo(&widget));
            widget.setErrorWidget(grandchild);
            check("content-alias-is-rejected", grandchild->isVisibleTo(&widget));
            widget.setPlaceholderWidget(&widget);
            widget.setErrorWidget(&owner);
            check("self-and-ancestor-are-rejected", widget.parentWidget() == &owner && !owner.parentWidget());
            delete grandchild;
            QTest::qWait(1);
            widget.setErrorText("Error");
            auto *replacement = new ImageSlot;
            widget.setPlaceholderWidget(replacement);
            check("content-can-be-restored-after-destruction", replacement->isVisibleTo(&widget));
            QPointer<QWidget> removed(replacement);
            widget.setPlaceholderWidget(nullptr);
            check("clear-destroys-old-content", !removed);
            first = new ImageSlot;
            widget.setErrorWidget(first);
            auto *errorReplacement = new ImageSlot;
            QObject::connect(first, &QObject::destroyed, &widget, [&] { widget.setErrorWidget(errorReplacement); });
            QPointer<QWidget> replacedError(new ImageSlot);
            widget.setErrorWidget(replacedError);
            widget.setSource(source + ".missing");
            for (int wait = 0; wait < 100 && widget.status() == EUI::EImage::Loading; ++wait)
                QTest::qWait(10);
            check("error-reentrant-replacement", !replacedError && errorReplacement->isVisibleTo(&widget));
            auto *doomed = new EUI::EImage(&owner);
            QPointer<EUI::EImage> doomedGuard(doomed);
            first = new ImageSlot;
            doomed->setPlaceholderWidget(first);
            QObject::connect(first, &QObject::destroyed, &owner, [&] { delete doomedGuard.data(); });
            QPointer<QWidget> doomedContent(new ImageSlot);
            doomed->setPlaceholderWidget(doomedContent);
            check("owner-destroyed-during-replacement", !doomedGuard && !doomedContent);
        }
    }
    if (samples.isEmpty())
        qFatal("No validation cases matched");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Image: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
