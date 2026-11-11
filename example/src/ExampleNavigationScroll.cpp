#include <QScrollBar>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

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
            auto *status = new EText(preview);
            preview->addWidget(status);
            QObject::connect(dock,
                             &EDock::command,
                             status,
                             [status](const QVariant &command, const QVariant &)
                             { status->setText(command.toString()); });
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
                     "preview->addWidget(dock);auto *status=new "
                     "EText(preview);preview->addWidget(status);QObject::connect(dock,&EDock::command,status,[status]("
                     "const QVariant &command,const QVariant &){status->setText(command.toString());});")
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
            cases.append(
                {tr("BasicUsage"),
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
                     "QObject *>(sections[i])}});anchor->setModel(links);preview->addWidget(anchor);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            auto root = links[0].toMap();
            root.insert("children", QVariantList{links[1], links[2]});
            anchor->setModel({root, links[3]});
            anchor->setSelectScrollTop(true);
            cases.append(
                {tr("LinkedSections"),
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
                     "QObject *>(sections[i])}});anchor->setModel(links);preview->addWidget(anchor);\nauto "
                     "root=links[0].toMap();root.insert(\"children\",QVariantList{links[1],links[2]});anchor->setModel("
                     "{root,links[3]});anchor->setSelectScrollTop(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            anchor->setFixedWidth(620);
            anchor->setDirection(Qt::Horizontal);
            anchor->setType("underline");
            cases.append(
                {tr("HorizontalAnchor"),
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
                     "QObject "
                     "*>(sections[i])}});anchor->setModel(links);preview->addWidget(anchor);\nanchor->setFixedWidth("
                     "620);anchor->setDirection(Qt::Horizontal);anchor->setType(\"underline\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            anchor->setDuration(300);
            anchor->setOffset(12);
            anchor->setBound(2);
            cases.append(
                {tr("AnimatedAnchor"),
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
                     "QObject "
                     "*>(sections[i])}});anchor->setModel(links);preview->addWidget(anchor);\nanchor->setDuration(300);"
                     "anchor->setOffset(12);anchor->setBound(2);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            auto disabled = links[1].toMap();
            disabled.insert("disabled", true);
            links[1] = disabled;
            anchor->setModel(links);
            cases.append(
                {tr("DisabledAnchor"),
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
                     "QObject *>(sections[i])}});anchor->setModel(links);preview->addWidget(anchor);\nauto "
                     "disabled=links[1].toMap();disabled.insert(\"disabled\",true);links[1]=disabled;anchor->setModel("
                     "links);")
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
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setVisibilityHeight(100);
            preview->addWidget(button);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(260); });
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(500,180);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);content->setSpacing(0);QList<"
                     "QWidget *> sections;for(int i=0;i<4;++i){auto *section=new EText(QString(\"Section "
                     "%1\").arg(i+1),content);section->setFixedHeight(180);content->addWidget(section);sections.append("
                     "section);}area->setWidget(content);preview->addWidget(area);\nauto *button=new "
                     "EBacktop(preview);button->setTarget(area);button->setVisibilityHeight(100);preview->addWidget("
                     "button);QTimer::singleShot(0,area,[area]{area->verticalScrollBar()->setValue(260);});\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setVisibilityHeight(100);
            preview->addWidget(button);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(260); });
            button->setDuration(0);
            button->setVisibilityHeight(0);
            cases.append(
                {tr("AlwaysVisibleBacktop"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(500,180);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);content->setSpacing(0);QList<"
                     "QWidget *> sections;for(int i=0;i<4;++i){auto *section=new EText(QString(\"Section "
                     "%1\").arg(i+1),content);section->setFixedHeight(180);content->addWidget(section);sections.append("
                     "section);}area->setWidget(content);preview->addWidget(area);\nauto *button=new "
                     "EBacktop(preview);button->setTarget(area);button->setVisibilityHeight(100);preview->addWidget("
                     "button);QTimer::singleShot(0,area,[area]{area->verticalScrollBar()->setValue(260);});\nbutton->"
                     "setDuration(0);button->setVisibilityHeight(0);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setVisibilityHeight(100);
            preview->addWidget(button);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(260); });
            button->setDuration(600);
            cases.append(
                {tr("BacktopAnimation"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(500,180);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);content->setSpacing(0);QList<"
                     "QWidget *> sections;for(int i=0;i<4;++i){auto *section=new EText(QString(\"Section "
                     "%1\").arg(i+1),content);section->setFixedHeight(180);content->addWidget(section);sections.append("
                     "section);}area->setWidget(content);preview->addWidget(area);\nauto *button=new "
                     "EBacktop(preview);button->setTarget(area);button->setVisibilityHeight(100);preview->addWidget("
                     "button);QTimer::singleShot(0,area,[area]{area->verticalScrollBar()->setValue(260);});\nbutton->"
                     "setDuration(600);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setVisibilityHeight(100);
            preview->addWidget(button);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(260); });
            button->setStyleType(EStyle::Success);
            button->setIconSource(int(EIcons::IconType::ARROW_UP));
            cases.append(
                {tr("BacktopIcon"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(500,180);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);content->setSpacing(0);QList<"
                     "QWidget *> sections;for(int i=0;i<4;++i){auto *section=new EText(QString(\"Section "
                     "%1\").arg(i+1),content);section->setFixedHeight(180);content->addWidget(section);sections.append("
                     "section);}area->setWidget(content);preview->addWidget(area);\nauto *button=new "
                     "EBacktop(preview);button->setTarget(area);button->setVisibilityHeight(100);preview->addWidget("
                     "button);QTimer::singleShot(0,area,[area]{area->verticalScrollBar()->setValue(260);});\nbutton->"
                     "setStyleType(EStyle::Success);button->setIconSource(int(EIcons::IconType::ARROW_UP));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setVisibilityHeight(100);
            preview->addWidget(button);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(260); });
            auto *second = new EScrollbar(preview);
            auto *text   = new EText("Alternate scroll target");
            text->setMinimumHeight(700);
            second->setWidget(text);
            second->setFixedSize(500, 140);
            preview->addWidget(second);
            auto *switchTarget = new EButton("Switch target", preview);
            preview->addWidget(switchTarget);
            QObject::connect(switchTarget,
                             &EButton::clicked,
                             button,
                             [button, second]
                             {
                                 button->setTarget(second);
                                 second->verticalScrollBar()->setValue(260);
                             });
            cases.append(
                {tr("BacktopRetarget"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(500,180);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);content->setSpacing(0);QList<"
                     "QWidget *> sections;for(int i=0;i<4;++i){auto *section=new EText(QString(\"Section "
                     "%1\").arg(i+1),content);section->setFixedHeight(180);content->addWidget(section);sections.append("
                     "section);}area->setWidget(content);preview->addWidget(area);\nauto *button=new "
                     "EBacktop(preview);button->setTarget(area);button->setVisibilityHeight(100);preview->addWidget("
                     "button);QTimer::singleShot(0,area,[area]{area->verticalScrollBar()->setValue(260);});\nauto "
                     "*second=new EScrollbar(preview);auto *text=new EText(\"Alternate scroll "
                     "target\");text->setMinimumHeight(700);second->setWidget(text);second->setFixedSize(500,140);"
                     "preview->addWidget(second);auto *switchTarget=new EButton(\"Switch "
                     "target\",preview);preview->addWidget(switchTarget);QObject::connect(switchTarget,&EButton::"
                     "clicked,button,[button,second]{button->setTarget(second);second->verticalScrollBar()->setValue("
                     "260);});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setVisibilityHeight(100);
            preview->addWidget(button);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(260); });
            auto *threshold = new ESpinBox(preview);
            threshold->setEditable(true);
            threshold->setRange(0, 500);
            threshold->setValue(100);
            preview->addWidget(threshold);
            QObject::connect(threshold,
                             QOverload<double>::of(&QDoubleSpinBox::valueChanged),
                             button,
                             [button](double value) { button->setVisibilityHeight(value); });
            cases.append(
                {tr("VisibilityThreshold"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(500,180);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);content->setSpacing(0);QList<"
                     "QWidget *> sections;for(int i=0;i<4;++i){auto *section=new EText(QString(\"Section "
                     "%1\").arg(i+1),content);section->setFixedHeight(180);content->addWidget(section);sections.append("
                     "section);}area->setWidget(content);preview->addWidget(area);\nauto *button=new "
                     "EBacktop(preview);button->setTarget(area);button->setVisibilityHeight(100);preview->addWidget("
                     "button);QTimer::singleShot(0,area,[area]{area->verticalScrollBar()->setValue(260);});\nauto "
                     "*threshold=new "
                     "ESpinBox(preview);threshold->setEditable(true);threshold->setRange(0,500);threshold->setValue("
                     "100);preview->addWidget("
                     "threshold);QObject::connect(threshold,QOverload<double>::of(&QDoubleSpinBox::valueChanged),"
                     "button,[button](double value){button->setVisibilityHeight(value);});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            auto *button = new EBacktop(preview);
            button->setTarget(area);
            button->setVisibilityHeight(100);
            preview->addWidget(button);
            QTimer::singleShot(0, area, [area] { area->verticalScrollBar()->setValue(260); });
            button->setEnabled(false);
            cases.append(
                {tr("DisabledBacktop"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(500,180);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);content->setSpacing(0);QList<"
                     "QWidget *> sections;for(int i=0;i<4;++i){auto *section=new EText(QString(\"Section "
                     "%1\").arg(i+1),content);section->setFixedHeight(180);content->addWidget(section);sections.append("
                     "section);}area->setWidget(content);preview->addWidget(area);\nauto *button=new "
                     "EBacktop(preview);button->setTarget(area);button->setVisibilityHeight(100);preview->addWidget("
                     "button);QTimer::singleShot(0,area,[area]{area->verticalScrollBar()->setValue(260);});\nbutton->"
                     "setEnabled(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EAffix")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *area = new EScrollbar(preview);
            area->setFixedSize(540, 200);
            auto *content = new EContainer;
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *intro = new EText("Scroll to keep the action visible", content);
            intro->setFixedHeight(60);
            content->addWidget(intro);
            auto *affix = new EAffix(content);
            affix->addWidget(new EButton(chinese ? QStringLiteral("固定操作") : QString("Sticky action"), affix));
            content->addWidget(affix);
            auto *body = new EText("Scrollable content", content);
            body->setMinimumHeight(600);
            content->addWidget(body);
            area->setWidget(content);
            preview->addWidget(area);
            affix->setTarget(area);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(540,200);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);auto *intro=new EText(\"Scroll "
                     "to keep the action visible\",content);intro->setFixedHeight(60);content->addWidget(intro);auto "
                     "*affix=new EAffix(content);affix->addWidget(new EButton(chinese ? QStringLiteral(\"固定操作\") : "
                     "QString(\"Sticky action\"),affix));content->addWidget(affix);auto *body=new EText(\"Scrollable "
                     "content\",content);body->setMinimumHeight(600);content->addWidget(body);area->setWidget(content);"
                     "preview->addWidget(area);affix->setTarget(area);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *area = new EScrollbar(preview);
            area->setFixedSize(540, 200);
            auto *content = new EContainer;
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *intro = new EText("Scroll to keep the action visible", content);
            intro->setFixedHeight(60);
            content->addWidget(intro);
            auto *affix = new EAffix(content);
            affix->addWidget(new EButton(chinese ? QStringLiteral("固定操作") : QString("Sticky action"), affix));
            content->addWidget(affix);
            auto *body = new EText("Scrollable content", content);
            body->setMinimumHeight(600);
            content->addWidget(body);
            area->setWidget(content);
            preview->addWidget(area);
            affix->setTarget(area);
            affix->setPosition(Qt::BottomEdge);
            affix->setOffset(12);
            cases.append(
                {tr("BottomAffix"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(540,200);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);auto *intro=new EText(\"Scroll "
                     "to keep the action visible\",content);intro->setFixedHeight(60);content->addWidget(intro);auto "
                     "*affix=new EAffix(content);affix->addWidget(new EButton(chinese ? QStringLiteral(\"固定操作\") : "
                     "QString(\"Sticky action\"),affix));content->addWidget(affix);auto *body=new EText(\"Scrollable "
                     "content\",content);body->setMinimumHeight(600);content->addWidget(body);area->setWidget(content);"
                     "preview->addWidget(area);affix->setTarget(area);\naffix->setPosition(Qt::BottomEdge);affix->"
                     "setOffset(12);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *area = new EScrollbar(preview);
            area->setFixedSize(540, 200);
            auto *content = new EContainer;
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *intro = new EText("Scroll to keep the action visible", content);
            intro->setFixedHeight(60);
            content->addWidget(intro);
            auto *affix = new EAffix(content);
            affix->addWidget(new EButton(chinese ? QStringLiteral("固定操作") : QString("Sticky action"), affix));
            content->addWidget(affix);
            auto *body = new EText("Scrollable content", content);
            body->setMinimumHeight(600);
            content->addWidget(body);
            area->setWidget(content);
            preview->addWidget(area);
            affix->setTarget(area);
            affix->setOffset(16);
            auto *status = new EText("Scroll to change state", preview);
            preview->addWidget(status);
            QObject::connect(affix,
                             &EAffix::changed,
                             status,
                             [status](bool fixed) { status->setText(fixed ? "Fixed" : "In flow"); });
            cases.append(
                {tr("TopAffixOffset"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(540,200);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);auto *intro=new EText(\"Scroll "
                     "to keep the action visible\",content);intro->setFixedHeight(60);content->addWidget(intro);auto "
                     "*affix=new EAffix(content);affix->addWidget(new EButton(chinese ? QStringLiteral(\"固定操作\") : "
                     "QString(\"Sticky action\"),affix));content->addWidget(affix);auto *body=new EText(\"Scrollable "
                     "content\",content);body->setMinimumHeight(600);content->addWidget(body);area->setWidget(content);"
                     "preview->addWidget(area);affix->setTarget(area);\naffix->setOffset(16);auto *status=new "
                     "EText(\"Scroll to change "
                     "state\",preview);preview->addWidget(status);QObject::connect(affix,&EAffix::changed,status,["
                     "status](bool fixed){status->setText(fixed ? \"Fixed\" : \"In flow\");});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *area = new EScrollbar(preview);
            area->setFixedSize(540, 200);
            auto *content = new EContainer;
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *intro = new EText("Scroll to keep the action visible", content);
            intro->setFixedHeight(60);
            content->addWidget(intro);
            auto *affix = new EAffix(content);
            affix->addWidget(new EButton(chinese ? QStringLiteral("固定操作") : QString("Sticky action"), affix));
            content->addWidget(affix);
            auto *body = new EText("Scrollable content", content);
            body->setMinimumHeight(600);
            content->addWidget(body);
            area->setWidget(content);
            preview->addWidget(area);
            affix->setTarget(area);
            affix->setAppendTo(preview);
            affix->setTeleported(true);
            cases.append(
                {tr("AffixedContent"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(540,200);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);auto *intro=new EText(\"Scroll "
                     "to keep the action visible\",content);intro->setFixedHeight(60);content->addWidget(intro);auto "
                     "*affix=new EAffix(content);affix->addWidget(new EButton(chinese ? QStringLiteral(\"固定操作\") : "
                     "QString(\"Sticky action\"),affix));content->addWidget(affix);auto *body=new EText(\"Scrollable "
                     "content\",content);body->setMinimumHeight(600);content->addWidget(body);area->setWidget(content);"
                     "preview->addWidget(area);affix->setTarget(area);\naffix->setAppendTo(preview);affix->"
                     "setTeleported(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *area = new EScrollbar(preview);
            area->setFixedSize(540, 200);
            auto *content = new EContainer;
            content->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *intro = new EText("Scroll to keep the action visible", content);
            intro->setFixedHeight(60);
            content->addWidget(intro);
            auto *affix = new EAffix(content);
            affix->addWidget(new EButton(chinese ? QStringLiteral("固定操作") : QString("Sticky action"), affix));
            content->addWidget(affix);
            auto *body = new EText("Scrollable content", content);
            body->setMinimumHeight(600);
            content->addWidget(body);
            area->setWidget(content);
            preview->addWidget(area);
            affix->setTarget(area);
            auto *toggle = new EButton("Toggle offset", preview);
            preview->addWidget(toggle);
            QObject::connect(toggle,
                             &EButton::clicked,
                             affix,
                             [affix]
                             {
                                 affix->setOffset(affix->offset() == 0 ? 24 : 0);
                                 affix->updateRoot();
                             });
            cases.append(
                {tr("AffixStatus"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*area=new EScrollbar(preview);area->setFixedSize(540,200);auto *content=new "
                     "EContainer;content->contentLayout()->setContentsMargins(0,0,0,0);auto *intro=new EText(\"Scroll "
                     "to keep the action visible\",content);intro->setFixedHeight(60);content->addWidget(intro);auto "
                     "*affix=new EAffix(content);affix->addWidget(new EButton(chinese ? QStringLiteral(\"固定操作\") : "
                     "QString(\"Sticky action\"),affix));content->addWidget(affix);auto *body=new EText(\"Scrollable "
                     "content\",content);body->setMinimumHeight(600);content->addWidget(body);area->setWidget(content);"
                     "preview->addWidget(area);affix->setTarget(area);\nauto *toggle=new EButton(\"Toggle "
                     "offset\",preview);preview->addWidget(toggle);QObject::connect(toggle,&EButton::clicked,affix,["
                     "affix]{affix->setOffset(affix->offset()==0 ? 24 : 0);affix->updateRoot();});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ESteps")
    {
        QList<ExampleCase> cases;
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
            steps->setClickable(true);
            auto *next = new EButton("Next", preview);
            preview->addWidget(next);
            QObject::connect(next,
                             &EButton::clicked,
                             steps,
                             [steps] { steps->setActive(steps->current() >= 3 ? 0 : steps->current() + 1); });
            cases.append(
                {tr("ClickableSteps"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*steps=new "
                     "ESteps(preview);steps->setFixedWidth(600);steps->setModel({QVariantMap{{\"title\",\"Create\"},{"
                     "\"description\",\"Create a "
                     "project\"}},QVariantMap{{\"title\",\"Configure\"},{\"description\",\"Choose "
                     "settings\"}},QVariantMap{{\"title\",\"Complete\"},{\"description\",\"Ready to "
                     "start\"}}});steps->setActive(1);preview->addWidget(steps);\nsteps->setClickable(true);auto "
                     "*next=new "
                     "EButton(\"Next\",preview);preview->addWidget(next);QObject::connect(next,&EButton::clicked,steps,"
                     "[steps]{steps->setActive(steps->current()>=3 ? 0 : steps->current()+1);});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            steps->setDirection(Qt::Vertical);
            cases.append(
                {tr("VerticalSteps"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*steps=new "
                     "ESteps(preview);steps->setFixedWidth(600);steps->setModel({QVariantMap{{\"title\",\"Create\"},{"
                     "\"description\",\"Create a "
                     "project\"}},QVariantMap{{\"title\",\"Configure\"},{\"description\",\"Choose "
                     "settings\"}},QVariantMap{{\"title\",\"Complete\"},{\"description\",\"Ready to "
                     "start\"}}});steps->setActive(1);preview->addWidget(steps);\nsteps->setDirection(Qt::Vertical);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            steps->setSimple(true);
            cases.append(
                {tr("SimpleSteps"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*steps=new "
                     "ESteps(preview);steps->setFixedWidth(600);steps->setModel({QVariantMap{{\"title\",\"Create\"},{"
                     "\"description\",\"Create a "
                     "project\"}},QVariantMap{{\"title\",\"Configure\"},{\"description\",\"Choose "
                     "settings\"}},QVariantMap{{\"title\",\"Complete\"},{\"description\",\"Ready to "
                     "start\"}}});steps->setActive(1);preview->addWidget(steps);\nsteps->setSimple(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            steps->setModel(
                {QVariantMap{{"title", "Success"}, {"status", "success"}, {"iconSource", int(EIcons::IconType::CHECK)}},
                 QVariantMap{{"title", "Failed"}, {"status", "error"}},
                 QVariantMap{{"title", "Waiting"}}});
            cases.append(
                {tr("StepStatus"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*steps=new "
                     "ESteps(preview);steps->setFixedWidth(600);steps->setModel({QVariantMap{{\"title\",\"Create\"},{"
                     "\"description\",\"Create a "
                     "project\"}},QVariantMap{{\"title\",\"Configure\"},{\"description\",\"Choose "
                     "settings\"}},QVariantMap{{\"title\",\"Complete\"},{\"description\",\"Ready to "
                     "start\"}}});steps->setActive(1);preview->addWidget(steps);\nsteps->setModel({QVariantMap{{"
                     "\"title\",\"Success\"},{\"status\",\"success\"},{\"iconSource\",int(EIcons::IconType::CHECK)}},"
                     "QVariantMap{{\"title\",\"Failed\"},{\"status\",\"error\"}},QVariantMap{{\"title\",\"Waiting\"}}})"
                     ";")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*steps=new "
                     "ESteps(preview);steps->setFixedWidth(600);steps->setModel({QVariantMap{{\"title\",\"Create\"},{"
                     "\"description\",\"Create a "
                     "project\"}},QVariantMap{{\"title\",\"Configure\"},{\"description\",\"Choose "
                     "settings\"}},QVariantMap{{\"title\",\"Complete\"},{\"description\",\"Ready to "
                     "start\"}}});steps->setActive(1);preview->addWidget(steps);\n")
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
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *crumb = new EBreadcrumb(preview);
            crumb->setItems({"Home", "Components", "Navigation"});
            preview->addWidget(crumb);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*crumb=new "
                     "EBreadcrumb(preview);crumb->setItems({\"Home\",\"Components\",\"Navigation\"});preview->"
                     "addWidget(crumb);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *crumb = new EBreadcrumb(preview);
            crumb->setItems({"Home", "Components", "Navigation"});
            preview->addWidget(crumb);
            crumb->setSeparatorIcon(int(EIcons::IconType::CHEVRON_RIGHT));
            auto *second = new EBreadcrumb(preview);
            second->setItems({"Home", "Project", "Details"});
            second->setSeparator(":");
            preview->addWidget(second);
            cases.append(
                {tr("IconSeparator"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*crumb=new "
                     "EBreadcrumb(preview);crumb->setItems({\"Home\",\"Components\",\"Navigation\"});preview->"
                     "addWidget(crumb);\ncrumb->setSeparatorIcon(int(EIcons::IconType::CHEVRON_RIGHT));auto "
                     "*second=new "
                     "EBreadcrumb(preview);second->setItems({\"Home\",\"Project\",\"Details\"});second->setSeparator("
                     "\":\");preview->addWidget(second);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *crumb = new EBreadcrumb(preview);
            crumb->setItems({"Home", "Components", "Navigation"});
            preview->addWidget(crumb);
            crumb->setClickableLast(true);
            auto *status = new EText(preview);
            preview->addWidget(status);
            QObject::connect(crumb,
                             &EBreadcrumb::selected,
                             status,
                             [status](int index) { status->setText(QString::number(index)); });
            cases.append(
                {tr("ClickableCurrentItem"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*crumb=new "
                     "EBreadcrumb(preview);crumb->setItems({\"Home\",\"Components\",\"Navigation\"});preview->"
                     "addWidget(crumb);\ncrumb->setClickableLast(true);auto *status=new "
                     "EText(preview);preview->addWidget(status);QObject::connect(crumb,&EBreadcrumb::selected,status,["
                     "status](int index){status->setText(QString::number(index));});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *crumb = new EBreadcrumb(preview);
            crumb->setItems({"Home", "Components", "Navigation"});
            preview->addWidget(crumb);
            crumb->setModel({QVariantMap{{"text", "Home"}},
                             QVariantMap{{"text", "Disabled"}, {"disabled", true}},
                             QVariantMap{{"text", "Current"}}});
            cases.append(
                {tr("DisabledBreadcrumb"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*crumb=new "
                     "EBreadcrumb(preview);crumb->setItems({\"Home\",\"Components\",\"Navigation\"});preview->"
                     "addWidget(crumb);\ncrumb->setModel({QVariantMap{{\"text\",\"Home\"}},QVariantMap{{\"text\","
                     "\"Disabled\"},{\"disabled\",true}},QVariantMap{{\"text\",\"Current\"}}});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *crumb = new EBreadcrumb(preview);
            crumb->setItems({"Home", "Components", "Navigation"});
            preview->addWidget(crumb);
            crumb->setSeparator(":");
            cases.append(
                {tr("TextSeparator"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview=new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese) : "
                     "QLocale(QLocale::English));\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                     "*crumb=new "
                     "EBreadcrumb(preview);crumb->setItems({\"Home\",\"Components\",\"Navigation\"});preview->"
                     "addWidget(crumb);\ncrumb->setSeparator(\":\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    return {};
}
