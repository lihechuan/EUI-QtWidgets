#include <QFile>
#include <QTest>
#include <QTcpServer>
#include <QTcpSocket>
#include <QApplication>
#include <QTemporaryDir>

#include "EUpload.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QTemporaryDir directory;
    QStringList paths;
    for (const auto &name : {"first.txt", "second file.txt", "third.txt"})
    {
        QFile file(directory.filePath(name));
        if (!file.open(QIODevice::WriteOnly) || file.write("sample") != 6)
            return 1;
        paths.append(file.fileName());
    }

    EUI::EUpload cancelled;
    for (const auto &suffix : {"?version=2", "#copy"})
    {
        if (cancelled.addFiles({QUrl::fromLocalFile(paths.first()).toString() + suffix}) ||
            cancelled.addDirectories({QUrl::fromLocalFile(directory.path()).toString() + suffix}))
            return 13;
    }
    int requests = 0;
    cancelled.setHttpRequest(
        [&](const EUI::EUploadRequest &)
        {
            ++requests;
            return std::function<void()>();
        });
    QObject::connect(&cancelled,
                     &EUI::EUpload::fileChanged,
                     &cancelled,
                     [&](const QVariantMap &file, const QVariantList &)
                     {
                         if (file.value("status") == "uploading")
                             cancelled.abort();
                     });
    if (!cancelled.addFiles({paths.first()}))
        return 2;
    cancelled.submit();
    const bool sentAfterCancellation =
        requests || cancelled.busy() || cancelled.fileList().first().toMap().value("status") != "ready";

    EUI::EUpload upload;
    QStringList checked;
    QList<EUI::EUploadRequest> sent;
    upload.setAutoUpload(true);
    upload.setBeforeUpload(
        [&](const QVariantMap &file)
        {
            const auto name = file.value("name").toString();
            checked.append(name);
            return name != "first.txt";
        });
    upload.setHttpRequest(
        [&](const EUI::EUploadRequest &request)
        {
            sent.append(request);
            return std::function<void()>();
        });
    if (!upload.addFiles(paths.mid(0, 2)))
        return 3;
    if (!QTest::qWaitFor([&] { return !sent.isEmpty(); }) || sent.size() != 1 ||
        sent.first().file.value("name") != "second file.txt" || !upload.addFiles({paths.last()}))
        return 4;
    const auto complete = sent.first().onSuccess;
    complete("ok");
    if (!QTest::qWaitFor([&] { return sent.size() > 1 || checked.size() > 2; }))
        return 5;
    qInfo() << "Request after cancellation:" << sentAfterCancellation << "Checked:" << checked;
    if (sentAfterCancellation || sent.size() != 2 || checked.size() != 3 ||
        sent.last().file.value("name") != "third.txt")
        return 6;
    sent.last().onError("retry");
    if (!QTest::qWaitFor([&] { return !upload.busy(); }) ||
        upload.fileList().at(0).toMap().value("status") != "ready" ||
        upload.fileList().at(1).toMap().value("status") != "success" ||
        upload.fileList().at(2).toMap().value("status") != "error" || upload.lastError() != "retry")
        return 7;
    if (!upload.upload(2) || sent.size() != 3)
        return 8;
    sent.last().onSuccess("recovered");
    if (!QTest::qWaitFor([&] { return !upload.busy(); }) || !upload.lastError().isEmpty() || checked.size() != 4 ||
        upload.fileList().last().toMap().value("response").toByteArray() != "recovered")
        return 9;

    EUI::EUpload appended;
    int calls = 0;
    appended.setAutoUpload(true);
    appended.setHttpRequest(
        [&](const EUI::EUploadRequest &request) -> std::function<void()>
        {
            if (++calls == 1)
                return [&] { appended.addFiles({paths.last()}); };
            request.onSuccess("saved");
            return {};
        });
    if (!appended.addFiles({paths.first()}) || !appended.abortFile(0))
        return 14;
    const bool continued = QTest::qWaitFor([&] { return calls == 2 && !appended.busy(); }, 1500) &&
                           appended.fileList().last().toMap().value("status") == "success";

    EUI::EUpload shifted;
    shifted.setFileList({QVariantMap{{"url", QUrl::fromLocalFile(paths.first())}},
                         QVariantMap{{"url", QUrl::fromLocalFile(paths.last())}, {"status", "success"}}});
    shifted.setHttpRequest([&](const EUI::EUploadRequest &) { return [&] { shifted.removeFile(0); }; });
    if (!shifted.submit() || !shifted.abortFile(0))
        return 15;
    const bool preserved =
        shifted.fileList().size() == 1 && shifted.fileList().first().toMap().value("status") == "success";

    EUI::EUpload cleaned;
    cleaned.setHttpRequest(
        [](const EUI::EUploadRequest &request)
        {
            request.onSuccess("saved");
            return std::function<void()>();
        });
    QObject::connect(&cleaned, &EUI::EUpload::succeeded, &cleaned, [&] { cleaned.clearFiles({"success"}); });
    if (!cleaned.addFiles(paths) || !cleaned.submit())
        return 16;
    const bool completed = QTest::qWaitFor([&] { return !cleaned.busy() && cleaned.fileList().isEmpty(); }, 1500);
    int staleFiles       = 0;
    EUI::EUpload deselected;
    QObject::connect(&deselected, &EUI::EUpload::selected, &deselected, [&] { deselected.clearFiles(); });
    QObject::connect(&deselected, &EUI::EUpload::fileChanged, &deselected, [&] { ++staleFiles; });
    if (!deselected.addFiles(paths) || !deselected.fileList().isEmpty())
        return 17;

    int staleProgress = 0;
    EUI::EUpload interrupted;
    interrupted.setHttpRequest(
        [](const EUI::EUploadRequest &request)
        {
            request.onProgress(50);
            return std::function<void()>();
        });
    QObject::connect(&interrupted, &EUI::EUpload::uploadProgress, &interrupted, [&] { ++staleProgress; });
    QObject::connect(&interrupted,
                     &EUI::EUpload::fileChanged,
                     &interrupted,
                     [&](const QVariantMap &file)
                     {
                         if (file.value("percentage").toInt() == 50)
                             interrupted.abort();
                     });
    if (!interrupted.addFiles({paths.first()}) || !interrupted.submit() ||
        !QTest::qWaitFor([&] { return !interrupted.busy(); }))
        return 18;
    qInfo() << "Appended during abort:" << continued << "Preserved after removal:" << preserved
            << "Continued after cleanup:" << completed << "Stale file and progress signals:" << staleFiles
            << staleProgress;
    if (!continued || !preserved || !completed || staleFiles || staleProgress)
        return 19;

    QTcpServer server;
    if (!server.listen(QHostAddress::LocalHost))
        return 10;
    const auto acceptUpload = [&server]
    {
        auto *socket       = server.nextPendingConnection();
        const auto respond = [socket, request = QByteArray()]() mutable
        {
            request += socket->readAll();
            // Qt 5 can deliver the headers separately from the final multipart boundary.
            if (!request.endsWith("--\r\n"))
                return;
            if (!request.contains("\r\n\r\nsample\r\n"))
                qFatal("Missing uploaded file contents");
            socket->write("HTTP/1.1 201 Created\r\nContent-Length: 2\r\nConnection: close\r\n\r\nok");
            socket->disconnectFromHost();
        };
        QObject::connect(socket, &QTcpSocket::readyRead, socket, respond);
    };
    QObject::connect(&server, &QTcpServer::newConnection, &server, acceptUpload);

    EUI::EUpload native;
    bool released = false;
    native.setAction(QUrl(QStringLiteral("http://127.0.0.1:%1/upload").arg(server.serverPort())));
    QObject::connect(&native,
                     &EUI::EUpload::succeeded,
                     &native,
                     [&](const QString &path, const QByteArray &response)
                     { released = path == paths.first() && response == "ok" && QFile::remove(path); });
    if (!native.addFiles({paths.first()}) || !native.submit() || !QTest::qWaitFor([&] { return !native.busy(); }))
        return 11;
    if (!released)
        return 12;
    return 0;
}
