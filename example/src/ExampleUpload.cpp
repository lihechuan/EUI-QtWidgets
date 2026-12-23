#include <QTimer>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"
#include "../../source/style/EControlStyle.h"

using namespace EUI;

QList<ExampleCase> uploadExamples(const QString &name, bool chinese, QWidget *parent)
{
    if (name != "EUpload")
        return {};
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    QList<ExampleCase> cases;
    {
        auto *preview = new EContainer(parent);
        preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
        preview->contentLayout()->setAlignment(Qt::AlignTop);
        preview->setSpacing(12);
        preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                   : QLocale(QLocale::English, QLocale::UnitedStates));
        const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
        auto *endpoint = new EInput(preview);
        endpoint->setObjectName("galleryUploadEndpoint");
        endpoint->setClearable(true);
        endpoint->setPlaceholderText(text("UploadEndpointEGHttpsExampleComUpload"));
        preview->addWidget(endpoint);
        auto *upload = new EUpload(preview);
        upload->setObjectName("webFormUpload");
        upload->setLimit(3);
        upload->setDrag(true);
        upload->setAutoUpload(false);
        upload->setMaxFileSize(5 * 1024 * 1024);
        upload->setAccept(".txt,.json,.png,.jpg");
        auto *tip = new EText(text("SelectFilesAndSetTheActionUpload"), upload);
        tip->setWordWrap(true);
        tip->setColor(EControlStyle::tokens().textSecondary);
        upload->setTipWidget(tip);
        preview->addWidget(upload);
        auto *tools  = new ESpace(preview);
        auto *send   = new EButton(text("UploadQueue"), tools);
        auto *cancel = new ETextButton(text("CancelUpload"), tools);
        tools->setSize(12);
        tools->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        send->setStyleType(EStyle::Primary);
        send->setObjectName("galleryQueueSubmit");
        cancel->setObjectName("galleryQueueCancel");
        tools->addWidget(send);
        tools->addWidget(cancel);
        preview->addWidget(tools);
        const auto sync = [endpoint, upload, send, cancel, tip]
        {
            const bool configured = !endpoint->text().trimmed().isEmpty();
            tip->setVisible(!configured);
            send->setEnabled(configured && !upload->busy() && !upload->fileList().isEmpty());
            cancel->setEnabled(upload->busy());
        };
        QObject::connect(endpoint, &EInput::textChanged, upload,
                         [upload, sync](const QString &url)
                         {
                             upload->setAction(QUrl(url.trimmed()));
                             sync();
                         });
        QObject::connect(upload, &EUpload::fileListChanged, tools, sync);
        QObject::connect(upload, &EUpload::busyChanged, tools, sync);
        QObject::connect(send, &EButton::clicked, upload, &EUpload::submit);
        QObject::connect(cancel, &EButton::clicked, upload, &EUpload::abort);
        QObject::connect(ETheme::instance(), &ETheme::changed, tip,
                         [tip] { tip->setColor(EControlStyle::tokens().textSecondary); });
        sync();
        cases.append(
            {tr("BasicUsage"),
             QString::fromUtf8(R"CPP(#include <EUI.h>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                       : QLocale(QLocale::English, QLocale::UnitedStates));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *endpoint = new EInput(preview);
endpoint->setObjectName("galleryUploadEndpoint");
endpoint->setClearable(true);
endpoint->setPlaceholderText(text("UploadEndpointEGHttpsExampleComUpload"));
preview->addWidget(endpoint);
auto *upload = new EUpload(preview);
upload->setObjectName("webFormUpload");
upload->setLimit(3);
upload->setDrag(true);
upload->setAutoUpload(false);
upload->setMaxFileSize(5 * 1024 * 1024);
upload->setAccept(".txt,.json,.png,.jpg");
auto *tip = new EText(text("SelectFilesAndSetTheActionUpload"), upload);
tip->setWordWrap(true);
tip->setColor(EControlStyle::tokens().textSecondary);
upload->setTipWidget(tip);
preview->addWidget(upload);
auto *tools  = new ESpace(preview);
auto *send   = new EButton(text("UploadQueue"), tools);
auto *cancel = new ETextButton(text("CancelUpload"), tools);
tools->setSize(12);
tools->setAlignment(Qt::AlignLeft | Qt::AlignTop);
send->setStyleType(EStyle::Primary);
send->setObjectName("galleryQueueSubmit");
cancel->setObjectName("galleryQueueCancel");
tools->addWidget(send);
tools->addWidget(cancel);
preview->addWidget(tools);
const auto sync = [endpoint, upload, send, cancel, tip]
{
const bool configured = !endpoint->text().trimmed().isEmpty();
tip->setVisible(!configured);
send->setEnabled(configured && !upload->busy() && !upload->fileList().isEmpty());
cancel->setEnabled(upload->busy());
};
QObject::connect(endpoint, &EInput::textChanged, upload,
             [upload, sync](const QString &url)
             {
                 upload->setAction(QUrl(url.trimmed()));
                 sync();
             });
QObject::connect(upload, &EUpload::fileListChanged, tools, sync);
QObject::connect(upload, &EUpload::busyChanged, tools, sync);
QObject::connect(send, &EButton::clicked, upload, &EUpload::submit);
QObject::connect(cancel, &EButton::clicked, upload, &EUpload::abort);
QObject::connect(ETheme::instance(), &ETheme::changed, tip,
             [tip] { tip->setColor(EControlStyle::tokens().textSecondary); });
sync();
)CPP")
                 .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
        preview->contentLayout()->setAlignment(Qt::AlignTop);
        preview->setSpacing(12);
        preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                   : QLocale(QLocale::English, QLocale::UnitedStates));
        const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
        auto *upload = new EUpload(preview);
        upload->setObjectName("webUploadDirectory");
        upload->setMaximumWidth(520);
        upload->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        upload->setDirectory(true);
        upload->setDataProvider(
            [](const QVariantMap &file, auto resolve)
            {
                resolve({{"relativePath", file.value("relativePath")}}, QString());
            });
        upload->setHttpRequest(
            [upload](const EUploadRequest &request)
            {
                QTimer::singleShot(0, upload,
                                   [request] { request.onSuccess("Received: " + request.data.value("relativePath").toByteArray()); });
                return std::function<void()>();
            });
        auto *trigger = new EButton(text("ChooseAFolder"), upload);
        trigger->setIconSource(int(EIcons::IconType::FOLDER));
        trigger->setMinimumHeight(trigger->sizeHint().height());
        trigger->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        upload->setTriggerWidget(trigger);
        auto *tip = new EText(text("ReadableFilesAreCollectedRecursivelyWithRelativePathSymbolic"), upload);
        tip->setWordWrap(true);
        tip->setMinimumHeight(tip->heightForWidth(520));
        upload->setTipWidget(tip);
        preview->addWidget(upload);
        auto *send = new EButton(text("SubmitDirectoryFiles"), preview);
        preview->contentLayout()->addWidget(send, 0, Qt::AlignLeft);
        QObject::connect(trigger, &EButton::clicked, upload, &EUpload::open);
        QObject::connect(send, &EButton::clicked, upload, &EUpload::submit);
        QObject::connect(upload, &EUpload::busyChanged, send, &QWidget::setDisabled);
        cases.append(
            {tr("DirectorySelectionAndRequestData"),
             QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                       : QLocale(QLocale::English, QLocale::UnitedStates));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *upload = new EUpload(preview);
upload->setObjectName("webUploadDirectory");
upload->setMaximumWidth(520);
upload->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
upload->setDirectory(true);
upload->setDataProvider(
[](const QVariantMap &file, auto resolve)
{
    resolve({{"relativePath", file.value("relativePath")}}, QString());
});
upload->setHttpRequest(
[upload](const EUploadRequest &request)
{
    QTimer::singleShot(0, upload,
                       [request] { request.onSuccess("Received: " + request.data.value("relativePath").toByteArray()); });
    return std::function<void()>();
});
auto *trigger = new EButton(text("ChooseAFolder"), upload);
trigger->setIconSource(int(EIcons::IconType::FOLDER));
trigger->setMinimumHeight(trigger->sizeHint().height());
trigger->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
upload->setTriggerWidget(trigger);
auto *tip = new EText(text("ReadableFilesAreCollectedRecursivelyWithRelativePathSymbolic"), upload);
tip->setWordWrap(true);
tip->setMinimumHeight(tip->heightForWidth(520));
upload->setTipWidget(tip);
preview->addWidget(upload);
auto *send = new EButton(text("SubmitDirectoryFiles"), preview);
preview->contentLayout()->addWidget(send, 0, Qt::AlignLeft);
QObject::connect(trigger, &EButton::clicked, upload, &EUpload::open);
QObject::connect(send, &EButton::clicked, upload, &EUpload::submit);
QObject::connect(upload, &EUpload::busyChanged, send, &QWidget::setDisabled);
)CPP")
                 .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
        preview->contentLayout()->setAlignment(Qt::AlignTop);
        preview->setSpacing(12);
        preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
        const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
        auto *upload = new EUpload(preview);
        upload->setLimit(6);
        upload->setAccept("image/*");
        upload->setMaximumWidth(520);
        upload->setHttpRequest(
            [upload](const EUploadRequest &request)
            {
                auto *timer = new QTimer(upload);
                timer->setSingleShot(true);
                QObject::connect(timer, &QTimer::timeout, upload, [request, timer]
                {
                    timer->deleteLater();
                    request.onProgress(100);
                    request.onSuccess("Demo upload completed");
                });
                timer->start(0);
                return std::function<void()>([timer]
                {
                    timer->stop();
                    timer->deleteLater();
                });
            });
        upload->setListType("picture-card");
        upload->setFileList({QVariantMap{{"url", "qrc:/example/images/gallery/lake.jpg"}, {"name", "lake.jpg"}},
                             QVariantMap{{"url", "qrc:/example/images/gallery/tree.jpg"}, {"name", "tree.jpg"}},
                             QVariantMap{{"url", "qrc:/example/images/gallery/ocean.jpg"}, {"name", "ocean.jpg"}}});
        auto *tools = new ESpace(upload);
        tools->setSize(8);
        tools->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        auto *start = new EButton(text("UploadAll"), tools);
        auto *cancel = new EButton(text("Cancel"), tools);
        auto *clear = new EButton(text("ClearCompleted"), tools);
        start->setObjectName("galleryUploadAll");
        clear->setObjectName("galleryUploadClear");
        tools->addWidget(start);
        tools->addWidget(cancel);
        tools->addWidget(clear);
        upload->setContentWidget(tools);
        auto *tip = new EText(text("PreviewRemoveAndRetryFilesThisDemoSimulates"), upload);
        tip->setWordWrap(true);
        tip->setMinimumHeight(tip->heightForWidth(upload->maximumWidth()));
        upload->setTipWidget(tip);
        preview->addWidget(upload);
        auto *status = new EText(text("ClickAThumbnailToInspectTheFile"), preview);
        status->setObjectName("galleryUploadPreview");
        preview->addWidget(status);
        QObject::connect(start, &EButton::clicked, upload, &EUpload::submit);
        QObject::connect(cancel, &EButton::clicked, upload, &EUpload::abort);
        QObject::connect(upload, &EUpload::busyChanged, start, &QWidget::setDisabled);
        QObject::connect(clear, &EButton::clicked, upload, [upload] { upload->clearFiles({"success"}); });
        QObject::connect(upload,
                         &EUpload::previewed,
                         status,
                         [status, text](const QVariantMap &file) { status->setText(text("Preview") + file.value("name").toString()); });
        cases.append(
            {tr("PhotoWallSlotsAndManualQueue"),
             QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *upload = new EUpload(preview);
upload->setLimit(6);
upload->setAccept("image/*");
upload->setMaximumWidth(520);
upload->setHttpRequest(
[upload](const EUploadRequest &request)
{
    auto *timer = new QTimer(upload);
    timer->setSingleShot(true);
    QObject::connect(timer, &QTimer::timeout, upload, [request, timer]
    {
        timer->deleteLater();
        request.onProgress(100);
        request.onSuccess("Demo upload completed");
    });
    timer->start(0);
    return std::function<void()>([timer]
    {
        timer->stop();
        timer->deleteLater();
    });
});
upload->setListType("picture-card");
upload->setFileList({QVariantMap{{"url", "qrc:/example/images/gallery/lake.jpg"}, {"name", "lake.jpg"}},
                 QVariantMap{{"url", "qrc:/example/images/gallery/tree.jpg"}, {"name", "tree.jpg"}},
                 QVariantMap{{"url", "qrc:/example/images/gallery/ocean.jpg"}, {"name", "ocean.jpg"}}});
auto *tools = new ESpace(upload);
tools->setSize(8);
tools->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *start = new EButton(text("UploadAll"), tools);
auto *cancel = new EButton(text("Cancel"), tools);
auto *clear = new EButton(text("ClearCompleted"), tools);
start->setObjectName("galleryUploadAll");
clear->setObjectName("galleryUploadClear");
tools->addWidget(start);
tools->addWidget(cancel);
tools->addWidget(clear);
upload->setContentWidget(tools);
auto *tip = new EText(text("PreviewRemoveAndRetryFilesThisDemoSimulates"), upload);
tip->setWordWrap(true);
tip->setMinimumHeight(tip->heightForWidth(upload->maximumWidth()));
upload->setTipWidget(tip);
preview->addWidget(upload);
auto *status = new EText(text("ClickAThumbnailToInspectTheFile"), preview);
status->setObjectName("galleryUploadPreview");
preview->addWidget(status);
QObject::connect(start, &EButton::clicked, upload, &EUpload::submit);
QObject::connect(cancel, &EButton::clicked, upload, &EUpload::abort);
QObject::connect(upload, &EUpload::busyChanged, start, &QWidget::setDisabled);
QObject::connect(clear, &EButton::clicked, upload, [upload] { upload->clearFiles({"success"}); });
QObject::connect(upload,
             &EUpload::previewed,
             status,
             [status, text](const QVariantMap &file) { status->setText(text("Preview") + file.value("name").toString()); });
)CPP")
                 .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
        preview->contentLayout()->setAlignment(Qt::AlignTop);
        preview->setSpacing(16);
        preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
        const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
        auto *endpoint = new EInput(preview);
        endpoint->setMaximumWidth(520);
        endpoint->setClearable(true);
        endpoint->setPlaceholderText(text("HttpOrHttpsUploadUrl"));
        preview->addWidget(endpoint);
        auto *upload = new EUpload(preview);
        upload->setLimit(5);
        upload->setMaximumWidth(520);
        preview->addWidget(upload);
        QObject::connect(endpoint,
                         &EInput::textChanged,
                         upload,
                         [upload](const QString &url) { upload->setAction(QUrl(url.trimmed())); });
        cases.append(
            {tr("SelectAndUploadFiles"),
             QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *endpoint = new EInput(preview);
endpoint->setMaximumWidth(520);
endpoint->setClearable(true);
endpoint->setPlaceholderText(text("HttpOrHttpsUploadUrl"));
preview->addWidget(endpoint);
auto *upload = new EUpload(preview);
upload->setLimit(5);
upload->setMaximumWidth(520);
preview->addWidget(upload);
QObject::connect(endpoint,
             &EInput::textChanged,
             upload,
             [upload](const QString &url) { upload->setAction(QUrl(url.trimmed())); });
)CPP")
                 .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        auto *upload = new EUpload(preview);
        upload->setLimit(3);
        upload->setAccept(".png,.jpg,.svg");
        upload->setMultiple(true);
        upload->setAutoUpload(false);
        upload->setMaxFileSize(2 * 1024 * 1024);
        upload->setMaximumWidth(360);
        preview->addWidget(upload);
        cases.append(
            {tr("ManualImageSelection"),
             QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
auto *upload = new EUpload(preview);
upload->setLimit(3);
upload->setAccept(".png,.jpg,.svg");
upload->setMultiple(true);
upload->setAutoUpload(false);
upload->setMaxFileSize(2 * 1024 * 1024);
upload->setMaximumWidth(360);
preview->addWidget(upload);
)CPP"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        auto *upload = new EUpload(preview);
        upload->setDrag(true);
        upload->setMultiple(true);
        upload->setAutoUpload(false);
        upload->setShowFileList(true);
        upload->setMaximumWidth(480);
        preview->addWidget(upload);
        cases.append(
            {tr("DropZone"),
             QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
auto *upload = new EUpload(preview);
upload->setDrag(true);
upload->setMultiple(true);
upload->setAutoUpload(false);
upload->setShowFileList(true);
upload->setMaximumWidth(480);
preview->addWidget(upload);
)CPP"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        auto *upload = new EUpload(preview);
        upload->setLimit(4);
        upload->setAutoUpload(false);
        upload->setPictureCardSize(96);
        upload->setMaximumWidth(360);
        upload->setListType("picture-card");
        upload->setFileList({QVariantMap{{"url", "qrc:/example/images/gallery/lake.jpg"}, {"name", "lake.jpg"}},
                             QVariantMap{{"url", "qrc:/example/images/gallery/tree.jpg"}, {"name", "tree.jpg"}},
                             QVariantMap{{"url", "qrc:/example/images/gallery/ocean.jpg"}, {"name", "ocean.jpg"}}});
        preview->addWidget(upload);
        cases.append(
            {tr("PictureCards"),
             QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
auto *upload = new EUpload(preview);
upload->setLimit(4);
upload->setAutoUpload(false);
upload->setPictureCardSize(96);
upload->setMaximumWidth(360);
upload->setListType("picture-card");
upload->setFileList({QVariantMap{{"url", "qrc:/example/images/gallery/lake.jpg"}, {"name", "lake.jpg"}},
                 QVariantMap{{"url", "qrc:/example/images/gallery/tree.jpg"}, {"name", "tree.jpg"}},
                 QVariantMap{{"url", "qrc:/example/images/gallery/ocean.jpg"}, {"name", "ocean.jpg"}}});
preview->addWidget(upload);
)CPP"),
             preview});
    }
    return cases;
}
