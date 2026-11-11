#include "ExampleCatalog.h"
#include "../../source/EUI.h"
#include "../../source/style/EControlStyle.h"

using namespace EUI;

QList<ExampleCase> navigationMenuExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "EMenu")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *menu = new EMenu(preview);
            menu->setDirection(Qt::Horizontal);
            menu->setModel(QVariantList{QVariantMap{{"index","workspace"},{"text",tr("Workspace")},{"children",QVariantList{QVariantMap{{"index","open"},{"text",tr("OpenProject")}},QVariantMap{{"index","recent"},{"text",tr("Recent")},{"children",QVariantList{QVariantMap{{"index","gallery"},{"text","EUI Gallery"}}}}}}}},QVariantMap{{"index","settings"},{"text",tr("Settings")}},QVariantMap{{"index","restricted"},{"text",tr("Restricted")},{"disabled",true}}});
            preview->addWidget(menu);
            cases.append({tr("NestedMenusAndOverflow"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMenu(preview);
menu->setDirection(Qt::Horizontal);
menu->setModel(QVariantList{QVariantMap{{"index","workspace"},{"text",QStringLiteral("工作区")},{"children",QVariantList{QVariantMap{{"index","open"},{"text",QStringLiteral("打开项目")}},QVariantMap{{"index","recent"},{"text",QStringLiteral("最近使用")},{"children",QVariantList{QVariantMap{{"index","gallery"},{"text","EUI Gallery"}}}}}}}},QVariantMap{{"index","settings"},{"text",QStringLiteral("设置")}},QVariantMap{{"index","restricted"},{"text",QStringLiteral("受限操作")},{"disabled",true}}});
preview->addWidget(menu);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMenu(preview);
menu->setDirection(Qt::Horizontal);
menu->setModel(QVariantList{QVariantMap{{"index","workspace"},{"text",QStringLiteral("Workspace")},{"children",QVariantList{QVariantMap{{"index","open"},{"text",QStringLiteral("Open project")}},QVariantMap{{"index","recent"},{"text",QStringLiteral("Recent")},{"children",QVariantList{QVariantMap{{"index","gallery"},{"text","EUI Gallery"}}}}}}}},QVariantMap{{"index","settings"},{"text",QStringLiteral("Settings")}},QVariantMap{{"index","restricted"},{"text",QStringLiteral("Restricted")},{"disabled",true}}});
preview->addWidget(menu);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(20);
            auto *row = new ESpace(preview);
            row->setWrap(false);
            row->setSize(24);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *menu = new EMenu(row);
            menu->setFixedWidth(260);
            menu->setCurrentIndex("home");
            menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",tr("MenuModelHome")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","workspace"},{"text",tr("MenuModelWorkspace2")},{"iconSource",int(EIcons::IconType::COMPASS)},{"children",QVariantList{QVariantMap{{"index","projects"},{"text",tr("MenuModelProjects")}},QVariantMap{{"index","reports"},{"text",tr("MenuModelReports")}}}}},QVariantMap{{"index","files"},{"text",tr("MenuModelFiles")},{"iconSource",int(EIcons::IconType::FOLDER)},{"children",QVariantList{QVariantMap{{"index","recent"},{"text",tr("MenuModelArchivedFiles")}},QVariantMap{{"index","archive"},{"text",tr("MenuModelArchive")},{"children",QVariantList{QVariantMap{{"index","year-2026"},{"text",tr("MenuModelValue2026")}}}}}}}},QVariantMap{{"index","disabled"},{"text",tr("MenuModelDisabledMenu")},{"disabled",true}}});
            row->addWidget(menu);
            auto *column = new EContainer(row);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            column->contentLayout()->setAlignment(Qt::AlignTop);
            column->setSpacing(14);
            row->addWidget(column);
            auto *selection = new EText(tr("CurrentSelection1").arg(tr("Home")), column);
            auto *path = new EText(tr("CurrentPath1").arg(menu->currentIndex()), column);
            auto *expanded = new EText(tr("ExpandedItems1").arg(menu->openedIndexes().join(tr("Symbol8"))), column);
            for (auto *text : {selection, path, expanded})
            {
                text->setColor(ETheme::instance()->text());
                column->addWidget(text);
            }
            auto *open = new EButton(tr("ExpandWorkspace"), column);
            auto *select = new EButton(tr("SelectProjects"), column);
            auto *close = new EButton(tr("CloseWorkspace"), column);
            column->addWidget(open);
            column->addWidget(select);
            column->addWidget(close);
            QObject::connect(open, &EButton::clicked, menu, [menu] { menu->open("workspace"); });
            QObject::connect(select, &EButton::clicked, menu, [menu] { menu->select("projects"); });
            QObject::connect(close, &EButton::clicked, menu, [menu] { menu->close("workspace"); });
            auto refresh = [menu, path, expanded, pathText = tr("CurrentPath1"), expandedText = tr("ExpandedItems1"), separator = tr("Symbol8")] {
                path->setText(pathText.arg(menu->currentIndex()));
                expanded->setText(expandedText.arg(menu->openedIndexes().join(separator)));
            };
            QObject::connect(menu, &EMenu::branchOpened, column, refresh);
            QObject::connect(menu, &EMenu::branchClosed, column, refresh);
            auto *horizontal = new EMenu(preview);
            horizontal->setDirection(Qt::Horizontal);
            horizontal->setStyleType(EStyle::Success);
            horizontal->setCurrentIndex("products");
            horizontal->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            horizontal->setModel(QVariantList{QVariantMap{{"index","products"},{"text",tr("MenuModelProducts")},{"iconSource",int(EIcons::IconType::STAR)}},QVariantMap{{"index","solutions"},{"text",tr("MenuModelSolutions")},{"iconSource",int(EIcons::IconType::COMPASS)}},QVariantMap{{"index","support"},{"text",tr("MenuModelSupport")},{"iconSource",int(EIcons::IconType::BELL)}}});
            preview->addWidget(horizontal);
            for (auto *entry : {menu, horizontal})
                QObject::connect(entry, &EMenu::itemSelected, selection, [selection, refresh, format = tr("CurrentSelection1")](const QString &, const QStringList &, const QVariant &item) {
                    selection->setText(format.arg(item.toMap().value("text").toString()));
                    refresh();
                });
            auto *collapsed = new EMenu(preview);
            collapsed->setFixedWidth(64);
            collapsed->setIndent(18);
            collapsed->setIconSize(20);
            collapsed->setDuration(260);
            collapsed->setCollapse(true);
            collapsed->setItemHeight(48);
            collapsed->setUniqueOpened(false);
            collapsed->setStyleType(EStyle::Warning);
            collapsed->setCurrentIndex("favorites");
            collapsed->setTextColor(EControlStyle::tokens().textPrimary);
            collapsed->setModel(QVariantList{QVariantMap{{"index","favorites"},{"text",tr("MenuModelFavorites")},{"iconSource",int(EIcons::IconType::STAR)}},QVariantMap{{"index","notifications"},{"text",tr("MenuModelNotifications")},{"iconSource",int(EIcons::IconType::BELL)}}});
            preview->addWidget(collapsed);
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <style/EControlStyle.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *row = new ESpace(preview);
row->setWrap(false);
row->setSize(24);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *menu = new EMenu(row);
menu->setFixedWidth(260);
menu->setCurrentIndex("home");
menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",QStringLiteral("首页")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","workspace"},{"text",QStringLiteral("工作台")},{"iconSource",int(EIcons::IconType::COMPASS)},{"children",QVariantList{QVariantMap{{"index","projects"},{"text",QStringLiteral("项目")}},QVariantMap{{"index","reports"},{"text",QStringLiteral("报表")}}}}},QVariantMap{{"index","files"},{"text",QStringLiteral("文件")},{"iconSource",int(EIcons::IconType::FOLDER)},{"children",QVariantList{QVariantMap{{"index","recent"},{"text",QStringLiteral("最近文件")}},QVariantMap{{"index","archive"},{"text",QStringLiteral("归档")},{"children",QVariantList{QVariantMap{{"index","year-2026"},{"text",QStringLiteral("2026")}}}}}}}},QVariantMap{{"index","disabled"},{"text",QStringLiteral("禁用菜单")},{"disabled",true}}});
row->addWidget(menu);
auto *column = new EContainer(row);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
column->contentLayout()->setAlignment(Qt::AlignTop);
column->setSpacing(14);
row->addWidget(column);
auto *selection = new EText(QStringLiteral("当前选择：%1").arg(QStringLiteral("首页")), column);
auto *path = new EText(QStringLiteral("当前索引：%1").arg(menu->currentIndex()), column);
auto *expanded = new EText(QStringLiteral("展开项：%1").arg(menu->openedIndexes().join(QStringLiteral(", "))), column);
for (auto *text : {selection, path, expanded})
{
    text->setColor(ETheme::instance()->text());
    column->addWidget(text);
}
auto *open = new EButton(QStringLiteral("展开工作台"), column);
auto *select = new EButton(QStringLiteral("选择项目"), column);
auto *close = new EButton(QStringLiteral("关闭工作台"), column);
column->addWidget(open);
column->addWidget(select);
column->addWidget(close);
QObject::connect(open, &EButton::clicked, menu, [menu] { menu->open("workspace"); });
QObject::connect(select, &EButton::clicked, menu, [menu] { menu->select("projects"); });
QObject::connect(close, &EButton::clicked, menu, [menu] { menu->close("workspace"); });
auto refresh = [menu, path, expanded, pathText = QStringLiteral("当前索引：%1"), expandedText = QStringLiteral("展开项：%1"), separator = QStringLiteral(", ")] {
    path->setText(pathText.arg(menu->currentIndex()));
    expanded->setText(expandedText.arg(menu->openedIndexes().join(separator)));
};
QObject::connect(menu, &EMenu::branchOpened, column, refresh);
QObject::connect(menu, &EMenu::branchClosed, column, refresh);
auto *horizontal = new EMenu(preview);
horizontal->setDirection(Qt::Horizontal);
horizontal->setStyleType(EStyle::Success);
horizontal->setCurrentIndex("products");
horizontal->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
horizontal->setModel(QVariantList{QVariantMap{{"index","products"},{"text",QStringLiteral("产品")},{"iconSource",int(EIcons::IconType::STAR)}},QVariantMap{{"index","solutions"},{"text",QStringLiteral("解决方案")},{"iconSource",int(EIcons::IconType::COMPASS)}},QVariantMap{{"index","support"},{"text",QStringLiteral("支持")},{"iconSource",int(EIcons::IconType::BELL)}}});
preview->addWidget(horizontal);
for (auto *entry : {menu, horizontal})
    QObject::connect(entry, &EMenu::itemSelected, selection, [selection, refresh, format = QStringLiteral("当前选择：%1")](const QString &, const QStringList &, const QVariant &item) {
        selection->setText(format.arg(item.toMap().value("text").toString()));
        refresh();
    });
