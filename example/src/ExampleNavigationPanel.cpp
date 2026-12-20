#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> navigationPanelExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "ESidebar")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *sidebar = new ESidebar(preview);
            sidebar->setResponsive(false);
            sidebar->setTitle(tr("DemoWorkspace"));
            sidebar->setModel({QVariantMap{{"index","home"},{"text",tr("DemoHome")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",tr("DemoFiles")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",tr("DemoSettings")},{"iconSource",int(EIcons::IconType::GEAR)}}});
            sidebar->setFixedHeight(300);
            preview->addWidget(sidebar);
            cases.append({tr("PrimeSidebarCase1"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *sidebar = new ESidebar(preview);
sidebar->setResponsive(false);
sidebar->setTitle(QStringLiteral("工作区"));
sidebar->setModel({QVariantMap{{"index","home"},{"text",QStringLiteral("首页")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",QStringLiteral("文件")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",QStringLiteral("设置")},{"iconSource",int(EIcons::IconType::GEAR)}}});
sidebar->setFixedHeight(300);
preview->addWidget(sidebar);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *sidebar = new ESidebar(preview);
sidebar->setResponsive(false);
sidebar->setTitle(QStringLiteral("Workspace"));
sidebar->setModel({QVariantMap{{"index","home"},{"text",QStringLiteral("Home")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",QStringLiteral("Files")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",QStringLiteral("Settings")},{"iconSource",int(EIcons::IconType::GEAR)}}});
sidebar->setFixedHeight(300);
preview->addWidget(sidebar);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *sidebar = new ESidebar(preview);
            sidebar->setResponsive(false);
            sidebar->setTitle(tr("DemoWorkspace"));
            sidebar->setModel({QVariantMap{{"index","home"},{"text",tr("DemoHome")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",tr("DemoFiles")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",tr("DemoSettings")},{"iconSource",int(EIcons::IconType::GEAR)}}});
            sidebar->setFixedHeight(300);
            sidebar->setCollapsed(true);
            preview->addWidget(sidebar);
            cases.append({tr("PrimeSidebarCase2"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *sidebar = new ESidebar(preview);
sidebar->setResponsive(false);
sidebar->setTitle(QStringLiteral("工作区"));
sidebar->setModel({QVariantMap{{"index","home"},{"text",QStringLiteral("首页")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",QStringLiteral("文件")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",QStringLiteral("设置")},{"iconSource",int(EIcons::IconType::GEAR)}}});
sidebar->setFixedHeight(300);
sidebar->setCollapsed(true);
preview->addWidget(sidebar);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *sidebar = new ESidebar(preview);
sidebar->setResponsive(false);
sidebar->setTitle(QStringLiteral("Workspace"));
sidebar->setModel({QVariantMap{{"index","home"},{"text",QStringLiteral("Home")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",QStringLiteral("Files")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",QStringLiteral("Settings")},{"iconSource",int(EIcons::IconType::GEAR)}}});
sidebar->setFixedHeight(300);
sidebar->setCollapsed(true);
preview->addWidget(sidebar);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *sidebar = new ESidebar(preview);
            sidebar->setResponsive(false);
            sidebar->setTitle(tr("DemoWorkspace"));
            sidebar->setModel({QVariantMap{{"index","home"},{"text",tr("DemoHome")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",tr("DemoFiles")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",tr("DemoSettings")},{"iconSource",int(EIcons::IconType::GEAR)}}});
            sidebar->setFixedHeight(300);
            sidebar->setCollapsed(true);
            sidebar->setOpenOnHover(true);
            preview->addWidget(sidebar);
            cases.append({tr("PrimeSidebarCase3"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *sidebar = new ESidebar(preview);
sidebar->setResponsive(false);
sidebar->setTitle(QStringLiteral("工作区"));
sidebar->setModel({QVariantMap{{"index","home"},{"text",QStringLiteral("首页")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",QStringLiteral("文件")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",QStringLiteral("设置")},{"iconSource",int(EIcons::IconType::GEAR)}}});
sidebar->setFixedHeight(300);
sidebar->setCollapsed(true);
sidebar->setOpenOnHover(true);
preview->addWidget(sidebar);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *sidebar = new ESidebar(preview);
sidebar->setResponsive(false);
sidebar->setTitle(QStringLiteral("Workspace"));
sidebar->setModel({QVariantMap{{"index","home"},{"text",QStringLiteral("Home")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",QStringLiteral("Files")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",QStringLiteral("Settings")},{"iconSource",int(EIcons::IconType::GEAR)}}});
sidebar->setFixedHeight(300);
sidebar->setCollapsed(true);
sidebar->setOpenOnHover(true);
preview->addWidget(sidebar);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *sidebar = new ESidebar(preview);
            sidebar->setResponsive(false);
            sidebar->setTitle(tr("DemoWorkspace"));
            sidebar->setModel({QVariantMap{{"index","home"},{"text",tr("DemoHome")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",tr("DemoFiles")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",tr("DemoSettings")},{"iconSource",int(EIcons::IconType::GEAR)}}});
            sidebar->setFixedHeight(300);
            sidebar->setVariant("floating");
            preview->addWidget(sidebar);
            cases.append({tr("PrimeSidebarCase4"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *sidebar = new ESidebar(preview);
sidebar->setResponsive(false);
sidebar->setTitle(QStringLiteral("工作区"));
sidebar->setModel({QVariantMap{{"index","home"},{"text",QStringLiteral("首页")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",QStringLiteral("文件")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",QStringLiteral("设置")},{"iconSource",int(EIcons::IconType::GEAR)}}});
sidebar->setFixedHeight(300);
sidebar->setVariant("floating");
preview->addWidget(sidebar);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *sidebar = new ESidebar(preview);
sidebar->setResponsive(false);
sidebar->setTitle(QStringLiteral("Workspace"));
sidebar->setModel({QVariantMap{{"index","home"},{"text",QStringLiteral("Home")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",QStringLiteral("Files")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",QStringLiteral("Settings")},{"iconSource",int(EIcons::IconType::GEAR)}}});
sidebar->setFixedHeight(300);
sidebar->setVariant("floating");
preview->addWidget(sidebar);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new EContainer(preview);
            host->setFixedSize(420, 60);
            host->contentLayout()->setContentsMargins(0, 0, 0, 0);
            host->contentLayout()->setAlignment(Qt::AlignTop);
            preview->addWidget(host);
            auto *button = new EButton(QStringLiteral("Open navigation"), host);
            host->addWidget(button);
            auto *sidebar = new ESidebar(host);
            sidebar->setResponsive(false);
            sidebar->setTitle(tr("DemoWorkspace"));
            sidebar->setModel({QVariantMap{{"index","home"},{"text",tr("DemoHome")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",tr("DemoFiles")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",tr("DemoSettings")},{"iconSource",int(EIcons::IconType::GEAR)}}});
            sidebar->setMode("offcanvas");
            sidebar->setOpen(false);
            sidebar->setGeometry(0, 0, 0, 0);
            QObject::connect(button, &EButton::clicked, sidebar, [sidebar] { sidebar->setOpen(true); });
            cases.append({tr("PrimeSidebarCase5"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 60);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open navigation"), host);
host->addWidget(button);
auto *sidebar = new ESidebar(host);
sidebar->setResponsive(false);
sidebar->setTitle(QStringLiteral("工作区"));
sidebar->setModel({QVariantMap{{"index","home"},{"text",QStringLiteral("首页")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",QStringLiteral("文件")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",QStringLiteral("设置")},{"iconSource",int(EIcons::IconType::GEAR)}}});
sidebar->setMode("offcanvas");
sidebar->setOpen(false);
sidebar->setGeometry(0, 0, 0, 0);
QObject::connect(button, &EButton::clicked, sidebar, [sidebar] { sidebar->setOpen(true); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new EContainer(preview);
host->setFixedSize(420, 60);
host->contentLayout()->setContentsMargins(0, 0, 0, 0);
host->contentLayout()->setAlignment(Qt::AlignTop);
preview->addWidget(host);
auto *button = new EButton(QStringLiteral("Open navigation"), host);
host->addWidget(button);
auto *sidebar = new ESidebar(host);
sidebar->setResponsive(false);
sidebar->setTitle(QStringLiteral("Workspace"));
sidebar->setModel({QVariantMap{{"index","home"},{"text",QStringLiteral("Home")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","files"},{"text",QStringLiteral("Files")},{"iconSource",int(EIcons::IconType::FOLDER)}},QVariantMap{{"index","settings"},{"text",QStringLiteral("Settings")},{"iconSource",int(EIcons::IconType::GEAR)}}});
sidebar->setMode("offcanvas");
sidebar->setOpen(false);
sidebar->setGeometry(0, 0, 0, 0);
QObject::connect(button, &EButton::clicked, sidebar, [sidebar] { sidebar->setOpen(true); });)CPP"), preview});
        }
        return cases;
    }
    if (name == "EMegaMenu")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *menu = new EMegaMenu(preview);
            menu->setMaximumWidth(520);
            menu->setModel(QVariantList{QVariantMap{{"label",tr("DemoWorkspace")},{"children",QVariantList{QVariantMap{{"label",tr("Design")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",tr("DemoDevelop")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",tr("DemoHelp")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
            preview->addWidget(menu);
            cases.append({tr("PrimeMegaMenuCase1"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMegaMenu(preview);
menu->setMaximumWidth(520);
menu->setModel(QVariantList{QVariantMap{{"label",QStringLiteral("工作区")},{"children",QVariantList{QVariantMap{{"label",QStringLiteral("设计")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",QStringLiteral("开发")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",QStringLiteral("帮助")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
preview->addWidget(menu);
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMegaMenu(preview);
menu->setMaximumWidth(520);
menu->setModel(QVariantList{QVariantMap{{"label",QStringLiteral("Workspace")},{"children",QVariantList{QVariantMap{{"label",QStringLiteral("Design")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",QStringLiteral("Develop")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",QStringLiteral("Help")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
preview->addWidget(menu);
)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *menu = new EMegaMenu(preview);
            menu->setFixedWidth(180);
            menu->setVertical(true);
            menu->setModel(QVariantList{QVariantMap{{"label",tr("DemoWorkspace")},{"children",QVariantList{QVariantMap{{"label",tr("Design")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",tr("DemoDevelop")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",tr("DemoHelp")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
            preview->addWidget(menu);
            cases.append({tr("PrimeMegaMenuCase2"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMegaMenu(preview);
menu->setFixedWidth(180);
menu->setVertical(true);
menu->setModel(QVariantList{QVariantMap{{"label",QStringLiteral("工作区")},{"children",QVariantList{QVariantMap{{"label",QStringLiteral("设计")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",QStringLiteral("开发")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",QStringLiteral("帮助")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
preview->addWidget(menu);
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMegaMenu(preview);
menu->setFixedWidth(180);
menu->setVertical(true);
menu->setModel(QVariantList{QVariantMap{{"label",QStringLiteral("Workspace")},{"children",QVariantList{QVariantMap{{"label",QStringLiteral("Design")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",QStringLiteral("Develop")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",QStringLiteral("Help")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
preview->addWidget(menu);
)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *menu = new EMegaMenu(preview);
            menu->setMaximumWidth(520);
            menu->setColumnWidth(240);
            menu->setModel(QVariantList{QVariantMap{{"label",tr("DemoWorkspace")},{"children",QVariantList{QVariantMap{{"label",tr("Design")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",tr("DemoDevelop")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",tr("DemoHelp")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
            preview->addWidget(menu);
            cases.append({tr("PrimeMegaMenuCase3"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMegaMenu(preview);
menu->setMaximumWidth(520);
menu->setColumnWidth(240);
menu->setModel(QVariantList{QVariantMap{{"label",QStringLiteral("工作区")},{"children",QVariantList{QVariantMap{{"label",QStringLiteral("设计")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",QStringLiteral("开发")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",QStringLiteral("帮助")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
preview->addWidget(menu);
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMegaMenu(preview);
menu->setMaximumWidth(520);
menu->setColumnWidth(240);
menu->setModel(QVariantList{QVariantMap{{"label",QStringLiteral("Workspace")},{"children",QVariantList{QVariantMap{{"label",QStringLiteral("Design")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",QStringLiteral("Develop")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",QStringLiteral("Help")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
preview->addWidget(menu);
)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *menu = new EMegaMenu(preview);
            menu->setMaximumWidth(520);
            menu->setModel(QVariantList{QVariantMap{{"label",tr("DemoWorkspace")},{"children",QVariantList{QVariantMap{{"label",tr("Design")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",tr("DemoDevelop")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",tr("DemoHelp")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
            preview->addWidget(menu);
            auto *feedback = new EMessage(menu);
            feedback->setType(EStyle::Success);
            QObject::connect(menu, &EMegaMenu::command, feedback, [feedback](const QVariant &value, const QVariant &) { feedback->open(value.toString()); });
            cases.append({tr("PrimeMegaMenuCase4"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMegaMenu(preview);
menu->setMaximumWidth(520);
menu->setModel(QVariantList{QVariantMap{{"label",QStringLiteral("工作区")},{"children",QVariantList{QVariantMap{{"label",QStringLiteral("设计")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",QStringLiteral("开发")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",QStringLiteral("帮助")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
preview->addWidget(menu);
auto *feedback = new EMessage(menu);
feedback->setType(EStyle::Success);
QObject::connect(menu, &EMegaMenu::command, feedback, [feedback](const QVariant &value, const QVariant &) { feedback->open(value.toString()); });
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMegaMenu(preview);
menu->setMaximumWidth(520);
menu->setModel(QVariantList{QVariantMap{{"label",QStringLiteral("Workspace")},{"children",QVariantList{QVariantMap{{"label",QStringLiteral("Design")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",QStringLiteral("Develop")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",QStringLiteral("Help")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
preview->addWidget(menu);
auto *feedback = new EMessage(menu);
feedback->setType(EStyle::Success);
QObject::connect(menu, &EMegaMenu::command, feedback, [feedback](const QVariant &value, const QVariant &) { feedback->open(value.toString()); });
)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *menu = new EMegaMenu(preview);
            menu->setMaximumWidth(520);
            menu->setEnabled(false);
            menu->setModel(QVariantList{QVariantMap{{"label",tr("DemoWorkspace")},{"children",QVariantList{QVariantMap{{"label",tr("Design")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",tr("DemoDevelop")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",tr("DemoHelp")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
            preview->addWidget(menu);
            cases.append({tr("PrimeMegaMenuCase5"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMegaMenu(preview);
menu->setMaximumWidth(520);
menu->setEnabled(false);
menu->setModel(QVariantList{QVariantMap{{"label",QStringLiteral("工作区")},{"children",QVariantList{QVariantMap{{"label",QStringLiteral("设计")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",QStringLiteral("开发")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",QStringLiteral("帮助")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
preview->addWidget(menu);
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMegaMenu(preview);
menu->setMaximumWidth(520);
menu->setEnabled(false);
menu->setModel(QVariantList{QVariantMap{{"label",QStringLiteral("Workspace")},{"children",QVariantList{QVariantMap{{"label",QStringLiteral("Design")},{"children",QVariantList{QVariantMap{{"label","Assets"},{"command","assets"}},QVariantMap{{"label","Themes"},{"command","themes"}}}}},QVariantMap{{"label",QStringLiteral("Develop")},{"children",QVariantList{QVariantMap{{"label","Code"},{"command","code"}},QVariantMap{{"label","Build"},{"command","build"}}}}}}}},QVariantMap{{"label",QStringLiteral("Help")},{"children",QVariantList{QVariantMap{{"label","Learn"},{"children",QVariantList{QVariantMap{{"label","Docs"},{"command","docs"}}}}}}}}});
preview->addWidget(menu);
)CPP"), preview});
        }
        return cases;
    }
    return {};
}
