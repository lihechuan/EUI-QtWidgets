#include <QDir>
#include <QFile>
#include <QPointer>
#include <QFileInfo>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "EFilePicker.h"
#include "style/ETheme.h"

class ReusedPicker : public EUI::EFilePicker
{
public:
    static void *operator new(std::size_t);
    static void operator delete(void *) noexcept {}
};

alignas(ReusedPicker) unsigned char pickerStorage[sizeof(ReusedPicker)];

void *ReusedPicker::operator new(std::size_t)
{
    return pickerStorage;
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("file_picker_safety output mode");
    const QString mode = QString::fromLocal8Bit(argv[2]);
    const bool replace = mode.endsWith("replace");
    QPointer<ReusedPicker> picker(new ReusedPicker), replacement;
    if (mode.startsWith("clear-"))
        picker->setValue("initial marker");
    int spuriousPath = 0, spuriousPicked = 0;
    bool invoked = false, reused = false;
    const auto action = [&]
    {
        invoked             = true;
        const auto *address = picker.data();
        delete picker.data();
        if (replace)
        {
            replacement = new ReusedPicker;
            reused      = replacement.data() == address;
            replacement->acceptSelection(QVariantList());
            QObject::connect(replacement.data(), &EUI::EFilePicker::pathChanged, [&] { ++spuriousPath; });
            QObject::connect(replacement.data(), &EUI::EFilePicker::picked, [&] { ++spuriousPicked; });
        }
    };
    if (mode.startsWith("value-") || mode.startsWith("clear-") || mode.startsWith("accept-"))
        QObject::connect(picker.data(), &EUI::EFilePicker::valueChanged, action);
    else if (mode == "path-delete")
        QObject::connect(picker.data(), &EUI::EFilePicker::pathChanged, action);
    else if (mode == "reject-delete")
        QObject::connect(picker.data(), &EUI::EFilePicker::selectionRejected, action);
    else if (mode == "picked-delete")
        QObject::connect(picker.data(), &EUI::EFilePicker::picked, action);
    else if (mode == "selected-delete")
        QObject::connect(picker.data(), &EUI::EFilePicker::selectedUrlsChanged, action);
    else if (mode == "mode-delete")
        QObject::connect(picker.data(), &EUI::EFilePicker::modeChanged, action);
    else if (mode == "folder-delete")
        QObject::connect(picker.data(), &EUI::EFilePicker::folderChanged, action);
    else if (mode == "multiple-delete")
        QObject::connect(picker.data(), &EUI::EFilePicker::multipleChanged, action);
    else if (mode == "title-delete")
        QObject::connect(picker.data(), &EUI::EFilePicker::dialogTitleChanged, action);
    else if (mode == "filters-delete")
        QObject::connect(picker.data(), &EUI::EFilePicker::nameFiltersChanged, action);
    else if (mode == "error-delete")
        QObject::connect(picker.data(), &EUI::EFilePicker::lastErrorChanged, action);
    else if (mode == "dialog-delete")
        QObject::connect(picker.data(), &EUI::EFilePicker::dialogChanged, action);
    else
        qFatal("Unknown file picker safety mode");
    if (mode == "mode-delete")
        picker->setMode("save");
    else if (mode == "folder-delete")
        picker->setFolder(QUrl::fromLocalFile(QDir::currentPath()));
    else if (mode == "multiple-delete")
        picker->setMultiple(true);
    else if (mode == "title-delete")
        picker->setDialogTitle("custom");
    else if (mode == "filters-delete")
        picker->setNameFilters({"Text (*.txt)"});
    else if (mode == "dialog-delete")
        picker->open();
    else if (mode.startsWith("clear-"))
        picker->clear();
    else if (mode.startsWith("accept-") || mode == "picked-delete")
    {
        const auto source = QUrl::fromLocalFile(QFileInfo(QString::fromLocal8Bit(argv[0])).absoluteFilePath());
        picker->acceptSelection(source.toString(QUrl::FullyEncoded));
    }
    else if (mode == "reject-delete" || mode == "error-delete")
        picker->acceptSelection(QVariantList());
    else
        picker->setValue("replacement marker");
    const bool matched =
        invoked && !picker &&
        (!replace || reused && replacement && !spuriousPath && !spuriousPicked &&
                         replacement->value().toString().isEmpty() && replacement->lastError() == "empty-selection");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write picker safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode},
                                           {"total", 1},
                                           {"failures", matched ? 0 : 1},
                                           {"matched", matched},
                                           {"invoked", invoked},
                                           {"reusedAddress", reused},
                                           {"spuriousPath", spuriousPath},
                                           {"spuriousPicked", spuriousPicked},
                                           {"replacementError", replacement ? replacement->lastError() : QString()}})
                     .toJson());
    delete replacement.data();
    delete picker.data();
    return matched ? 0 : 1;
}