auto *collapsed = new EMenu(preview);
collapsed->setFixedWidth(64);
collapsed->setIndent(18);
collapsed->setIconSize(20);
collapsed->setDuration(260);
collapsed->setCollapse(true);
collapsed->setItemHeight(48);
collapsed->setUniqueOpened(false);
collapsed->setStyleType(EStyle::Warning);
collapsed->setCurrentIndex("favorites");
collapsed->setTextColor(EControlStyle::tokens().textPrimary);
collapsed->setModel(QVariantList{QVariantMap{{"index","favorites"},{"text",QStringLiteral("收藏")},{"iconSource",int(EIcons::IconType::STAR)}},QVariantMap{{"index","notifications"},{"text",QStringLiteral("通知")},{"iconSource",int(EIcons::IconType::BELL)}}});
preview->addWidget(collapsed);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <style/EControlStyle.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *row = new ESpace(preview);
row->setWrap(false);
row->setSize(24);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *menu = new EMenu(row);
menu->setFixedWidth(260);
menu->setCurrentIndex("home");
menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",QStringLiteral("Home")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","workspace"},{"text",QStringLiteral("Workspace")},{"iconSource",int(EIcons::IconType::COMPASS)},{"children",QVariantList{QVariantMap{{"index","projects"},{"text",QStringLiteral("Projects")}},QVariantMap{{"index","reports"},{"text",QStringLiteral("Reports")}}}}},QVariantMap{{"index","files"},{"text",QStringLiteral("Files")},{"iconSource",int(EIcons::IconType::FOLDER)},{"children",QVariantList{QVariantMap{{"index","recent"},{"text",QStringLiteral("Archived files")}},QVariantMap{{"index","archive"},{"text",QStringLiteral("Archive")},{"children",QVariantList{QVariantMap{{"index","year-2026"},{"text",QStringLiteral("2026")}}}}}}}},QVariantMap{{"index","disabled"},{"text",QStringLiteral("Disabled menu")},{"disabled",true}}});
row->addWidget(menu);
auto *column = new EContainer(row);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
column->contentLayout()->setAlignment(Qt::AlignTop);
column->setSpacing(14);
row->addWidget(column);
auto *selection = new EText(QStringLiteral("Current selection: %1").arg(QStringLiteral("Home")), column);
auto *path = new EText(QStringLiteral("Current path: %1").arg(menu->currentIndex()), column);
auto *expanded = new EText(QStringLiteral("Expanded items: %1").arg(menu->openedIndexes().join(QStringLiteral(", "))), column);
for (auto *text : {selection, path, expanded})
{
    text->setColor(ETheme::instance()->text());
    column->addWidget(text);
}
auto *open = new EButton(QStringLiteral("Expand workspace"), column);
auto *select = new EButton(QStringLiteral("Select projects"), column);
auto *close = new EButton(QStringLiteral("Close workspace"), column);
column->addWidget(open);
column->addWidget(select);
column->addWidget(close);
QObject::connect(open, &EButton::clicked, menu, [menu] { menu->open("workspace"); });
QObject::connect(select, &EButton::clicked, menu, [menu] { menu->select("projects"); });
QObject::connect(close, &EButton::clicked, menu, [menu] { menu->close("workspace"); });
auto refresh = [menu, path, expanded, pathText = QStringLiteral("Current path: %1"), expandedText = QStringLiteral("Expanded items: %1"), separator = QStringLiteral(", ")] {
    path->setText(pathText.arg(menu->currentIndex()));
    expanded->setText(expandedText.arg(menu->openedIndexes().join(separator)));
};
QObject::connect(menu, &EMenu::branchOpened, column, refresh);
QObject::connect(menu, &EMenu::branchClosed, column, refresh);
auto *horizontal = new EMenu(preview);
horizontal->setDirection(Qt::Horizontal);
horizontal->setStyleType(EStyle::Success);
horizontal->setCurrentIndex("products");
horizontal->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
horizontal->setModel(QVariantList{QVariantMap{{"index","products"},{"text",QStringLiteral("Products")},{"iconSource",int(EIcons::IconType::STAR)}},QVariantMap{{"index","solutions"},{"text",QStringLiteral("Solutions")},{"iconSource",int(EIcons::IconType::COMPASS)}},QVariantMap{{"index","support"},{"text",QStringLiteral("Support")},{"iconSource",int(EIcons::IconType::BELL)}}});
preview->addWidget(horizontal);
for (auto *entry : {menu, horizontal})
    QObject::connect(entry, &EMenu::itemSelected, selection, [selection, refresh, format = QStringLiteral("Current selection: %1")](const QString &, const QStringList &, const QVariant &item) {
        selection->setText(format.arg(item.toMap().value("text").toString()));
        refresh();
    });
