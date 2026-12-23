#include <QTimer>
#include <QScrollBar>
#include <QScrollArea>
#include <QVBoxLayout>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"
#include "../../source/style/EControlStyle.h"

using namespace EUI;

QList<ExampleCase> navigationScrollExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "EPageHeader")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *header = new EPageHeader(preview);
            header->setTitle(tr("Back"));
            header->setContent(tr("ProjectDetails"));
            auto *edit = new EButton(tr("Edit"), header);
            edit->setStyleType(EStyle::Primary);
            header->setExtraWidget(edit);
            preview->addWidget(header);
            preview->setSpacing(20);
            auto *status = new EText(tr("CurrentPageProjectDetails"), preview);
            status->setColor(ETheme::instance()->text());
            preview->addWidget(status);
            QObject::connect(header, &EPageHeader::back, status, [status, text = tr("BackActionTriggered")] { status->setText(text); });
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *header = new EPageHeader(preview);
header->setTitle(QStringLiteral("返回"));
header->setContent(QStringLiteral("项目详情"));
auto *edit = new EButton(QStringLiteral("编辑"), header);
edit->setStyleType(EStyle::Primary);
header->setExtraWidget(edit);
preview->addWidget(header);
preview->setSpacing(20);
auto *status = new EText(QStringLiteral("当前页面：项目详情"), preview);
status->setColor(ETheme::instance()->text());
preview->addWidget(status);
QObject::connect(header, &EPageHeader::back, status, [status, text = QStringLiteral("已触发返回")] { status->setText(text); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *header = new EPageHeader(preview);
header->setTitle(QStringLiteral("Back"));
header->setContent(QStringLiteral("Project details"));
auto *edit = new EButton(QStringLiteral("Edit"), header);
edit->setStyleType(EStyle::Primary);
header->setExtraWidget(edit);
preview->addWidget(header);
preview->setSpacing(20);
auto *status = new EText(QStringLiteral("Current page: Project details"), preview);
status->setColor(ETheme::instance()->text());
preview->addWidget(status);
QObject::connect(header, &EPageHeader::back, status, [status, text = QStringLiteral("Back action triggered")] { status->setText(text); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *header = new EPageHeader(preview);
            header->setTitle(tr("Workspace2"));
            header->setContent(tr("ProjectDetails"));
            header->setShowBack(false);
            preview->addWidget(header);
            cases.append({tr("HeaderWithoutBack"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *header = new EPageHeader(preview);
header->setTitle(QStringLiteral("工作台"));
header->setContent(QStringLiteral("项目详情"));
header->setShowBack(false);
preview->addWidget(header);
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *header = new EPageHeader(preview);
header->setTitle(QStringLiteral("Workspace"));
header->setContent(QStringLiteral("Project details"));
header->setShowBack(false);
preview->addWidget(header);
)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *header = new EPageHeader(preview);
            header->setTitle(tr("Workspace2"));
            header->setContent(tr("ProjectDetails"));
            header->setIconSource(int(EIcons::IconType::HOUSE));
            preview->addWidget(header);
            cases.append({tr("HeaderIcon"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *header = new EPageHeader(preview);
header->setTitle(QStringLiteral("工作台"));
header->setContent(QStringLiteral("项目详情"));
header->setIconSource(int(EIcons::IconType::HOUSE));
preview->addWidget(header);
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *header = new EPageHeader(preview);
header->setTitle(QStringLiteral("Workspace"));
header->setContent(QStringLiteral("Project details"));
header->setIconSource(int(EIcons::IconType::HOUSE));
preview->addWidget(header);
)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *header = new EPageHeader(preview);
            header->setTitle(tr("Workspace2"));
            header->setContent(tr("ProjectDetails"));
            auto *edit = new EButton(tr("Edit"), header);
            edit->setStyleType(EStyle::Primary);
            edit->setSize(ESize::Small);
            header->setExtraWidget(edit);
            preview->addWidget(header);
            cases.append({tr("HeaderActions"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *header = new EPageHeader(preview);
header->setTitle(QStringLiteral("工作台"));
header->setContent(QStringLiteral("项目详情"));
auto *edit = new EButton(QStringLiteral("编辑"), header);
edit->setStyleType(EStyle::Primary);
edit->setSize(ESize::Small);
header->setExtraWidget(edit);
preview->addWidget(header);
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *header = new EPageHeader(preview);
header->setTitle(QStringLiteral("Workspace"));
header->setContent(QStringLiteral("Project details"));
auto *edit = new EButton(QStringLiteral("Edit"), header);
edit->setStyleType(EStyle::Primary);
edit->setSize(ESize::Small);
header->setExtraWidget(edit);
preview->addWidget(header);
)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *header = new EPageHeader(preview);
            header->setTitle(tr("Workspace2"));
            header->setContent(tr("ProjectDetails"));
            auto *body = new EText(tr("ShowTheCurrentProjectDescriptionAndStatusBelow"), header);
            body->setWordWrap(true);
            header->setBodyWidget(body);
            preview->addWidget(header);
            cases.append({tr("HeaderBody"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *header = new EPageHeader(preview);
header->setTitle(QStringLiteral("工作台"));
header->setContent(QStringLiteral("项目详情"));
auto *body = new EText(QStringLiteral("在页面标题下展示当前项目的说明与状态。"), header);
body->setWordWrap(true);
header->setBodyWidget(body);
preview->addWidget(header);
)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *header = new EPageHeader(preview);
header->setTitle(QStringLiteral("Workspace"));
header->setContent(QStringLiteral("Project details"));
auto *body = new EText(QStringLiteral("Show the current project description and status below the page title."), header);
body->setWordWrap(true);
header->setBodyWidget(body);
preview->addWidget(header);
)CPP"), preview});
        }
        return cases;
    }
    if (name == "EDock")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *dock = new EDock(preview);
            dock->setModel(QVariantList{
                QVariantMap{{"label", "Home"}, {"iconSource", int(EIcons::IconType::HOUSE)}, {"command", "home"}},
                QVariantMap{{"label", "Files"}, {"iconSource", int(EIcons::IconType::FOLDER)}, {"command", "files"}},
                QVariantMap{
                    {"label", "Search"}, {"iconSource", int(EIcons::IconType::MAGNIFIER)}, {"command", "search"}}});
            preview->addWidget(dock);
            cases.append(
                {tr("PrimeDockCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*dock=new "
                     "EDock(preview);dock->setModel(QVariantList{QVariantMap{{\"label\",\"Home\"},{\"iconSource\",int("
                     "EIcons::IconType::HOUSE)},{\"command\",\"home\"}},QVariantMap{{\"label\",\"Files\"},{"
                     "\"iconSource\",int(EIcons::IconType::FOLDER)},{\"command\",\"files\"}},QVariantMap{{\"label\","
                     "\"Search\"},{\"iconSource\",int(EIcons::IconType::MAGNIFIER)},{\"command\",\"search\"}}});"
                     "preview->addWidget(dock);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *dock = new EDock(preview);
            dock->setModel(QVariantList{
                QVariantMap{{"label", "Home"}, {"iconSource", int(EIcons::IconType::HOUSE)}, {"command", "home"}},
                QVariantMap{{"label", "Files"}, {"iconSource", int(EIcons::IconType::FOLDER)}, {"command", "files"}},
                QVariantMap{
                    {"label", "Search"}, {"iconSource", int(EIcons::IconType::MAGNIFIER)}, {"command", "search"}}});
            preview->addWidget(dock);
            dock->setPlacement("left");
            cases.append(
                {tr("PrimeDockCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*dock=new "
                     "EDock(preview);dock->setModel(QVariantList{QVariantMap{{\"label\",\"Home\"},{\"iconSource\",int("
                     "EIcons::IconType::HOUSE)},{\"command\",\"home\"}},QVariantMap{{\"label\",\"Files\"},{"
                     "\"iconSource\",int(EIcons::IconType::FOLDER)},{\"command\",\"files\"}},QVariantMap{{\"label\","
                     "\"Search\"},{\"iconSource\",int(EIcons::IconType::MAGNIFIER)},{\"command\",\"search\"}}});"
                     "preview->addWidget(dock);dock->setPlacement(\"left\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *dock = new EDock(preview);
            dock->setModel(QVariantList{
                QVariantMap{{"label", "Home"}, {"iconSource", int(EIcons::IconType::HOUSE)}, {"command", "home"}},
                QVariantMap{{"label", "Files"}, {"iconSource", int(EIcons::IconType::FOLDER)}, {"command", "files"}},
                QVariantMap{
                    {"label", "Search"}, {"iconSource", int(EIcons::IconType::MAGNIFIER)}, {"command", "search"}}});
            preview->addWidget(dock);
            dock->setIconSize(32);
            dock->setItemSize(60);
            cases.append(
                {tr("PrimeDockCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*dock=new "
                     "EDock(preview);dock->setModel(QVariantList{QVariantMap{{\"label\",\"Home\"},{\"iconSource\",int("
                     "EIcons::IconType::HOUSE)},{\"command\",\"home\"}},QVariantMap{{\"label\",\"Files\"},{"
                     "\"iconSource\",int(EIcons::IconType::FOLDER)},{\"command\",\"files\"}},QVariantMap{{\"label\","
                     "\"Search\"},{\"iconSource\",int(EIcons::IconType::MAGNIFIER)},{\"command\",\"search\"}}});"
                     "preview->addWidget(dock);dock->setIconSize(32);dock->setItemSize(60);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *dock = new EDock(preview);
            dock->setModel(QVariantList{
                QVariantMap{{"label", "Home"}, {"iconSource", int(EIcons::IconType::HOUSE)}, {"command", "home"}},
                QVariantMap{{"label", "Files"}, {"iconSource", int(EIcons::IconType::FOLDER)}, {"command", "files"}},
                QVariantMap{
                    {"label", "Search"}, {"iconSource", int(EIcons::IconType::MAGNIFIER)}, {"command", "search"}}});
            preview->addWidget(dock);
            dock->setMagnification(1);
            cases.append(
                {tr("PrimeDockCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*dock=new "
                     "EDock(preview);dock->setModel(QVariantList{QVariantMap{{\"label\",\"Home\"},{\"iconSource\",int("
                     "EIcons::IconType::HOUSE)},{\"command\",\"home\"}},QVariantMap{{\"label\",\"Files\"},{"
                     "\"iconSource\",int(EIcons::IconType::FOLDER)},{\"command\",\"files\"}},QVariantMap{{\"label\","
                     "\"Search\"},{\"iconSource\",int(EIcons::IconType::MAGNIFIER)},{\"command\",\"search\"}}});"
                     "preview->addWidget(dock);dock->setMagnification(1);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *dock = new EDock(preview);
            dock->setModel(QVariantList{
                QVariantMap{{"label", "Home"}, {"iconSource", int(EIcons::IconType::HOUSE)}, {"command", "home"}},
                QVariantMap{{"label", "Files"}, {"iconSource", int(EIcons::IconType::FOLDER)}, {"command", "files"}},
                QVariantMap{
                    {"label", "Search"}, {"iconSource", int(EIcons::IconType::MAGNIFIER)}, {"command", "search"}}});
            preview->addWidget(dock);
            auto *feedback = new EMessage(dock);
            feedback->setType(EStyle::Success);
            QObject::connect(dock,
                             &EDock::command,
                             feedback,
                             [feedback](const QVariant &command, const QVariant &)
                             { feedback->open(command.toString()); });
            cases.append(
                {tr("PrimeDockCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*dock=new "
                     "EDock(preview);dock->setModel(QVariantList{QVariantMap{{\"label\",\"Home\"},{\"iconSource\",int("
                     "EIcons::IconType::HOUSE)},{\"command\",\"home\"}},QVariantMap{{\"label\",\"Files\"},{"
                     "\"iconSource\",int(EIcons::IconType::FOLDER)},{\"command\",\"files\"}},QVariantMap{{\"label\","
                     "\"Search\"},{\"iconSource\",int(EIcons::IconType::MAGNIFIER)},{\"command\",\"search\"}}});"
                     "preview->addWidget(dock);\nauto *feedback = new EMessage(dock);\n"
                     "feedback->setType(EStyle::Success);\n"
                     "QObject::connect(dock,&EDock::command,feedback,[feedback](const QVariant &command,"
                     "const QVariant &){feedback->open(command.toString());});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EAnchor")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(24);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            preview->setOrientation(Qt::Horizontal);
            auto *anchor = new EAnchor(preview);
            anchor->setFixedWidth(160);
            preview->contentLayout()->addWidget(anchor, 0, Qt::AlignTop);
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(180);
            auto *content = new EContainer;
            content->setFixedHeight(660);
            content->setSpacing(0);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->contentLayout()->setAlignment(Qt::AlignTop);
            const auto label = [content](const QString &value)
            {
                auto *line = new EText(value, content);
                line->setColor(EControlStyle::tokens().textRegular);
                QObject::connect(ETheme::instance(), &ETheme::changed, line,
                                 [line] { line->setColor(EControlStyle::tokens().textRegular); });
                content->addWidget(line);
                return line;
            };
            const QStringList titles = chinese ? QStringList{QStringLiteral("概览"), QStringLiteral("配置"), QStringLiteral("资源")}
                                               : QStringList{"Overview", "Configuration", "Resources"};
            const QStringList sections = {text("OverviewProjectStatusAndDescription"), text("SettingsThemeAndBehavior"),
                                          text("ResourcesFilesAndDependencies")};
            QVariantList links;
            for (int index = 0; index < sections.size(); ++index)
            {
                auto *section = label(sections[index]);
                section->setFixedHeight(220);
                links.append(QVariantMap{{"text", titles[index]}, {"target", QVariant::fromValue<QObject *>(section)}});
            }
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            anchor->setTarget(area);
            anchor->setModel(links);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(24);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
preview->setOrientation(Qt::Horizontal);
auto *anchor = new EAnchor(preview);
anchor->setFixedWidth(160);
preview->contentLayout()->addWidget(anchor, 0, Qt::AlignTop);
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(180);
auto *content = new EContainer;
content->setFixedHeight(660);
content->setSpacing(0);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->contentLayout()->setAlignment(Qt::AlignTop);
const auto label = [content](const QString &value)
{
    auto *line = new EText(value, content);
    line->setColor(EControlStyle::tokens().textRegular);
    QObject::connect(ETheme::instance(), &ETheme::changed, line,
                     [line] { line->setColor(EControlStyle::tokens().textRegular); });
    content->addWidget(line);
    return line;
};
const QStringList titles = chinese ? QStringList{QStringLiteral("概览"), QStringLiteral("配置"), QStringLiteral("资源")}
                                   : QStringList{"Overview", "Configuration", "Resources"};
const QStringList sections = {text("OverviewProjectStatusAndDescription"), text("SettingsThemeAndBehavior"),
                              text("ResourcesFilesAndDependencies")};
QVariantList links;
for (int index = 0; index < sections.size(); ++index)
{
    auto *section = label(sections[index]);
    section->setFixedHeight(220);
    links.append(QVariantMap{{"text", titles[index]}, {"target", QVariant::fromValue<QObject *>(section)}});
}
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
anchor->setTarget(area);
anchor->setModel(links);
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
            auto *anchor = new EAnchor(preview);
            anchor->setMaximumWidth(480);
            anchor->setMarker(true);
            preview->contentLayout()->addWidget(anchor, 0, Qt::AlignTop);
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new EContainer;
            content->setFixedHeight(600);
            content->setSpacing(16);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->contentLayout()->setAlignment(Qt::AlignTop);
            const QStringList titles   = {text("Design"), text("Engineering"), text("Publish")};
            const QStringList sections = {text("DesignGuidelines"), text("DevelopmentGuidelines"), text("ReleaseGuidelines")};
            QVariantList links;
            for (int index = 0; index < sections.size(); ++index)
            {
                auto *section = new EText(sections[index], content);
                section->setFixedHeight(200);
                content->addWidget(section);
                links.append(QVariantMap{{"text", titles[index]}, {"target", QVariant::fromValue<QObject *>(section)}});
            }
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            anchor->setTarget(area);
            anchor->setModel(links);
            cases.append(
                {tr("LinkedSections"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *anchor = new EAnchor(preview);
anchor->setMaximumWidth(480);
anchor->setMarker(true);
preview->contentLayout()->addWidget(anchor, 0, Qt::AlignTop);
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new EContainer;
content->setFixedHeight(600);
content->setSpacing(16);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->contentLayout()->setAlignment(Qt::AlignTop);
const QStringList titles   = {text("Design"), text("Engineering"), text("Publish")};
const QStringList sections = {text("DesignGuidelines"), text("DevelopmentGuidelines"), text("ReleaseGuidelines")};
QVariantList links;
for (int index = 0; index < sections.size(); ++index)
{
    auto *section = new EText(sections[index], content);
    section->setFixedHeight(200);
    content->addWidget(section);
    links.append(QVariantMap{{"text", titles[index]}, {"target", QVariant::fromValue<QObject *>(section)}});
}
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
anchor->setTarget(area);
anchor->setModel(links);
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
            auto *anchor = new EAnchor(preview);
            anchor->setMaximumWidth(480);
            anchor->setDirection(Qt::Horizontal);
            preview->contentLayout()->addWidget(anchor, 0, Qt::AlignTop);
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new EContainer;
            content->setFixedHeight(600);
            content->setSpacing(16);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->contentLayout()->setAlignment(Qt::AlignTop);
            const QStringList titles   = {text("Design"), text("Engineering"), text("Publish")};
            const QStringList sections = {text("DesignGuidelines"), text("DevelopmentGuidelines"), text("ReleaseGuidelines")};
            QVariantList links;
            for (int index = 0; index < sections.size(); ++index)
            {
                auto *section = new EText(sections[index], content);
                section->setFixedHeight(200);
                content->addWidget(section);
                links.append(QVariantMap{{"text", titles[index]}, {"target", QVariant::fromValue<QObject *>(section)}});
            }
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            anchor->setTarget(area);
            anchor->setModel(links);
            cases.append(
                {tr("HorizontalAnchor"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *anchor = new EAnchor(preview);
anchor->setMaximumWidth(480);
anchor->setDirection(Qt::Horizontal);
preview->contentLayout()->addWidget(anchor, 0, Qt::AlignTop);
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new EContainer;
content->setFixedHeight(600);
content->setSpacing(16);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->contentLayout()->setAlignment(Qt::AlignTop);
const QStringList titles   = {text("Design"), text("Engineering"), text("Publish")};
const QStringList sections = {text("DesignGuidelines"), text("DevelopmentGuidelines"), text("ReleaseGuidelines")};
QVariantList links;
for (int index = 0; index < sections.size(); ++index)
{
    auto *section = new EText(sections[index], content);
    section->setFixedHeight(200);
    content->addWidget(section);
    links.append(QVariantMap{{"text", titles[index]}, {"target", QVariant::fromValue<QObject *>(section)}});
}
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
anchor->setTarget(area);
anchor->setModel(links);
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
            auto *anchor = new EAnchor(preview);
            anchor->setMaximumWidth(480);
            anchor->setOffset(12);
            anchor->setDuration(350);
            preview->contentLayout()->addWidget(anchor, 0, Qt::AlignTop);
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new EContainer;
            content->setFixedHeight(600);
            content->setSpacing(16);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->contentLayout()->setAlignment(Qt::AlignTop);
            const QStringList titles   = {text("Design"), text("Engineering"), text("Publish")};
            const QStringList sections = {text("DesignGuidelines"), text("DevelopmentGuidelines"), text("ReleaseGuidelines")};
            QVariantList links;
            for (int index = 0; index < sections.size(); ++index)
            {
                auto *section = new EText(sections[index], content);
                section->setFixedHeight(200);
                content->addWidget(section);
                links.append(QVariantMap{{"text", titles[index]}, {"target", QVariant::fromValue<QObject *>(section)}});
            }
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            anchor->setTarget(area);
            anchor->setModel(links);
            cases.append(
                {tr("AnimatedAnchor"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *anchor = new EAnchor(preview);
anchor->setMaximumWidth(480);
anchor->setOffset(12);
anchor->setDuration(350);
preview->contentLayout()->addWidget(anchor, 0, Qt::AlignTop);
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new EContainer;
content->setFixedHeight(600);
content->setSpacing(16);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->contentLayout()->setAlignment(Qt::AlignTop);
const QStringList titles   = {text("Design"), text("Engineering"), text("Publish")};
const QStringList sections = {text("DesignGuidelines"), text("DevelopmentGuidelines"), text("ReleaseGuidelines")};
QVariantList links;
for (int index = 0; index < sections.size(); ++index)
{
    auto *section = new EText(sections[index], content);
    section->setFixedHeight(200);
    content->addWidget(section);
    links.append(QVariantMap{{"text", titles[index]}, {"target", QVariant::fromValue<QObject *>(section)}});
}
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
anchor->setTarget(area);
anchor->setModel(links);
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
            auto *anchor = new EAnchor(preview);
            anchor->setMaximumWidth(480);
            anchor->setEnabled(false);
            preview->contentLayout()->addWidget(anchor, 0, Qt::AlignTop);
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new EContainer;
            content->setFixedHeight(600);
            content->setSpacing(16);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->contentLayout()->setAlignment(Qt::AlignTop);
            const QStringList titles   = {text("Design"), text("Engineering"), text("Publish")};
            const QStringList sections = {text("DesignGuidelines"), text("DevelopmentGuidelines"), text("ReleaseGuidelines")};
            QVariantList links;
            for (int index = 0; index < sections.size(); ++index)
            {
                auto *section = new EText(sections[index], content);
                section->setFixedHeight(200);
                content->addWidget(section);
                links.append(QVariantMap{{"text", titles[index]}, {"target", QVariant::fromValue<QObject *>(section)}});
            }
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            anchor->setTarget(area);
            anchor->setModel(links);
            cases.append(
                {tr("DisabledAnchor"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *anchor = new EAnchor(preview);
anchor->setMaximumWidth(480);
anchor->setEnabled(false);
preview->contentLayout()->addWidget(anchor, 0, Qt::AlignTop);
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new EContainer;
content->setFixedHeight(600);
content->setSpacing(16);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->contentLayout()->setAlignment(Qt::AlignTop);
const QStringList titles   = {text("Design"), text("Engineering"), text("Publish")};
const QStringList sections = {text("DesignGuidelines"), text("DevelopmentGuidelines"), text("ReleaseGuidelines")};
QVariantList links;
for (int index = 0; index < sections.size(); ++index)
{
    auto *section = new EText(sections[index], content);
    section->setFixedHeight(200);
    content->addWidget(section);
    links.append(QVariantMap{{"text", titles[index]}, {"target", QVariant::fromValue<QObject *>(section)}});
}
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
anchor->setTarget(area);
anchor->setModel(links);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *area = new EScrollbar(preview);
            area->setFixedSize(500, 180);
            auto *content = new EContainer;
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->setSpacing(0);
            QList<QWidget *> sections;
            for (int i = 0; i < 4; ++i)
            {
                auto *section = new EText(QString("Section %1").arg(i + 1), content);
                section->setFixedHeight(180);
                content->addWidget(section);
                sections.append(section);
            }
            area->setWidget(content);
            preview->addWidget(area);
            auto *anchor = new EAnchor(preview);
            anchor->setFixedWidth(240);
            anchor->setTarget(area);
            QVariantList links;
            for (int i = 0; i < sections.size(); ++i)
                links.append(QVariantMap{{"text", QString("Section %1").arg(i + 1)},
                                         {"href", QString("#section%1").arg(i + 1)},
                                         {"target", QVariant::fromValue<QObject *>(sections[i])}});
            anchor->setModel(links);
            preview->addWidget(anchor);
            auto *tag = new ETag(anchor);
            tag->setText(chinese ? QStringLiteral("项目概览") : QString("Overview"));
            anchor->setItemWidget(0, tag);
            anchor->setMarker(false);
            cases.append(
                {tr("AnchorCustomContent"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(500,180);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);content->setSpacing(0);QList<"
                     "QWidget *> sections;for(int i=0;i<4;++i){auto *section=new EText(QString(\"Section "
                     "%1\").arg(i+1),content);section->setFixedHeight(180);content->addWidget(section);sections.append("
                     "section);}area->setWidget(content);preview->addWidget(area);\nauto *anchor=new "
                     "EAnchor(preview);anchor->setFixedWidth(240);anchor->setTarget(area);QVariantList links;for(int "
                     "i=0;i<sections.size();++i)links.append(QVariantMap{{\"text\",QString(\"Section "
                     "%1\").arg(i+1)},{\"href\",QString(\"#section%1\").arg(i+1)},{\"target\",QVariant::fromValue<"
                     "QObject *>(sections[i])}});anchor->setModel(links);preview->addWidget(anchor);\nauto *tag=new "
                     "ETag(anchor);tag->setText(chinese ? QStringLiteral(\"项目概览\") : "
                     "QString(\"Overview\"));anchor->setItemWidget(0,tag);anchor->setMarker(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EBacktop")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(180);
            auto *content = new EContainer;
            content->setFixedHeight(620);
            content->setSpacing(30);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->contentLayout()->setAlignment(Qt::AlignTop);
            const auto label = [content](const QString &value)
            {
                auto *line = new EText(value, content);
                line->setColor(EControlStyle::tokens().textRegular);
                QObject::connect(ETheme::instance(), &ETheme::changed, line,
                                 [line] { line->setColor(EControlStyle::tokens().textRegular); });
                content->addWidget(line);
                return line;
            };
            for (int index = 1; index <= 12; ++index)
                label(text("ScrollableContent") + QString::number(index));
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            auto *button = new EBacktop(area->viewport());
            button->setTarget(area);
            button->setVisibilityHeight(100);
            auto *overlay = new QVBoxLayout(area->viewport());
            overlay->setContentsMargins(16, 16, 16, 16);
            overlay->addWidget(button, 0, Qt::AlignRight | Qt::AlignBottom);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>
#include <style/EControlStyle.h>
#include <QVBoxLayout>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(180);
auto *content = new EContainer;
content->setFixedHeight(620);
content->setSpacing(30);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->contentLayout()->setAlignment(Qt::AlignTop);
const auto label = [content](const QString &value)
{
    auto *line = new EText(value, content);
    line->setColor(EControlStyle::tokens().textRegular);
    QObject::connect(ETheme::instance(), &ETheme::changed, line,
                     [line] { line->setColor(EControlStyle::tokens().textRegular); });
    content->addWidget(line);
    return line;
};
for (int index = 1; index <= 12; ++index)
    label(text("ScrollableContent") + QString::number(index));
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
auto *button = new EBacktop(area->viewport());
button->setTarget(area);
button->setVisibilityHeight(100);
auto *overlay = new QVBoxLayout(area->viewport());
overlay->setContentsMargins(16, 16, 16, 16);
overlay->addWidget(button, 0, Qt::AlignRight | Qt::AlignBottom);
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
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new QWidget;
            content->setFixedHeight(600);
            for (int index = 1; index <= 12; ++index)
            {
                auto *line = new EText(text("ProjectNumber").arg(index), content);
                line->setGeometry(0, (index - 1) * 64, line->sizeHint().width(), 48);
            }
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setVisibilityHeight(80);
            preview->contentLayout()->addWidget(button, 0, Qt::AlignLeft);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(120); });
            cases.append(
                {tr("VisibilityThreshold"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new QWidget;
content->setFixedHeight(600);
for (int index = 1; index <= 12; ++index)
{
    auto *line = new EText(text("ProjectNumber").arg(index), content);
    line->setGeometry(0, (index - 1) * 64, line->sizeHint().width(), 48);
}
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
auto *button = new EBacktop(preview);
button->setTarget(area);
button->setVisibilityHeight(80);
preview->contentLayout()->addWidget(button, 0, Qt::AlignLeft);
QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(120); });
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
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new QWidget;
            content->setFixedHeight(600);
            for (int index = 1; index <= 12; ++index)
            {
                auto *line = new EText(text("ProjectNumber").arg(index), content);
                line->setGeometry(0, (index - 1) * 64, line->sizeHint().width(), 48);
            }
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setVisibilityHeight(0);
            preview->contentLayout()->addWidget(button, 0, Qt::AlignLeft);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(120); });
            cases.append(
                {tr("AlwaysVisibleBacktop"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new QWidget;
content->setFixedHeight(600);
for (int index = 1; index <= 12; ++index)
{
    auto *line = new EText(text("ProjectNumber").arg(index), content);
    line->setGeometry(0, (index - 1) * 64, line->sizeHint().width(), 48);
}
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
auto *button = new EBacktop(preview);
button->setTarget(area);
button->setVisibilityHeight(0);
preview->contentLayout()->addWidget(button, 0, Qt::AlignLeft);
QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(120); });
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
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new QWidget;
            content->setFixedHeight(600);
            for (int index = 1; index <= 12; ++index)
            {
                auto *line = new EText(text("ProjectNumber").arg(index), content);
                line->setGeometry(0, (index - 1) * 64, line->sizeHint().width(), 48);
            }
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setVisibilityHeight(0);
            button->setIconSource(int(EIcons::IconType::ARROW_UP_FROM_LINE));
            preview->contentLayout()->addWidget(button, 0, Qt::AlignLeft);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(120); });
            cases.append(
                {tr("BacktopIcon"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new QWidget;
content->setFixedHeight(600);
for (int index = 1; index <= 12; ++index)
{
    auto *line = new EText(text("ProjectNumber").arg(index), content);
    line->setGeometry(0, (index - 1) * 64, line->sizeHint().width(), 48);
}
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
auto *button = new EBacktop(preview);
button->setTarget(area);
button->setVisibilityHeight(0);
button->setIconSource(int(EIcons::IconType::ARROW_UP_FROM_LINE));
preview->contentLayout()->addWidget(button, 0, Qt::AlignLeft);
QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(120); });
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
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new QWidget;
            content->setFixedHeight(600);
            for (int index = 1; index <= 12; ++index)
            {
                auto *line = new EText(text("ProjectNumber").arg(index), content);
                line->setGeometry(0, (index - 1) * 64, line->sizeHint().width(), 48);
            }
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setVisibilityHeight(0);
            button->setEnabled(false);
            preview->contentLayout()->addWidget(button, 0, Qt::AlignLeft);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(120); });
            cases.append(
                {tr("DisabledBacktop"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new QWidget;
content->setFixedHeight(600);
for (int index = 1; index <= 12; ++index)
{
    auto *line = new EText(text("ProjectNumber").arg(index), content);
    line->setGeometry(0, (index - 1) * 64, line->sizeHint().width(), 48);
}
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
auto *button = new EBacktop(preview);
button->setTarget(area);
button->setVisibilityHeight(0);
button->setEnabled(false);
preview->contentLayout()->addWidget(button, 0, Qt::AlignLeft);
QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(120); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *area = new EScrollbar(preview);
            area->setFixedHeight(180);
            area->setMaximumWidth(500);
            auto *content = new EContainer;
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->setSpacing(0);
            for (int i = 1; i <= 4; ++i)
            {
                auto *section = new EText(EConfigProvider::textFor(preview, "ProjectNumber").arg(i), content);
                section->setFixedHeight(180);
                content->addWidget(section);
            }
            area->setWidget(content);
            preview->addWidget(area);
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setDuration(600);
            button->setVisibilityHeight(100);
            preview->contentLayout()->addWidget(button, 0, Qt::AlignLeft);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(260); });
            cases.append(
                {tr("BacktopAnimation"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>
#include <QScrollBar>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *area = new EScrollbar(preview);
area->setFixedHeight(180);
area->setMaximumWidth(500);
auto *content = new EContainer;
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->setSpacing(0);
for (int i = 1; i <= 4; ++i)
{
    auto *section = new EText(EConfigProvider::textFor(preview, "ProjectNumber").arg(i), content);
    section->setFixedHeight(180);
    content->addWidget(section);
}
area->setWidget(content);
preview->addWidget(area);
auto *button = new EBacktop(preview);
button->setTarget(area);
button->setDuration(600);
button->setVisibilityHeight(100);
preview->contentLayout()->addWidget(button, 0, Qt::AlignLeft);
QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(260); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setContentsMargins(8, 8, 8, 8);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(8);
            const auto makeList = [preview](const QString &prefix)
            {
                auto *area = new EScrollbar(preview);
                area->setFixedHeight(104);
                area->setMaximumWidth(500);
                auto *content = new EContainer;
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->setSpacing(0);
                for (int i = 1; i <= 10; ++i)
                {
                    auto *line = new EText(prefix + EConfigProvider::textFor(preview, "ProjectNumber").arg(i), content);
                    line->setFixedHeight(52);
                    content->addWidget(line);
                }
                area->setWidget(content);
                QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(260); });
                return area;
            };
            auto *first  = makeList(QStringLiteral("A · "));
            auto *second = makeList(QStringLiteral("B · "));
            preview->addWidget(first);
            auto *actions = new EContainer(preview);
            actions->setOrientation(Qt::Horizontal);
            actions->contentLayout()->setContentsMargins(0, 0, 0, 0);
            actions->contentLayout()->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            actions->setFixedHeight(40);
            auto *button = new EBacktop(actions);
            button->setTarget(first);
            button->setVisibilityHeight(100);
            auto policy = button->sizePolicy();
            policy.setRetainSizeWhenHidden(true);
            button->setSizePolicy(policy);
            actions->addWidget(button);
            const auto format = tr("BacktopTarget");
            auto *label = new EText(format.arg("A"), actions);
            label->setObjectName("galleryBacktopTarget");
            actions->addWidget(label);
            preview->addWidget(actions);
            preview->addWidget(second);
            auto *switcher = new EButton(tr("BacktopRetarget"), preview);
            switcher->setObjectName("galleryBacktopSwitch");
            preview->contentLayout()->addWidget(switcher, 0, Qt::AlignLeft);
            QObject::connect(switcher, &EButton::clicked, button,
                             [button, first, second, label, format, useFirst = true]() mutable
                             {
                                 useFirst = !useFirst;
                                 button->setTarget(useFirst ? first : second);
                                 label->setText(format.arg(useFirst ? "A" : "B"));
                             });
            cases.append(
                {tr("BacktopRetarget"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>
#include <QScrollBar>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->contentLayout()->setContentsMargins(8, 8, 8, 8);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(8);
const auto makeList = [preview](const QString &prefix)
{
    auto *area = new EScrollbar(preview);
    area->setFixedHeight(104);
    area->setMaximumWidth(500);
    auto *content = new EContainer;
    content->contentLayout()->setContentsMargins(0, 0, 0, 0);
    content->setSpacing(0);
    for (int i = 1; i <= 10; ++i)
    {
        auto *line = new EText(prefix + EConfigProvider::textFor(preview, "ProjectNumber").arg(i), content);
        line->setFixedHeight(52);
        content->addWidget(line);
    }
    area->setWidget(content);
    QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(260); });
    return area;
};
auto *first  = makeList(QStringLiteral("A · "));
auto *second = makeList(QStringLiteral("B · "));
preview->addWidget(first);
auto *actions = new EContainer(preview);
actions->setOrientation(Qt::Horizontal);
actions->contentLayout()->setContentsMargins(0, 0, 0, 0);
actions->contentLayout()->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
actions->setFixedHeight(40);
auto *button = new EBacktop(actions);
button->setTarget(first);
button->setVisibilityHeight(100);
auto policy = button->sizePolicy();
policy.setRetainSizeWhenHidden(true);
button->setSizePolicy(policy);
actions->addWidget(button);
const auto format = chinese ? QStringLiteral("当前目标 · 列表 %1") : QStringLiteral("Target · List %1");
auto *label = new EText(format.arg("A"), actions);
actions->addWidget(label);
preview->addWidget(actions);
preview->addWidget(second);
auto *switcher = new EButton(chinese ? QStringLiteral("切换回顶目标") : QStringLiteral("Switch scroll target"), preview);
preview->contentLayout()->addWidget(switcher, 0, Qt::AlignLeft);
QObject::connect(switcher, &EButton::clicked, button,
                 [button, first, second, label, format, useFirst = true]() mutable
                 {
                     useFirst = !useFirst;
                     button->setTarget(useFirst ? first : second);
                     label->setText(format.arg(useFirst ? "A" : "B"));
                 });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EAffix")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(180);
            auto *content = new EContainer;
            content->setFixedHeight(420);
            content->setSpacing(24);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->contentLayout()->setAlignment(Qt::AlignTop);
            const auto label = [content](const QString &value)
            {
                auto *line = new EText(value, content);
                line->setColor(EControlStyle::tokens().textRegular);
                QObject::connect(ETheme::instance(), &ETheme::changed, line,
                                 [line] { line->setColor(EControlStyle::tokens().textRegular); });
                content->addWidget(line);
                return line;
            };
            label(text("ScrollDownToSeeTheStickyBehavior"));
            auto *affix  = new EAffix(content);
            auto *action = new EButton(text("StickyActionBar"), affix);
            action->setStyleType(EStyle::Primary);
            affix->addWidget(action);
            content->contentLayout()->addWidget(affix, 0, Qt::AlignLeft);
            for (int i = 1; i <= 6; ++i)
                label(text("PageContent") + QString::number(i));
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            affix->setTarget(area);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(180);
auto *content = new EContainer;
content->setFixedHeight(420);
content->setSpacing(24);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->contentLayout()->setAlignment(Qt::AlignTop);
const auto label = [content](const QString &value)
{
    auto *line = new EText(value, content);
    line->setColor(EControlStyle::tokens().textRegular);
    QObject::connect(ETheme::instance(), &ETheme::changed, line,
                     [line] { line->setColor(EControlStyle::tokens().textRegular); });
    content->addWidget(line);
    return line;
};
label(text("ScrollDownToSeeTheStickyBehavior"));
auto *affix  = new EAffix(content);
auto *action = new EButton(text("StickyActionBar"), affix);
action->setStyleType(EStyle::Primary);
affix->addWidget(action);
content->contentLayout()->addWidget(affix, 0, Qt::AlignLeft);
for (int i = 1; i <= 6; ++i)
    label(text("PageContent") + QString::number(i));
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
affix->setTarget(area);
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
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new EContainer;
            content->setFixedHeight(600);
            content->setSpacing(20);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->contentLayout()->setAlignment(Qt::AlignTop);
            content->contentLayout()->addSpacing(80);
            auto *affix  = new EAffix(content);
            auto *action = new EButton(text("AffixedAction"), affix);
            action->setStyleType(EStyle::Primary);
            affix->addWidget(action);
            content->contentLayout()->addWidget(affix, 0, Qt::AlignLeft);
            affix->setOffset(12);
            auto *body = new EText(text("ScrollTheContainerToSeeTheAffixBehavior"), content);
            body->setFixedHeight(400);
            content->addWidget(body);
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            affix->setTarget(area);
            cases.append(
                {tr("TopAffixOffset"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new EContainer;
content->setFixedHeight(600);
content->setSpacing(20);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->contentLayout()->setAlignment(Qt::AlignTop);
content->contentLayout()->addSpacing(80);
auto *affix  = new EAffix(content);
auto *action = new EButton(text("AffixedAction"), affix);
action->setStyleType(EStyle::Primary);
affix->addWidget(action);
content->contentLayout()->addWidget(affix, 0, Qt::AlignLeft);
affix->setOffset(12);
auto *body = new EText(text("ScrollTheContainerToSeeTheAffixBehavior"), content);
body->setFixedHeight(400);
content->addWidget(body);
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
affix->setTarget(area);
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
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new EContainer;
            content->setFixedHeight(600);
            content->setSpacing(20);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->contentLayout()->setAlignment(Qt::AlignTop);
            content->contentLayout()->addSpacing(80);
            auto *affix  = new EAffix(content);
            auto *action = new EButton(text("AffixedAction"), affix);
            action->setStyleType(EStyle::Primary);
            affix->addWidget(action);
            content->contentLayout()->addWidget(affix, 0, Qt::AlignLeft);
            affix->setOffset(12);
            affix->setPosition(Qt::BottomEdge);
            auto *body = new EText(text("ScrollTheContainerToSeeTheAffixBehavior"), content);
            body->setFixedHeight(400);
            content->addWidget(body);
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            affix->setTarget(area);
            cases.append(
                {tr("BottomAffix"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new EContainer;
content->setFixedHeight(600);
content->setSpacing(20);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->contentLayout()->setAlignment(Qt::AlignTop);
content->contentLayout()->addSpacing(80);
auto *affix  = new EAffix(content);
auto *action = new EButton(text("AffixedAction"), affix);
action->setStyleType(EStyle::Primary);
affix->addWidget(action);
content->contentLayout()->addWidget(affix, 0, Qt::AlignLeft);
affix->setOffset(12);
affix->setPosition(Qt::BottomEdge);
auto *body = new EText(text("ScrollTheContainerToSeeTheAffixBehavior"), content);
body->setFixedHeight(400);
content->addWidget(body);
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
affix->setTarget(area);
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
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new EContainer;
            content->setFixedHeight(600);
            content->setSpacing(20);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->contentLayout()->setAlignment(Qt::AlignTop);
            content->contentLayout()->addSpacing(80);
            auto *affix  = new EAffix(content);
            auto *action = new EButton(text("AffixedAction"), affix);
            action->setStyleType(EStyle::Primary);
            affix->addWidget(action);
            content->contentLayout()->addWidget(affix, 0, Qt::AlignLeft);
            auto *body = new EText(text("ScrollTheContainerToSeeTheAffixBehavior"), content);
            body->setFixedHeight(400);
            content->addWidget(body);
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            affix->setTarget(area);
            cases.append(
                {tr("AffixedContent"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new EContainer;
content->setFixedHeight(600);
content->setSpacing(20);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->contentLayout()->setAlignment(Qt::AlignTop);
content->contentLayout()->addSpacing(80);
auto *affix  = new EAffix(content);
auto *action = new EButton(text("AffixedAction"), affix);
action->setStyleType(EStyle::Primary);
affix->addWidget(action);
content->contentLayout()->addWidget(affix, 0, Qt::AlignLeft);
auto *body = new EText(text("ScrollTheContainerToSeeTheAffixBehavior"), content);
body->setFixedHeight(400);
content->addWidget(body);
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
affix->setTarget(area);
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
            auto *area = new QScrollArea(preview);
            area->setWidgetResizable(true);
            area->setFrameShape(QFrame::NoFrame);
            area->viewport()->setAutoFillBackground(false);
            area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            area->setFixedHeight(200);
            area->setMaximumWidth(480);
            auto *content = new EContainer;
            content->setFixedHeight(600);
            content->setSpacing(20);
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            content->contentLayout()->setAlignment(Qt::AlignTop);
            content->contentLayout()->addSpacing(80);
            auto *affix  = new EAffix(content);
            auto *action = new EButton(text("AffixedAction"), affix);
            action->setStyleType(EStyle::Primary);
            affix->addWidget(action);
            content->contentLayout()->addWidget(affix, 0, Qt::AlignLeft);
            auto *body = new EText(text("ScrollTheContainerToSeeTheAffixBehavior"), content);
            body->setFixedHeight(400);
            content->addWidget(body);
            area->setWidget(content);
            content->setAutoFillBackground(false);
            preview->addWidget(area);
            affix->setTarget(area);
            auto *result = new EText(text("FollowingContent"), preview);
            preview->addWidget(result);
            QObject::connect(affix, &EAffix::changed, result,
                             [result, text](bool fixed) { result->setText(text(fixed ? "Affixed" : "FollowingContent")); });
            cases.append(
                {tr("AffixStatus"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScrollArea>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *area = new QScrollArea(preview);
area->setWidgetResizable(true);
area->setFrameShape(QFrame::NoFrame);
area->viewport()->setAutoFillBackground(false);
area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
area->setFixedHeight(200);
area->setMaximumWidth(480);
auto *content = new EContainer;
content->setFixedHeight(600);
content->setSpacing(20);
content->contentLayout()->setContentsMargins(0, 0, 0, 0);
content->contentLayout()->setAlignment(Qt::AlignTop);
content->contentLayout()->addSpacing(80);
auto *affix  = new EAffix(content);
auto *action = new EButton(text("AffixedAction"), affix);
action->setStyleType(EStyle::Primary);
affix->addWidget(action);
content->contentLayout()->addWidget(affix, 0, Qt::AlignLeft);
auto *body = new EText(text("ScrollTheContainerToSeeTheAffixBehavior"), content);
body->setFixedHeight(400);
content->addWidget(body);
area->setWidget(content);
content->setAutoFillBackground(false);
preview->addWidget(area);
affix->setTarget(area);
auto *result = new EText(text("FollowingContent"), preview);
preview->addWidget(result);
QObject::connect(affix, &EAffix::changed, result,
                 [result, text](bool fixed) { result->setText(text(fixed ? "Affixed" : "FollowingContent")); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "ESteps")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *steps = new ESteps(preview);
            steps->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
            const auto step = [](const QString &title, const QString &description)
            {
                return QVariantMap{{"title", title}, {"description", description}};
            };
            steps->setModel(chinese ? QVariantList{step(QStringLiteral("创建项目"), QStringLiteral("命名与描述")),
                                                    step(QStringLiteral("配置资源"), QStringLiteral("添加组件")),
                                                    step(QStringLiteral("完成"), QStringLiteral("确认并发布"))}
                                    : QVariantList{step("Project created", "Name and description"),
                                                   step("Configure resources", "Add components"),
                                                   step("Done", "Confirm and publish")});
            steps->setClickable(true);
            steps->setActive(1);
            preview->addWidget(steps);
            auto *next = new EButton(text("Next"), preview);
            next->setObjectName("galleryNextStep");
            preview->contentLayout()->addWidget(next, 0, Qt::AlignLeft);
            QObject::connect(steps, &ESteps::changed, next, [next, text](int current)
            {
                next->setText(text(current >= 3 ? "StartOver" : "Next"));
            });
            QObject::connect(next, &EButton::clicked, steps, [steps]
            {
                if (steps->current() >= 3)
                    steps->setActive(0);
                else
                    steps->advance();
            });
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *steps = new ESteps(preview);
steps->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
const auto step = [](const QString &title, const QString &description)
{
    return QVariantMap{{"title", title}, {"description", description}};
};
steps->setModel(chinese ? QVariantList{step(QStringLiteral("创建项目"), QStringLiteral("命名与描述")),
                                        step(QStringLiteral("配置资源"), QStringLiteral("添加组件")),
                                        step(QStringLiteral("完成"), QStringLiteral("确认并发布"))}
                        : QVariantList{step("Project created", "Name and description"),
                                       step("Configure resources", "Add components"),
                                       step("Done", "Confirm and publish")});
steps->setClickable(true);
steps->setActive(1);
preview->addWidget(steps);
auto *next = new EButton(text("Next"), preview);
next->setObjectName("galleryNextStep");
preview->contentLayout()->addWidget(next, 0, Qt::AlignLeft);
QObject::connect(steps, &ESteps::changed, next, [next, text](int current)
{
    next->setText(text(current >= 3 ? "StartOver" : "Next"));
});
QObject::connect(next, &EButton::clicked, steps, [steps]
{
    if (steps->current() >= 3)
        steps->setActive(0);
    else
        steps->advance();
});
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
            auto *steps = new ESteps(preview);
            steps->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
            steps->setModel({QVariantMap{{"title", text("Selection")}, {"description", text("ChooseAWorkspace")}},
                             QVariantMap{{"title", text("Configuration")}, {"description", text("ConfigureProject")}},
                             QVariantMap{{"title", text("Done")}, {"description", text("Ready2")}}});
            steps->setMaximumWidth(480);
            steps->setClickable(true);
            steps->setAlignCenter(true);
            steps->setActive(1);
            preview->addWidget(steps);
            cases.append(
                {tr("ClickableSteps"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *steps = new ESteps(preview);
steps->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
steps->setModel({QVariantMap{{"title", text("Selection")}, {"description", text("ChooseAWorkspace")}},
                 QVariantMap{{"title", text("Configuration")}, {"description", text("ConfigureProject")}},
                 QVariantMap{{"title", text("Done")}, {"description", text("Ready2")}}});
steps->setMaximumWidth(480);
steps->setClickable(true);
steps->setAlignCenter(true);
steps->setActive(1);
preview->addWidget(steps);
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
            auto *steps = new ESteps(preview);
            steps->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
            steps->setModel({QVariantMap{{"title", text("Selection")}, {"description", text("ChooseAWorkspace")}},
                             QVariantMap{{"title", text("Configuration")}, {"description", text("ConfigureProject")}},
                             QVariantMap{{"title", text("Done")}, {"description", text("Ready2")}}});
            steps->setMaximumWidth(320);
            steps->setDirection(Qt::Vertical);
            steps->setActive(1);
            preview->addWidget(steps);
            cases.append(
                {tr("VerticalSteps"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *steps = new ESteps(preview);
steps->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
steps->setModel({QVariantMap{{"title", text("Selection")}, {"description", text("ChooseAWorkspace")}},
                 QVariantMap{{"title", text("Configuration")}, {"description", text("ConfigureProject")}},
                 QVariantMap{{"title", text("Done")}, {"description", text("Ready2")}}});
steps->setMaximumWidth(320);
steps->setDirection(Qt::Vertical);
steps->setActive(1);
preview->addWidget(steps);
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
            auto *steps = new ESteps(preview);
            steps->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
            steps->setModel({QVariantMap{{"title", text("Selection")}, {"description", text("ChooseAWorkspace")}},
                             QVariantMap{{"title", text("Configuration")}, {"description", text("ConfigureProject")}},
                             QVariantMap{{"title", text("Done")}, {"description", text("Ready2")}}});
            steps->setMaximumWidth(480);
            steps->setSimple(true);
            steps->setActive(1);
            preview->addWidget(steps);
            cases.append(
                {tr("SimpleSteps"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *steps = new ESteps(preview);
steps->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
steps->setModel({QVariantMap{{"title", text("Selection")}, {"description", text("ChooseAWorkspace")}},
                 QVariantMap{{"title", text("Configuration")}, {"description", text("ConfigureProject")}},
                 QVariantMap{{"title", text("Done")}, {"description", text("Ready2")}}});
steps->setMaximumWidth(480);
steps->setSimple(true);
steps->setActive(1);
preview->addWidget(steps);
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
            auto *steps = new ESteps(preview);
            steps->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
            steps->setModel({QVariantMap{{"title", text("Selection")}, {"description", text("ChooseAWorkspace")}},
                             QVariantMap{{"title", text("Configuration")}, {"description", text("ConfigureProject")}},
                             QVariantMap{{"title", text("Done")}, {"description", text("Ready2")}}});
            steps->setMaximumWidth(480);
            steps->setProcessStatus("error");
            steps->setFinishStatus("success");
            preview->addWidget(steps);
            auto *next = new EButton(text("Next"), preview);
            next->setObjectName("galleryNextStep");
            preview->contentLayout()->addWidget(next, 0, Qt::AlignLeft);
            QObject::connect(steps, &ESteps::changed, next, [next, text](int current)
            {
                next->setText(text(current >= 3 ? "StartOver" : "Next"));
            });
            QObject::connect(next, &EButton::clicked, steps, [steps]
            {
                if (steps->current() >= 3)
                    steps->setActive(0);
                else
                    steps->advance();
            });
            cases.append(
                {tr("StepStatus"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *steps = new ESteps(preview);
steps->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
steps->setModel({QVariantMap{{"title", text("Selection")}, {"description", text("ChooseAWorkspace")}},
                 QVariantMap{{"title", text("Configuration")}, {"description", text("ConfigureProject")}},
                 QVariantMap{{"title", text("Done")}, {"description", text("Ready2")}}});
steps->setMaximumWidth(480);
steps->setProcessStatus("error");
steps->setFinishStatus("success");
preview->addWidget(steps);
auto *next = new EButton(text("Next"), preview);
next->setObjectName("galleryNextStep");
preview->contentLayout()->addWidget(next, 0, Qt::AlignLeft);
QObject::connect(steps, &ESteps::changed, next, [next, text](int current)
{
    next->setText(text(current >= 3 ? "StartOver" : "Next"));
});
QObject::connect(next, &EButton::clicked, steps, [steps]
{
    if (steps->current() >= 3)
        steps->setActive(0);
    else
        steps->advance();
});
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *steps = new ESteps(preview);
            steps->setFixedWidth(600);
            steps->setModel({QVariantMap{{"title", "Create"}, {"description", "Create a project"}},
                             QVariantMap{{"title", "Configure"}, {"description", "Choose settings"}},
                             QVariantMap{{"title", "Complete"}, {"description", "Ready to start"}}});
            steps->setActive(1);
            preview->addWidget(steps);
            steps->setSpace("30%");
            steps->setAlignCenter(true);
            steps->setClickable(true);
            steps->setModel({QVariantMap{{"title", "Create"}},
                             QVariantMap{{"title", "Disabled"}, {"disabled", true}},
                             QVariantMap{{"title", "Complete"}}});
            cases.append(
                {tr("StepsSpacingAndDisabled"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*steps=new "
                     "ESteps(preview);steps->setFixedWidth(600);steps->setModel({QVariantMap{{\"title\",\"Create\"},{"
                     "\"description\",\"Create a "
                     "project\"}},QVariantMap{{\"title\",\"Configure\"},{\"description\",\"Choose "
                     "settings\"}},QVariantMap{{\"title\",\"Complete\"},{\"description\",\"Ready to "
                     "start\"}}});steps->setActive(1);preview->addWidget(steps);\nsteps->setSpace(\"30%\");steps->"
                     "setAlignCenter(true);steps->setClickable(true);steps->setModel({QVariantMap{{\"title\","
                     "\"Create\"}},QVariantMap{{\"title\",\"Disabled\"},{\"disabled\",true}},QVariantMap{{\"title\","
                     "\"Complete\"}}});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EBreadcrumb")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *crumb = new EBreadcrumb(preview);
            const QStringList path = chinese ? QStringList{QStringLiteral("首页"), QStringLiteral("组件"), QStringLiteral("导航")}
                                             : QStringList{"Home", "Components", "Navigation"};
            crumb->setItems(path);
            preview->addWidget(crumb);
            auto *status = new EText(text("CurrentLocationNavigation"), preview);
            status->setColor(EControlStyle::tokens().textRegular);
            preview->addWidget(status);
            QObject::connect(crumb, &EBreadcrumb::clicked, status, [status, path, text](int index)
            {
                status->setText(text("NavigateTo") + path.value(index));
            });
            QObject::connect(ETheme::instance(), &ETheme::changed, status,
                             [status] { status->setColor(EControlStyle::tokens().textRegular); });
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *crumb = new EBreadcrumb(preview);
const QStringList path = chinese ? QStringList{QStringLiteral("首页"), QStringLiteral("组件"), QStringLiteral("导航")}
                                 : QStringList{"Home", "Components", "Navigation"};
crumb->setItems(path);
preview->addWidget(crumb);
auto *status = new EText(text("CurrentLocationNavigation"), preview);
status->setColor(EControlStyle::tokens().textRegular);
preview->addWidget(status);
QObject::connect(crumb, &EBreadcrumb::clicked, status, [status, path, text](int index)
{
    status->setText(text("NavigateTo") + path.value(index));
});
QObject::connect(ETheme::instance(), &ETheme::changed, status,
                 [status] { status->setColor(EControlStyle::tokens().textRegular); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *crumb = new EBreadcrumb(preview);
            crumb->setItems({text("Workspace2"), text("Project"), text("Details")});
            crumb->setSeparatorIcon(int(EIcons::IconType::CHEVRON_RIGHT));
            preview->addWidget(crumb);
            cases.append(
                {tr("IconSeparator"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *crumb = new EBreadcrumb(preview);
crumb->setItems({text("Workspace2"), text("Project"), text("Details")});
crumb->setSeparatorIcon(int(EIcons::IconType::CHEVRON_RIGHT));
preview->addWidget(crumb);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *crumb = new EBreadcrumb(preview);
            crumb->setItems({text("Workspace2"), text("Project"), text("Details")});
            crumb->setSeparator(QStringLiteral("→"));
            preview->addWidget(crumb);
            cases.append(
                {tr("TextSeparator"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *crumb = new EBreadcrumb(preview);
crumb->setItems({text("Workspace2"), text("Project"), text("Details")});
crumb->setSeparator(QStringLiteral("→"));
preview->addWidget(crumb);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *crumb = new EBreadcrumb(preview);
            crumb->setItems({text("Workspace2"), text("Project"), text("Details")});
            crumb->setClickableLast(true);
            preview->addWidget(crumb);
            cases.append(
                {tr("ClickableCurrentItem"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *crumb = new EBreadcrumb(preview);
crumb->setItems({text("Workspace2"), text("Project"), text("Details")});
crumb->setClickableLast(true);
preview->addWidget(crumb);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *crumb = new EBreadcrumb(preview);
            crumb->setItems({text("Workspace2"), text("Project"), text("Details")});
            crumb->setEnabled(false);
            preview->addWidget(crumb);
            cases.append(
                {tr("DisabledBreadcrumb"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *crumb = new EBreadcrumb(preview);
crumb->setItems({text("Workspace2"), text("Project"), text("Details")});
crumb->setEnabled(false);
preview->addWidget(crumb);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *crumb = new EBreadcrumb(preview);
            crumb->setItems({"Home", "Components", "Navigation"});
            preview->addWidget(crumb);
            auto *tag = new ETag(crumb);
            tag->setText("Project");
            tag->setStyleType(EStyle::Primary);
            crumb->setItemWidget(1, tag);
            cases.append(
                {tr("BreadcrumbCustomItem"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*crumb=new "
                     "EBreadcrumb(preview);crumb->setItems({\"Home\",\"Components\",\"Navigation\"});preview->"
                     "addWidget(crumb);\nauto *tag=new "
                     "ETag(crumb);tag->setText(\"Project\");tag->setStyleType(EStyle::Primary);crumb->setItemWidget(1,"
                     "tag);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    return {};
}
