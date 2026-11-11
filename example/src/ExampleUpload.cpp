#include <QTimer>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> uploadExamples(const QString &name, bool chinese, QWidget *parent)
{
    if (name != "EUpload")
        return {};
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    QList<ExampleCase> cases;
    {
        auto *preview = new EContainer(parent);
        preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                   : QLocale(QLocale::English, QLocale::UnitedStates));
        auto *upload = new EUpload(preview);
        preview->addWidget(upload);
        upload->setHttpRequest(
            [upload](const EUploadRequest &request)
            {
                auto *timer = new QTimer(upload);
                timer->setInterval(80);
                QObject::connect(timer,
                                 &QTimer::timeout,
                                 upload,
                                 [request, timer, percentage = 0]() mutable
                                 {
                                     percentage += 20;
                                     request.onProgress(percentage);
                                     if (percentage >= 100)
                                     {
                                         timer->stop();
                                         timer->deleteLater();
                                         request.onSuccess("{\"ok\":true}");
                                     }
                                 });
                timer->start();
                return std::function<void()>(
                    [timer]
                    {
                        timer->stop();
                        timer->deleteLater();
                    });
            });
        upload->setLimit(3);
        upload->setMaxFileSize(1024 * 1024);
        upload->setTipWidget(
            new EText(chinese ? QStringLiteral("每个文件最多 1 MB；示例使用本地模拟请求")
                              : QString("Up to 1 MB per file; this example uses a local simulated request"),
                      upload));
        auto *allow = new ECheckBox(chinese ? QStringLiteral("允许删除") : QString("Allow removal"), preview);
        allow->setChecked(true);
        allow->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Preferred);
        upload->setBeforeRemove([allow](const QVariantMap &, const QVariantList &) { return allow->isChecked(); });
        preview->addWidget(allow);
        cases.append(
            {tr("BasicUsage"),
             QString::fromUtf8(
                 "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                 "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                 "QLocale(QLocale::Chinese,QLocale::China) : QLocale(QLocale::English,QLocale::UnitedStates));\nauto "
                 "*upload = new EUpload(preview);\npreview->addWidget(upload);\nupload->setHttpRequest([upload](const "
                 "EUploadRequest &request) {\n    auto *timer = new QTimer(upload);\n    timer->setInterval(80);\n    "
                 "QObject::connect(timer,&QTimer::timeout,upload,[request,timer,percentage=0]() mutable {\n        "
                 "percentage+=20;\n        request.onProgress(percentage);\n        if (percentage>=100) "
                 "{timer->stop();timer->deleteLater();request.onSuccess(\"{\\\"ok\\\":true}\");}\n    });\n    "
                 "timer->start();\n    return std::function<void()>([timer] "
                 "{timer->stop();timer->deleteLater();});\n});\nupload->setLimit(3);\nupload->setMaxFileSize(1024*1024)"
                 ";\nupload->setTipWidget(new EText(chinese ? QStringLiteral(\"每个文件最多 1 "
                 "MB；示例使用本地模拟请求\") : QString(\"Up to 1 MB per file; this example uses a local simulated "
                 "request\"),upload));\nauto *allow = new ECheckBox(chinese ? QStringLiteral(\"允许删除\") : "
                 "QString(\"Allow "
                 "removal\"),preview);\nallow->setChecked(true);\nallow->setSizePolicy(QSizePolicy::Maximum,"
                 "QSizePolicy::Preferred);\nupload->setBeforeRemove([allow](const QVariantMap "
                 "&,const QVariantList &) {return allow->isChecked();});\npreview->addWidget(allow);")
                 .replace("const bool chinese = true",
                          chinese ? "const bool chinese = true" : "const bool chinese = false"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                   : QLocale(QLocale::English, QLocale::UnitedStates));
        auto *upload = new EUpload(preview);
        preview->addWidget(upload);
        upload->setHttpRequest(
            [upload](const EUploadRequest &request)
            {
                auto *timer = new QTimer(upload);
                timer->setInterval(80);
                QObject::connect(timer,
                                 &QTimer::timeout,
                                 upload,
                                 [request, timer, percentage = 0]() mutable
                                 {
                                     percentage += 20;
                                     request.onProgress(percentage);
                                     if (percentage >= 100)
                                     {
                                         timer->stop();
                                         timer->deleteLater();
                                         request.onSuccess("{\"ok\":true}");
                                     }
                                 });
                timer->start();
                return std::function<void()>(
                    [timer]
                    {
                        timer->stop();
                        timer->deleteLater();
                    });
            });
        upload->setDirectory(true);
        upload->setDataProvider(
            [](const QVariantMap &file, auto resolve) {
                resolve({{"project", "EUI"}, {"path", file.value("relativePath")}}, QString());
            });
        upload->setMethod("PUT");
        upload->setFieldName("document");
        upload->setHeaders({{"X-Project", "EUI"}});
        cases.append(
            {tr("DirectorySelectionAndRequestData"),
             QString::fromUtf8(
                 "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                 "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                 "QLocale(QLocale::Chinese,QLocale::China) : QLocale(QLocale::English,QLocale::UnitedStates));\nauto "
                 "*upload = new EUpload(preview);\npreview->addWidget(upload);\nupload->setHttpRequest([upload](const "
                 "EUploadRequest &request) {\n    auto *timer = new QTimer(upload);\n    timer->setInterval(80);\n    "
                 "QObject::connect(timer,&QTimer::timeout,upload,[request,timer,percentage=0]() mutable {\n        "
                 "percentage+=20;\n        request.onProgress(percentage);\n        if (percentage>=100) "
                 "{timer->stop();timer->deleteLater();request.onSuccess(\"{\\\"ok\\\":true}\");}\n    });\n    "
                 "timer->start();\n    return std::function<void()>([timer] "
                 "{timer->stop();timer->deleteLater();});\n});\nupload->setDirectory(true);\nupload->setDataProvider([]"
                 "(const QVariantMap &file,auto resolve) "
                 "{resolve({{\"project\",\"EUI\"},{\"path\",file.value(\"relativePath\")}},QString());});\nupload->"
                 "setMethod(\"PUT\");\nupload->setFieldName(\"document\");\nupload->setHeaders({{\"X-Project\",\"EUI\"}"
                 "});")
                 .replace("const bool chinese = true",
                          chinese ? "const bool chinese = true" : "const bool chinese = false"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                   : QLocale(QLocale::English, QLocale::UnitedStates));
        auto *upload = new EUpload(preview);
        preview->addWidget(upload);
        upload->setHttpRequest(
            [upload](const EUploadRequest &request)
            {
                auto *timer = new QTimer(upload);
                timer->setInterval(80);
                QObject::connect(timer,
                                 &QTimer::timeout,
                                 upload,
                                 [request, timer, percentage = 0]() mutable
                                 {
                                     percentage += 20;
                                     request.onProgress(percentage);
                                     if (percentage >= 100)
                                     {
                                         timer->stop();
                                         timer->deleteLater();
                                         request.onSuccess("{\"ok\":true}");
                                     }
                                 });
                timer->start();
                return std::function<void()>(
                    [timer]
                    {
                        timer->stop();
                        timer->deleteLater();
                    });
            });
        upload->setListType("picture-card");
        upload->setAccept("image/*");
        upload->setFileList(
            {QVariantMap{{"url", "qrc:/eui/mark.svg"}, {"name", "EUI.svg"}, {"status", "success"}},
             QVariantMap{{"url", "qrc:/eui/icons/QT_LIGHT.svg"}, {"name", "Qt.svg"}, {"status", "ready"}}});
        auto *trigger = new EButton(chinese ? QStringLiteral("添加图片") : QString("Add pictures"), upload);
        QObject::connect(trigger, &EButton::clicked, upload, &EUpload::open);
        upload->setTriggerWidget(trigger);
        upload->setTipWidget(new EText(chinese ? QStringLiteral("预览、删除、逐项上传，或点击上传处理整个队列")
                                               : QString("Preview, remove, upload one item, or upload the full queue"),
                                       upload));
        auto *status = new EText(preview);
        QObject::connect(upload,
                         &EUpload::previewed,
                         status,
                         [status](const QVariantMap &file) { status->setText(file.value("name").toString()); });
        preview->addWidget(status);
        cases.append(
            {tr("PhotoWallSlotsAndManualQueue"),
             QString::fromUtf8(
                 "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                 "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                 "QLocale(QLocale::Chinese,QLocale::China) : QLocale(QLocale::English,QLocale::UnitedStates));\nauto "
                 "*upload = new EUpload(preview);\npreview->addWidget(upload);\nupload->setHttpRequest([upload](const "
                 "EUploadRequest &request) {\n    auto *timer = new QTimer(upload);\n    timer->setInterval(80);\n    "
                 "QObject::connect(timer,&QTimer::timeout,upload,[request,timer,percentage=0]() mutable {\n        "
                 "percentage+=20;\n        request.onProgress(percentage);\n        if (percentage>=100) "
                 "{timer->stop();timer->deleteLater();request.onSuccess(\"{\\\"ok\\\":true}\");}\n    });\n    "
                 "timer->start();\n    return std::function<void()>([timer] "
                 "{timer->stop();timer->deleteLater();});\n});\nupload->setListType(\"picture-card\");\nupload->"
                 "setAccept(\"image/*\");\nupload->setFileList({QVariantMap{{\"url\",\"qrc:/eui/"
                 "mark.svg\"},{\"name\",\"EUI.svg\"},{\"status\",\"success\"}},QVariantMap{{\"url\",\"qrc:/eui/icons/"
                 "QT_LIGHT.svg\"},{\"name\",\"Qt.svg\"},{\"status\",\"ready\"}}});\nauto *trigger = new "
                 "EButton(chinese ? QStringLiteral(\"添加图片\") : QString(\"Add "
                 "pictures\"),upload);\nQObject::connect(trigger,&EButton::clicked,upload,&EUpload::open);\nupload->"
                 "setTriggerWidget(trigger);\nupload->setTipWidget(new EText(chinese ? "
                 "QStringLiteral(\"预览、删除、逐项上传，或点击上传处理整个队列\") : QString(\"Preview, remove, upload "
                 "one item, or upload the full queue\"),upload));\nauto *status = new "
                 "EText(preview);\nQObject::connect(upload,&EUpload::previewed,status,[status](const QVariantMap "
                 "&file) {status->setText(file.value(\"name\").toString());});\npreview->addWidget(status);")
                 .replace("const bool chinese = true",
                          chinese ? "const bool chinese = true" : "const bool chinese = false"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                   : QLocale(QLocale::English, QLocale::UnitedStates));
        auto *upload = new EUpload(preview);
        preview->addWidget(upload);
        upload->setHttpRequest(
            [upload](const EUploadRequest &request)
            {
                auto *timer = new QTimer(upload);
                timer->setInterval(80);
                QObject::connect(timer,
                                 &QTimer::timeout,
                                 upload,
                                 [request, timer, percentage = 0]() mutable
                                 {
                                     percentage += 20;
                                     request.onProgress(percentage);
                                     if (percentage >= 100)
                                     {
                                         timer->stop();
                                         timer->deleteLater();
                                         request.onSuccess("{\"ok\":true}");
                                     }
                                 });
                timer->start();
                return std::function<void()>(
                    [timer]
                    {
                        timer->stop();
                        timer->deleteLater();
                    });
            });
        upload->setAutoUpload(true);
        upload->setMultiple(true);
        cases.append(
            {tr("SelectAndUploadFiles"),
             QString::fromUtf8(
                 "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                 "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                 "QLocale(QLocale::Chinese,QLocale::China) : QLocale(QLocale::English,QLocale::UnitedStates));\nauto "
                 "*upload = new EUpload(preview);\npreview->addWidget(upload);\nupload->setHttpRequest([upload](const "
                 "EUploadRequest &request) {\n    auto *timer = new QTimer(upload);\n    timer->setInterval(80);\n    "
                 "QObject::connect(timer,&QTimer::timeout,upload,[request,timer,percentage=0]() mutable {\n        "
                 "percentage+=20;\n        request.onProgress(percentage);\n        if (percentage>=100) "
                 "{timer->stop();timer->deleteLater();request.onSuccess(\"{\\\"ok\\\":true}\");}\n    });\n    "
                 "timer->start();\n    return std::function<void()>([timer] "
                 "{timer->stop();timer->deleteLater();});\n});\nupload->setAutoUpload(true);\nupload->setMultiple(true)"
                 ";")
                 .replace("const bool chinese = true",
                          chinese ? "const bool chinese = true" : "const bool chinese = false"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                   : QLocale(QLocale::English, QLocale::UnitedStates));
        auto *upload = new EUpload(preview);
        preview->addWidget(upload);
        upload->setHttpRequest(
            [upload](const EUploadRequest &request)
            {
                auto *timer = new QTimer(upload);
                timer->setInterval(80);
                QObject::connect(timer,
                                 &QTimer::timeout,
                                 upload,
                                 [request, timer, percentage = 0]() mutable
                                 {
                                     percentage += 20;
                                     request.onProgress(percentage);
                                     if (percentage >= 100)
                                     {
                                         timer->stop();
                                         timer->deleteLater();
                                         request.onSuccess("{\"ok\":true}");
                                     }
                                 });
                timer->start();
                return std::function<void()>(
                    [timer]
                    {
                        timer->stop();
                        timer->deleteLater();
                    });
            });
        upload->setAccept("image/*");
        upload->setListType("picture");
        upload->setAutoUpload(false);
        upload->setFileList({QVariantMap{{"url", "qrc:/eui/mark.svg"}, {"name", "EUI.svg"}, {"status", "ready"}}});
        cases.append(
            {tr("ManualImageSelection"),
             QString::fromUtf8(
                 "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                 "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                 "QLocale(QLocale::Chinese,QLocale::China) : QLocale(QLocale::English,QLocale::UnitedStates));\nauto "
                 "*upload = new EUpload(preview);\npreview->addWidget(upload);\nupload->setHttpRequest([upload](const "
                 "EUploadRequest &request) {\n    auto *timer = new QTimer(upload);\n    timer->setInterval(80);\n    "
                 "QObject::connect(timer,&QTimer::timeout,upload,[request,timer,percentage=0]() mutable {\n        "
                 "percentage+=20;\n        request.onProgress(percentage);\n        if (percentage>=100) "
                 "{timer->stop();timer->deleteLater();request.onSuccess(\"{\\\"ok\\\":true}\");}\n    });\n    "
                 "timer->start();\n    return std::function<void()>([timer] "
                 "{timer->stop();timer->deleteLater();});\n});\nupload->setAccept(\"image/"
                 "*\");\nupload->setListType(\"picture\");\nupload->setAutoUpload(false);\nupload->setFileList({"
                 "QVariantMap{{\"url\",\"qrc:/eui/mark.svg\"},{\"name\",\"EUI.svg\"},{\"status\",\"ready\"}}});")
                 .replace("const bool chinese = true",
                          chinese ? "const bool chinese = true" : "const bool chinese = false"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                   : QLocale(QLocale::English, QLocale::UnitedStates));
        auto *upload = new EUpload(preview);
        preview->addWidget(upload);
        upload->setHttpRequest(
            [upload](const EUploadRequest &request)
            {
                auto *timer = new QTimer(upload);
                timer->setInterval(80);
                QObject::connect(timer,
                                 &QTimer::timeout,
                                 upload,
                                 [request, timer, percentage = 0]() mutable
                                 {
                                     percentage += 20;
                                     request.onProgress(percentage);
                                     if (percentage >= 100)
                                     {
                                         timer->stop();
                                         timer->deleteLater();
                                         request.onSuccess("{\"ok\":true}");
                                     }
                                 });
                timer->start();
                return std::function<void()>(
                    [timer]
                    {
                        timer->stop();
                        timer->deleteLater();
                    });
            });
        upload->setDrag(true);
        upload->setAutoUpload(false);
        upload->setLimit(5);
        cases.append(
            {tr("DropZone"),
             QString::fromUtf8(
                 "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                 "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                 "QLocale(QLocale::Chinese,QLocale::China) : QLocale(QLocale::English,QLocale::UnitedStates));\nauto "
                 "*upload = new EUpload(preview);\npreview->addWidget(upload);\nupload->setHttpRequest([upload](const "
                 "EUploadRequest &request) {\n    auto *timer = new QTimer(upload);\n    timer->setInterval(80);\n    "
                 "QObject::connect(timer,&QTimer::timeout,upload,[request,timer,percentage=0]() mutable {\n        "
                 "percentage+=20;\n        request.onProgress(percentage);\n        if (percentage>=100) "
                 "{timer->stop();timer->deleteLater();request.onSuccess(\"{\\\"ok\\\":true}\");}\n    });\n    "
                 "timer->start();\n    return std::function<void()>([timer] "
                 "{timer->stop();timer->deleteLater();});\n});\nupload->setDrag(true);\nupload->setAutoUpload(false);"
                 "\nupload->setLimit(5);")
                 .replace("const bool chinese = true",
                          chinese ? "const bool chinese = true" : "const bool chinese = false"),
             preview});
    }
    {
        auto *preview = new EContainer(parent);
        preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                   : QLocale(QLocale::English, QLocale::UnitedStates));
        auto *upload = new EUpload(preview);
        preview->addWidget(upload);
        upload->setHttpRequest(
            [upload](const EUploadRequest &request)
            {
                auto *timer = new QTimer(upload);
                timer->setInterval(80);
                QObject::connect(timer,
                                 &QTimer::timeout,
                                 upload,
                                 [request, timer, percentage = 0]() mutable
                                 {
                                     percentage += 20;
                                     request.onProgress(percentage);
                                     if (percentage >= 100)
                                     {
                                         timer->stop();
                                         timer->deleteLater();
                                         request.onSuccess("{\"ok\":true}");
                                     }
                                 });
                timer->start();
                return std::function<void()>(
                    [timer]
                    {
                        timer->stop();
                        timer->deleteLater();
                    });
            });
        upload->setListType("picture-card");
        upload->setAccept("image/*");
        upload->setPictureCardSize(144);
        upload->setFileList({QVariantMap{{"url", "qrc:/eui/mark.svg"}, {"name", "EUI.svg"}, {"status", "success"}},
                             QVariantMap{{"url", "qrc:/eui/icons/CPP.svg"}, {"name", "C++.svg"}, {"status", "ready"}}});
        cases.append(
            {tr("PictureCards"),
             QString::fromUtf8(
                 "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                 "*preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                 "QLocale(QLocale::Chinese,QLocale::China) : QLocale(QLocale::English,QLocale::UnitedStates));\nauto "
                 "*upload = new EUpload(preview);\npreview->addWidget(upload);\nupload->setHttpRequest([upload](const "
                 "EUploadRequest &request) {\n    auto *timer = new QTimer(upload);\n    timer->setInterval(80);\n    "
                 "QObject::connect(timer,&QTimer::timeout,upload,[request,timer,percentage=0]() mutable {\n        "
                 "percentage+=20;\n        request.onProgress(percentage);\n        if (percentage>=100) "
                 "{timer->stop();timer->deleteLater();request.onSuccess(\"{\\\"ok\\\":true}\");}\n    });\n    "
                 "timer->start();\n    return std::function<void()>([timer] "
                 "{timer->stop();timer->deleteLater();});\n});\nupload->setListType(\"picture-card\");\nupload->"
                 "setAccept(\"image/"
                 "*\");\nupload->setPictureCardSize(144);\nupload->setFileList({QVariantMap{{\"url\",\"qrc:/eui/"
                 "mark.svg\"},{\"name\",\"EUI.svg\"},{\"status\",\"success\"}},QVariantMap{{\"url\",\"qrc:/eui/icons/"
                 "CPP.svg\"},{\"name\",\"C++.svg\"},{\"status\",\"ready\"}}});")
                 .replace("const bool chinese = true",
                          chinese ? "const bool chinese = true" : "const bool chinese = false"),
             preview});
    }
    return cases;
}
