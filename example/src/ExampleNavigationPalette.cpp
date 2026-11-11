#include <QAction>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> navigationPaletteExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "ECommandPalette")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(8);
            auto *palette = new ECommandPalette(preview);
            palette->setShortcut({});
            auto *open = new EButton(tr("DesktopOpenPalette"), preview);
            preview->addWidget(open);
            QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
            palette->setCommands(
                {QVariantMap{
                     {"text", tr("DesktopOpen")}, {"command", "open"}, {"iconSource", int(EIcons::IconType::FOLDER)}},
                 QVariantMap{
                     {"text", tr("DesktopSave")}, {"command", "save"}, {"iconSource", int(EIcons::IconType::COPY)}},
                 QVariantMap{
                     {"text", tr("DesktopCopy")}, {"command", "copy"}, {"iconSource", int(EIcons::IconType::COPY)}}});
            cases.append({tr("PaletteBasicExample"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(8);
auto *palette = new ECommandPalette(preview);
palette->setShortcut({});
auto *open = new EButton(QStringLiteral("打开命令面板"), preview);
preview->addWidget(open);
QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
palette->setCommands({QVariantMap{{"text", QStringLiteral("打开")}, {"command", "open"}, {"iconSource", int(EIcons::IconType::FOLDER)}}, QVariantMap{{"text", QStringLiteral("保存")}, {"command", "save"}, {"iconSource", int(EIcons::IconType::COPY)}}, QVariantMap{{"text", QStringLiteral("复制")}, {"command", "copy"}, {"iconSource", int(EIcons::IconType::COPY)}}});)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(8);
auto *palette = new ECommandPalette(preview);
palette->setShortcut({});
auto *open = new EButton(QStringLiteral("Open command palette"), preview);
preview->addWidget(open);
QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
palette->setCommands({QVariantMap{{"text", QStringLiteral("Open")}, {"command", "open"}, {"iconSource", int(EIcons::IconType::FOLDER)}}, QVariantMap{{"text", QStringLiteral("Save")}, {"command", "save"}, {"iconSource", int(EIcons::IconType::COPY)}}, QVariantMap{{"text", QStringLiteral("Copy")}, {"command", "copy"}, {"iconSource", int(EIcons::IconType::COPY)}}});)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(8);
            auto *palette = new ECommandPalette(preview);
            palette->setShortcut({});
            auto *open = new EButton(tr("DesktopOpenPalette"), preview);
            preview->addWidget(open);
            QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
            palette->setCommands({QVariantMap{{"text", tr("DesktopOpen")},
                                              {"command", "open"},
                                              {"keywords", tr("DesktopDocumentKeywords")}},
                                  QVariantMap{{"text", tr("DesktopSave")}, {"command", "save"}}});
            cases.append({tr("PaletteKeywordsExample"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(8);
auto *palette = new ECommandPalette(preview);
palette->setShortcut({});
auto *open = new EButton(QStringLiteral("打开命令面板"), preview);
preview->addWidget(open);
QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
palette->setCommands({QVariantMap{{"text", QStringLiteral("打开")}, {"command", "open"}, {"keywords", QStringLiteral("document 文件")}}, QVariantMap{{"text", QStringLiteral("保存")}, {"command", "save"}}});)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(8);
auto *palette = new ECommandPalette(preview);
palette->setShortcut({});
auto *open = new EButton(QStringLiteral("Open command palette"), preview);
preview->addWidget(open);
QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
palette->setCommands({QVariantMap{{"text", QStringLiteral("Open")}, {"command", "open"}, {"keywords", QStringLiteral("document file")}}, QVariantMap{{"text", QStringLiteral("Save")}, {"command", "save"}}});)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(8);
            auto *palette = new ECommandPalette(preview);
            palette->setShortcut({});
            auto *open = new EButton(tr("DesktopOpenPalette"), preview);
            preview->addWidget(open);
            QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
            palette->setCommands({QVariantMap{{"text", tr("DesktopOpen")}, {"command", "open"}, {"enabled", false}},
                                  QVariantMap{{"text", tr("DesktopSave")}, {"command", "save"}}});
            cases.append({tr("PaletteDisabledExample"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(8);
auto *palette = new ECommandPalette(preview);
palette->setShortcut({});
auto *open = new EButton(QStringLiteral("打开命令面板"), preview);
preview->addWidget(open);
QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
palette->setCommands({QVariantMap{{"text", QStringLiteral("打开")}, {"command", "open"}, {"enabled", false}}, QVariantMap{{"text", QStringLiteral("保存")}, {"command", "save"}}});)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(8);
auto *palette = new ECommandPalette(preview);
palette->setShortcut({});
auto *open = new EButton(QStringLiteral("Open command palette"), preview);
preview->addWidget(open);
QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
palette->setCommands({QVariantMap{{"text", QStringLiteral("Open")}, {"command", "open"}, {"enabled", false}}, QVariantMap{{"text", QStringLiteral("Save")}, {"command", "save"}}});)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(8);
            auto *palette = new ECommandPalette(preview);
            palette->setShortcut({});
            auto *open = new EButton(tr("DesktopOpenPalette"), preview);
            preview->addWidget(open);
            QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
            palette->setCommands(
                {QVariantMap{
                     {"text", tr("DesktopOpen")}, {"command", "open"}, {"iconSource", int(EIcons::IconType::FOLDER)}},
                 QVariantMap{
                     {"text", tr("DesktopSave")}, {"command", "save"}, {"iconSource", int(EIcons::IconType::COPY)}},
                 QVariantMap{
                     {"text", tr("DesktopCopy")}, {"command", "copy"}, {"iconSource", int(EIcons::IconType::COPY)}}});
            palette->setCloseOnTrigger(false);
            cases.append({tr("PalettePersistentExample"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(8);
auto *palette = new ECommandPalette(preview);
palette->setShortcut({});
auto *open = new EButton(QStringLiteral("打开命令面板"), preview);
preview->addWidget(open);
QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
palette->setCommands({QVariantMap{{"text", QStringLiteral("打开")}, {"command", "open"}, {"iconSource", int(EIcons::IconType::FOLDER)}}, QVariantMap{{"text", QStringLiteral("保存")}, {"command", "save"}, {"iconSource", int(EIcons::IconType::COPY)}}, QVariantMap{{"text", QStringLiteral("复制")}, {"command", "copy"}, {"iconSource", int(EIcons::IconType::COPY)}}});
palette->setCloseOnTrigger(false);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(8);
auto *palette = new ECommandPalette(preview);
palette->setShortcut({});
auto *open = new EButton(QStringLiteral("Open command palette"), preview);
preview->addWidget(open);
QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
palette->setCommands({QVariantMap{{"text", QStringLiteral("Open")}, {"command", "open"}, {"iconSource", int(EIcons::IconType::FOLDER)}}, QVariantMap{{"text", QStringLiteral("Save")}, {"command", "save"}, {"iconSource", int(EIcons::IconType::COPY)}}, QVariantMap{{"text", QStringLiteral("Copy")}, {"command", "copy"}, {"iconSource", int(EIcons::IconType::COPY)}}});
palette->setCloseOnTrigger(false);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(8);
            auto *palette = new ECommandPalette(preview);
            palette->setShortcut({});
            auto *open = new EButton(tr("DesktopOpenPalette"), preview);
            preview->addWidget(open);
            QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
            auto *save = new QAction(tr("DesktopSave"), palette);
            palette->setCommands({QVariantMap{{"action", QVariant::fromValue<QObject *>(save)}}});
            cases.append({tr("PaletteNativeExample"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QAction>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(8);
auto *palette = new ECommandPalette(preview);
palette->setShortcut({});
auto *open = new EButton(QStringLiteral("打开命令面板"), preview);
preview->addWidget(open);
QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
auto *save = new QAction(QStringLiteral("保存"), palette);
palette->setCommands({QVariantMap{{"action", QVariant::fromValue<QObject *>(save)}}});)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QAction>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(8);
auto *palette = new ECommandPalette(preview);
palette->setShortcut({});
auto *open = new EButton(QStringLiteral("Open command palette"), preview);
preview->addWidget(open);
QObject::connect(open, &EButton::clicked, palette, &QDialog::open);
auto *save = new QAction(QStringLiteral("Save"), palette);
palette->setCommands({QVariantMap{{"action", QVariant::fromValue<QObject *>(save)}}});)CPP"),
                          preview});
        }
        return cases;
    }
    return {};
}