auto *collapsed = new EMenu(preview);
collapsed->setFixedWidth(64);
collapsed->setIndent(18);
collapsed->setIconSize(20);
collapsed->setDuration(260);
collapsed->setCollapse(true);
collapsed->setItemHeight(48);
collapsed->setUniqueOpened(false);
collapsed->setStyleType(EStyle::Warning);
collapsed->setCurrentIndex("favorites");
collapsed->setTextColor(EControlStyle::tokens().textPrimary);
collapsed->setModel(QVariantList{QVariantMap{{"index","favorites"},{"text",QStringLiteral("Favorites")},{"iconSource",int(EIcons::IconType::STAR)}},QVariantMap{{"index","notifications"},{"text",QStringLiteral("Notifications")},{"iconSource",int(EIcons::IconType::BELL)}}});
preview->addWidget(collapsed);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *menu = new EMenu(preview);
            menu->setDirection(Qt::Horizontal);
            menu->setCurrentIndex("home");
            menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",tr("Overview")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","work"},{"text",tr("Workspace")},{"children",QVariantList{QVariantMap{{"index","design"},{"text",tr("Design")}},QVariantMap{{"index","dev"},{"text",tr("Engineering")}}}}},QVariantMap{{"index","locked"},{"text",tr("Archived")},{"disabled",true}}});
            preview->addWidget(menu);
            cases.append({tr("HorizontalMenu"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMenu(preview);
menu->setDirection(Qt::Horizontal);
menu->setCurrentIndex("home");
menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",QStringLiteral("概览")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","work"},{"text",QStringLiteral("工作区")},{"children",QVariantList{QVariantMap{{"index","design"},{"text",QStringLiteral("设计")}},QVariantMap{{"index","dev"},{"text",QStringLiteral("开发")}}}}},QVariantMap{{"index","locked"},{"text",QStringLiteral("归档")},{"disabled",true}}});
preview->addWidget(menu);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMenu(preview);
menu->setDirection(Qt::Horizontal);
menu->setCurrentIndex("home");
menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",QStringLiteral("Overview")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","work"},{"text",QStringLiteral("Workspace")},{"children",QVariantList{QVariantMap{{"index","design"},{"text",QStringLiteral("Design")}},QVariantMap{{"index","dev"},{"text",QStringLiteral("Engineering")}}}}},QVariantMap{{"index","locked"},{"text",QStringLiteral("Archived")},{"disabled",true}}});
preview->addWidget(menu);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *collapse = new ESwitch(preview);
            collapse->setText(tr("CollapseMenu"));
            preview->addWidget(collapse);
            auto *menu = new EMenu(preview);
            menu->setFixedWidth(480);
            menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",tr("Overview")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","work"},{"text",tr("Workspace")},{"children",QVariantList{QVariantMap{{"index","design"},{"text",tr("Design")}},QVariantMap{{"index","dev"},{"text",tr("Engineering")}}}}},QVariantMap{{"index","locked"},{"text",tr("Archived")},{"disabled",true}}});
            preview->addWidget(menu);
            QObject::connect(collapse, &ESwitch::toggled, menu, &EMenu::setCollapse);
            cases.append({tr("CollapsibleMenu"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *collapse = new ESwitch(preview);
collapse->setText(QStringLiteral("折叠菜单"));
preview->addWidget(collapse);
auto *menu = new EMenu(preview);
menu->setFixedWidth(480);
menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",QStringLiteral("概览")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","work"},{"text",QStringLiteral("工作区")},{"children",QVariantList{QVariantMap{{"index","design"},{"text",QStringLiteral("设计")}},QVariantMap{{"index","dev"},{"text",QStringLiteral("开发")}}}}},QVariantMap{{"index","locked"},{"text",QStringLiteral("归档")},{"disabled",true}}});
preview->addWidget(menu);
QObject::connect(collapse, &ESwitch::toggled, menu, &EMenu::setCollapse);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *collapse = new ESwitch(preview);
collapse->setText(QStringLiteral("Collapse menu"));
preview->addWidget(collapse);
auto *menu = new EMenu(preview);
menu->setFixedWidth(480);
menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",QStringLiteral("Overview")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","work"},{"text",QStringLiteral("Workspace")},{"children",QVariantList{QVariantMap{{"index","design"},{"text",QStringLiteral("Design")}},QVariantMap{{"index","dev"},{"text",QStringLiteral("Engineering")}}}}},QVariantMap{{"index","locked"},{"text",QStringLiteral("Archived")},{"disabled",true}}});
preview->addWidget(menu);
QObject::connect(collapse, &ESwitch::toggled, menu, &EMenu::setCollapse);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *menu = new EMenu(preview);
            menu->setFixedWidth(480);
            menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",tr("Overview")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","work"},{"text",tr("Workspace")},{"children",QVariantList{QVariantMap{{"index","design"},{"text",tr("Design")}},QVariantMap{{"index","dev"},{"text",tr("Engineering")}}}}},QVariantMap{{"index","locked"},{"text",tr("Archived")},{"disabled",true}}});
            menu->setCurrentIndex("design");
            menu->setOpenedIndexes({"work"});
            menu->setActiveTextColor(QColor("#67c23a"));
            preview->addWidget(menu);
            cases.append({tr("MenuInitialState"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMenu(preview);
menu->setFixedWidth(480);
menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",QStringLiteral("概览")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","work"},{"text",QStringLiteral("工作区")},{"children",QVariantList{QVariantMap{{"index","design"},{"text",QStringLiteral("设计")}},QVariantMap{{"index","dev"},{"text",QStringLiteral("开发")}}}}},QVariantMap{{"index","locked"},{"text",QStringLiteral("归档")},{"disabled",true}}});
menu->setCurrentIndex("design");
menu->setOpenedIndexes({"work"});
menu->setActiveTextColor(QColor("#67c23a"));
preview->addWidget(menu);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *menu = new EMenu(preview);
menu->setFixedWidth(480);
menu->setModel(QVariantList{QVariantMap{{"index","home"},{"text",QStringLiteral("Overview")},{"iconSource",int(EIcons::IconType::HOUSE)}},QVariantMap{{"index","work"},{"text",QStringLiteral("Workspace")},{"children",QVariantList{QVariantMap{{"index","design"},{"text",QStringLiteral("Design")}},QVariantMap{{"index","dev"},{"text",QStringLiteral("Engineering")}}}}},QVariantMap{{"index","locked"},{"text",QStringLiteral("Archived")},{"disabled",true}}});
menu->setCurrentIndex("design");
menu->setOpenedIndexes({"work"});
menu->setActiveTextColor(QColor("#67c23a"));
preview->addWidget(menu);)CPP"), preview});
        }
        return cases;
    }
    if (name == "EMenuBar")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *bar = new EMenuBar(preview);
            bar->setModel({QVariantMap{{"text",tr("File")},{"children",QVariantList{QVariantMap{{"index","new"},{"text",tr("New")}},QVariantMap{{"index","open"},{"text",tr("Open")}}}}},QVariantMap{{"text",tr("Edit")},{"children",QVariantList{QVariantMap{{"index","copy"},{"text",tr("Copy")}},QVariantMap{{"index","paste"},{"text",tr("Paste")},{"disabled",true}}}}}});
            preview->addWidget(bar);
            auto *result = new EText(tr("Waiting"), preview);
            result->setColor(ETheme::instance()->text());
            preview->setSpacing(20);
            preview->addWidget(result);
            QObject::connect(bar, &EMenuBar::command, result, [result](const QString &, const QVariant &item) { result->setText(item.toMap().value("text").toString()); });
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *bar = new EMenuBar(preview);
bar->setModel({QVariantMap{{"text",QStringLiteral("文件")},{"children",QVariantList{QVariantMap{{"index","new"},{"text",QStringLiteral("新建")}},QVariantMap{{"index","open"},{"text",QStringLiteral("打开")}}}}},QVariantMap{{"text",QStringLiteral("编辑")},{"children",QVariantList{QVariantMap{{"index","copy"},{"text",QStringLiteral("复制")}},QVariantMap{{"index","paste"},{"text",QStringLiteral("粘贴")},{"disabled",true}}}}}});
preview->addWidget(bar);
auto *result = new EText(QStringLiteral("等待操作"), preview);
result->setColor(ETheme::instance()->text());
preview->setSpacing(20);
preview->addWidget(result);
QObject::connect(bar, &EMenuBar::command, result, [result](const QString &, const QVariant &item) { result->setText(item.toMap().value("text").toString()); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *bar = new EMenuBar(preview);
bar->setModel({QVariantMap{{"text",QStringLiteral("File")},{"children",QVariantList{QVariantMap{{"index","new"},{"text",QStringLiteral("New")}},QVariantMap{{"index","open"},{"text",QStringLiteral("Open")}}}}},QVariantMap{{"text",QStringLiteral("Edit")},{"children",QVariantList{QVariantMap{{"index","copy"},{"text",QStringLiteral("Copy")}},QVariantMap{{"index","paste"},{"text",QStringLiteral("Paste")},{"disabled",true}}}}}});
preview->addWidget(bar);
auto *result = new EText(QStringLiteral("Waiting for an action"), preview);
result->setColor(ETheme::instance()->text());
preview->setSpacing(20);
preview->addWidget(result);
QObject::connect(bar, &EMenuBar::command, result, [result](const QString &, const QVariant &item) { result->setText(item.toMap().value("text").toString()); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *bar = new EMenuBar(preview);
            bar->setFixedWidth(480);
            bar->setModel({QVariantMap{{"text",tr("File")},{"children",QVariantList{QVariantMap{{"index","new"},{"text",tr("New")},{"shortcut","Ctrl+N"}},QVariantMap{{"index","save"},{"text",tr("CoreSampleSave")},{"shortcut","Ctrl+S"}},QVariantMap{{"index","close"},{"text",tr("Close")},{"divided",true}}}}},QVariantMap{{"text",tr("Edit")},{"children",QVariantList{QVariantMap{{"index","copy"},{"text",tr("Copy")}}}}}});
            preview->addWidget(bar);
            auto *result = new EText(tr("ChooseACommand"), preview);
            preview->addWidget(result);
            QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });
            cases.append({tr("MenuShortcuts"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *bar = new EMenuBar(preview);
bar->setFixedWidth(480);
bar->setModel({QVariantMap{{"text",QStringLiteral("文件")},{"children",QVariantList{QVariantMap{{"index","new"},{"text",QStringLiteral("新建")},{"shortcut","Ctrl+N"}},QVariantMap{{"index","save"},{"text",QStringLiteral("保存")},{"shortcut","Ctrl+S"}},QVariantMap{{"index","close"},{"text",QStringLiteral("关闭")},{"divided",true}}}}},QVariantMap{{"text",QStringLiteral("编辑")},{"children",QVariantList{QVariantMap{{"index","copy"},{"text",QStringLiteral("复制")}}}}}});
preview->addWidget(bar);
auto *result = new EText(QStringLiteral("选择一个命令"), preview);
preview->addWidget(result);
QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *bar = new EMenuBar(preview);
bar->setFixedWidth(480);
bar->setModel({QVariantMap{{"text",QStringLiteral("File")},{"children",QVariantList{QVariantMap{{"index","new"},{"text",QStringLiteral("New")},{"shortcut","Ctrl+N"}},QVariantMap{{"index","save"},{"text",QStringLiteral("Save")},{"shortcut","Ctrl+S"}},QVariantMap{{"index","close"},{"text",QStringLiteral("Close")},{"divided",true}}}}},QVariantMap{{"text",QStringLiteral("Edit")},{"children",QVariantList{QVariantMap{{"index","copy"},{"text",QStringLiteral("Copy")}}}}}});
preview->addWidget(bar);
auto *result = new EText(QStringLiteral("Choose a command"), preview);
preview->addWidget(result);
QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *bar = new EMenuBar(preview);
            bar->setFixedWidth(480);
            bar->setModel({QVariantMap{{"text",tr("Project")},{"children",QVariantList{QVariantMap{{"index","open"},{"text",tr("Open")}},QVariantMap{{"index","locked"},{"text",tr("Archived")},{"disabled",true}}}}}});
            preview->addWidget(bar);
            auto *result = new EText(tr("ChooseACommand"), preview);
            preview->addWidget(result);
            QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });
            cases.append({tr("DisabledCommands"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *bar = new EMenuBar(preview);
bar->setFixedWidth(480);
bar->setModel({QVariantMap{{"text",QStringLiteral("项目")},{"children",QVariantList{QVariantMap{{"index","open"},{"text",QStringLiteral("打开")}},QVariantMap{{"index","locked"},{"text",QStringLiteral("归档")},{"disabled",true}}}}}});
preview->addWidget(bar);
auto *result = new EText(QStringLiteral("选择一个命令"), preview);
preview->addWidget(result);
QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *bar = new EMenuBar(preview);
bar->setFixedWidth(480);
bar->setModel({QVariantMap{{"text",QStringLiteral("Project")},{"children",QVariantList{QVariantMap{{"index","open"},{"text",QStringLiteral("Open")}},QVariantMap{{"index","locked"},{"text",QStringLiteral("Archived")},{"disabled",true}}}}}});
preview->addWidget(bar);
auto *result = new EText(QStringLiteral("Choose a command"), preview);
preview->addWidget(result);
QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *bar = new EMenuBar(preview);
            bar->setFixedWidth(480);
            bar->setModel({QVariantMap{{"text",tr("Tools")},{"children",QVariantList{QVariantMap{{"text",tr("TableExport")},{"children",QVariantList{QVariantMap{{"index","png"},{"text","PNG"}},QVariantMap{{"index","svg"},{"text","SVG"}}}}}}}}});
            preview->addWidget(bar);
            auto *result = new EText(tr("ChooseACommand"), preview);
            preview->addWidget(result);
            QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });
            cases.append({tr("NestedMenus"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *bar = new EMenuBar(preview);
bar->setFixedWidth(480);
bar->setModel({QVariantMap{{"text",QStringLiteral("工具")},{"children",QVariantList{QVariantMap{{"text",QStringLiteral("导出")},{"children",QVariantList{QVariantMap{{"index","png"},{"text","PNG"}},QVariantMap{{"index","svg"},{"text","SVG"}}}}}}}}});
preview->addWidget(bar);
auto *result = new EText(QStringLiteral("选择一个命令"), preview);
preview->addWidget(result);
QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *bar = new EMenuBar(preview);
bar->setFixedWidth(480);
bar->setModel({QVariantMap{{"text",QStringLiteral("Tools")},{"children",QVariantList{QVariantMap{{"text",QStringLiteral("Export")},{"children",QVariantList{QVariantMap{{"index","png"},{"text","PNG"}},QVariantMap{{"index","svg"},{"text","SVG"}}}}}}}}});
preview->addWidget(bar);
auto *result = new EText(QStringLiteral("Choose a command"), preview);
preview->addWidget(result);
QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *bar = new EMenuBar(preview);
            bar->setFixedWidth(480);
            bar->setModel({QVariantMap{{"text",tr("View2")},{"children",QVariantList{QVariantMap{{"index","light"},{"text",tr("Light2")}},QVariantMap{{"index","dark"},{"text",tr("Dark3")}}}}}});
            preview->addWidget(bar);
            auto *result = new EText(tr("ChooseACommand"), preview);
            preview->addWidget(result);
            QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });
            cases.append({tr("CommandFeedback"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *bar = new EMenuBar(preview);
bar->setFixedWidth(480);
bar->setModel({QVariantMap{{"text",QStringLiteral("视图")},{"children",QVariantList{QVariantMap{{"index","light"},{"text",QStringLiteral("浅色")}},QVariantMap{{"index","dark"},{"text",QStringLiteral("深色")}}}}}});
preview->addWidget(bar);
auto *result = new EText(QStringLiteral("选择一个命令"), preview);
preview->addWidget(result);
QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *bar = new EMenuBar(preview);
bar->setFixedWidth(480);
bar->setModel({QVariantMap{{"text",QStringLiteral("View")},{"children",QVariantList{QVariantMap{{"index","light"},{"text",QStringLiteral("Light")}},QVariantMap{{"index","dark"},{"text",QStringLiteral("Dark")}}}}}});
preview->addWidget(bar);
auto *result = new EText(QStringLiteral("Choose a command"), preview);
preview->addWidget(result);
QObject::connect(bar, &EMenuBar::command, result, [result](const QString &index, const QVariant &) { result->setText(index); });)CPP"), preview});
        }
        return cases;
    }
    if (name == "EDropdown")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *dropdown = new EDropdown(preview);
            dropdown->setText(tr("MoreActions"));
            dropdown->setModel({QVariantMap{{"text",tr("Edit")},{"command","edit"}},QVariantMap{{"text",tr("Copy")},{"command","copy"}},QVariantMap{{"text",tr("Delete")},{"command","delete"},{"disabled",true}}});
            preview->addWidget(dropdown);
            auto *result = new EText(tr("SelectAnAction"), preview);
            result->setColor(ETheme::instance()->text());
            preview->setSpacing(20);
            preview->addWidget(result);
            QObject::connect(dropdown, &EDropdown::command, result, [result, prefix = tr("Execute")](const QVariant &value, const QVariant &) { result->setText(prefix + value.toString()); });
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *dropdown = new EDropdown(preview);
dropdown->setText(QStringLiteral("更多操作"));
dropdown->setModel({QVariantMap{{"text",QStringLiteral("编辑")},{"command","edit"}},QVariantMap{{"text",QStringLiteral("复制")},{"command","copy"}},QVariantMap{{"text",QStringLiteral("删除")},{"command","delete"},{"disabled",true}}});
preview->addWidget(dropdown);
auto *result = new EText(QStringLiteral("请选择一项操作"), preview);
result->setColor(ETheme::instance()->text());
preview->setSpacing(20);
preview->addWidget(result);
QObject::connect(dropdown, &EDropdown::command, result, [result, prefix = QStringLiteral("执行：")](const QVariant &value, const QVariant &) { result->setText(prefix + value.toString()); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *dropdown = new EDropdown(preview);
dropdown->setText(QStringLiteral("More actions"));
dropdown->setModel({QVariantMap{{"text",QStringLiteral("Edit")},{"command","edit"}},QVariantMap{{"text",QStringLiteral("Copy")},{"command","copy"}},QVariantMap{{"text",QStringLiteral("Delete")},{"command","delete"},{"disabled",true}}});
preview->addWidget(dropdown);
auto *result = new EText(QStringLiteral("Select an action"), preview);
result->setColor(ETheme::instance()->text());
preview->setSpacing(20);
preview->addWidget(result);
QObject::connect(dropdown, &EDropdown::command, result, [result, prefix = QStringLiteral("Execute: ")](const QVariant &value, const QVariant &) { result->setText(prefix + value.toString()); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *dropdown = new EDropdown(preview);
            dropdown->setText(tr("ProjectActions"));
            dropdown->setSplitButton(true);
            dropdown->setModel({QVariantMap{{"text",tr("Edit")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",tr("Copy")},{"command","copy"}},QVariantMap{{"text",tr("Delete")},{"command","delete"},{"divided",true},{"disabled",true}}});
            preview->addWidget(dropdown);
            auto *result = new EText(tr("WaitingForAnAction"), preview);
            preview->addWidget(result);
            QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });
            cases.append({tr("SplitButton"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *dropdown = new EDropdown(preview);
dropdown->setText(QStringLiteral("项目操作"));
dropdown->setSplitButton(true);
dropdown->setModel({QVariantMap{{"text",QStringLiteral("编辑")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",QStringLiteral("复制")},{"command","copy"}},QVariantMap{{"text",QStringLiteral("删除")},{"command","delete"},{"divided",true},{"disabled",true}}});
preview->addWidget(dropdown);
auto *result = new EText(QStringLiteral("等待操作"), preview);
preview->addWidget(result);
QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *dropdown = new EDropdown(preview);
dropdown->setText(QStringLiteral("Project actions"));
dropdown->setSplitButton(true);
dropdown->setModel({QVariantMap{{"text",QStringLiteral("Edit")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",QStringLiteral("Copy")},{"command","copy"}},QVariantMap{{"text",QStringLiteral("Delete")},{"command","delete"},{"divided",true},{"disabled",true}}});
preview->addWidget(dropdown);
auto *result = new EText(QStringLiteral("Waiting for an action"), preview);
preview->addWidget(result);
QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *dropdown = new EDropdown(preview);
            dropdown->setText(tr("ProjectActions"));
            dropdown->setTrigger("hover");
            dropdown->setShowTimeout(150);
            dropdown->setHideTimeout(300);
            dropdown->setModel({QVariantMap{{"text",tr("Edit")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",tr("Copy")},{"command","copy"}},QVariantMap{{"text",tr("Delete")},{"command","delete"},{"divided",true},{"disabled",true}}});
            preview->addWidget(dropdown);
            auto *result = new EText(tr("WaitingForAnAction"), preview);
            preview->addWidget(result);
            QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });
            cases.append({tr("HoverDropdown"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *dropdown = new EDropdown(preview);
dropdown->setText(QStringLiteral("项目操作"));
dropdown->setTrigger("hover");
dropdown->setShowTimeout(150);
dropdown->setHideTimeout(300);
dropdown->setModel({QVariantMap{{"text",QStringLiteral("编辑")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",QStringLiteral("复制")},{"command","copy"}},QVariantMap{{"text",QStringLiteral("删除")},{"command","delete"},{"divided",true},{"disabled",true}}});
preview->addWidget(dropdown);
auto *result = new EText(QStringLiteral("等待操作"), preview);
preview->addWidget(result);
QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *dropdown = new EDropdown(preview);
dropdown->setText(QStringLiteral("Project actions"));
dropdown->setTrigger("hover");
dropdown->setShowTimeout(150);
dropdown->setHideTimeout(300);
dropdown->setModel({QVariantMap{{"text",QStringLiteral("Edit")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",QStringLiteral("Copy")},{"command","copy"}},QVariantMap{{"text",QStringLiteral("Delete")},{"command","delete"},{"divided",true},{"disabled",true}}});
preview->addWidget(dropdown);
auto *result = new EText(QStringLiteral("Waiting for an action"), preview);
preview->addWidget(result);
QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *dropdown = new EDropdown(preview);
            dropdown->setText(tr("ProjectActions"));
            dropdown->setMaxHeight(140);
            dropdown->setMenuWidth(240);
            dropdown->setShowArrow(true);
            dropdown->setModel({QVariantMap{{"text",tr("Edit")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",tr("Copy")},{"command","copy"}},QVariantMap{{"text",tr("Delete")},{"command","delete"},{"divided",true},{"disabled",true}}});
            preview->addWidget(dropdown);
            auto *result = new EText(tr("WaitingForAnAction"), preview);
            preview->addWidget(result);
            QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });
            cases.append({tr("DropdownSizing"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *dropdown = new EDropdown(preview);
dropdown->setText(QStringLiteral("项目操作"));
dropdown->setMaxHeight(140);
dropdown->setMenuWidth(240);
dropdown->setShowArrow(true);
dropdown->setModel({QVariantMap{{"text",QStringLiteral("编辑")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",QStringLiteral("复制")},{"command","copy"}},QVariantMap{{"text",QStringLiteral("删除")},{"command","delete"},{"divided",true},{"disabled",true}}});
preview->addWidget(dropdown);
auto *result = new EText(QStringLiteral("等待操作"), preview);
preview->addWidget(result);
QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *dropdown = new EDropdown(preview);
dropdown->setText(QStringLiteral("Project actions"));
dropdown->setMaxHeight(140);
dropdown->setMenuWidth(240);
dropdown->setShowArrow(true);
dropdown->setModel({QVariantMap{{"text",QStringLiteral("Edit")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",QStringLiteral("Copy")},{"command","copy"}},QVariantMap{{"text",QStringLiteral("Delete")},{"command","delete"},{"divided",true},{"disabled",true}}});
preview->addWidget(dropdown);
auto *result = new EText(QStringLiteral("Waiting for an action"), preview);
preview->addWidget(result);
QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *dropdown = new EDropdown(preview);
            dropdown->setText(tr("ProjectActions"));
            dropdown->setHideOnClick(false);
            dropdown->setModel({QVariantMap{{"text",tr("Edit")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",tr("Copy")},{"command","copy"}},QVariantMap{{"text",tr("Delete")},{"command","delete"},{"divided",true},{"disabled",true}}});
            preview->addWidget(dropdown);
            auto *result = new EText(tr("WaitingForAnAction"), preview);
            preview->addWidget(result);
            QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });
            cases.append({tr("PersistentDropdown"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *dropdown = new EDropdown(preview);
dropdown->setText(QStringLiteral("项目操作"));
dropdown->setHideOnClick(false);
dropdown->setModel({QVariantMap{{"text",QStringLiteral("编辑")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",QStringLiteral("复制")},{"command","copy"}},QVariantMap{{"text",QStringLiteral("删除")},{"command","delete"},{"divided",true},{"disabled",true}}});
preview->addWidget(dropdown);
auto *result = new EText(QStringLiteral("等待操作"), preview);
preview->addWidget(result);
QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *dropdown = new EDropdown(preview);
dropdown->setText(QStringLiteral("Project actions"));
dropdown->setHideOnClick(false);
dropdown->setModel({QVariantMap{{"text",QStringLiteral("Edit")},{"command","edit"},{"iconSource",int(EIcons::IconType::PENCIL)}},QVariantMap{{"text",QStringLiteral("Copy")},{"command","copy"}},QVariantMap{{"text",QStringLiteral("Delete")},{"command","delete"},{"divided",true},{"disabled",true}}});
preview->addWidget(dropdown);
auto *result = new EText(QStringLiteral("Waiting for an action"), preview);
preview->addWidget(result);
QObject::connect(dropdown, &EDropdown::command, result, [result](const QVariant &value, const QVariant &) { result->setText(value.toString()); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *host = new ERectangle(preview);
            host->setFixedSize(420, 100);
            host->setColor(EControlStyle::tokens().surfaceHover);
            preview->addWidget(host);
            auto *text = new EText(QStringLiteral("Right-click anywhere"), host);
            text->setAlignment(Qt::AlignCenter);
            text->setGeometry(host->rect());
            auto *dropdown = new EDropdown(host);
            dropdown->setTextButton(true);
            dropdown->setGeometry(host->rect());
            dropdown->setReference(host);
            dropdown->setTrigger("contextmenu");
            dropdown->setModel({QVariantMap{{"label","Copy"},{"command","copy"}},QVariantMap{{"label","Paste"},{"command","paste"}}});
            cases.append({tr("PrimeDropdownCase1"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <style/EControlStyle.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new ERectangle(preview);
host->setFixedSize(420, 100);
host->setColor(EControlStyle::tokens().surfaceHover);
preview->addWidget(host);
auto *text = new EText(QStringLiteral("Right-click anywhere"), host);
text->setAlignment(Qt::AlignCenter);
text->setGeometry(host->rect());
auto *dropdown = new EDropdown(host);
dropdown->setTextButton(true);
dropdown->setGeometry(host->rect());
dropdown->setReference(host);
dropdown->setTrigger("contextmenu");
dropdown->setModel({QVariantMap{{"label","Copy"},{"command","copy"}},QVariantMap{{"label","Paste"},{"command","paste"}}});)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <style/EControlStyle.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *host = new ERectangle(preview);
host->setFixedSize(420, 100);
host->setColor(EControlStyle::tokens().surfaceHover);
preview->addWidget(host);
auto *text = new EText(QStringLiteral("Right-click anywhere"), host);
text->setAlignment(Qt::AlignCenter);
text->setGeometry(host->rect());
auto *dropdown = new EDropdown(host);
dropdown->setTextButton(true);
dropdown->setGeometry(host->rect());
dropdown->setReference(host);
dropdown->setTrigger("contextmenu");
dropdown->setModel({QVariantMap{{"label","Copy"},{"command","copy"}},QVariantMap{{"label","Paste"},{"command","paste"}}});)CPP"), preview});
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
            auto *button = new EButton(QStringLiteral("Open at (120, 40)"), host);
            host->addWidget(button);
            auto *dropdown = new EDropdown(host);
            dropdown->resize(dropdown->sizeHint());
            dropdown->setModel({QVariantMap{{"label","Action"},{"command","action"}}});
            QObject::connect(button, &EButton::clicked, dropdown, [dropdown, host] { dropdown->openAt(QPoint(120, 40), host); });
            cases.append({tr("PrimeDropdownCase2"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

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
auto *button = new EButton(QStringLiteral("Open at (120, 40)"), host);
host->addWidget(button);
auto *dropdown = new EDropdown(host);
dropdown->resize(dropdown->sizeHint());
dropdown->setModel({QVariantMap{{"label","Action"},{"command","action"}}});
QObject::connect(button, &EButton::clicked, dropdown, [dropdown, host] { dropdown->openAt(QPoint(120, 40), host); });)CPP")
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
auto *button = new EButton(QStringLiteral("Open at (120, 40)"), host);
host->addWidget(button);
auto *dropdown = new EDropdown(host);
dropdown->resize(dropdown->sizeHint());
dropdown->setModel({QVariantMap{{"label","Action"},{"command","action"}}});
QObject::connect(button, &EButton::clicked, dropdown, [dropdown, host] { dropdown->openAt(QPoint(120, 40), host); });)CPP"), preview});
        }
        return cases;
    }
    return {};
}
