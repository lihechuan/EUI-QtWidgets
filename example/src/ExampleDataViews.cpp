#include <QFile>
#include <QTimer>
#include <QJsonArray>
#include <QJsonDocument>
#include <QStyledItemDelegate>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> dataViewExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "EPagination")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(12);
            auto *pages = new EPagination(preview);
            pages->setTotal(258);
            pages->setPageSizes({10, 20, 50, 100});
            pages->setPageLayout("total, sizes, prev, pager, next, jumper");
            preview->addWidget(pages);
            auto *status = new EText(preview);
            preview->addWidget(status);
            const auto update = [pages, status, pattern = tr("PageSizeStatus")] { status->setText(pattern.arg(pages->page()).arg(pages->pageSize())); };
            QObject::connect(pages, &EPagination::changed, status, [update](int, int) { update(); });
            update();
            cases.append({tr("PageSizeAndPageJump"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(12);
auto *pages = new EPagination(preview);
pages->setTotal(258);
pages->setPageSizes({10, 20, 50, 100});
pages->setPageLayout("total, sizes, prev, pager, next, jumper");
preview->addWidget(pages);
auto *status = new EText(preview);
preview->addWidget(status);
const auto update = [pages, status, pattern = QStringLiteral("第 %1 页，每页 %2 条")] { status->setText(pattern.arg(pages->page()).arg(pages->pageSize())); };
QObject::connect(pages, &EPagination::changed, status, [update](int, int) { update(); });
update();)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(12);
auto *pages = new EPagination(preview);
pages->setTotal(258);
pages->setPageSizes({10, 20, 50, 100});
pages->setPageLayout("total, sizes, prev, pager, next, jumper");
preview->addWidget(pages);
auto *status = new EText(preview);
preview->addWidget(status);
const auto update = [pages, status, pattern = QStringLiteral("Page %1; items per page: %2")] { status->setText(pattern.arg(pages->page()).arg(pages->pageSize())); };
QObject::connect(pages, &EPagination::changed, status, [update](int, int) { update(); });
update();)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(20);
            auto *pages = new EPagination(preview);
            pages->setTotal(256);
            pages->setPageSize(10);
            preview->addWidget(pages);
            auto *status = new EText(preview);
            status->setColor(ETheme::instance()->text());
            preview->addWidget(status);
            const auto update = [pages, status, pattern = tr("Page1Of2")] { status->setText(pattern.arg(pages->page()).arg(pages->pageCount())); };
            QObject::connect(pages, &EPagination::changed, status, [update](int, int) { update(); });
            update();
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *pages = new EPagination(preview);
pages->setTotal(256);
pages->setPageSize(10);
preview->addWidget(pages);
auto *status = new EText(preview);
status->setColor(ETheme::instance()->text());
preview->addWidget(status);
const auto update = [pages, status, pattern = QStringLiteral("当前第 %1 页，共 %2 页")] { status->setText(pattern.arg(pages->page()).arg(pages->pageCount())); };
QObject::connect(pages, &EPagination::changed, status, [update](int, int) { update(); });
update();)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *pages = new EPagination(preview);
pages->setTotal(256);
pages->setPageSize(10);
preview->addWidget(pages);
auto *status = new EText(preview);
status->setColor(ETheme::instance()->text());
preview->addWidget(status);
const auto update = [pages, status, pattern = QStringLiteral("Page %1 of %2")] { status->setText(pattern.arg(pages->page()).arg(pages->pageCount())); };
QObject::connect(pages, &EPagination::changed, status, [update](int, int) { update(); });
update();)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *pages = new EPagination(preview);
            pages->setTotal(240);
            pages->setPageSize(20);
            pages->setButtonBackground(true);
            pages->setPageSizes({10, 20, 50});
            pages->setPageLayout("total, sizes, prev, pager, next, jumper");
            preview->addWidget(pages);
            cases.append({tr("FullPagination"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *pages = new EPagination(preview);
pages->setTotal(240);
pages->setPageSize(20);
pages->setButtonBackground(true);
pages->setPageSizes({10, 20, 50});
pages->setPageLayout("total, sizes, prev, pager, next, jumper");
preview->addWidget(pages);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *pages = new EPagination(preview);
pages->setTotal(240);
pages->setPageSize(20);
pages->setButtonBackground(true);
pages->setPageSizes({10, 20, 50});
pages->setPageLayout("total, sizes, prev, pager, next, jumper");
preview->addWidget(pages);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *pages = new EPagination(preview);
            pages->setTotal(80);
            pages->setPageSize(10);
            pages->setPagerCount(5);
            pages->setSize(ESize::Small);
            preview->addWidget(pages);
            auto *hidden = new EPagination(preview);
            hidden->setTotal(5);
            hidden->setHideOnSinglePage(true);
            preview->addWidget(hidden);
            cases.append({tr("CompactPagination"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *pages = new EPagination(preview);
pages->setTotal(80);
pages->setPageSize(10);
pages->setPagerCount(5);
pages->setSize(ESize::Small);
preview->addWidget(pages);
auto *hidden = new EPagination(preview);
hidden->setTotal(5);
hidden->setHideOnSinglePage(true);
preview->addWidget(hidden);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *pages = new EPagination(preview);
pages->setTotal(80);
pages->setPageSize(10);
pages->setPagerCount(5);
pages->setSize(ESize::Small);
preview->addWidget(pages);
auto *hidden = new EPagination(preview);
hidden->setTotal(5);
hidden->setHideOnSinglePage(true);
preview->addWidget(hidden);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *pages = new EPagination(preview);
            pages->setPage(3);
            pages->setTotal(360);
            pages->setPageSize(20);
            pages->setShowTotal(true);
            preview->addWidget(pages);
            auto *status = new EText(preview);
            preview->addWidget(status);
            const auto update = [pages, status, pattern = tr("CurrentPageAndSize")] { status->setText(pattern.arg(pages->page()).arg(pages->pageSize())); };
            QObject::connect(pages, &EPagination::changed, status, [update](int, int) { update(); });
            update();
            cases.append({tr("PaginationState"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *pages = new EPagination(preview);
pages->setPage(3);
pages->setTotal(360);
pages->setPageSize(20);
pages->setShowTotal(true);
preview->addWidget(pages);
auto *status = new EText(preview);
preview->addWidget(status);
const auto update = [pages, status, pattern = QStringLiteral("当前页：%1，每页：%2")] { status->setText(pattern.arg(pages->page()).arg(pages->pageSize())); };
QObject::connect(pages, &EPagination::changed, status, [update](int, int) { update(); });
update();)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *pages = new EPagination(preview);
pages->setPage(3);
pages->setTotal(360);
pages->setPageSize(20);
pages->setShowTotal(true);
preview->addWidget(pages);
auto *status = new EText(preview);
preview->addWidget(status);
const auto update = [pages, status, pattern = QStringLiteral("Current page: %1; items per page: %2")] { status->setText(pattern.arg(pages->page()).arg(pages->pageSize())); };
QObject::connect(pages, &EPagination::changed, status, [update](int, int) { update(); });
update();)CPP"), preview});
        }
        return cases;
    }
    if (name == "ETree")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *tree = new ETree(preview);
            tree->setNodes(
                {QVariantMap{
                     {"id", "team"},
                     {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "design"},
                                               {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                                   QVariantMap{{"id", "engineering"},
                                               {"label", chinese ? QStringLiteral("研发") : QString("Engineering")}},
                                   QVariantMap{{"id", "archived"},
                                               {"label", chinese ? QStringLiteral("已归档") : QString("Archived")},
                                               {"disabled", true}}}}},
                 QVariantMap{
                     {"id", "operations"},
                     {"label", chinese ? QStringLiteral("运营") : QString("Operations")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "support"},
                                               {"label", chinese ? QStringLiteral("支持") : QString("Support")}}}}}});
            tree->setMinimumHeight(220);
            preview->addWidget(tree);
            tree->setExpandedKeys({"team"});
            tree->setCurrentKey("design");
            cases.append({tr("BasicUsage"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                              "QLocale::UnitedStates));\nauto *tree = new "
                              "ETree(preview);\ntree->setNodes({QVariantMap{{\"id\",\"team\"},{\"label\",chinese ? "
                              "QStringLiteral(\"产品团队\") : QString(\"Product "
                              "team\")},{\"children\",QVariantList{QVariantMap{{\"id\",\"design\"},{\"label\",chinese "
                              "? QStringLiteral(\"设计\") : "
                              "QString(\"Design\")}},QVariantMap{{\"id\",\"engineering\"},{\"label\",chinese ? "
                              "QStringLiteral(\"研发\") : "
                              "QString(\"Engineering\")}},QVariantMap{{\"id\",\"archived\"},{\"label\",chinese ? "
                              "QStringLiteral(\"已归档\") : "
                              "QString(\"Archived\")},{\"disabled\",true}}}}},QVariantMap{{\"id\",\"operations\"},{"
                              "\"label\",chinese ? QStringLiteral(\"运营\") : "
                              "QString(\"Operations\")},{\"children\",QVariantList{QVariantMap{{\"id\",\"support\"},{"
                              "\"label\",chinese ? QStringLiteral(\"支持\") : "
                              "QString(\"Support\")}}}}}});\ntree->setMinimumHeight(220);\npreview->addWidget(tree);"
                              "\ntree->setExpandedKeys({\"team\"});\ntree->setCurrentKey(\"design\");")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *tree = new ETree(preview);
            tree->setNodes(
                {QVariantMap{
                     {"id", "team"},
                     {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "design"},
                                               {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                                   QVariantMap{{"id", "engineering"},
                                               {"label", chinese ? QStringLiteral("研发") : QString("Engineering")}},
                                   QVariantMap{{"id", "archived"},
                                               {"label", chinese ? QStringLiteral("已归档") : QString("Archived")},
                                               {"disabled", true}}}}},
                 QVariantMap{
                     {"id", "operations"},
                     {"label", chinese ? QStringLiteral("运营") : QString("Operations")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "support"},
                                               {"label", chinese ? QStringLiteral("支持") : QString("Support")}}}}}});
            tree->setMinimumHeight(220);
            preview->addWidget(tree);
            tree->setShowCheckbox(true);
            tree->setDraggable(true);
            tree->setExpandedKeys({"team"});
            tree->setExpandOnClickNode(true);
            auto *filter = new EInput(preview);
            filter->setPlaceholderText(chinese ? QStringLiteral("筛选节点") : QString("Filter nodes"));
            QObject::connect(filter, &EInput::textChanged, tree, &ETree::filter);
            preview->addWidget(filter);
            auto *check = new EButton(chinese ? QStringLiteral("勾选团队") : QString("Check team"), preview);
            QObject::connect(check, &EButton::clicked, tree, [tree] { tree->setCheckedKeys({"team"}); });
            preview->addWidget(check);
            auto *status = new EText(preview);
            status->setWordWrap(true);
            QObject::connect(tree,
                             &ETree::checkedKeysChanged,
                             status,
                             [tree, status]
                             {
                                 QStringList full, half;
                                 for (const auto &key : tree->checkedKeys())
                                     full.append(key.toString());
                                 for (const auto &key : tree->halfCheckedKeys())
                                     half.append(key.toString());
                                 status->setText(
                                     QString("Checked: %1 | Partial: %2").arg(full.join(", "), half.join(", ")));
                             });
            preview->addWidget(status);
            cases.append(
                {tr("CheckingPartialSelectionFilteringAndDragAndDrop"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                     "QLocale::UnitedStates));\nauto *tree = new "
                     "ETree(preview);\ntree->setNodes({QVariantMap{{\"id\",\"team\"},{\"label\",chinese ? "
                     "QStringLiteral(\"产品团队\") : QString(\"Product "
                     "team\")},{\"children\",QVariantList{QVariantMap{{\"id\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : "
                     "QString(\"Design\")}},QVariantMap{{\"id\",\"engineering\"},{\"label\",chinese ? "
                     "QStringLiteral(\"研发\") : "
                     "QString(\"Engineering\")}},QVariantMap{{\"id\",\"archived\"},{\"label\",chinese ? "
                     "QStringLiteral(\"已归档\") : "
                     "QString(\"Archived\")},{\"disabled\",true}}}}},QVariantMap{{\"id\",\"operations\"},{\"label\","
                     "chinese ? QStringLiteral(\"运营\") : "
                     "QString(\"Operations\")},{\"children\",QVariantList{QVariantMap{{\"id\",\"support\"},{\"label\","
                     "chinese ? QStringLiteral(\"支持\") : "
                     "QString(\"Support\")}}}}}});\ntree->setMinimumHeight(220);\npreview->addWidget(tree);\ntree->"
                     "setShowCheckbox(true);tree->setDraggable(true);tree->setExpandedKeys({\"team\"});tree->"
                     "setExpandOnClickNode(true);\nauto *filter = new "
                     "EInput(preview);filter->setPlaceholderText(chinese ? QStringLiteral(\"筛选节点\") : "
                     "QString(\"Filter "
                     "nodes\"));\nQObject::connect(filter,&EInput::textChanged,tree,&ETree::filter);preview->addWidget("
                     "filter);\nauto *check = new EButton(chinese ? QStringLiteral(\"勾选团队\") : QString(\"Check "
                     "team\"),preview);\nQObject::connect(check,&EButton::clicked,tree,[tree] "
                     "{tree->setCheckedKeys({\"team\"});});preview->addWidget(check);\nauto *status = new "
                     "EText(preview);status->setWordWrap(true);\nQObject::connect(tree,&ETree::checkedKeysChanged,"
                     "status,[tree,status] {QStringList full,half;for(const auto "
                     "&key:tree->checkedKeys())full.append(key.toString());for(const auto "
                     "&key:tree->halfCheckedKeys())half.append(key.toString());status->setText(QString(\"Checked: %1 | "
                     "Partial: %2\").arg(full.join(\", \"),half.join(\", \")));});preview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *tree = new ETree(preview);
            tree->setNodes(
                {QVariantMap{
                     {"id", "team"},
                     {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "design"},
                                               {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                                   QVariantMap{{"id", "engineering"},
                                               {"label", chinese ? QStringLiteral("研发") : QString("Engineering")}},
                                   QVariantMap{{"id", "archived"},
                                               {"label", chinese ? QStringLiteral("已归档") : QString("Archived")},
                                               {"disabled", true}}}}},
                 QVariantMap{
                     {"id", "operations"},
                     {"label", chinese ? QStringLiteral("运营") : QString("Operations")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "support"},
                                               {"label", chinese ? QStringLiteral("支持") : QString("Support")}}}}}});
            tree->setMinimumHeight(220);
            preview->addWidget(tree);
            tree->setShowCheckbox(true);
            tree->setCheckStrictly(true);
            tree->setDefaultExpandAll(true);
            tree->setCheckedKeys({"team", "support"});
            cases.append({tr("IndependentTreeChecks"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                              "QLocale::UnitedStates));\nauto *tree = new "
                              "ETree(preview);\ntree->setNodes({QVariantMap{{\"id\",\"team\"},{\"label\",chinese ? "
                              "QStringLiteral(\"产品团队\") : QString(\"Product "
                              "team\")},{\"children\",QVariantList{QVariantMap{{\"id\",\"design\"},{\"label\",chinese "
                              "? QStringLiteral(\"设计\") : "
                              "QString(\"Design\")}},QVariantMap{{\"id\",\"engineering\"},{\"label\",chinese ? "
                              "QStringLiteral(\"研发\") : "
                              "QString(\"Engineering\")}},QVariantMap{{\"id\",\"archived\"},{\"label\",chinese ? "
                              "QStringLiteral(\"已归档\") : "
                              "QString(\"Archived\")},{\"disabled\",true}}}}},QVariantMap{{\"id\",\"operations\"},{"
                              "\"label\",chinese ? QStringLiteral(\"运营\") : "
                              "QString(\"Operations\")},{\"children\",QVariantList{QVariantMap{{\"id\",\"support\"},{"
                              "\"label\",chinese ? QStringLiteral(\"支持\") : "
                              "QString(\"Support\")}}}}}});\ntree->setMinimumHeight(220);\npreview->addWidget(tree);"
                              "\ntree->setShowCheckbox(true);tree->setCheckStrictly(true);tree->setDefaultExpandAll("
                              "true);tree->setCheckedKeys({\"team\",\"support\"});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *tree = new ETree(preview);
            tree->setNodes(
                {QVariantMap{
                     {"id", "team"},
                     {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "design"},
                                               {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                                   QVariantMap{{"id", "engineering"},
                                               {"label", chinese ? QStringLiteral("研发") : QString("Engineering")}},
                                   QVariantMap{{"id", "archived"},
                                               {"label", chinese ? QStringLiteral("已归档") : QString("Archived")},
                                               {"disabled", true}}}}},
                 QVariantMap{
                     {"id", "operations"},
                     {"label", chinese ? QStringLiteral("运营") : QString("Operations")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "support"},
                                               {"label", chinese ? QStringLiteral("支持") : QString("Support")}}}}}});
            tree->setMinimumHeight(220);
            preview->addWidget(tree);
            tree->setDefaultExpandAll(true);
            auto *filter = new EInput(preview);
            filter->setPlaceholderText(chinese ? QStringLiteral("按节点名称筛选") : QString("Filter by node label"));
            QObject::connect(filter, &EInput::textChanged, tree, &ETree::filter);
            preview->addWidget(filter);
            cases.append({tr("TreeFiltering"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                              "QLocale::UnitedStates));\nauto *tree = new "
                              "ETree(preview);\ntree->setNodes({QVariantMap{{\"id\",\"team\"},{\"label\",chinese ? "
                              "QStringLiteral(\"产品团队\") : QString(\"Product "
                              "team\")},{\"children\",QVariantList{QVariantMap{{\"id\",\"design\"},{\"label\",chinese "
                              "? QStringLiteral(\"设计\") : "
                              "QString(\"Design\")}},QVariantMap{{\"id\",\"engineering\"},{\"label\",chinese ? "
                              "QStringLiteral(\"研发\") : "
                              "QString(\"Engineering\")}},QVariantMap{{\"id\",\"archived\"},{\"label\",chinese ? "
                              "QStringLiteral(\"已归档\") : "
                              "QString(\"Archived\")},{\"disabled\",true}}}}},QVariantMap{{\"id\",\"operations\"},{"
                              "\"label\",chinese ? QStringLiteral(\"运营\") : "
                              "QString(\"Operations\")},{\"children\",QVariantList{QVariantMap{{\"id\",\"support\"},{"
                              "\"label\",chinese ? QStringLiteral(\"支持\") : "
                              "QString(\"Support\")}}}}}});\ntree->setMinimumHeight(220);\npreview->addWidget(tree);"
                              "\ntree->setDefaultExpandAll(true);\nauto *filter = new "
                              "EInput(preview);filter->setPlaceholderText(chinese ? QStringLiteral(\"按节点名称筛选\") "
                              ": QString(\"Filter by node "
                              "label\"));\nQObject::connect(filter,&EInput::textChanged,tree,&ETree::filter);preview->"
                              "addWidget(filter);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *tree = new ETree(preview);
            tree->setNodes(
                {QVariantMap{
                     {"id", "team"},
                     {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "design"},
                                               {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                                   QVariantMap{{"id", "engineering"},
                                               {"label", chinese ? QStringLiteral("研发") : QString("Engineering")}},
                                   QVariantMap{{"id", "archived"},
                                               {"label", chinese ? QStringLiteral("已归档") : QString("Archived")},
                                               {"disabled", true}}}}},
                 QVariantMap{
                     {"id", "operations"},
                     {"label", chinese ? QStringLiteral("运营") : QString("Operations")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "support"},
                                               {"label", chinese ? QStringLiteral("支持") : QString("Support")}}}}}});
            tree->setMinimumHeight(220);
            preview->addWidget(tree);
            tree->setAccordion(true);
            tree->setExpandOnClickNode(true);
            tree->setExpandedKeys({"team"});
            cases.append(
                {tr("AccordionTree"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                     "QLocale::UnitedStates));\nauto *tree = new "
                     "ETree(preview);\ntree->setNodes({QVariantMap{{\"id\",\"team\"},{\"label\",chinese ? "
                     "QStringLiteral(\"产品团队\") : QString(\"Product "
                     "team\")},{\"children\",QVariantList{QVariantMap{{\"id\",\"design\"},{\"label\",chinese ? "
                     "QStringLiteral(\"设计\") : "
                     "QString(\"Design\")}},QVariantMap{{\"id\",\"engineering\"},{\"label\",chinese ? "
                     "QStringLiteral(\"研发\") : "
                     "QString(\"Engineering\")}},QVariantMap{{\"id\",\"archived\"},{\"label\",chinese ? "
                     "QStringLiteral(\"已归档\") : "
                     "QString(\"Archived\")},{\"disabled\",true}}}}},QVariantMap{{\"id\",\"operations\"},{\"label\","
                     "chinese ? QStringLiteral(\"运营\") : "
                     "QString(\"Operations\")},{\"children\",QVariantList{QVariantMap{{\"id\",\"support\"},{\"label\","
                     "chinese ? QStringLiteral(\"支持\") : "
                     "QString(\"Support\")}}}}}});\ntree->setMinimumHeight(220);\npreview->addWidget(tree);\ntree->"
                     "setAccordion(true);tree->setExpandOnClickNode(true);tree->setExpandedKeys({\"team\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *tree = new ETree(preview);
            tree->setLazy(true);
            tree->setShowCheckbox(true);
            tree->setMinimumHeight(220);
            tree->setNodes({QVariantMap{{"id", "root"},
                                        {"label", chinese ? QStringLiteral("按需加载") : QString("Load on demand")}}});
            tree->setLoad(
                [tree, chinese](const QVariantMap &node, auto done)
                {
                    QTimer::singleShot(
                        350,
                        tree,
                        [node, done, chinese]
                        {
                            done(
                                {QVariantMap{{"id", node.value("id").toString() + "-1"},
                                             {"label", chinese ? QStringLiteral("加载的节点") : QString("Loaded node")},
                                             {"isLeaf", true}},
                                 QVariantMap{
                                     {"id", node.value("id").toString() + "-2"},
                                     {"label", chinese ? QStringLiteral("另一个节点") : QString("Another node")},
                                     {"isLeaf", true}}},
                                QString());
                        });
                });
            preview->addWidget(tree);
            auto *append = new EButton(chinese ? QStringLiteral("添加节点") : QString("Append node"), preview);
            QObject::connect(append,
                             &EButton::clicked,
                             tree,
                             [tree]
                             { tree->append({{"id", "extra"}, {"label", "New node"}, {"isLeaf", true}}, "root"); });
            preview->addWidget(append);
            cases.append({tr("NodeEditingAndLazyLoading"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                              "QLocale::UnitedStates));\nauto *tree = new "
                              "ETree(preview);tree->setLazy(true);tree->setShowCheckbox(true);tree->setMinimumHeight("
                              "220);\ntree->setNodes({QVariantMap{{\"id\",\"root\"},{\"label\",chinese ? "
                              "QStringLiteral(\"按需加载\") : QString(\"Load on "
                              "demand\")}}});\ntree->setLoad([tree,chinese](const QVariantMap &node,auto done) "
                              "{QTimer::singleShot(350,tree,[node,done,chinese] "
                              "{done({QVariantMap{{\"id\",node.value(\"id\").toString()+\"-1\"},{\"label\",chinese ? "
                              "QStringLiteral(\"加载的节点\") : QString(\"Loaded "
                              "node\")},{\"isLeaf\",true}},QVariantMap{{\"id\",node.value(\"id\").toString()+\"-2\"},{"
                              "\"label\",chinese ? QStringLiteral(\"另一个节点\") : QString(\"Another "
                              "node\")},{\"isLeaf\",true}}},QString());});});\npreview->addWidget(tree);\nauto *append "
                              "= new EButton(chinese ? QStringLiteral(\"添加节点\") : QString(\"Append "
                              "node\"),preview);\nQObject::connect(append,&EButton::clicked,tree,[tree] "
                              "{tree->append({{\"id\",\"extra\"},{\"label\",\"New "
                              "node\"},{\"isLeaf\",true}},\"root\");});preview->addWidget(append);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        return cases;
    }
    if (name == "EList")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            QVariantList items;
            for (int index = 0; index < 30; ++index)
                items.append(QVariantMap{
                    {"key", index},
                    {"label", (chinese ? QStringLiteral("项目 ") : QString("Item ")) + QString::number(index + 1)},
                    {"category",
                     index < 10   ? "Design"
                     : index < 20 ? "Engineering"
                                  : "Operations"}});
            auto *list = new EList(preview);
            list->setModelData(items);
            list->setMinimumHeight(260);
            preview->addWidget(list);
            list->setSplit(true);
            list->setBordered(true);
            cases.append({tr("CoreListBasic"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                              "QLocale::UnitedStates));\nQVariantList items;\nfor(int "
                              "index=0;index<30;++index)items.append(QVariantMap{{\"key\",index},{\"label\",(chinese ? "
                              "QStringLiteral(\"项目 \") : QString(\"Item "
                              "\"))+QString::number(index+1)},{\"category\",index<10?\"Design\":index<20?"
                              "\"Engineering\":\"Operations\"}});\nauto *list = new "
                              "EList(preview);list->setModelData(items);list->setMinimumHeight(260);preview->addWidget("
                              "list);\nlist->setSplit(true);list->setBordered(true);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            QVariantList items;
            for (int index = 0; index < 30; ++index)
                items.append(QVariantMap{
                    {"key", index},
                    {"label", (chinese ? QStringLiteral("项目 ") : QString("Item ")) + QString::number(index + 1)},
                    {"category",
                     index < 10   ? "Design"
                     : index < 20 ? "Engineering"
                                  : "Operations"}});
            auto *list = new EList(preview);
            list->setModelData(items);
            list->setMinimumHeight(260);
            preview->addWidget(list);
            list->setHeaderText(chinese ? QStringLiteral("团队项目") : QString("Team projects"));
            list->setFooterText(chinese ? QStringLiteral("点击列表项查看业务数据")
                                        : QString("Click an item to inspect its data"));
            auto *status = new EText(preview);
            QObject::connect(
                list,
                &EList::itemActivated,
                status,
                [status](const QVariant &item, int index)
                { status->setText(QString("%1: %2").arg(index).arg(item.toMap().value("label").toString())); });
            preview->addWidget(status);
            cases.append(
                {tr("CoreListHeader"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                     "QLocale::UnitedStates));\nQVariantList items;\nfor(int "
                     "index=0;index<30;++index)items.append(QVariantMap{{\"key\",index},{\"label\",(chinese ? "
                     "QStringLiteral(\"项目 \") : QString(\"Item "
                     "\"))+QString::number(index+1)},{\"category\",index<10?\"Design\":index<20?\"Engineering\":"
                     "\"Operations\"}});\nauto *list = new "
                     "EList(preview);list->setModelData(items);list->setMinimumHeight(260);preview->addWidget(list);"
                     "\nlist->setHeaderText(chinese ? QStringLiteral(\"团队项目\") : QString(\"Team "
                     "projects\"));\nlist->setFooterText(chinese ? QStringLiteral(\"点击列表项查看业务数据\") : "
                     "QString(\"Click an item to inspect its data\"));\nauto *status = new "
                     "EText(preview);QObject::connect(list,&EList::itemActivated,status,[status](const QVariant "
                     "&item,int index) {status->setText(QString(\"%1: "
                     "%2\").arg(index).arg(item.toMap().value(\"label\").toString()));});preview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            QVariantList items;
            for (int index = 0; index < 30; ++index)
                items.append(QVariantMap{
                    {"key", index},
                    {"label", (chinese ? QStringLiteral("项目 ") : QString("Item ")) + QString::number(index + 1)},
                    {"category",
                     index < 10   ? "Design"
                     : index < 20 ? "Engineering"
                                  : "Operations"}});
            auto *list = new EList(preview);
            list->setModelData(items);
            list->setMinimumHeight(260);
            preview->addWidget(list);
            list->setPagination(true);
            list->setPageSize(5);
            cases.append({tr("CoreListPagination"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                              "QLocale::UnitedStates));\nQVariantList items;\nfor(int "
                              "index=0;index<30;++index)items.append(QVariantMap{{\"key\",index},{\"label\",(chinese ? "
                              "QStringLiteral(\"项目 \") : QString(\"Item "
                              "\"))+QString::number(index+1)},{\"category\",index<10?\"Design\":index<20?"
                              "\"Engineering\":\"Operations\"}});\nauto *list = new "
                              "EList(preview);list->setModelData(items);list->setMinimumHeight(260);preview->addWidget("
                              "list);\nlist->setPagination(true);list->setPageSize(5);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            QVariantList items;
            for (int index = 0; index < 30; ++index)
                items.append(QVariantMap{
                    {"key", index},
                    {"label", (chinese ? QStringLiteral("项目 ") : QString("Item ")) + QString::number(index + 1)},
                    {"category",
                     index < 10   ? "Design"
                     : index < 20 ? "Engineering"
                                  : "Operations"}});
            auto *list = new EList(preview);
            list->setModelData(items);
            list->setMinimumHeight(260);
            preview->addWidget(list);
            list->setGrid({{"columns", 3}, {"xs", 1}, {"sm", 2}, {"lg", 3}, {"gutter", 12}});
            list->setItemHeight(100);
            list->setItemFactory(
                [](const QVariant &item, int, QWidget *parent)
                {
                    auto *card = new ECard(parent);
                    card->setTitle(item.toMap().value("label").toString());
                    card->addWidget(new EText(item.toMap().value("category").toString(), card));
                    return card;
                });
            cases.append({tr("CoreListGrid"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                              "QLocale::UnitedStates));\nQVariantList items;\nfor(int "
                              "index=0;index<30;++index)items.append(QVariantMap{{\"key\",index},{\"label\",(chinese ? "
                              "QStringLiteral(\"项目 \") : QString(\"Item "
                              "\"))+QString::number(index+1)},{\"category\",index<10?\"Design\":index<20?"
                              "\"Engineering\":\"Operations\"}});\nauto *list = new "
                              "EList(preview);list->setModelData(items);list->setMinimumHeight(260);preview->addWidget("
                              "list);\nlist->setGrid({{\"columns\",3},{\"xs\",1},{\"sm\",2},{\"lg\",3},{\"gutter\",12}}"
                              ");list->setItemHeight(100);\nlist->setItemFactory([](const QVariant &item,int,QWidget "
                              "*parent) {auto *card=new "
                              "ECard(parent);card->setTitle(item.toMap().value(\"label\").toString());card->addWidget("
                              "new EText(item.toMap().value(\"category\").toString(),card));return card;});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *list = new EList(preview);
            list->setBordered(true);
            list->setEmptyText(chinese ? QStringLiteral("暂无项目") : QString("No projects yet"));
            preview->addWidget(list);
            auto *loading = new ECheckBox(chinese ? QStringLiteral("加载状态") : QString("Loading state"), preview);
            QObject::connect(loading, &ECheckBox::toggled, list, &EList::setLoading);
            preview->addWidget(loading);
            cases.append(
                {tr("CoreListEmpty"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                     "QLocale::UnitedStates));\nauto *list = new "
                     "EList(preview);list->setBordered(true);list->setEmptyText(chinese ? QStringLiteral(\"暂无项目\") "
                     ": QString(\"No projects yet\"));preview->addWidget(list);\nauto *loading = new ECheckBox(chinese "
                     "? QStringLiteral(\"加载状态\") : QString(\"Loading "
                     "state\"),preview);QObject::connect(loading,&ECheckBox::toggled,list,&EList::setLoading);preview->"
                     "addWidget(loading);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EListy")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            QVariantList items;
            for (int index = 0; index < 10000; ++index)
                items.append(QVariantMap{{"key", index},
                                         {"label", QString("Row %1").arg(index + 1)},
                                         {"category", QString("Group %1").arg(index / 1000 + 1)}});
            auto *list = new EListy(preview);
            list->setModelData(items);
            list->setMinimumHeight(280);
            preview->addWidget(list);
            list->setVirtual(true);
            list->setOverscan(240);
            cases.append(
                {tr("CoreListyVirtual"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                     "QLocale::UnitedStates));\nQVariantList items;\nfor(int "
                     "index=0;index<10000;++index)items.append(QVariantMap{{\"key\",index},{\"label\",QString(\"Row "
                     "%1\").arg(index+1)},{\"category\",QString(\"Group %1\").arg(index/1000+1)}});\nauto *list = new "
                     "EListy(preview);list->setModelData(items);list->setMinimumHeight(280);preview->addWidget(list);"
                     "\nlist->setVirtual(true);list->setOverscan(240);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            QVariantList items;
            for (int index = 0; index < 10000; ++index)
                items.append(QVariantMap{{"key", index},
                                         {"label", QString("Row %1").arg(index + 1)},
                                         {"category", QString("Group %1").arg(index / 1000 + 1)}});
            auto *list = new EListy(preview);
            list->setModelData(items);
            list->setMinimumHeight(280);
            preview->addWidget(list);
            list->setGroup("category");
            list->setGroupTitleMethod([](const QVariant &key, const QVariantList &items)
                                      { return QString("%1 (%2)").arg(key.toString()).arg(items.size()); });
            cases.append(
                {tr("CoreListyGroups"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                     "QLocale::UnitedStates));\nQVariantList items;\nfor(int "
                     "index=0;index<10000;++index)items.append(QVariantMap{{\"key\",index},{\"label\",QString(\"Row "
                     "%1\").arg(index+1)},{\"category\",QString(\"Group %1\").arg(index/1000+1)}});\nauto *list = new "
                     "EListy(preview);list->setModelData(items);list->setMinimumHeight(280);preview->addWidget(list);"
                     "\nlist->setGroup(\"category\");list->setGroupTitleMethod([](const QVariant &key,const "
                     "QVariantList &items){return QString(\"%1 (%2)\").arg(key.toString()).arg(items.size());});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            QVariantList items;
            for (int index = 0; index < 10000; ++index)
                items.append(QVariantMap{{"key", index},
                                         {"label", QString("Row %1").arg(index + 1)},
                                         {"category", QString("Group %1").arg(index / 1000 + 1)}});
            auto *list = new EListy(preview);
            list->setModelData(items);
            list->setMinimumHeight(280);
            preview->addWidget(list);
            list->setGroup("category");
            list->setSticky(true);
            cases.append(
                {tr("CoreListySticky"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                     "QLocale::UnitedStates));\nQVariantList items;\nfor(int "
                     "index=0;index<10000;++index)items.append(QVariantMap{{\"key\",index},{\"label\",QString(\"Row "
                     "%1\").arg(index+1)},{\"category\",QString(\"Group %1\").arg(index/1000+1)}});\nauto *list = new "
                     "EListy(preview);list->setModelData(items);list->setMinimumHeight(280);preview->addWidget(list);"
                     "\nlist->setGroup(\"category\");list->setSticky(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            QVariantList items;
            for (int index = 0; index < 10000; ++index)
                items.append(QVariantMap{{"key", index},
                                         {"label", QString("Row %1").arg(index + 1)},
                                         {"category", QString("Group %1").arg(index / 1000 + 1)}});
            auto *list = new EListy(preview);
            list->setModelData(items);
            list->setMinimumHeight(280);
            preview->addWidget(list);
            list->setItemHeight(58);
            list->setItemDelegate(new QStyledItemDelegate(list));
            list->setModelData(items.mid(0, 30));
            list->setItemFactory(
                [](const QVariant &item, int index, QWidget *parent)
                {
                    auto *row    = new ESpace(parent);
                    auto *avatar = new EAvatar(row);
                    avatar->setName(QString::number(index + 1));
                    row->addWidget(avatar);
                    row->addWidget(new EText(item.toMap().value("label").toString(), row));
                    return row;
                });
            cases.append(
                {tr("CoreListyDelegate"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                     "QLocale::UnitedStates));\nQVariantList items;\nfor(int "
                     "index=0;index<10000;++index)items.append(QVariantMap{{\"key\",index},{\"label\",QString(\"Row "
                     "%1\").arg(index+1)},{\"category\",QString(\"Group %1\").arg(index/1000+1)}});\nauto *list = new "
                     "EListy(preview);list->setModelData(items);list->setMinimumHeight(280);preview->addWidget(list);"
                     "\nlist->setItemHeight(58);\nlist->setItemDelegate(new "
                     "QStyledItemDelegate(list));\nlist->setModelData(items.mid(0,30));\nlist->setItemFactory([](const "
                     "QVariant &item,int index,QWidget *parent) {auto *row=new ESpace(parent);auto *avatar=new "
                     "EAvatar(row);avatar->setName(QString::number(index+1));row->addWidget(avatar);row->addWidget(new "
                     "EText(item.toMap().value(\"label\").toString(),row));return row;});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            QVariantList items;
            for (int index = 0; index < 10000; ++index)
                items.append(QVariantMap{{"key", index},
                                         {"label", QString("Row %1").arg(index + 1)},
                                         {"category", QString("Group %1").arg(index / 1000 + 1)}});
            auto *list = new EListy(preview);
            list->setModelData(items);
            list->setMinimumHeight(280);
            preview->addWidget(list);
            list->setGroup("category");
            list->setSticky(true);
            auto *locate =
                new EButton(chinese ? QStringLiteral("定位到第 5001 项") : QString("Locate row 5001"), preview);
            QObject::connect(locate,
                             &EButton::clicked,
                             list,
                             [list] { list->scrollTo({{"key", 5000}, {"align", "top"}, {"offset", -36}}); });
            preview->addWidget(locate);
            auto *group = new EButton(chinese ? QStringLiteral("定位到第 8 组") : QString("Locate group 8"), preview);
            QObject::connect(group,
                             &EButton::clicked,
                             list,
                             [list] { list->scrollTo({{"groupKey", "Group 8"}, {"align", "top"}}); });
            preview->addWidget(group);
            cases.append(
                {tr("CoreListyLocate"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese, QLocale::China) : QLocale(QLocale::English, "
                     "QLocale::UnitedStates));\nQVariantList items;\nfor(int "
                     "index=0;index<10000;++index)items.append(QVariantMap{{\"key\",index},{\"label\",QString(\"Row "
                     "%1\").arg(index+1)},{\"category\",QString(\"Group %1\").arg(index/1000+1)}});\nauto *list = new "
                     "EListy(preview);list->setModelData(items);list->setMinimumHeight(280);preview->addWidget(list);"
                     "\nlist->setGroup(\"category\");list->setSticky(true);\nauto *locate = new EButton(chinese ? "
                     "QStringLiteral(\"定位到第 5001 项\") : QString(\"Locate row "
                     "5001\"),preview);\nQObject::connect(locate,&EButton::clicked,list,[list]{list->scrollTo({{"
                     "\"key\",5000},{\"align\",\"top\"},{\"offset\",-36}});});preview->addWidget(locate);\nauto *group "
                     "= new EButton(chinese ? QStringLiteral(\"定位到第 8 组\") : QString(\"Locate group "
                     "8\"),preview);QObject::connect(group,&EButton::clicked,list,[list]{list->scrollTo({{\"groupKey\","
                     "\"Group 8\"},{\"align\",\"top\"}});});preview->addWidget(group);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ETable")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 70}, {"sortable", true}, {"editable", false}},
                 QVariantMap{{"prop", "name"},
                             {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                             {"minWidth", 150},
                             {"sortable", true}},
                 QVariantMap{{"prop", "department"},
                             {"label", chinese ? QStringLiteral("部门") : QString("Department")},
                             {"width", 140}},
                 QVariantMap{{"prop", "score"},
                             {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                             {"width", 100},
                             {"sortable", true},
                             {"editRender", QVariantMap{{"type", "number"}}}}});
            table->setRows({QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"score", 94}},
                            QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"score", 87}},
                            QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"score", 96}},
                            QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"score", 72}}});
            preview->addWidget(table);
            table->setStripe(true);
            table->setBorderMode("full");
            cases.append({tr("BasicUsage"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table = new "
                              "ETable(preview);table->setRowKey(\"id\");table->setMinimumHeight(300);\ntable->"
                              "setColumnDefinitions({QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\",70},{"
                              "\"sortable\",true},{\"editable\",false}},QVariantMap{{\"prop\",\"name\"},{\"label\","
                              "chinese ? QStringLiteral(\"名称\") : "
                              "QString(\"Name\")},{\"minWidth\",150},{\"sortable\",true}},QVariantMap{{\"prop\","
                              "\"department\"},{\"label\",chinese ? QStringLiteral(\"部门\") : "
                              "QString(\"Department\")},{\"width\",140}},QVariantMap{{\"prop\",\"score\"},{\"label\","
                              "chinese ? QStringLiteral(\"得分\") : "
                              "QString(\"Score\")},{\"width\",100},{\"sortable\",true},{\"editRender\",QVariantMap{{"
                              "\"type\",\"number\"}}}}});\ntable->setRows({QVariantMap{{\"id\",1},{\"name\",\"Aurora\"}"
                              ",{\"department\",\"Design\"},{\"score\",94}},QVariantMap{{\"id\",2},{\"name\",\"Atlas\"}"
                              ",{\"department\",\"Engineering\"},{\"score\",87}},QVariantMap{{\"id\",3},{\"name\","
                              "\"Cedar\"},{\"department\",\"Engineering\"},{\"score\",96}},QVariantMap{{\"id\",4},{"
                              "\"name\",\"Nova\"},{\"department\",\"Operations\"},{\"score\",72}}});\npreview->"
                              "addWidget(table);\ntable->setStripe(true);table->setBorderMode(\"full\");")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 70}, {"sortable", true}, {"editable", false}},
                 QVariantMap{{"prop", "name"},
                             {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                             {"minWidth", 150},
                             {"sortable", true}},
                 QVariantMap{{"prop", "department"},
                             {"label", chinese ? QStringLiteral("部门") : QString("Department")},
                             {"width", 140}},
                 QVariantMap{{"prop", "score"},
                             {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                             {"width", 100},
                             {"sortable", true},
                             {"editRender", QVariantMap{{"type", "number"}}}}});
            table->setRows({QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"score", 94}},
                            QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"score", 87}},
                            QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"score", 96}},
                            QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"score", 72}}});
            preview->addWidget(table);
            auto columns        = table->columnDefinitions();
            auto nameColumn     = columns[1].toMap();
            nameColumn["fixed"] = "left";
            columns[1]          = nameColumn;
            auto score          = columns[3].toMap();
            score["fixed"]      = "right";
            columns[3]          = score;
            columns.prepend(QVariantMap{{"type", "selection"}, {"width", 44}, {"fixed", "left"}});
            table->setColumnDefinitions(columns);
            table->setSelectionReserve(true);
            table->setShowColumnSettings(true);
            table->setShowSummary(true);
            auto *filter = new ESelect(preview);
            filter->setOptions(
                {QVariantMap{{"label", chinese ? QStringLiteral("全部部门") : QString("All departments")},
                             {"value", ""}},
                 QVariantMap{{"label", "Engineering"}, {"value", "Engineering"}},
                 QVariantMap{{"label", "Design"}, {"value", "Design"}}});
            QObject::connect(
                filter,
                &ESelect::changed,
                table,
                [table](const QVariant &value)
                { table->setFilter("department", value.toString().isEmpty() ? QVariantList() : QVariantList{value}); });
            preview->addWidget(filter);
            cases.append({tr("ColumnsSelectionFiltersAndFixedColumns"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table = new "
                              "ETable(preview);table->setRowKey(\"id\");table->setMinimumHeight(300);\ntable->"
                              "setColumnDefinitions({QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\",70},{"
                              "\"sortable\",true},{\"editable\",false}},QVariantMap{{\"prop\",\"name\"},{\"label\","
                              "chinese ? QStringLiteral(\"名称\") : "
                              "QString(\"Name\")},{\"minWidth\",150},{\"sortable\",true}},QVariantMap{{\"prop\","
                              "\"department\"},{\"label\",chinese ? QStringLiteral(\"部门\") : "
                              "QString(\"Department\")},{\"width\",140}},QVariantMap{{\"prop\",\"score\"},{\"label\","
                              "chinese ? QStringLiteral(\"得分\") : "
                              "QString(\"Score\")},{\"width\",100},{\"sortable\",true},{\"editRender\",QVariantMap{{"
                              "\"type\",\"number\"}}}}});\ntable->setRows({QVariantMap{{\"id\",1},{\"name\",\"Aurora\"}"
                              ",{\"department\",\"Design\"},{\"score\",94}},QVariantMap{{\"id\",2},{\"name\",\"Atlas\"}"
                              ",{\"department\",\"Engineering\"},{\"score\",87}},QVariantMap{{\"id\",3},{\"name\","
                              "\"Cedar\"},{\"department\",\"Engineering\"},{\"score\",96}},QVariantMap{{\"id\",4},{"
                              "\"name\",\"Nova\"},{\"department\",\"Operations\"},{\"score\",72}}});\npreview->"
                              "addWidget(table);\nauto columns=table->columnDefinitions();auto "
                              "nameColumn=columns[1].toMap();nameColumn[\"fixed\"]=\"left\";columns[1]=nameColumn;auto "
                              "score=columns[3].toMap();score[\"fixed\"]=\"right\";columns[3]=score;columns.prepend("
                              "QVariantMap{{\"type\",\"selection\"},{\"width\",44},{\"fixed\",\"left\"}});table->"
                              "setColumnDefinitions(columns);table->setSelectionReserve(true);table->"
                              "setShowColumnSettings(true);table->setShowSummary(true);\nauto *filter=new "
                              "ESelect(preview);filter->setOptions({QVariantMap{{\"label\",chinese ? "
                              "QStringLiteral(\"全部部门\") : QString(\"All "
                              "departments\")},{\"value\",\"\"}},QVariantMap{{\"label\",\"Engineering\"},{\"value\","
                              "\"Engineering\"}},QVariantMap{{\"label\",\"Design\"},{\"value\",\"Design\"}}});QObject::"
                              "connect(filter,&ESelect::changed,table,[table](const QVariant "
                              "&value){table->setFilter(\"department\",value.toString().isEmpty()?QVariantList():"
                              "QVariantList{value});});preview->addWidget(filter);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setLazy(true);
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"label", chinese ? QStringLiteral("项目") : QString("Project")},
                             {"children",
                              QVariantList{QVariantMap{{"prop", "name"},
                                                       {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                                                       {"width", 220}},
                                           QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 100}}}}},
                 QVariantMap{{"label", chinese ? QStringLiteral("状态") : QString("Status")},
                             {"children",
                              QVariantList{QVariantMap{{"prop", "score"},
                                                       {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                                                       {"sortable", true},
                                                       {"width", 120}}}}}});
            table->setRows(
                {QVariantMap{{"id", "project"}, {"name", "Project Aurora"}, {"score", 94}, {"hasChildren", true}}});
            table->setLoad(
                [table](const QVariantMap &, auto done)
                {
                    QTimer::singleShot(350,
                                       table,
                                       [done]
                                       {
                                           done(
                                               {QVariantMap{{"id", "design"}, {"name", "Design system"}, {"score", 96}},
                                                QVariantMap{{"id", "delivery"}, {"name", "Delivery"}, {"score", 91}}},
                                               QString());
                                       });
                });
            preview->addWidget(table);
            cases.append(
                {tr("GroupedHeadersTreeRowsAndLazyLoading"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table=new "
                     "ETable(preview);table->setRowKey(\"id\");table->setLazy(true);table->setMinimumHeight(300);"
                     "\ntable->setColumnDefinitions({QVariantMap{{\"label\",chinese ? QStringLiteral(\"项目\") : "
                     "QString(\"Project\")},{\"children\",QVariantList{QVariantMap{{\"prop\",\"name\"},{\"label\","
                     "chinese ? QStringLiteral(\"名称\") : "
                     "QString(\"Name\")},{\"width\",220}},QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\","
                     "100}}}}},QVariantMap{{\"label\",chinese ? QStringLiteral(\"状态\") : "
                     "QString(\"Status\")},{\"children\",QVariantList{QVariantMap{{\"prop\",\"score\"},{\"label\","
                     "chinese ? QStringLiteral(\"得分\") : "
                     "QString(\"Score\")},{\"sortable\",true},{\"width\",120}}}}}});\ntable->setRows({QVariantMap{{"
                     "\"id\",\"project\"},{\"name\",\"Project "
                     "Aurora\"},{\"score\",94},{\"hasChildren\",true}}});\ntable->setLoad([table](const QVariantMap "
                     "&,auto "
                     "done){QTimer::singleShot(350,table,[done]{done({QVariantMap{{\"id\",\"design\"},{\"name\","
                     "\"Design "
                     "system\"},{\"score\",96}},QVariantMap{{\"id\",\"delivery\"},{\"name\",\"Delivery\"},{\"score\","
                     "91}}},QString());});});preview->addWidget(table);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 70}, {"sortable", true}, {"editable", false}},
                 QVariantMap{{"prop", "name"},
                             {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                             {"minWidth", 150},
                             {"sortable", true}},
                 QVariantMap{{"prop", "department"},
                             {"label", chinese ? QStringLiteral("部门") : QString("Department")},
                             {"width", 140}},
                 QVariantMap{{"prop", "score"},
                             {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                             {"width", 100},
                             {"sortable", true},
                             {"editRender", QVariantMap{{"type", "number"}}}}});
            table->setRows({QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"score", 94}},
                            QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"score", 87}},
                            QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"score", 96}},
                            QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"score", 72}}});
            preview->addWidget(table);
            auto columns = table->columnDefinitions();
            columns.prepend(QVariantMap{{"type", "expand"}, {"width", 44}});
            table->setColumnDefinitions(columns);
            table->setExpandFactory(
                [chinese](const QVariantMap &row, QWidget *parent)
                {
                    auto *details = new EContainer(parent);
                    details->addWidget(
                        new EText((chinese ? QStringLiteral("项目详情：") : QString("Project details: ")) +
                                      row.value("name").toString(),
                                  details));
                    auto *tag = new ETag(details);
                    tag->setText(row.value("department").toString());
                    details->addWidget(tag);
                    return details;
                });
            auto *merged = new ETable(preview);
            merged->setColumns({"team", "name"});
            merged->setRows({QVariantMap{{"team", "Design"}, {"name", "Alice"}},
                             QVariantMap{{"team", "Design"}, {"name", "Bob"}},
                             QVariantMap{{"team", "Engineering"}, {"name", "Carol"}}});
            merged->setMergeCells({QVariantMap{{"row", 0}, {"col", 0}, {"rowspan", 2}, {"colspan", 1}}});
            merged->setMinimumHeight(200);
            preview->addWidget(merged);
            cases.append(
                {tr("ExpandedDetailsAndMergedCells"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table = new "
                     "ETable(preview);table->setRowKey(\"id\");table->setMinimumHeight(300);\ntable->"
                     "setColumnDefinitions({QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\",70},{"
                     "\"sortable\",true},{\"editable\",false}},QVariantMap{{\"prop\",\"name\"},{\"label\",chinese ? "
                     "QStringLiteral(\"名称\") : "
                     "QString(\"Name\")},{\"minWidth\",150},{\"sortable\",true}},QVariantMap{{\"prop\",\"department\"},"
                     "{\"label\",chinese ? QStringLiteral(\"部门\") : "
                     "QString(\"Department\")},{\"width\",140}},QVariantMap{{\"prop\",\"score\"},{\"label\",chinese ? "
                     "QStringLiteral(\"得分\") : "
                     "QString(\"Score\")},{\"width\",100},{\"sortable\",true},{\"editRender\",QVariantMap{{\"type\","
                     "\"number\"}}}}});\ntable->setRows({QVariantMap{{\"id\",1},{\"name\",\"Aurora\"},{\"department\","
                     "\"Design\"},{\"score\",94}},QVariantMap{{\"id\",2},{\"name\",\"Atlas\"},{\"department\","
                     "\"Engineering\"},{\"score\",87}},QVariantMap{{\"id\",3},{\"name\",\"Cedar\"},{\"department\","
                     "\"Engineering\"},{\"score\",96}},QVariantMap{{\"id\",4},{\"name\",\"Nova\"},{\"department\","
                     "\"Operations\"},{\"score\",72}}});\npreview->addWidget(table);\nauto "
                     "columns=table->columnDefinitions();columns.prepend(QVariantMap{{\"type\",\"expand\"},{\"width\","
                     "44}});table->setColumnDefinitions(columns);\ntable->setExpandFactory([chinese](const QVariantMap "
                     "&row,QWidget *parent){auto *details=new EContainer(parent);details->addWidget(new EText((chinese "
                     "? QStringLiteral(\"项目详情：\") : QString(\"Project details: "
                     "\"))+row.value(\"name\").toString(),details));auto *tag=new "
                     "ETag(details);tag->setText(row.value(\"department\").toString());details->addWidget(tag);return "
                     "details;});\nauto *merged=new "
                     "ETable(preview);merged->setColumns({\"team\",\"name\"});merged->setRows({QVariantMap{{\"team\","
                     "\"Design\"},{\"name\",\"Alice\"}},QVariantMap{{\"team\",\"Design\"},{\"name\",\"Bob\"}},"
                     "QVariantMap{{\"team\",\"Engineering\"},{\"name\",\"Carol\"}}});merged->setMergeCells({"
                     "QVariantMap{{\"row\",0},{\"col\",0},{\"rowspan\",2},{\"colspan\",1}}});merged->setMinimumHeight("
                     "200);preview->addWidget(merged);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 70}, {"sortable", true}, {"editable", false}},
                 QVariantMap{{"prop", "name"},
                             {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                             {"minWidth", 150},
                             {"sortable", true}},
                 QVariantMap{{"prop", "department"},
                             {"label", chinese ? QStringLiteral("部门") : QString("Department")},
                             {"width", 140}},
                 QVariantMap{{"prop", "score"},
                             {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                             {"width", 100},
                             {"sortable", true},
                             {"editRender", QVariantMap{{"type", "number"}}}}});
            table->setRows({QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"score", 94}},
                            QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"score", 87}},
                            QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"score", 96}},
                            QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"score", 72}}});
            preview->addWidget(table);
            table->setEditable(true);
            table->setKeepSource(true);
            table->setShowToolbar(true);
            table->setShowColumnSettings(true);
            table->setColumnDraggable(true);
            table->setPagination(true);
            table->setPageSize(3);
            table->setEditRules({{"name", QVariantList{QVariantMap{{"required", true}}}},
                                 {"score", QVariantList{QVariantMap{{"type", "number"}, {"min", 0}, {"max", 100}}}}});
            auto *revert = new EButton(chinese ? QStringLiteral("还原数据") : QString("Revert data"), preview);
            QObject::connect(revert, &EButton::clicked, table, &ETable::revertData);
            preview->addWidget(revert);
            cases.append(
                {tr("TableEditingExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table = new "
                     "ETable(preview);table->setRowKey(\"id\");table->setMinimumHeight(300);\ntable->"
                     "setColumnDefinitions({QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\",70},{"
                     "\"sortable\",true},{\"editable\",false}},QVariantMap{{\"prop\",\"name\"},{\"label\",chinese ? "
                     "QStringLiteral(\"名称\") : "
                     "QString(\"Name\")},{\"minWidth\",150},{\"sortable\",true}},QVariantMap{{\"prop\",\"department\"},"
                     "{\"label\",chinese ? QStringLiteral(\"部门\") : "
                     "QString(\"Department\")},{\"width\",140}},QVariantMap{{\"prop\",\"score\"},{\"label\",chinese ? "
                     "QStringLiteral(\"得分\") : "
                     "QString(\"Score\")},{\"width\",100},{\"sortable\",true},{\"editRender\",QVariantMap{{\"type\","
                     "\"number\"}}}}});\ntable->setRows({QVariantMap{{\"id\",1},{\"name\",\"Aurora\"},{\"department\","
                     "\"Design\"},{\"score\",94}},QVariantMap{{\"id\",2},{\"name\",\"Atlas\"},{\"department\","
                     "\"Engineering\"},{\"score\",87}},QVariantMap{{\"id\",3},{\"name\",\"Cedar\"},{\"department\","
                     "\"Engineering\"},{\"score\",96}},QVariantMap{{\"id\",4},{\"name\",\"Nova\"},{\"department\","
                     "\"Operations\"},{\"score\",72}}});\npreview->addWidget(table);\ntable->setEditable(true);table->"
                     "setKeepSource(true);table->setShowToolbar(true);table->setShowColumnSettings(true);table->"
                     "setColumnDraggable(true);table->setPagination(true);table->setPageSize(3);\ntable->setEditRules({"
                     "{\"name\",QVariantList{QVariantMap{{\"required\",true}}}},{\"score\",QVariantList{QVariantMap{{"
                     "\"type\",\"number\"},{\"min\",0},{\"max\",100}}}}});\nauto *revert=new EButton(chinese ? "
                     "QStringLiteral(\"还原数据\") : QString(\"Revert "
                     "data\"),preview);QObject::connect(revert,&EButton::clicked,table,&ETable::revertData);preview->"
                     "addWidget(revert);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 70}, {"sortable", true}, {"editable", false}},
                 QVariantMap{{"prop", "name"},
                             {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                             {"minWidth", 150},
                             {"sortable", true}},
                 QVariantMap{{"prop", "department"},
                             {"label", chinese ? QStringLiteral("部门") : QString("Department")},
                             {"width", 140}},
                 QVariantMap{{"prop", "score"},
                             {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                             {"width", 100},
                             {"sortable", true},
                             {"editRender", QVariantMap{{"type", "number"}}}}});
            table->setRows({QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"score", 94}},
                            QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"score", 87}},
                            QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"score", 96}},
                            QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"score", 72}}});
            preview->addWidget(table);
            table->setEditable(true);
            table->setRangeSelection(true);
            table->setTypingEdit(true);
            table->setShowToolbar(true);
            table->selectCell(0, 1);
            table->selectCell(1, 3, true);
            auto *find = new EInput(preview);
            find->setPlaceholderText(chinese ? QStringLiteral("查找文本") : QString("Find text"));
            auto *status = new EText(preview);
            QObject::connect(find,
                             &EInput::textChanged,
                             status,
                             [table, status](const QString &query)
                             { status->setText(QString("%1 matches").arg(table->findCells(query).size())); });
            preview->addWidget(find);
            preview->addWidget(status);
            cases.append({tr("TableSpreadsheetExample"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table = new "
                              "ETable(preview);table->setRowKey(\"id\");table->setMinimumHeight(300);\ntable->"
                              "setColumnDefinitions({QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\",70},{"
                              "\"sortable\",true},{\"editable\",false}},QVariantMap{{\"prop\",\"name\"},{\"label\","
                              "chinese ? QStringLiteral(\"名称\") : "
                              "QString(\"Name\")},{\"minWidth\",150},{\"sortable\",true}},QVariantMap{{\"prop\","
                              "\"department\"},{\"label\",chinese ? QStringLiteral(\"部门\") : "
                              "QString(\"Department\")},{\"width\",140}},QVariantMap{{\"prop\",\"score\"},{\"label\","
                              "chinese ? QStringLiteral(\"得分\") : "
                              "QString(\"Score\")},{\"width\",100},{\"sortable\",true},{\"editRender\",QVariantMap{{"
                              "\"type\",\"number\"}}}}});\ntable->setRows({QVariantMap{{\"id\",1},{\"name\",\"Aurora\"}"
                              ",{\"department\",\"Design\"},{\"score\",94}},QVariantMap{{\"id\",2},{\"name\",\"Atlas\"}"
                              ",{\"department\",\"Engineering\"},{\"score\",87}},QVariantMap{{\"id\",3},{\"name\","
                              "\"Cedar\"},{\"department\",\"Engineering\"},{\"score\",96}},QVariantMap{{\"id\",4},{"
                              "\"name\",\"Nova\"},{\"department\",\"Operations\"},{\"score\",72}}});\npreview->"
                              "addWidget(table);\ntable->setEditable(true);table->setRangeSelection(true);table->"
                              "setTypingEdit(true);table->setShowToolbar(true);table->selectCell(0,1);table->"
                              "selectCell(1,3,true);\nauto *find=new EInput(preview);find->setPlaceholderText(chinese "
                              "? QStringLiteral(\"查找文本\") : QString(\"Find text\"));auto *status=new "
                              "EText(preview);QObject::connect(find,&EInput::textChanged,status,[table,status](const "
                              "QString &query){status->setText(QString(\"%1 "
                              "matches\").arg(table->findCells(query).size()));});preview->addWidget(find);preview->"
                              "addWidget(status);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 70}, {"sortable", true}, {"editable", false}},
                 QVariantMap{{"prop", "name"},
                             {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                             {"minWidth", 150},
                             {"sortable", true}},
                 QVariantMap{{"prop", "department"},
                             {"label", chinese ? QStringLiteral("部门") : QString("Department")},
                             {"width", 140}},
                 QVariantMap{{"prop", "score"},
                             {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                             {"width", 100},
                             {"sortable", true},
                             {"editRender", QVariantMap{{"type", "number"}}}}});
            table->setRows({QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"score", 94}},
                            QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"score", 87}},
                            QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"score", 96}},
                            QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"score", 72}}});
            preview->addWidget(table);
            table->setGroupFields({"department"});
            table->setShowSummary(true);
            auto *pivot  = new EButton(chinese ? QStringLiteral("查看数据透视") : QString("Pivot data"), preview);
            auto *status = new EText(preview);
            QObject::connect(pivot,
                             &EButton::clicked,
                             status,
                             [table, status]
                             {
                                 const auto result = table->pivot({"department"}, "name", "score");
                                 status->setText(QString("%1 groups, %2 columns")
                                                     .arg(result.value("rows").toList().size())
                                                     .arg(result.value("columns").toList().size()));
                             });
            preview->addWidget(pivot);
            preview->addWidget(status);
            cases.append(
                {tr("TableGroupingExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table = new "
                     "ETable(preview);table->setRowKey(\"id\");table->setMinimumHeight(300);\ntable->"
                     "setColumnDefinitions({QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\",70},{"
                     "\"sortable\",true},{\"editable\",false}},QVariantMap{{\"prop\",\"name\"},{\"label\",chinese ? "
                     "QStringLiteral(\"名称\") : "
                     "QString(\"Name\")},{\"minWidth\",150},{\"sortable\",true}},QVariantMap{{\"prop\",\"department\"},"
                     "{\"label\",chinese ? QStringLiteral(\"部门\") : "
                     "QString(\"Department\")},{\"width\",140}},QVariantMap{{\"prop\",\"score\"},{\"label\",chinese ? "
                     "QStringLiteral(\"得分\") : "
                     "QString(\"Score\")},{\"width\",100},{\"sortable\",true},{\"editRender\",QVariantMap{{\"type\","
                     "\"number\"}}}}});\ntable->setRows({QVariantMap{{\"id\",1},{\"name\",\"Aurora\"},{\"department\","
                     "\"Design\"},{\"score\",94}},QVariantMap{{\"id\",2},{\"name\",\"Atlas\"},{\"department\","
                     "\"Engineering\"},{\"score\",87}},QVariantMap{{\"id\",3},{\"name\",\"Cedar\"},{\"department\","
                     "\"Engineering\"},{\"score\",96}},QVariantMap{{\"id\",4},{\"name\",\"Nova\"},{\"department\","
                     "\"Operations\"},{\"score\",72}}});\npreview->addWidget(table);\ntable->setGroupFields({"
                     "\"department\"});table->setShowSummary(true);\nauto *pivot=new EButton(chinese ? "
                     "QStringLiteral(\"查看数据透视\") : QString(\"Pivot data\"),preview);auto *status=new "
                     "EText(preview);QObject::connect(pivot,&EButton::clicked,status,[table,status]{const auto "
                     "result=table->pivot({\"department\"},\"name\",\"score\");status->setText(QString(\"%1 groups, %2 "
                     "columns\").arg(result.value(\"rows\").toList().size()).arg(result.value(\"columns\").toList()."
                     "size()));});preview->addWidget(pivot);preview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setMinimumHeight(320);
            table->setRowKey("id");
            table->setVirtualColumns(true);
            QVariantList columns{QVariantMap{{"prop", "id"}, {"label", "ID"}, {"fixed", "left"}, {"width", 90}}};
            for (int index = 0; index < 80; ++index)
                columns.append(QVariantMap{{"prop", "score"},
                                           {"columnKey", QString("score-%1").arg(index)},
                                           {"label", QString("C%1").arg(index + 1)},
                                           {"width", 110}});
            columns.append(QVariantMap{{"prop", "name"},
                                       {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                                       {"fixed", "right"},
                                       {"width", 150}});
            table->setColumnDefinitions(columns);
            QVariantList rows;
            for (int index = 0; index < 10000; ++index)
                rows.append(QVariantMap{
                    {"id", index + 1}, {"name", QString("Record %1").arg(index + 1)}, {"score", index % 101}});
            table->setRows(rows);
            preview->addWidget(table);
            cases.append(
                {tr("TableVirtualExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table=new "
                     "ETable(preview);table->setMinimumHeight(320);table->setRowKey(\"id\");table->setVirtualColumns("
                     "true);\nQVariantList "
                     "columns{QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"fixed\",\"left\"},{\"width\",90}}};"
                     "\nfor(int "
                     "index=0;index<80;++index)columns.append(QVariantMap{{\"prop\",\"score\"},{\"columnKey\",QString("
                     "\"score-%1\").arg(index)},{\"label\",QString(\"C%1\").arg(index+1)},{\"width\",110}});\ncolumns."
                     "append(QVariantMap{{\"prop\",\"name\"},{\"label\",chinese ? QStringLiteral(\"名称\") : "
                     "QString(\"Name\")},{\"fixed\",\"right\"},{\"width\",150}});table->setColumnDefinitions(columns);"
                     "\nQVariantList rows;for(int "
                     "index=0;index<10000;++index)rows.append(QVariantMap{{\"id\",index+1},{\"name\",QString(\"Record "
                     "%1\").arg(index+1)},{\"score\",index%101}});table->setRows(rows);preview->addWidget(table);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 70}, {"sortable", true}, {"editable", false}},
                 QVariantMap{{"prop", "name"},
                             {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                             {"minWidth", 150},
                             {"sortable", true}},
                 QVariantMap{{"prop", "department"},
                             {"label", chinese ? QStringLiteral("部门") : QString("Department")},
                             {"width", 140}},
                 QVariantMap{{"prop", "score"},
                             {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                             {"width", 100},
                             {"sortable", true},
                             {"editRender", QVariantMap{{"type", "number"}}}}});
            table->setRows({QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"score", 94}},
                            QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"score", 87}},
                            QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"score", 96}},
                            QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"score", 72}}});
            preview->addWidget(table);
            table->setRowDraggable(true);
            table->setColumnDraggable(true);
            auto *move =
                new EButton(chinese ? QStringLiteral("首行移到末尾") : QString("Move first row to last"), preview);
            QObject::connect(move, &EButton::clicked, table, [table] { table->moveRow(0, table->rows().size() - 1); });
            preview->addWidget(move);
            cases.append(
                {tr("TableDragExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table = new "
                     "ETable(preview);table->setRowKey(\"id\");table->setMinimumHeight(300);\ntable->"
                     "setColumnDefinitions({QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\",70},{"
                     "\"sortable\",true},{\"editable\",false}},QVariantMap{{\"prop\",\"name\"},{\"label\",chinese ? "
                     "QStringLiteral(\"名称\") : "
                     "QString(\"Name\")},{\"minWidth\",150},{\"sortable\",true}},QVariantMap{{\"prop\",\"department\"},"
                     "{\"label\",chinese ? QStringLiteral(\"部门\") : "
                     "QString(\"Department\")},{\"width\",140}},QVariantMap{{\"prop\",\"score\"},{\"label\",chinese ? "
                     "QStringLiteral(\"得分\") : "
                     "QString(\"Score\")},{\"width\",100},{\"sortable\",true},{\"editRender\",QVariantMap{{\"type\","
                     "\"number\"}}}}});\ntable->setRows({QVariantMap{{\"id\",1},{\"name\",\"Aurora\"},{\"department\","
                     "\"Design\"},{\"score\",94}},QVariantMap{{\"id\",2},{\"name\",\"Atlas\"},{\"department\","
                     "\"Engineering\"},{\"score\",87}},QVariantMap{{\"id\",3},{\"name\",\"Cedar\"},{\"department\","
                     "\"Engineering\"},{\"score\",96}},QVariantMap{{\"id\",4},{\"name\",\"Nova\"},{\"department\","
                     "\"Operations\"},{\"score\",72}}});\npreview->addWidget(table);\ntable->setRowDraggable(true);"
                     "table->setColumnDraggable(true);\nauto *move=new EButton(chinese ? "
                     "QStringLiteral(\"首行移到末尾\") : QString(\"Move first row to "
                     "last\"),preview);QObject::connect(move,&EButton::clicked,table,[table]{table->moveRow(0,table->"
                     "rows().size()-1);});preview->addWidget(move);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 70}, {"sortable", true}, {"editable", false}},
                 QVariantMap{{"prop", "name"},
                             {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                             {"minWidth", 150},
                             {"sortable", true}},
                 QVariantMap{{"prop", "department"},
                             {"label", chinese ? QStringLiteral("部门") : QString("Department")},
                             {"width", 140}},
                 QVariantMap{{"prop", "score"},
                             {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                             {"width", 100},
                             {"sortable", true},
                             {"editRender", QVariantMap{{"type", "number"}}}}});
            table->setRows({QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"score", 94}},
                            QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"score", 87}},
                            QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"score", 96}},
                            QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"score", 72}}});
            preview->addWidget(table);
            table->setPagination(true);
            table->setPageSize(5);
            table->setMinimumHeight(360);
            table->setShowToolbar(true);
            table->setQuery(
                [table, chinese](const QVariantMap &context, auto done)
                {
                    QTimer::singleShot(
                        250,
                        table,
                        [context, done, chinese]
                        {
                            const int page = context.value("page").toInt(), size = context.value("pageSize").toInt();
                            QVariantList rows;
                            for (int index = (page - 1) * size; index < qMin(page * size, 37); ++index)
                                rows.append(
                                    QVariantMap{{"id", index + 1},
                                                {"name",
                                                 (chinese ? QStringLiteral("远程记录 ") : QString("Remote record ")) +
                                                     QString::number(index + 1)},
                                                {"department", index % 2 ? "Design" : "Engineering"},
                                                {"score", 60 + index % 41}});
                            done(QVariantMap{{"rows", rows}, {"total", 37}}, QString());
                        });
                });
            table->commitProxy("reload");
            auto *reload = new EButton(chinese ? QStringLiteral("重新查询") : QString("Reload query"), preview);
            QObject::connect(reload, &EButton::clicked, table, [table] { table->commitProxy("reload"); });
            preview->addWidget(reload);
            cases.append(
                {tr("TableProxyExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table = new "
                     "ETable(preview);table->setRowKey(\"id\");table->setMinimumHeight(300);\ntable->"
                     "setColumnDefinitions({QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\",70},{"
                     "\"sortable\",true},{\"editable\",false}},QVariantMap{{\"prop\",\"name\"},{\"label\",chinese ? "
                     "QStringLiteral(\"名称\") : "
                     "QString(\"Name\")},{\"minWidth\",150},{\"sortable\",true}},QVariantMap{{\"prop\",\"department\"},"
                     "{\"label\",chinese ? QStringLiteral(\"部门\") : "
                     "QString(\"Department\")},{\"width\",140}},QVariantMap{{\"prop\",\"score\"},{\"label\",chinese ? "
                     "QStringLiteral(\"得分\") : "
                     "QString(\"Score\")},{\"width\",100},{\"sortable\",true},{\"editRender\",QVariantMap{{\"type\","
                     "\"number\"}}}}});\ntable->setRows({QVariantMap{{\"id\",1},{\"name\",\"Aurora\"},{\"department\","
                     "\"Design\"},{\"score\",94}},QVariantMap{{\"id\",2},{\"name\",\"Atlas\"},{\"department\","
                     "\"Engineering\"},{\"score\",87}},QVariantMap{{\"id\",3},{\"name\",\"Cedar\"},{\"department\","
                     "\"Engineering\"},{\"score\",96}},QVariantMap{{\"id\",4},{\"name\",\"Nova\"},{\"department\","
                     "\"Operations\"},{\"score\",72}}});\npreview->addWidget(table);\ntable->setPagination(true);table-"
                     ">setPageSize(5);table->setMinimumHeight(360);table->setShowToolbar(true);\ntable->setQuery(["
                     "table,chinese](const QVariantMap &context,auto "
                     "done){QTimer::singleShot(250,table,[context,done,chinese]{const int "
                     "page=context.value(\"page\").toInt(),size=context.value(\"pageSize\").toInt();QVariantList "
                     "rows;for(int "
                     "index=(page-1)*size;index<qMin(page*size,37);++index)rows.append(QVariantMap{{\"id\",index+1},{"
                     "\"name\",(chinese ? QStringLiteral(\"远程记录 \") : QString(\"Remote record "
                     "\"))+QString::number(index+1)},{\"department\",index%2?\"Design\":\"Engineering\"},{\"score\",60+"
                     "index%41}});done(QVariantMap{{\"rows\",rows},{\"total\",37}},QString());});});\ntable->"
                     "commitProxy(\"reload\");\nauto *reload=new EButton(chinese ? QStringLiteral(\"重新查询\") : "
                     "QString(\"Reload "
                     "query\"),preview);QObject::connect(reload,&EButton::clicked,table,[table]{table->commitProxy("
                     "\"reload\");});preview->addWidget(reload);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 70}, {"sortable", true}, {"editable", false}},
                 QVariantMap{{"prop", "name"},
                             {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                             {"minWidth", 150},
                             {"sortable", true}},
                 QVariantMap{{"prop", "department"},
                             {"label", chinese ? QStringLiteral("部门") : QString("Department")},
                             {"width", 140}},
                 QVariantMap{{"prop", "score"},
                             {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                             {"width", 100},
                             {"sortable", true},
                             {"editRender", QVariantMap{{"type", "number"}}}}});
            table->setRows({QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"score", 94}},
                            QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"score", 87}},
                            QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"score", 96}},
                            QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"score", 72}}});
            preview->addWidget(table);
            table->setRowHeight(32);
            table->setHeaderHeight(32);
            table->setShowSummary(true);
            table->setStripe(true);
            table->setBorderMode("none");
            cases.append({tr("CompactSummaryTable"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table = new "
                              "ETable(preview);table->setRowKey(\"id\");table->setMinimumHeight(300);\ntable->"
                              "setColumnDefinitions({QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\",70},{"
                              "\"sortable\",true},{\"editable\",false}},QVariantMap{{\"prop\",\"name\"},{\"label\","
                              "chinese ? QStringLiteral(\"名称\") : "
                              "QString(\"Name\")},{\"minWidth\",150},{\"sortable\",true}},QVariantMap{{\"prop\","
                              "\"department\"},{\"label\",chinese ? QStringLiteral(\"部门\") : "
                              "QString(\"Department\")},{\"width\",140}},QVariantMap{{\"prop\",\"score\"},{\"label\","
                              "chinese ? QStringLiteral(\"得分\") : "
                              "QString(\"Score\")},{\"width\",100},{\"sortable\",true},{\"editRender\",QVariantMap{{"
                              "\"type\",\"number\"}}}}});\ntable->setRows({QVariantMap{{\"id\",1},{\"name\",\"Aurora\"}"
                              ",{\"department\",\"Design\"},{\"score\",94}},QVariantMap{{\"id\",2},{\"name\",\"Atlas\"}"
                              ",{\"department\",\"Engineering\"},{\"score\",87}},QVariantMap{{\"id\",3},{\"name\","
                              "\"Cedar\"},{\"department\",\"Engineering\"},{\"score\",96}},QVariantMap{{\"id\",4},{"
                              "\"name\",\"Nova\"},{\"department\",\"Operations\"},{\"score\",72}}});\npreview->"
                              "addWidget(table);\ntable->setRowHeight(32);table->setHeaderHeight(32);table->"
                              "setShowSummary(true);table->setStripe(true);table->setBorderMode(\"none\");")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 70}, {"sortable", true}, {"editable", false}},
                 QVariantMap{{"prop", "name"},
                             {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                             {"minWidth", 150},
                             {"sortable", true}},
                 QVariantMap{{"prop", "department"},
                             {"label", chinese ? QStringLiteral("部门") : QString("Department")},
                             {"width", 140}},
                 QVariantMap{{"prop", "score"},
                             {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                             {"width", 100},
                             {"sortable", true},
                             {"editRender", QVariantMap{{"type", "number"}}}}});
            table->setRows({QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"score", 94}},
                            QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"score", 87}},
                            QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"score", 96}},
                            QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"score", 72}}});
            preview->addWidget(table);
            table->setShowColumnSettings(true);
            table->setCurrentRow(2);
            auto *current = new EText(preview);
            QObject::connect(table,
                             &ETable::currentChange,
                             current,
                             [current](const QVariantMap &row, const QVariantMap &)
                             { current->setText(row.value("name").toString()); });
            preview->addWidget(current);
            table->setCellStyle(
                [](const QVariantMap &row, const QVariantMap &column, int, int)
                {
                    return column.value("prop") == "score" && row.value("score").toDouble() >= 90
                               ? QVariantMap{{"color", "#67c23a"}}
                               : QVariantMap();
                });
            cases.append(
                {tr("ColumnsAndCurrentRow"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table = new "
                     "ETable(preview);table->setRowKey(\"id\");table->setMinimumHeight(300);\ntable->"
                     "setColumnDefinitions({QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\",70},{"
                     "\"sortable\",true},{\"editable\",false}},QVariantMap{{\"prop\",\"name\"},{\"label\",chinese ? "
                     "QStringLiteral(\"名称\") : "
                     "QString(\"Name\")},{\"minWidth\",150},{\"sortable\",true}},QVariantMap{{\"prop\",\"department\"},"
                     "{\"label\",chinese ? QStringLiteral(\"部门\") : "
                     "QString(\"Department\")},{\"width\",140}},QVariantMap{{\"prop\",\"score\"},{\"label\",chinese ? "
                     "QStringLiteral(\"得分\") : "
                     "QString(\"Score\")},{\"width\",100},{\"sortable\",true},{\"editRender\",QVariantMap{{\"type\","
                     "\"number\"}}}}});\ntable->setRows({QVariantMap{{\"id\",1},{\"name\",\"Aurora\"},{\"department\","
                     "\"Design\"},{\"score\",94}},QVariantMap{{\"id\",2},{\"name\",\"Atlas\"},{\"department\","
                     "\"Engineering\"},{\"score\",87}},QVariantMap{{\"id\",3},{\"name\",\"Cedar\"},{\"department\","
                     "\"Engineering\"},{\"score\",96}},QVariantMap{{\"id\",4},{\"name\",\"Nova\"},{\"department\","
                     "\"Operations\"},{\"score\",72}}});\npreview->addWidget(table);\ntable->setShowColumnSettings("
                     "true);table->setCurrentRow(2);\nauto *current=new "
                     "EText(preview);QObject::connect(table,&ETable::currentChange,current,[current](const QVariantMap "
                     "&row,const QVariantMap "
                     "&){current->setText(row.value(\"name\").toString());});preview->addWidget(current);\ntable->"
                     "setCellStyle([](const QVariantMap &row,const QVariantMap &column,int,int){return "
                     "column.value(\"prop\")==\"score\"&&row.value(\"score\").toDouble()>=90?QVariantMap{{\"color\",\"#"
                     "67c23a\"}}:QVariantMap();});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *table = new ETable(preview);
            table->setRowKey("id");
            table->setMinimumHeight(300);
            table->setColumnDefinitions(
                {QVariantMap{{"prop", "id"}, {"label", "ID"}, {"width", 70}, {"sortable", true}, {"editable", false}},
                 QVariantMap{{"prop", "name"},
                             {"label", chinese ? QStringLiteral("名称") : QString("Name")},
                             {"minWidth", 150},
                             {"sortable", true}},
                 QVariantMap{{"prop", "department"},
                             {"label", chinese ? QStringLiteral("部门") : QString("Department")},
                             {"width", 140}},
                 QVariantMap{{"prop", "score"},
                             {"label", chinese ? QStringLiteral("得分") : QString("Score")},
                             {"width", 100},
                             {"sortable", true},
                             {"editRender", QVariantMap{{"type", "number"}}}}});
            table->setRows({QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"score", 94}},
                            QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"score", 87}},
                            QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"score", 96}},
                            QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"score", 72}}});
            preview->addWidget(table);
            table->setEditable(true);
            auto *code = new ECodeView(preview);
            code->setCode(table->exportText({{"type", "csv"}, {"mode", "all"}}));
            preview->addWidget(code);
            auto *exportButton =
                new EButton(chinese ? QStringLiteral("导出 CSV 到预览") : QString("Export CSV to preview"), preview);
            QObject::connect(exportButton,
                             &EButton::clicked,
                             code,
                             [table, code] { code->setCode(table->exportText({{"type", "csv"}, {"mode", "all"}})); });
            preview->addWidget(exportButton);
            auto *importButton =
                new EButton(chinese ? QStringLiteral("重新导入示例数据") : QString("Import sample data"), preview);
            QObject::connect(importButton,
                             &EButton::clicked,
                             table,
                             [table] { table->importText("id,name,department,score\n9,Imported,Design,92"); });
            preview->addWidget(importButton);
            cases.append(
                {tr("TableImportExport"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *table = new "
                     "ETable(preview);table->setRowKey(\"id\");table->setMinimumHeight(300);\ntable->"
                     "setColumnDefinitions({QVariantMap{{\"prop\",\"id\"},{\"label\",\"ID\"},{\"width\",70},{"
                     "\"sortable\",true},{\"editable\",false}},QVariantMap{{\"prop\",\"name\"},{\"label\",chinese ? "
                     "QStringLiteral(\"名称\") : "
                     "QString(\"Name\")},{\"minWidth\",150},{\"sortable\",true}},QVariantMap{{\"prop\",\"department\"},"
                     "{\"label\",chinese ? QStringLiteral(\"部门\") : "
                     "QString(\"Department\")},{\"width\",140}},QVariantMap{{\"prop\",\"score\"},{\"label\",chinese ? "
                     "QStringLiteral(\"得分\") : "
                     "QString(\"Score\")},{\"width\",100},{\"sortable\",true},{\"editRender\",QVariantMap{{\"type\","
                     "\"number\"}}}}});\ntable->setRows({QVariantMap{{\"id\",1},{\"name\",\"Aurora\"},{\"department\","
                     "\"Design\"},{\"score\",94}},QVariantMap{{\"id\",2},{\"name\",\"Atlas\"},{\"department\","
                     "\"Engineering\"},{\"score\",87}},QVariantMap{{\"id\",3},{\"name\",\"Cedar\"},{\"department\","
                     "\"Engineering\"},{\"score\",96}},QVariantMap{{\"id\",4},{\"name\",\"Nova\"},{\"department\","
                     "\"Operations\"},{\"score\",72}}});\npreview->addWidget(table);\ntable->setEditable(true);auto "
                     "*code=new "
                     "ECodeView(preview);code->setCode(table->exportText({{\"type\",\"csv\"},{\"mode\",\"all\"}}));"
                     "preview->addWidget(code);\nauto *exportButton=new EButton(chinese ? QStringLiteral(\"导出 CSV "
                     "到预览\") : QString(\"Export CSV to "
                     "preview\"),preview);QObject::connect(exportButton,&EButton::clicked,code,[table,code]{code->"
                     "setCode(table->exportText({{\"type\",\"csv\"},{\"mode\",\"all\"}}));});preview->addWidget("
                     "exportButton);\nauto *importButton=new EButton(chinese ? QStringLiteral(\"重新导入示例数据\") : "
                     "QString(\"Import sample "
                     "data\"),preview);QObject::connect(importButton,&EButton::clicked,table,[table]{table->importText("
                     "\"id,name,department,score\\n9,Imported,Design,92\");});preview->addWidget(importButton);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EOrgChart")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *chart = new EOrgChart(preview);
            chart->setFixedHeight(270);
            chart->setMaximumWidth(700);
            chart->setModel(QVariantMap{
                {"key", "team"},
                {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
                {"children",
                 QVariantList{
                     QVariantMap{{"key", "design"}, {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                     QVariantMap{
                         {"key", "dev"},
                         {"label", chinese ? QStringLiteral("研发") : QString("Development")},
                         {"children",
                          QVariantList{QVariantMap{
                              {"key", "qa"},
                              {"label", chinese ? QStringLiteral("质量保障") : QString("Quality assurance")}}}}}}}});
            preview->addWidget(chart);
            cases.append(
                {tr("PrimeOrgChartCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)\n        "
                     "                   : QLocale(QLocale::English, QLocale::UnitedStates));\nauto *chart = new "
                     "EOrgChart(preview);\nchart->setFixedHeight(270);\nchart->setMaximumWidth(700);\nchart->setModel("
                     "QVariantMap{\n    {\"key\", \"team\"},\n    {\"label\", chinese ? QStringLiteral(\"产品团队\") : "
                     "QString(\"Product team\")},\n    {\"children\",\n     QVariantList{\n         QVariantMap{{\"key\", "
                     "\"design\"}, {\"label\", chinese ? QStringLiteral(\"设计\") : QString(\"Design\")}},\n         "
                     "QVariantMap{\n             {\"key\", \"dev\"},\n             {\"label\", chinese ? "
                     "QStringLiteral(\"研发\") : QString(\"Development\")},\n             {\"children\",\n              "
                     "QVariantList{QVariantMap{\n                  {\"key\", \"qa\"},\n                  {\"label\", "
                     "chinese ? QStringLiteral(\"质量保障\") : QString(\"Quality "
                     "assurance\")}}}}}}}});\npreview->addWidget(chart);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *chart = new EOrgChart(preview);
            chart->setFixedHeight(270);
            chart->setMaximumWidth(700);
            chart->setModel(QVariantMap{
                {"key", "team"},
                {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
                {"children",
                 QVariantList{
                     QVariantMap{{"key", "design"}, {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                     QVariantMap{
                         {"key", "dev"},
                         {"label", chinese ? QStringLiteral("研发") : QString("Development")},
                         {"children",
                          QVariantList{QVariantMap{
                              {"key", "qa"},
                              {"label", chinese ? QStringLiteral("质量保障") : QString("Quality assurance")}}}}}}}});
            preview->addWidget(chart);
            chart->setCollapsedKeys({"dev"});
            cases.append(
                {tr("PrimeOrgChartCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)\n        "
                     "                   : QLocale(QLocale::English, QLocale::UnitedStates));\nauto *chart = new "
                     "EOrgChart(preview);\nchart->setFixedHeight(270);\nchart->setMaximumWidth(700);\nchart->setModel("
                     "QVariantMap{\n    {\"key\", \"team\"},\n    {\"label\", chinese ? QStringLiteral(\"产品团队\") : "
                     "QString(\"Product team\")},\n    {\"children\",\n     QVariantList{\n         QVariantMap{{\"key\", "
                     "\"design\"}, {\"label\", chinese ? QStringLiteral(\"设计\") : QString(\"Design\")}},\n         "
                     "QVariantMap{\n             {\"key\", \"dev\"},\n             {\"label\", chinese ? "
                     "QStringLiteral(\"研发\") : QString(\"Development\")},\n             {\"children\",\n              "
                     "QVariantList{QVariantMap{\n                  {\"key\", \"qa\"},\n                  {\"label\", "
                     "chinese ? QStringLiteral(\"质量保障\") : QString(\"Quality "
                     "assurance\")}}}}}}}});\npreview->addWidget(chart);\nchart->setCollapsedKeys({\"dev\"});\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *chart = new EOrgChart(preview);
            chart->setFixedHeight(270);
            chart->setMaximumWidth(700);
            chart->setModel(QVariantMap{
                {"key", "team"},
                {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
                {"children",
                 QVariantList{
                     QVariantMap{{"key", "design"}, {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                     QVariantMap{
                         {"key", "dev"},
                         {"label", chinese ? QStringLiteral("研发") : QString("Development")},
                         {"children",
                          QVariantList{QVariantMap{
                              {"key", "qa"},
                              {"label", chinese ? QStringLiteral("质量保障") : QString("Quality assurance")}}}}}}}});
            preview->addWidget(chart);
            chart->setSelectionMode("multiple");
            chart->setSelectedKeys({"design", "qa"});
            cases.append(
                {tr("PrimeOrgChartCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)\n        "
                     "                   : QLocale(QLocale::English, QLocale::UnitedStates));\nauto *chart = new "
                     "EOrgChart(preview);\nchart->setFixedHeight(270);\nchart->setMaximumWidth(700);\nchart->setModel("
                     "QVariantMap{\n    {\"key\", \"team\"},\n    {\"label\", chinese ? QStringLiteral(\"产品团队\") : "
                     "QString(\"Product team\")},\n    {\"children\",\n     QVariantList{\n         QVariantMap{{\"key\", "
                     "\"design\"}, {\"label\", chinese ? QStringLiteral(\"设计\") : QString(\"Design\")}},\n         "
                     "QVariantMap{\n             {\"key\", \"dev\"},\n             {\"label\", chinese ? "
                     "QStringLiteral(\"研发\") : QString(\"Development\")},\n             {\"children\",\n              "
                     "QVariantList{QVariantMap{\n                  {\"key\", \"qa\"},\n                  {\"label\", "
                     "chinese ? QStringLiteral(\"质量保障\") : QString(\"Quality "
                     "assurance\")}}}}}}}});\npreview->addWidget(chart);\nchart->setSelectionMode(\"multiple\");\nchart->"
                     "setSelectedKeys({\"design\", \"qa\"});\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *chart = new EOrgChart(preview);
            chart->setFixedHeight(270);
            chart->setMaximumWidth(700);
            chart->setModel(QVariantMap{
                {"key", "team"},
                {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
                {"children",
                 QVariantList{
                     QVariantMap{{"key", "design"}, {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                     QVariantMap{
                         {"key", "dev"},
                         {"label", chinese ? QStringLiteral("研发") : QString("Development")},
                         {"children",
                          QVariantList{QVariantMap{
                              {"key", "qa"},
                              {"label", chinese ? QStringLiteral("质量保障") : QString("Quality assurance")}}}}}}}});
            preview->addWidget(chart);
            chart->setSelectionMode("checkbox");
            cases.append(
                {tr("PrimeOrgChartCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)\n        "
                     "                   : QLocale(QLocale::English, QLocale::UnitedStates));\nauto *chart = new "
                     "EOrgChart(preview);\nchart->setFixedHeight(270);\nchart->setMaximumWidth(700);\nchart->setModel("
                     "QVariantMap{\n    {\"key\", \"team\"},\n    {\"label\", chinese ? QStringLiteral(\"产品团队\") : "
                     "QString(\"Product team\")},\n    {\"children\",\n     QVariantList{\n         QVariantMap{{\"key\", "
                     "\"design\"}, {\"label\", chinese ? QStringLiteral(\"设计\") : QString(\"Design\")}},\n         "
                     "QVariantMap{\n             {\"key\", \"dev\"},\n             {\"label\", chinese ? "
                     "QStringLiteral(\"研发\") : QString(\"Development\")},\n             {\"children\",\n              "
                     "QVariantList{QVariantMap{\n                  {\"key\", \"qa\"},\n                  {\"label\", "
                     "chinese ? QStringLiteral(\"质量保障\") : QString(\"Quality "
                     "assurance\")}}}}}}}});\npreview->addWidget(chart);\nchart->setSelectionMode(\"checkbox\");\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *chart = new EOrgChart(preview);
            chart->setFixedHeight(270);
            chart->setMaximumWidth(700);
            chart->setModel(QVariantMap{
                {"key", "team"},
                {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
                {"children",
                 QVariantList{
                     QVariantMap{{"key", "design"}, {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                     QVariantMap{
                         {"key", "dev"},
                         {"label", chinese ? QStringLiteral("研发") : QString("Development")},
                         {"children",
                          QVariantList{QVariantMap{
                              {"key", "qa"},
                              {"label", chinese ? QStringLiteral("质量保障") : QString("Quality assurance")}}}}}}}});
            preview->addWidget(chart);
            chart->setNodeFactory(
                [](const QVariantMap &node, bool, QWidget *parent)
                {
                    auto *label = new EText(QStringLiteral("★ ") + node.value("label").toString(), parent);
                    label->setAlignment(Qt::AlignLeft | Qt::AlignTop);
                    label->setAttribute(Qt::WA_TransparentForMouseEvents);
                    return label;
                });
            cases.append(
                {tr("PrimeOrgChartCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)\n        "
                     "                   : QLocale(QLocale::English, QLocale::UnitedStates));\nauto *chart = new "
                     "EOrgChart(preview);\nchart->setFixedHeight(270);\nchart->setMaximumWidth(700);\nchart->setModel("
                     "QVariantMap{\n    {\"key\", \"team\"},\n    {\"label\", chinese ? QStringLiteral(\"产品团队\") : "
                     "QString(\"Product team\")},\n    {\"children\",\n     QVariantList{\n         QVariantMap{{\"key\", "
                     "\"design\"}, {\"label\", chinese ? QStringLiteral(\"设计\") : QString(\"Design\")}},\n         "
                     "QVariantMap{\n             {\"key\", \"dev\"},\n             {\"label\", chinese ? "
                     "QStringLiteral(\"研发\") : QString(\"Development\")},\n             {\"children\",\n              "
                     "QVariantList{QVariantMap{\n                  {\"key\", \"qa\"},\n                  {\"label\", "
                     "chinese ? QStringLiteral(\"质量保障\") : QString(\"Quality "
                     "assurance\")}}}}}}}});\npreview->addWidget(chart);\nchart->setNodeFactory(\n    [](const QVariantMap "
                     "&node, bool, QWidget *parent)\n    {\n        auto *label = new EText(QStringLiteral(\"★ \") + "
                     "node.value(\"label\").toString(), parent);\n        label->setAlignment(Qt::AlignLeft | "
                     "Qt::AlignTop);\n        label->setAttribute(Qt::WA_TransparentForMouseEvents);\n        return "
                     "label;\n    });\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EScheduler")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *scheduler = new EScheduler(preview);
            scheduler->setMinimumHeight(500);
            scheduler->setDate(QDate(2026, 10, 15));
            scheduler->setEvents(
                {QVariantMap{{"key", "design"},
                             {"title", chinese ? QStringLiteral("设计评审") : QString("Design review")},
                             {"start", QDateTime(QDate(2026, 10, 15), QTime(9, 0))},
                             {"end", QDateTime(QDate(2026, 10, 15), QTime(10, 0))}},
                 QVariantMap{{"key", "release"},
                             {"title", chinese ? QStringLiteral("发布") : QString("Release")},
                             {"start", QDateTime(QDate(2026, 10, 16), QTime(0, 0))},
                             {"end", QDateTime(QDate(2026, 10, 18), QTime(0, 0))},
                             {"allDay", true},
                             {"color", "#67c23a"}}});
            preview->addWidget(scheduler);
            cases.append({tr("PrimeSchedulerCase1"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *scheduler = new "
                              "EScheduler(preview);scheduler->setMinimumHeight(500);scheduler->setDate(QDate(2026,10,"
                              "15));\nscheduler->setEvents({QVariantMap{{\"key\",\"design\"},{\"title\",chinese ? "
                              "QStringLiteral(\"设计评审\") : QString(\"Design "
                              "review\")},{\"start\",QDateTime(QDate(2026,10,15),QTime(9,0))},{\"end\",QDateTime(QDate("
                              "2026,10,15),QTime(10,0))}},QVariantMap{{\"key\",\"release\"},{\"title\",chinese ? "
                              "QStringLiteral(\"发布\") : "
                              "QString(\"Release\")},{\"start\",QDateTime(QDate(2026,10,16),QTime(0,0))},{\"end\","
                              "QDateTime(QDate(2026,10,18),QTime(0,0))},{\"allDay\",true},{\"color\",\"#67c23a\"}}});"
                              "preview->addWidget(scheduler);\n")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *scheduler = new EScheduler(preview);
            scheduler->setMinimumHeight(500);
            scheduler->setDate(QDate(2026, 10, 15));
            scheduler->setEvents(
                {QVariantMap{{"key", "design"},
                             {"title", chinese ? QStringLiteral("设计评审") : QString("Design review")},
                             {"start", QDateTime(QDate(2026, 10, 15), QTime(9, 0))},
                             {"end", QDateTime(QDate(2026, 10, 15), QTime(10, 0))}},
                 QVariantMap{{"key", "release"},
                             {"title", chinese ? QStringLiteral("发布") : QString("Release")},
                             {"start", QDateTime(QDate(2026, 10, 16), QTime(0, 0))},
                             {"end", QDateTime(QDate(2026, 10, 18), QTime(0, 0))},
                             {"allDay", true},
                             {"color", "#67c23a"}}});
            preview->addWidget(scheduler);
            scheduler->setView("week");
            cases.append({tr("PrimeSchedulerCase2"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *scheduler = new "
                              "EScheduler(preview);scheduler->setMinimumHeight(500);scheduler->setDate(QDate(2026,10,"
                              "15));\nscheduler->setEvents({QVariantMap{{\"key\",\"design\"},{\"title\",chinese ? "
                              "QStringLiteral(\"设计评审\") : QString(\"Design "
                              "review\")},{\"start\",QDateTime(QDate(2026,10,15),QTime(9,0))},{\"end\",QDateTime(QDate("
                              "2026,10,15),QTime(10,0))}},QVariantMap{{\"key\",\"release\"},{\"title\",chinese ? "
                              "QStringLiteral(\"发布\") : "
                              "QString(\"Release\")},{\"start\",QDateTime(QDate(2026,10,16),QTime(0,0))},{\"end\","
                              "QDateTime(QDate(2026,10,18),QTime(0,0))},{\"allDay\",true},{\"color\",\"#67c23a\"}}});"
                              "preview->addWidget(scheduler);\nscheduler->setView(\"week\");")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *scheduler = new EScheduler(preview);
            scheduler->setMinimumHeight(500);
            scheduler->setDate(QDate(2026, 10, 15));
            scheduler->setEvents(
                {QVariantMap{{"key", "design"},
                             {"title", chinese ? QStringLiteral("设计评审") : QString("Design review")},
                             {"start", QDateTime(QDate(2026, 10, 15), QTime(9, 0))},
                             {"end", QDateTime(QDate(2026, 10, 15), QTime(10, 0))}},
                 QVariantMap{{"key", "release"},
                             {"title", chinese ? QStringLiteral("发布") : QString("Release")},
                             {"start", QDateTime(QDate(2026, 10, 16), QTime(0, 0))},
                             {"end", QDateTime(QDate(2026, 10, 18), QTime(0, 0))},
                             {"allDay", true},
                             {"color", "#67c23a"}}});
            preview->addWidget(scheduler);
            scheduler->setView("day");
            cases.append({tr("PrimeSchedulerCase3"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *scheduler = new "
                              "EScheduler(preview);scheduler->setMinimumHeight(500);scheduler->setDate(QDate(2026,10,"
                              "15));\nscheduler->setEvents({QVariantMap{{\"key\",\"design\"},{\"title\",chinese ? "
                              "QStringLiteral(\"设计评审\") : QString(\"Design "
                              "review\")},{\"start\",QDateTime(QDate(2026,10,15),QTime(9,0))},{\"end\",QDateTime(QDate("
                              "2026,10,15),QTime(10,0))}},QVariantMap{{\"key\",\"release\"},{\"title\",chinese ? "
                              "QStringLiteral(\"发布\") : "
                              "QString(\"Release\")},{\"start\",QDateTime(QDate(2026,10,16),QTime(0,0))},{\"end\","
                              "QDateTime(QDate(2026,10,18),QTime(0,0))},{\"allDay\",true},{\"color\",\"#67c23a\"}}});"
                              "preview->addWidget(scheduler);\nscheduler->setView(\"day\");")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *scheduler = new EScheduler(preview);
            scheduler->setMinimumHeight(500);
            scheduler->setDate(QDate(2026, 10, 15));
            scheduler->setEvents(
                {QVariantMap{{"key", "design"},
                             {"title", chinese ? QStringLiteral("设计评审") : QString("Design review")},
                             {"start", QDateTime(QDate(2026, 10, 15), QTime(9, 0))},
                             {"end", QDateTime(QDate(2026, 10, 15), QTime(10, 0))}},
                 QVariantMap{{"key", "release"},
                             {"title", chinese ? QStringLiteral("发布") : QString("Release")},
                             {"start", QDateTime(QDate(2026, 10, 16), QTime(0, 0))},
                             {"end", QDateTime(QDate(2026, 10, 18), QTime(0, 0))},
                             {"allDay", true},
                             {"color", "#67c23a"}}});
            preview->addWidget(scheduler);
            auto *status = new EText(preview);
            preview->addWidget(status);
            QObject::connect(scheduler,
                             &EScheduler::eventClicked,
                             status,
                             [status](const QVariantMap &event) { status->setText(event.value("title").toString()); });
            QObject::connect(scheduler,
                             &EScheduler::slotClicked,
                             status,
                             [status](const QDate &day) { status->setText(day.toString("yyyy-MM-dd")); });
            cases.append({tr("PrimeSchedulerCase4"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *scheduler = new "
                              "EScheduler(preview);scheduler->setMinimumHeight(500);scheduler->setDate(QDate(2026,10,"
                              "15));\nscheduler->setEvents({QVariantMap{{\"key\",\"design\"},{\"title\",chinese ? "
                              "QStringLiteral(\"设计评审\") : QString(\"Design "
                              "review\")},{\"start\",QDateTime(QDate(2026,10,15),QTime(9,0))},{\"end\",QDateTime(QDate("
                              "2026,10,15),QTime(10,0))}},QVariantMap{{\"key\",\"release\"},{\"title\",chinese ? "
                              "QStringLiteral(\"发布\") : "
                              "QString(\"Release\")},{\"start\",QDateTime(QDate(2026,10,16),QTime(0,0))},{\"end\","
                              "QDateTime(QDate(2026,10,18),QTime(0,0))},{\"allDay\",true},{\"color\",\"#67c23a\"}}});"
                              "preview->addWidget(scheduler);\nauto *status = new "
                              "EText(preview);preview->addWidget(status);QObject::connect(scheduler,&EScheduler::"
                              "eventClicked,status,[status](const QVariantMap "
                              "&event){status->setText(event.value(\"title\").toString());});QObject::connect("
                              "scheduler,&EScheduler::slotClicked,status,[status](const QDate "
                              "&day){status->setText(day.toString(\"yyyy-MM-dd\"));});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            auto *scheduler = new EScheduler(preview);
            scheduler->setMinimumHeight(500);
            scheduler->setDate(QDate(2026, 10, 15));
            scheduler->setEvents(
                {QVariantMap{{"key", "design"},
                             {"title", chinese ? QStringLiteral("设计评审") : QString("Design review")},
                             {"start", QDateTime(QDate(2026, 10, 15), QTime(9, 0))},
                             {"end", QDateTime(QDate(2026, 10, 15), QTime(10, 0))}},
                 QVariantMap{{"key", "release"},
                             {"title", chinese ? QStringLiteral("发布") : QString("Release")},
                             {"start", QDateTime(QDate(2026, 10, 16), QTime(0, 0))},
                             {"end", QDateTime(QDate(2026, 10, 18), QTime(0, 0))},
                             {"allDay", true},
                             {"color", "#67c23a"}}});
            preview->addWidget(scheduler);
            scheduler->setReadOnly(true);
            cases.append({tr("PrimeSchedulerCase5"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *scheduler = new "
                              "EScheduler(preview);scheduler->setMinimumHeight(500);scheduler->setDate(QDate(2026,10,"
                              "15));\nscheduler->setEvents({QVariantMap{{\"key\",\"design\"},{\"title\",chinese ? "
                              "QStringLiteral(\"设计评审\") : QString(\"Design "
                              "review\")},{\"start\",QDateTime(QDate(2026,10,15),QTime(9,0))},{\"end\",QDateTime(QDate("
                              "2026,10,15),QTime(10,0))}},QVariantMap{{\"key\",\"release\"},{\"title\",chinese ? "
                              "QStringLiteral(\"发布\") : "
                              "QString(\"Release\")},{\"start\",QDateTime(QDate(2026,10,16),QTime(0,0))},{\"end\","
                              "QDateTime(QDate(2026,10,18),QTime(0,0))},{\"allDay\",true},{\"color\",\"#67c23a\"}}});"
                              "preview->addWidget(scheduler);\nscheduler->setReadOnly(true);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        return cases;
    }
    if (name == "EListItem")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *item = new EListItem(preview);
            item->setTitle(chinese ? QStringLiteral("设计系统") : QString("Design system"));
            item->setDescription(chinese ? QStringLiteral("统一组件与交互体验。")
                                         : QString("Shared components and interaction patterns."));
            preview->addWidget(item);
            cases.append({tr("CoreListItemBasic"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->"
                              "setAlignment(Qt::AlignTop);\nauto *item = new EListItem(preview);item->setTitle(chinese "
                              "? QStringLiteral(\"设计系统\") : QString(\"Design "
                              "system\"));item->setDescription(chinese ? QStringLiteral(\"统一组件与交互体验。\") : "
                              "QString(\"Shared components and interaction patterns.\"));preview->addWidget(item);\n")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *item = new EListItem(preview);
            item->setTitle(chinese ? QStringLiteral("设计系统") : QString("Design system"));
            item->setDescription(chinese ? QStringLiteral("统一组件与交互体验。")
                                         : QString("Shared components and interaction patterns."));
            preview->addWidget(item);
            item->setAvatarText("DS");
            item->setExtra(chinese ? QStringLiteral("今天") : QString("Today"));
            cases.append(
                {tr("CoreListItemAvatar"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nauto *item = new EListItem(preview);item->setTitle(chinese ? "
                     "QStringLiteral(\"设计系统\") : QString(\"Design system\"));item->setDescription(chinese ? "
                     "QStringLiteral(\"统一组件与交互体验。\") : QString(\"Shared components and interaction "
                     "patterns.\"));preview->addWidget(item);\nitem->setAvatarText(\"DS\");item->setExtra(chinese ? "
                     "QStringLiteral(\"今天\") : QString(\"Today\"));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *item = new EListItem(preview);
            item->setTitle(chinese ? QStringLiteral("设计系统") : QString("Design system"));
            item->setDescription(chinese ? QStringLiteral("统一组件与交互体验。")
                                         : QString("Shared components and interaction patterns."));
            preview->addWidget(item);
            auto *status = new EText(preview);
            preview->addWidget(status);
            auto *edit = new ETextButton(item);
            edit->setText(chinese ? QStringLiteral("编辑") : QString("Edit"));
            item->addAction(edit);
            QObject::connect(edit,
                             &ETextButton::clicked,
                             status,
                             [status, chinese]
                             { status->setText(chinese ? QStringLiteral("已选择编辑") : QString("Edit selected")); });
            cases.append(
                {tr("CoreListItemActions"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nauto *item = new EListItem(preview);item->setTitle(chinese ? "
                     "QStringLiteral(\"设计系统\") : QString(\"Design system\"));item->setDescription(chinese ? "
                     "QStringLiteral(\"统一组件与交互体验。\") : QString(\"Shared components and interaction "
                     "patterns.\"));preview->addWidget(item);\nauto *status=new "
                     "EText(preview);preview->addWidget(status);auto *edit=new ETextButton(item);edit->setText(chinese "
                     "? QStringLiteral(\"编辑\") : "
                     "QString(\"Edit\"));item->addAction(edit);QObject::connect(edit,&ETextButton::clicked,status,["
                     "status,chinese]{status->setText(chinese ? QStringLiteral(\"已选择编辑\") : QString(\"Edit "
                     "selected\"));});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            for (int index = 0; index < 3; ++index)
            {
                auto *item = new EListItem(preview);
                item->setItemIndex(index);
                item->setItemData(QVariantMap{{"title", QString("Project %1").arg(index + 1)},
                                              {"description",
                                               chinese ? QStringLiteral("由业务数据生成的列表项")
                                                       : QString("List item generated from business data")}});
                item->setActionsFactory(
                    [chinese](const QVariant &, int index, QWidget *parent)
                    {
                        auto *button = new ETextButton(parent);
                        button->setText((chinese ? QStringLiteral("查看 ") : QString("View ")) +
                                        QString::number(index + 1));
                        return button;
                    });
                preview->addWidget(item);
            }
            cases.append(
                {tr("CoreListItemData"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nfor(int index=0;index<3;++index){auto *item=new "
                     "EListItem(preview);item->setItemIndex(index);item->setItemData(QVariantMap{{\"title\",QString("
                     "\"Project %1\").arg(index+1)},{\"description\",chinese ? "
                     "QStringLiteral(\"由业务数据生成的列表项\") : QString(\"List item generated from business "
                     "data\")}});item->setActionsFactory([chinese](const QVariant &,int index,QWidget *parent){auto "
                     "*button=new ETextButton(parent);button->setText((chinese ? QStringLiteral(\"查看 \") : "
                     "QString(\"View \"))+QString::number(index+1));return button;});preview->addWidget(item);}")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *item = new EListItem(preview);
            item->setTitle(chinese ? QStringLiteral("设计系统") : QString("Design system"));
            item->setDescription(chinese ? QStringLiteral("统一组件与交互体验。")
                                         : QString("Shared components and interaction patterns."));
            preview->addWidget(item);
            item->setSplit(false);
            cases.append(
                {tr("CoreListItemPlain"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nauto *item = new EListItem(preview);item->setTitle(chinese ? "
                     "QStringLiteral(\"设计系统\") : QString(\"Design system\"));item->setDescription(chinese ? "
                     "QStringLiteral(\"统一组件与交互体验。\") : QString(\"Shared components and interaction "
                     "patterns.\"));preview->addWidget(item);\nitem->setSplit(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ECalendar")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *calendar = new ECalendar(preview);
            calendar->setValue("2026-10-15");
            calendar->setMinimumHeight(480);
            preview->addWidget(calendar);
            auto *status = new EText(preview);
            preview->addWidget(status);
            QObject::connect(calendar, &ECalendar::dateSelected, status, &EText::setText);
            cases.append({tr("BasicUsage"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->"
                              "setAlignment(Qt::AlignTop);\nauto *calendar=new "
                              "ECalendar(preview);calendar->setValue(\"2026-10-15\");calendar->setMinimumHeight(480);"
                              "preview->addWidget(calendar);\nauto *status=new "
                              "EText(preview);preview->addWidget(status);QObject::connect(calendar,&ECalendar::"
                              "dateSelected,status,&EText::setText);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *calendar = new ECalendar(preview);
            calendar->setValue("2026-10-15");
            calendar->setMinimumHeight(480);
            preview->addWidget(calendar);
            QDate first(2026, 9, 28);
            first = first.addDays(-((first.dayOfWeek() - int(calendar->locale().firstDayOfWeek()) + 7) % 7));
            calendar->setRange({first, first.addDays(13)});
            calendar->setMinimumHeight(760);
            calendar->markDate(QDate(2026, 10, 1), QColor("#e1f3d8"));
            calendar->setDisabledDate([](const QDate &day) { return day.dayOfWeek() == Qt::Saturday; });
            cases.append({tr("DateRangesAndCustomDateCells"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->"
                              "setAlignment(Qt::AlignTop);\nauto *calendar=new "
                              "ECalendar(preview);calendar->setValue(\"2026-10-15\");calendar->setMinimumHeight(480);"
                              "preview->addWidget(calendar);\nQDate "
                              "first(2026,9,28);first=first.addDays(-((first.dayOfWeek()-int(calendar->locale()."
                              "firstDayOfWeek())+7)%7));calendar->setRange({first,first.addDays(13)});calendar->"
                              "setMinimumHeight(760);calendar->markDate(QDate(2026,10,1),QColor(\"#e1f3d8\"));calendar-"
                              ">setDisabledDate([](const QDate &day){return day.dayOfWeek()==Qt::Saturday;});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *calendar = new ECalendar(preview);
            calendar->setValue("2026-10-15");
            calendar->setMinimumHeight(480);
            preview->addWidget(calendar);
            QDate first(2026, 10, 5);
            first = first.addDays(-((first.dayOfWeek() - int(calendar->locale().firstDayOfWeek()) + 7) % 7));
            calendar->setRange({first, first.addDays(20)});
            cases.append({tr("CalendarRange"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->"
                              "setAlignment(Qt::AlignTop);\nauto *calendar=new "
                              "ECalendar(preview);calendar->setValue(\"2026-10-15\");calendar->setMinimumHeight(480);"
                              "preview->addWidget(calendar);\nQDate "
                              "first(2026,10,5);first=first.addDays(-((first.dayOfWeek()-int(calendar->locale()."
                              "firstDayOfWeek())+7)%7));calendar->setRange({first,first.addDays(20)});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *calendar = new ECalendar(preview);
            calendar->setValue("2026-10-15");
            calendar->setMinimumHeight(480);
            preview->addWidget(calendar);
            calendar->setControllerType("select");
            calendar->setFormatter(
                [chinese](int value, const QString &type)
                {
                    return type == "month"
                               ? (chinese ? QStringLiteral("%1 月").arg(value) : QString("Month %1").arg(value))
                               : QString::number(value);
                });
            cases.append(
                {tr("SelectController"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nauto *calendar=new "
                     "ECalendar(preview);calendar->setValue(\"2026-10-15\");calendar->setMinimumHeight(480);preview->"
                     "addWidget(calendar);\ncalendar->setControllerType(\"select\");calendar->setFormatter([chinese]("
                     "int value,const QString &type){return type==\"month\"?(chinese?QStringLiteral(\"%1 "
                     "月\").arg(value):QString(\"Month %1\").arg(value)):QString::number(value);});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *calendar = new ECalendar(preview);
            calendar->setValue("2026-10-15");
            calendar->setMinimumHeight(480);
            preview->addWidget(calendar);
            calendar->setControllerType("none");
            calendar->setHeaderWidget(new EText(chinese ? QStringLiteral("团队日程 · 2026 年 10 月")
                                                        : QString("Team calendar · October 2026"),
                                                calendar));
            calendar->setDateCellFactory(
                [](const QVariantMap &context, QWidget *parent)
                {
                    const auto day = context.value("date").toDate();
                    auto *text     = new EText(QString::number(day.day()) +
                                               (day.day() == 15 ? QStringLiteral("\n● Review") : QString()),
                                           parent);
                    text->setAlignment(Qt::AlignTop | Qt::AlignLeft);
                    text->setContentsMargins(8, 8, 4, 4);
                    return text;
                });
            cases.append(
                {tr("CalendarCellContent"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nauto *calendar=new "
                     "ECalendar(preview);calendar->setValue(\"2026-10-15\");calendar->setMinimumHeight(480);preview->"
                     "addWidget(calendar);\ncalendar->setControllerType(\"none\");calendar->setHeaderWidget(new "
                     "EText(chinese?QStringLiteral(\"团队日程 · 2026 年 10 月\"):QString(\"Team calendar · October "
                     "2026\"),calendar));calendar->setDateCellFactory([](const QVariantMap &context,QWidget "
                     "*parent){const auto day=context.value(\"date\").toDate();auto *text=new "
                     "EText(QString::number(day.day())+(day.day()==15?QStringLiteral(\"\\n● "
                     "Review\"):QString()),parent);text->setAlignment(Qt::AlignTop|Qt::AlignLeft);text->"
                     "setContentsMargins(8,8,4,4);return text;});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EProgress")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(20);
            auto *progress = new EProgress(preview);
            progress->setFixedSize(500, 20);
            progress->setPercentage(68);
            progress->setTextVisible(true);
            progress->setStriped(true);
            progress->setStripedFlow(true);
            progress->setColorStops({QVariantMap{{"color", "#E6A23C"}, {"percentage", 30}},
                                     QVariantMap{{"color", "#409EFF"}, {"percentage", 70}},
                                     QVariantMap{{"color", "#67C23A"}, {"percentage", 100}}});
            preview->addWidget(progress);
            auto *indeterminate = new EProgress(preview);
            indeterminate->setFixedSize(500, 10);
            indeterminate->setIndeterminate(true);
            indeterminate->setDuration(1800);
            preview->addWidget(indeterminate);
            cases.append({tr("PercentagesColorThresholdsStripesAndIndeterminateProgress"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *progress = new EProgress(preview);
progress->setFixedSize(500, 20);
progress->setPercentage(68);
progress->setTextVisible(true);
progress->setStriped(true);
progress->setStripedFlow(true);
progress->setColorStops({QVariantMap{{"color", "#E6A23C"}, {"percentage", 30}},
                       QVariantMap{{"color", "#409EFF"}, {"percentage", 70}},
                       QVariantMap{{"color", "#67C23A"}, {"percentage", 100}}});
preview->addWidget(progress);
auto *indeterminate = new EProgress(preview);
indeterminate->setFixedSize(500, 10);
indeterminate->setIndeterminate(true);
indeterminate->setDuration(1800);
preview->addWidget(indeterminate);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *progress = new EProgress(preview);
progress->setFixedSize(500, 20);
progress->setPercentage(68);
progress->setTextVisible(true);
progress->setStriped(true);
progress->setStripedFlow(true);
progress->setColorStops({QVariantMap{{"color", "#E6A23C"}, {"percentage", 30}},
                       QVariantMap{{"color", "#409EFF"}, {"percentage", 70}},
                       QVariantMap{{"color", "#67C23A"}, {"percentage", 100}}});
preview->addWidget(progress);
auto *indeterminate = new EProgress(preview);
indeterminate->setFixedSize(500, 10);
indeterminate->setIndeterminate(true);
indeterminate->setDuration(1800);
preview->addWidget(indeterminate);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(14);
            for (int index = 0; index < 3; ++index)
            {
                auto *progress = new EProgress(preview);
                progress->setFixedWidth(560);
                progress->setProgress(index == 0 ? .25 : index == 1 ? .5 : .76);
                progress->setStyleType(index == 0 ? EStyle::Primary : index == 1 ? EStyle::Warning : EStyle::Success);
                preview->addWidget(progress);
            }
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(14);
for (int index = 0; index < 3; ++index)
{
    auto *progress = new EProgress(preview);
    progress->setFixedWidth(560);
    progress->setProgress(index == 0 ? .25 : index == 1 ? .5 : .76);
    progress->setStyleType(index == 0 ? EStyle::Primary : index == 1 ? EStyle::Warning : EStyle::Success);
    preview->addWidget(progress);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(14);
for (int index = 0; index < 3; ++index)
{
    auto *progress = new EProgress(preview);
    progress->setFixedWidth(560);
    progress->setProgress(index == 0 ? .25 : index == 1 ? .5 : .76);
    progress->setStyleType(index == 0 ? EStyle::Primary : index == 1 ? EStyle::Warning : EStyle::Success);
    preview->addWidget(progress);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (const auto &status : QStringList{"success", "warning", "exception"})
            {
                auto *progress = new EProgress(row);
                progress->setFixedWidth(260);
                progress->setProgress(65);
                progress->setStatus(status);
                row->addWidget(progress);
            }
            cases.append({tr("ProgressStatus"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto &status : QStringList{"success", "warning", "exception"})
{
    auto *progress = new EProgress(row);
    progress->setFixedWidth(260);
    progress->setProgress(65);
    progress->setStatus(status);
    row->addWidget(progress);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto &status : QStringList{"success", "warning", "exception"})
{
    auto *progress = new EProgress(row);
    progress->setFixedWidth(260);
    progress->setProgress(65);
    progress->setStatus(status);
    row->addWidget(progress);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *progress = new EProgress(preview);
            progress->setFixedWidth(260);
            progress->setProgress(65);
            progress->setStrokeWidth(8);
            progress->setColor(QColor("#67c23a"));
            progress->setFormat([](qreal value) { return QString::number(qRound(value)) + " / 100"; });
            preview->addWidget(progress);
            cases.append({tr("ProgressFormatting"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *progress = new EProgress(preview);
progress->setFixedWidth(260);
progress->setProgress(65);
progress->setStrokeWidth(8);
progress->setColor(QColor("#67c23a"));
progress->setFormat([](qreal value) { return QString::number(qRound(value)) + " / 100"; });
preview->addWidget(progress);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *progress = new EProgress(preview);
progress->setFixedWidth(260);
progress->setProgress(65);
progress->setStrokeWidth(8);
progress->setColor(QColor("#67c23a"));
progress->setFormat([](qreal value) { return QString::number(qRound(value)) + " / 100"; });
preview->addWidget(progress);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *progress = new EProgress(preview);
            progress->setFixedWidth(260);
            progress->setProgress(65);
            progress->setTextVisible(false);
            progress->setIndeterminate(true);
            preview->addWidget(progress);
            cases.append({tr("IndeterminateProgress"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *progress = new EProgress(preview);
progress->setFixedWidth(260);
progress->setProgress(65);
progress->setTextVisible(false);
progress->setIndeterminate(true);
preview->addWidget(progress);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *progress = new EProgress(preview);
progress->setFixedWidth(260);
progress->setProgress(65);
progress->setTextVisible(false);
progress->setIndeterminate(true);
preview->addWidget(progress);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "ECircleProgress")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(28);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *dashboard = new ECircleProgress(row);
            dashboard->setPercentage(75);
            dashboard->setShowText(true);
            dashboard->setDashboard(true);
            dashboard->setStrokeWidth(10);
            dashboard->setStatus("warning");
            dashboard->setFormat([points = tr("Points")](qreal value) { return QString::number(value) + points; });
            row->addWidget(dashboard);
            auto *success = new ECircleProgress(row);
            success->setShowText(true);
            success->setPercentage(100);
            success->setStatus("success");
            success->setStrokeLinecap("square");
            row->addWidget(success);
            cases.append({tr("DashboardStatusAndFormattedText"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(28);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *dashboard = new ECircleProgress(row);
dashboard->setPercentage(75);
dashboard->setShowText(true);
dashboard->setDashboard(true);
dashboard->setStrokeWidth(10);
dashboard->setStatus("warning");
dashboard->setFormat([points = QStringLiteral(" 分")](qreal value) { return QString::number(value) + points; });
row->addWidget(dashboard);
auto *success = new ECircleProgress(row);
success->setShowText(true);
success->setPercentage(100);
success->setStatus("success");
success->setStrokeLinecap("square");
row->addWidget(success);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(28);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *dashboard = new ECircleProgress(row);
dashboard->setPercentage(75);
dashboard->setShowText(true);
dashboard->setDashboard(true);
dashboard->setStrokeWidth(10);
dashboard->setStatus("warning");
dashboard->setFormat([points = QStringLiteral(" points")](qreal value) { return QString::number(value) + points; });
row->addWidget(dashboard);
auto *success = new ECircleProgress(row);
success->setShowText(true);
success->setPercentage(100);
success->setStatus("success");
success->setStrokeLinecap("square");
row->addWidget(success);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(26);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (int index = 0; index < 3; ++index)
            {
                auto *circle = new ECircleProgress(row);
                circle->setFixedSize(index == 2 ? 110 : 92, index == 2 ? 110 : 92);
                circle->setValue(index == 0 ? .35 : index == 1 ? .68 : .72);
                circle->setStyleType(index == 0 ? EStyle::Primary : index == 1 ? EStyle::Warning : EStyle::Success);
                if (index > 0)
                    circle->setStrokeWidth(10);
                if (index == 2)
                {
                    circle->setDashboard(true);
                    circle->setStartAngle(120);
                    circle->setClockwise(false);
                    circle->setShowBackground(true);
                }
                row->addWidget(circle);
            }
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(26);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int index = 0; index < 3; ++index)
{
    auto *circle = new ECircleProgress(row);
    circle->setFixedSize(index == 2 ? 110 : 92, index == 2 ? 110 : 92);
    circle->setValue(index == 0 ? .35 : index == 1 ? .68 : .72);
    circle->setStyleType(index == 0 ? EStyle::Primary : index == 1 ? EStyle::Warning : EStyle::Success);
    if (index > 0)
        circle->setStrokeWidth(10);
    if (index == 2)
    {
        circle->setDashboard(true);
        circle->setStartAngle(120);
        circle->setClockwise(false);
        circle->setShowBackground(true);
    }
    row->addWidget(circle);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(26);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int index = 0; index < 3; ++index)
{
    auto *circle = new ECircleProgress(row);
    circle->setFixedSize(index == 2 ? 110 : 92, index == 2 ? 110 : 92);
    circle->setValue(index == 0 ? .35 : index == 1 ? .68 : .72);
    circle->setStyleType(index == 0 ? EStyle::Primary : index == 1 ? EStyle::Warning : EStyle::Success);
    if (index > 0)
        circle->setStrokeWidth(10);
    if (index == 2)
    {
        circle->setDashboard(true);
        circle->setStartAngle(120);
        circle->setClockwise(false);
        circle->setShowBackground(true);
    }
    row->addWidget(circle);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (const auto &status : QStringList{"success", "warning", "exception"})
            {
                auto *circle = new ECircleProgress(row);
                circle->setFixedSize(100, 100);
                circle->setValue(65);
                circle->setStatus(status);
                row->addWidget(circle);
            }
            cases.append({tr("ProgressStatus"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto &status : QStringList{"success", "warning", "exception"})
{
    auto *circle = new ECircleProgress(row);
    circle->setFixedSize(100, 100);
    circle->setValue(65);
    circle->setStatus(status);
    row->addWidget(circle);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto &status : QStringList{"success", "warning", "exception"})
{
    auto *circle = new ECircleProgress(row);
    circle->setFixedSize(100, 100);
    circle->setValue(65);
    circle->setStatus(status);
    row->addWidget(circle);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *circle = new ECircleProgress(preview);
            circle->setFixedSize(100, 100);
            circle->setValue(65);
            circle->setStrokeWidth(8);
            circle->setColor(QColor("#67c23a"));
            circle->setFormat([](qreal value) { return QString::number(qRound(value)) + " / 100"; });
            preview->addWidget(circle);
            cases.append({tr("ProgressFormatting"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *circle = new ECircleProgress(preview);
circle->setFixedSize(100, 100);
circle->setValue(65);
circle->setStrokeWidth(8);
circle->setColor(QColor("#67c23a"));
circle->setFormat([](qreal value) { return QString::number(qRound(value)) + " / 100"; });
preview->addWidget(circle);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *circle = new ECircleProgress(preview);
circle->setFixedSize(100, 100);
circle->setValue(65);
circle->setStrokeWidth(8);
circle->setColor(QColor("#67c23a"));
circle->setFormat([](qreal value) { return QString::number(qRound(value)) + " / 100"; });
preview->addWidget(circle);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *circle = new ECircleProgress(preview);
            circle->setFixedSize(100, 100);
            circle->setValue(65);
            circle->setShowText(false);
            circle->setIndeterminate(true);
            preview->addWidget(circle);
            cases.append({tr("IndeterminateProgress"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *circle = new ECircleProgress(preview);
circle->setFixedSize(100, 100);
circle->setValue(65);
circle->setShowText(false);
circle->setIndeterminate(true);
preview->addWidget(circle);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *circle = new ECircleProgress(preview);
circle->setFixedSize(100, 100);
circle->setValue(65);
circle->setShowText(false);
circle->setIndeterminate(true);
preview->addWidget(circle);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EMeterGroup")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *meter = new EMeterGroup(preview);
            meter->setValues({QVariantMap{{"label", chinese ? QStringLiteral("应用") : QString("Apps")},
                                          {"value", 25},
                                          {"color", "#409eff"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("媒体") : QString("Media")},
                                          {"value", 35},
                                          {"color", "#67c23a"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("文档") : QString("Documents")},
                                          {"value", 15},
                                          {"color", "#e6a23c"}}});
            preview->addWidget(meter);
            cases.append({tr("PrimeMeterGroupCase1"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->"
                              "setAlignment(Qt::AlignTop);\nauto *meter=new "
                              "EMeterGroup(preview);meter->setValues({QVariantMap{{\"label\",chinese?QStringLiteral("
                              "\"应用\"):QString(\"Apps\")},{\"value\",25},{\"color\",\"#409eff\"}},QVariantMap{{"
                              "\"label\",chinese?QStringLiteral(\"媒体\"):QString(\"Media\")},{\"value\",35},{"
                              "\"color\",\"#67c23a\"}},QVariantMap{{\"label\",chinese?QStringLiteral(\"文档\"):QString("
                              "\"Documents\")},{\"value\",15},{\"color\",\"#e6a23c\"}}});preview->addWidget(meter);\n")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *meter = new EMeterGroup(preview);
            meter->setValues({QVariantMap{{"label", chinese ? QStringLiteral("应用") : QString("Apps")},
                                          {"value", 25},
                                          {"color", "#409eff"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("媒体") : QString("Media")},
                                          {"value", 35},
                                          {"color", "#67c23a"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("文档") : QString("Documents")},
                                          {"value", 15},
                                          {"color", "#e6a23c"}}});
            preview->addWidget(meter);
            meter->setMaximum(150);
            cases.append(
                {tr("PrimeMeterGroupCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nauto *meter=new "
                     "EMeterGroup(preview);meter->setValues({QVariantMap{{\"label\",chinese?QStringLiteral(\"应用\"):"
                     "QString(\"Apps\")},{\"value\",25},{\"color\",\"#409eff\"}},QVariantMap{{\"label\",chinese?"
                     "QStringLiteral(\"媒体\"):QString(\"Media\")},{\"value\",35},{\"color\",\"#67c23a\"}},QVariantMap{"
                     "{\"label\",chinese?QStringLiteral(\"文档\"):QString(\"Documents\")},{\"value\",15},{\"color\",\"#"
                     "e6a23c\"}}});preview->addWidget(meter);\nmeter->setMaximum(150);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *meter = new EMeterGroup(preview);
            meter->setValues({QVariantMap{{"label", chinese ? QStringLiteral("应用") : QString("Apps")},
                                          {"value", 25},
                                          {"color", "#409eff"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("媒体") : QString("Media")},
                                          {"value", 35},
                                          {"color", "#67c23a"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("文档") : QString("Documents")},
                                          {"value", 15},
                                          {"color", "#e6a23c"}}});
            preview->addWidget(meter);
            meter->setVertical(true);
            cases.append(
                {tr("PrimeMeterGroupCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nauto *meter=new "
                     "EMeterGroup(preview);meter->setValues({QVariantMap{{\"label\",chinese?QStringLiteral(\"应用\"):"
                     "QString(\"Apps\")},{\"value\",25},{\"color\",\"#409eff\"}},QVariantMap{{\"label\",chinese?"
                     "QStringLiteral(\"媒体\"):QString(\"Media\")},{\"value\",35},{\"color\",\"#67c23a\"}},QVariantMap{"
                     "{\"label\",chinese?QStringLiteral(\"文档\"):QString(\"Documents\")},{\"value\",15},{\"color\",\"#"
                     "e6a23c\"}}});preview->addWidget(meter);\nmeter->setVertical(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *meter = new EMeterGroup(preview);
            meter->setValues({QVariantMap{{"label", chinese ? QStringLiteral("应用") : QString("Apps")},
                                          {"value", 25},
                                          {"color", "#409eff"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("媒体") : QString("Media")},
                                          {"value", 35},
                                          {"color", "#67c23a"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("文档") : QString("Documents")},
                                          {"value", 15},
                                          {"color", "#e6a23c"}}});
            preview->addWidget(meter);
            meter->setLabelsOnTop(true);
            cases.append(
                {tr("PrimeMeterGroupCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nauto *meter=new "
                     "EMeterGroup(preview);meter->setValues({QVariantMap{{\"label\",chinese?QStringLiteral(\"应用\"):"
                     "QString(\"Apps\")},{\"value\",25},{\"color\",\"#409eff\"}},QVariantMap{{\"label\",chinese?"
                     "QStringLiteral(\"媒体\"):QString(\"Media\")},{\"value\",35},{\"color\",\"#67c23a\"}},QVariantMap{"
                     "{\"label\",chinese?QStringLiteral(\"文档\"):QString(\"Documents\")},{\"value\",15},{\"color\",\"#"
                     "e6a23c\"}}});preview->addWidget(meter);\nmeter->setLabelsOnTop(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *meter = new EMeterGroup(preview);
            meter->setValues({QVariantMap{{"label", chinese ? QStringLiteral("应用") : QString("Apps")},
                                          {"value", 25},
                                          {"color", "#409eff"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("媒体") : QString("Media")},
                                          {"value", 35},
                                          {"color", "#67c23a"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("文档") : QString("Documents")},
                                          {"value", 15},
                                          {"color", "#e6a23c"}}});
            preview->addWidget(meter);
            meter->setCircular(true);
            cases.append(
                {tr("PrimeMeterGroupCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nauto *meter=new "
                     "EMeterGroup(preview);meter->setValues({QVariantMap{{\"label\",chinese?QStringLiteral(\"应用\"):"
                     "QString(\"Apps\")},{\"value\",25},{\"color\",\"#409eff\"}},QVariantMap{{\"label\",chinese?"
                     "QStringLiteral(\"媒体\"):QString(\"Media\")},{\"value\",35},{\"color\",\"#67c23a\"}},QVariantMap{"
                     "{\"label\",chinese?QStringLiteral(\"文档\"):QString(\"Documents\")},{\"value\",15},{\"color\",\"#"
                     "e6a23c\"}}});preview->addWidget(meter);\nmeter->setCircular(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *meter = new EMeterGroup(preview);
            meter->setValues({QVariantMap{{"label", chinese ? QStringLiteral("应用") : QString("Apps")},
                                          {"value", 25},
                                          {"color", "#409eff"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("媒体") : QString("Media")},
                                          {"value", 35},
                                          {"color", "#67c23a"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("文档") : QString("Documents")},
                                          {"value", 15},
                                          {"color", "#e6a23c"}}});
            preview->addWidget(meter);
            meter->setCircular(true);
            meter->setDiameter(200);
            meter->setBarSize(20);
            cases.append({tr("PrimeMeterGroupCase6"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->"
                              "setAlignment(Qt::AlignTop);\nauto *meter=new "
                              "EMeterGroup(preview);meter->setValues({QVariantMap{{\"label\",chinese?QStringLiteral("
                              "\"应用\"):QString(\"Apps\")},{\"value\",25},{\"color\",\"#409eff\"}},QVariantMap{{"
                              "\"label\",chinese?QStringLiteral(\"媒体\"):QString(\"Media\")},{\"value\",35},{"
                              "\"color\",\"#67c23a\"}},QVariantMap{{\"label\",chinese?QStringLiteral(\"文档\"):QString("
                              "\"Documents\")},{\"value\",15},{\"color\",\"#e6a23c\"}}});preview->addWidget(meter);"
                              "\nmeter->setCircular(true);meter->setDiameter(200);meter->setBarSize(20);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *meter = new EMeterGroup(preview);
            meter->setValues({QVariantMap{{"label", chinese ? QStringLiteral("应用") : QString("Apps")},
                                          {"value", 25},
                                          {"color", "#409eff"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("媒体") : QString("Media")},
                                          {"value", 35},
                                          {"color", "#67c23a"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("文档") : QString("Documents")},
                                          {"value", 15},
                                          {"color", "#e6a23c"}}});
            preview->addWidget(meter);
            meter->setMaximum(50);
            cases.append(
                {tr("PrimeMeterGroupCase7"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nauto *meter=new "
                     "EMeterGroup(preview);meter->setValues({QVariantMap{{\"label\",chinese?QStringLiteral(\"应用\"):"
                     "QString(\"Apps\")},{\"value\",25},{\"color\",\"#409eff\"}},QVariantMap{{\"label\",chinese?"
                     "QStringLiteral(\"媒体\"):QString(\"Media\")},{\"value\",35},{\"color\",\"#67c23a\"}},QVariantMap{"
                     "{\"label\",chinese?QStringLiteral(\"文档\"):QString(\"Documents\")},{\"value\",15},{\"color\",\"#"
                     "e6a23c\"}}});preview->addWidget(meter);\nmeter->setMaximum(50);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)
                                       : QLocale(QLocale::English, QLocale::UnitedStates));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *meter = new EMeterGroup(preview);
            meter->setValues({QVariantMap{{"label", chinese ? QStringLiteral("应用") : QString("Apps")},
                                          {"value", 25},
                                          {"color", "#409eff"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("媒体") : QString("Media")},
                                          {"value", 35},
                                          {"color", "#67c23a"}},
                              QVariantMap{{"label", chinese ? QStringLiteral("文档") : QString("Documents")},
                                          {"value", 15},
                                          {"color", "#e6a23c"}}});
            preview->addWidget(meter);
            auto *slider = new ESlider(preview);
            slider->setRange(1, 150);
            slider->setValue(100);
            QObject::connect(
                slider, &ESlider::valueChanged, meter, [meter](int maximum) { meter->setMaximum(maximum); });
            preview->addWidget(slider);
            cases.append(
                {tr("PrimeMeterGroupCase8"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese ? "
                     "QLocale(QLocale::Chinese,QLocale::China) : "
                     "QLocale(QLocale::English,QLocale::UnitedStates));\npreview->contentLayout()->setAlignment(Qt::"
                     "AlignTop);\nauto *meter=new "
                     "EMeterGroup(preview);meter->setValues({QVariantMap{{\"label\",chinese?QStringLiteral(\"应用\"):"
                     "QString(\"Apps\")},{\"value\",25},{\"color\",\"#409eff\"}},QVariantMap{{\"label\",chinese?"
                     "QStringLiteral(\"媒体\"):QString(\"Media\")},{\"value\",35},{\"color\",\"#67c23a\"}},QVariantMap{"
                     "{\"label\",chinese?QStringLiteral(\"文档\"):QString(\"Documents\")},{\"value\",15},{\"color\",\"#"
                     "e6a23c\"}}});preview->addWidget(meter);\nauto *slider=new "
                     "ESlider(preview);slider->setRange(1,150);slider->setValue(100);QObject::connect(slider,&ESlider::"
                     "valueChanged,meter,[meter](int "
                     "maximum){meter->setMaximum(maximum);});preview->addWidget(slider);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EAvatar")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *icon = new EAvatar(row);
            icon->setAvatarSize(56);
            icon->setIconSource(int(EIcons::IconType::PERSON));
            row->addWidget(icon);
            auto *image = new EAvatar(row);
            image->setAvatarSize(56);
            image->setShape("square");
            image->setFillMode(EAvatar::PreserveAspectFit);
            image->setSource(":/example/images/gallery/avatar-01.jpg");
            row->addWidget(image);
            auto *fallback = new EAvatar(row);
            fallback->setAvatarSize(56);
            auto *text = new EText(tr("Design"), fallback);
            text->setColor(Qt::white);
            text->setAlignment(Qt::AlignCenter);
            fallback->setFallbackWidget(text);
            row->addWidget(fallback);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *icon = new EAvatar(row);
icon->setAvatarSize(56);
icon->setIconSource(int(EIcons::IconType::PERSON));
row->addWidget(icon);
auto *image = new EAvatar(row);
image->setAvatarSize(56);
image->setShape("square");
image->setFillMode(EAvatar::PreserveAspectFit);
image->setSource(":/example/images/gallery/avatar-01.jpg");
row->addWidget(image);
auto *fallback = new EAvatar(row);
fallback->setAvatarSize(56);
auto *text = new EText(QStringLiteral("设计"), fallback);
text->setColor(Qt::white);
text->setAlignment(Qt::AlignCenter);
fallback->setFallbackWidget(text);
row->addWidget(fallback);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *icon = new EAvatar(row);
icon->setAvatarSize(56);
icon->setIconSource(int(EIcons::IconType::PERSON));
row->addWidget(icon);
auto *image = new EAvatar(row);
image->setAvatarSize(56);
image->setShape("square");
image->setFillMode(EAvatar::PreserveAspectFit);
image->setSource(":/example/images/gallery/avatar-01.jpg");
row->addWidget(image);
auto *fallback = new EAvatar(row);
fallback->setAvatarSize(56);
auto *text = new EText(QStringLiteral("Design"), fallback);
text->setColor(Qt::white);
text->setAlignment(Qt::AlignCenter);
fallback->setFallbackWidget(text);
row->addWidget(fallback);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (int i = 0; i < 3; ++i)
            {
                auto *avatar = new EAvatar(row);
                avatar->setAvatarSize(i == 0 ? 48 : i == 1 ? 40 : 32);
                avatar->setText(i == 0 ? tr("Eu") : i == 1 ? tr("Z") : tr("L"));
                if (i == 1)
                    avatar->setShape("square");
                if (i == 2)
                    avatar->setBackgroundColor(QColor("#67c23a"));
                row->addWidget(avatar);
            }
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 3; ++i)
{
    auto *avatar = new EAvatar(row);
    avatar->setAvatarSize(i == 0 ? 48 : i == 1 ? 40 : 32);
    avatar->setText(i == 0 ? QStringLiteral("EU") : i == 1 ? QStringLiteral("张") : QStringLiteral("林"));
    if (i == 1)
        avatar->setShape("square");
    if (i == 2)
        avatar->setBackgroundColor(QColor("#67c23a"));
    row->addWidget(avatar);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 3; ++i)
{
    auto *avatar = new EAvatar(row);
    avatar->setAvatarSize(i == 0 ? 48 : i == 1 ? 40 : 32);
    avatar->setText(i == 0 ? QStringLiteral("EU") : i == 1 ? QStringLiteral("Z") : QStringLiteral("L"));
    if (i == 1)
        avatar->setShape("square");
    if (i == 2)
        avatar->setBackgroundColor(QColor("#67c23a"));
    row->addWidget(avatar);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (const int size : {32, 48, 64})
            {
                auto *avatar = new EAvatar(row);
                avatar->setAvatarSize(size);
                avatar->setText("UI");
                avatar->setBackgroundColor(QColor("#409eff"));
                row->addWidget(avatar);
            }
            cases.append({tr("AvatarSizes"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const int size : {32, 48, 64})
{
    auto *avatar = new EAvatar(row);
    avatar->setAvatarSize(size);
    avatar->setText("UI");
    avatar->setBackgroundColor(QColor("#409eff"));
    row->addWidget(avatar);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const int size : {32, 48, 64})
{
    auto *avatar = new EAvatar(row);
    avatar->setAvatarSize(size);
    avatar->setText("UI");
    avatar->setBackgroundColor(QColor("#409eff"));
    row->addWidget(avatar);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (int i = 0; i < 3; ++i)
            {
                auto *avatar = new EAvatar(row);
                avatar->setAvatarSize(56);
                if (i == 0)
                {
                    avatar->setText("Qt");
                    avatar->setShape("square");
                }
                if (i == 1)
                    avatar->setIconSource(int(EIcons::IconType::HOUSE));
                if (i == 2)
                    avatar->setSource(":/example/images/gallery/avatar-01.jpg");
                row->addWidget(avatar);
            }
            cases.append({tr("AvatarContent"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 3; ++i)
{
    auto *avatar = new EAvatar(row);
    avatar->setAvatarSize(56);
    if (i == 0)
    {
        avatar->setText("Qt");
        avatar->setShape("square");
    }
    if (i == 1)
        avatar->setIconSource(int(EIcons::IconType::HOUSE));
    if (i == 2)
        avatar->setSource(":/example/images/gallery/avatar-01.jpg");
    row->addWidget(avatar);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 3; ++i)
{
    auto *avatar = new EAvatar(row);
    avatar->setAvatarSize(56);
    if (i == 0)
    {
        avatar->setText("Qt");
        avatar->setShape("square");
    }
    if (i == 1)
        avatar->setIconSource(int(EIcons::IconType::HOUSE));
    if (i == 2)
        avatar->setSource(":/example/images/gallery/avatar-01.jpg");
    row->addWidget(avatar);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *avatar = new EAvatar(preview);
            avatar->setAvatarSize(64);
            avatar->setAlt("UI");
            avatar->setText("UI");
            preview->addWidget(avatar);
            cases.append({tr("AvatarFallback"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *avatar = new EAvatar(preview);
avatar->setAvatarSize(64);
avatar->setAlt("UI");
avatar->setText("UI");
preview->addWidget(avatar);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *avatar = new EAvatar(preview);
avatar->setAvatarSize(64);
avatar->setAlt("UI");
avatar->setText("UI");
preview->addWidget(avatar);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EAvatarGroup")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new EAvatarGroup(preview);
            group->setAvatarSize(44);
            group->setOverlap(10);
            group->setCollapseAvatars(true);
            group->setMaxCollapseAvatars(3);
            group->setCollapseAvatarsTooltip(true);
            for (int index = 0; index < 6; ++index)
            {
                auto *avatar = new EAvatar(group);
                avatar->setText(QString(QChar('A' + index)));
                avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
                group->addWidget(avatar);
            }
            preview->addWidget(group);
            cases.append({tr("AvatarGroupsCollapseAndHoverPreviews"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new EAvatarGroup(preview);
group->setAvatarSize(44);
group->setOverlap(10);
group->setCollapseAvatars(true);
group->setMaxCollapseAvatars(3);
group->setCollapseAvatarsTooltip(true);
for (int index = 0; index < 6; ++index)
{
    auto *avatar = new EAvatar(group);
    avatar->setText(QString(QChar('A' + index)));
    avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
    group->addWidget(avatar);
}
preview->addWidget(group);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new EAvatarGroup(preview);
group->setAvatarSize(44);
group->setOverlap(10);
group->setCollapseAvatars(true);
group->setMaxCollapseAvatars(3);
group->setCollapseAvatarsTooltip(true);
for (int index = 0; index < 6; ++index)
{
    auto *avatar = new EAvatar(group);
    avatar->setText(QString(QChar('A' + index)));
    avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
    group->addWidget(avatar);
}
preview->addWidget(group);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new EAvatarGroup(preview);
            group->setAvatarSize(48);
            group->setOverlap(14);
            group->setCollapseAvatars(true);
            group->setMaxCollapseAvatars(3);
            for (int index = 0; index < 5; ++index)
            {
                auto *avatar = new EAvatar(group);
                avatar->setText(QString(QChar('A' + index)));
                avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
                group->addWidget(avatar);
            }
            preview->addWidget(group);
            cases.append({tr("CollapsedAvatars"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new EAvatarGroup(preview);
group->setAvatarSize(48);
group->setOverlap(14);
group->setCollapseAvatars(true);
group->setMaxCollapseAvatars(3);
for (int index = 0; index < 5; ++index)
{
    auto *avatar = new EAvatar(group);
    avatar->setText(QString(QChar('A' + index)));
    avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
    group->addWidget(avatar);
}
preview->addWidget(group);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new EAvatarGroup(preview);
group->setAvatarSize(48);
group->setOverlap(14);
group->setCollapseAvatars(true);
group->setMaxCollapseAvatars(3);
for (int index = 0; index < 5; ++index)
{
    auto *avatar = new EAvatar(group);
    avatar->setText(QString(QChar('A' + index)));
    avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
    group->addWidget(avatar);
}
preview->addWidget(group);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new EAvatarGroup(preview);
            group->setAvatarSize(40);
            group->setOverlap(8);
            group->setShape("square");
            for (int index = 0; index < 3; ++index)
            {
                auto *avatar = new EAvatar(group);
                avatar->setText(QStringList{"Qt", "UI", "C++"}[index]);
                avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
                group->addWidget(avatar);
            }
            preview->addWidget(group);
            cases.append({tr("SquareAvatars"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new EAvatarGroup(preview);
group->setAvatarSize(40);
group->setOverlap(8);
group->setShape("square");
for (int index = 0; index < 3; ++index)
{
    auto *avatar = new EAvatar(group);
    avatar->setText(QStringList{"Qt", "UI", "C++"}[index]);
    avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
    group->addWidget(avatar);
}
preview->addWidget(group);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new EAvatarGroup(preview);
group->setAvatarSize(40);
group->setOverlap(8);
group->setShape("square");
for (int index = 0; index < 3; ++index)
{
    auto *avatar = new EAvatar(group);
    avatar->setText(QStringList{"Qt", "UI", "C++"}[index]);
    avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
    group->addWidget(avatar);
}
preview->addWidget(group);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new EAvatarGroup(preview);
            group->setAvatarSize(28);
            group->setOverlap(6);
            for (int index = 0; index < 4; ++index)
            {
                auto *avatar = new EAvatar(group);
                avatar->setText(QString(QChar('A' + index)));
                avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
                group->addWidget(avatar);
            }
            preview->addWidget(group);
            cases.append({tr("CompactTeam"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new EAvatarGroup(preview);
group->setAvatarSize(28);
group->setOverlap(6);
for (int index = 0; index < 4; ++index)
{
    auto *avatar = new EAvatar(group);
    avatar->setText(QString(QChar('A' + index)));
    avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
    group->addWidget(avatar);
}
preview->addWidget(group);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new EAvatarGroup(preview);
group->setAvatarSize(28);
group->setOverlap(6);
for (int index = 0; index < 4; ++index)
{
    auto *avatar = new EAvatar(group);
    avatar->setText(QString(QChar('A' + index)));
    avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
    group->addWidget(avatar);
}
preview->addWidget(group);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *group = new EAvatarGroup(preview);
            group->setAvatarSize(40);
            group->setOverlap(8);
            group->setCollapseAvatars(true);
            group->setMaxCollapseAvatars(2);
            group->setCollapseAvatarsTooltip(true);
            for (int index = 0; index < 4; ++index)
            {
                auto *avatar = new EAvatar(group);
                avatar->setText(QString(QChar('A' + index)));
                avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
                group->addWidget(avatar);
            }
            preview->addWidget(group);
            cases.append({tr("CollapsedAvatarPreview"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new EAvatarGroup(preview);
group->setAvatarSize(40);
group->setOverlap(8);
group->setCollapseAvatars(true);
group->setMaxCollapseAvatars(2);
group->setCollapseAvatarsTooltip(true);
for (int index = 0; index < 4; ++index)
{
    auto *avatar = new EAvatar(group);
    avatar->setText(QString(QChar('A' + index)));
    avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
    group->addWidget(avatar);
}
preview->addWidget(group);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *group = new EAvatarGroup(preview);
group->setAvatarSize(40);
group->setOverlap(8);
group->setCollapseAvatars(true);
group->setMaxCollapseAvatars(2);
group->setCollapseAvatarsTooltip(true);
for (int index = 0; index < 4; ++index)
{
    auto *avatar = new EAvatar(group);
    avatar->setText(QString(QChar('A' + index)));
    avatar->setSource(QString(":/example/images/gallery/avatar-%1.jpg").arg(index + 1, 2, 10, QChar('0')));
    group->addWidget(avatar);
}
preview->addWidget(group);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "ETag")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(12);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *toggle = new ETag(row);
            toggle->setText(tr("Toggle"));
            toggle->setCheckable(true);
            row->addWidget(toggle);
            auto *important = new ETag(row);
            important->setText(tr("Important"));
            important->setHit(true);
            important->setColor(QColor("#FFF0DE"));
            important->setStyleType(EStyle::Warning);
            row->addWidget(important);
            auto *closable = new ETag(row);
            closable->setText(tr("Closeable"));
            closable->setClosable(true);
            QObject::connect(closable, &ETag::closed, closable, &QWidget::hide);
            row->addWidget(closable);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *toggle = new ETag(row);
toggle->setText(QStringLiteral("可切换"));
toggle->setCheckable(true);
row->addWidget(toggle);
auto *important = new ETag(row);
important->setText(QStringLiteral("重点"));
important->setHit(true);
important->setColor(QColor("#FFF0DE"));
important->setStyleType(EStyle::Warning);
row->addWidget(important);
auto *closable = new ETag(row);
closable->setText(QStringLiteral("可关闭"));
closable->setClosable(true);
QObject::connect(closable, &ETag::closed, closable, &QWidget::hide);
row->addWidget(closable);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *toggle = new ETag(row);
toggle->setText(QStringLiteral("Toggle"));
toggle->setCheckable(true);
row->addWidget(toggle);
auto *important = new ETag(row);
important->setText(QStringLiteral("Important"));
important->setHit(true);
important->setColor(QColor("#FFF0DE"));
important->setStyleType(EStyle::Warning);
row->addWidget(important);
auto *closable = new ETag(row);
closable->setText(QStringLiteral("Closeable"));
closable->setClosable(true);
QObject::connect(closable, &ETag::closed, closable, &QWidget::hide);
row->addWidget(closable);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(12);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (int i = 0; i < 6; ++i)
            {
                auto *tag = new ETag(row);
                tag->setText(i == 0   ? tr("DefaultTag")
                             : i == 1 ? tr("Success2")
                             : i == 2 ? tr("Warning2")
                             : i == 3 ? tr("Danger2")
                             : i == 4 ? tr("Disabled2")
                                      : tr("Closable"));
                tag->setStyleType(i == 1   ? EStyle::Success
                                  : i == 2 ? EStyle::Warning
                                  : i == 3 ? EStyle::Danger
                                           : EStyle::Primary);
                if (i == 2)
                    tag->setEffect(tr("Dark2"));
                if (i == 3)
                    tag->setEffect(tr("Plain2"));
                tag->setEnabled(i != 4);
                tag->setClosable(i == 5);
                QObject::connect(tag, &ETag::closed, tag, &QWidget::hide);
                row->addWidget(tag);
            }
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 6; ++i)
{
    auto *tag = new ETag(row);
    tag->setText(i == 0 ? QStringLiteral("默认标签") : i == 1 ? QStringLiteral("成功") : i == 2 ? QStringLiteral("警告") : i == 3 ? QStringLiteral("危险") : i == 4 ? QStringLiteral("禁用") : QStringLiteral("可关闭"));
    tag->setStyleType(i == 1 ? EStyle::Success : i == 2 ? EStyle::Warning : i == 3 ? EStyle::Danger : EStyle::Primary);
    if (i == 2)
        tag->setEffect(QStringLiteral("dark"));
    if (i == 3)
        tag->setEffect(QStringLiteral("plain"));
    tag->setEnabled(i != 4);
    tag->setClosable(i == 5);
    QObject::connect(tag, &ETag::closed, tag, &QWidget::hide);
    row->addWidget(tag);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 6; ++i)
{
    auto *tag = new ETag(row);
    tag->setText(i == 0 ? QStringLiteral("Default tag") : i == 1 ? QStringLiteral("Success") : i == 2 ? QStringLiteral("Warning") : i == 3 ? QStringLiteral("Danger") : i == 4 ? QStringLiteral("Disabled") : QStringLiteral("Closable"));
    tag->setStyleType(i == 1 ? EStyle::Success : i == 2 ? EStyle::Warning : i == 3 ? EStyle::Danger : EStyle::Primary);
    if (i == 2)
        tag->setEffect(QStringLiteral("dark"));
    if (i == 3)
        tag->setEffect(QStringLiteral("plain"));
    tag->setEnabled(i != 4);
    tag->setClosable(i == 5);
    QObject::connect(tag, &ETag::closed, tag, &QWidget::hide);
    row->addWidget(tag);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (const auto style : {EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger})
            {
                auto *tag = new ETag(row);
                tag->setText(tr("Status"));
                tag->setStyleType(style);
                row->addWidget(tag);
            }
            cases.append({tr("SemanticFeedback"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto style : {EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger})
{
    auto *tag = new ETag(row);
    tag->setText(QStringLiteral("状态"));
    tag->setStyleType(style);
    row->addWidget(tag);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto style : {EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Danger})
{
    auto *tag = new ETag(row);
    tag->setText(QStringLiteral("Status"));
    tag->setStyleType(style);
    row->addWidget(tag);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (const auto &effect : {QString("light"), QString("dark"), QString("plain")})
            {
                auto *tag = new ETag(row);
                tag->setText(tr("Status"));
                tag->setEffect(effect);
                row->addWidget(tag);
            }
            cases.append({tr("Effects"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto &effect : {QString("light"), QString("dark"), QString("plain")})
{
    auto *tag = new ETag(row);
    tag->setText(QStringLiteral("状态"));
    tag->setEffect(effect);
    row->addWidget(tag);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto &effect : {QString("light"), QString("dark"), QString("plain")})
{
    auto *tag = new ETag(row);
    tag->setText(QStringLiteral("Status"));
    tag->setEffect(effect);
    row->addWidget(tag);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (int i = 0; i < 3; ++i)
            {
                auto *tag = new ETag(row);
                tag->setText(i == 0 ? tr("Closable") : i == 1 ? tr("Selectable") : tr("Round"));
                tag->setClosable(i == 0);
                tag->setCheckable(i == 1);
                tag->setRound(i == 2);
                QObject::connect(tag, &ETag::closed, tag, &QWidget::hide);
                row->addWidget(tag);
            }
            cases.append({tr("InteractiveTags"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 3; ++i)
{
    auto *tag = new ETag(row);
    tag->setText(i == 0 ? QStringLiteral("可关闭") : i == 1 ? QStringLiteral("可选择") : QStringLiteral("圆角"));
    tag->setClosable(i == 0);
    tag->setCheckable(i == 1);
    tag->setRound(i == 2);
    QObject::connect(tag, &ETag::closed, tag, &QWidget::hide);
    row->addWidget(tag);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int i = 0; i < 3; ++i)
{
    auto *tag = new ETag(row);
    tag->setText(i == 0 ? QStringLiteral("Closable") : i == 1 ? QStringLiteral("Selectable") : QStringLiteral("Round"));
    tag->setClosable(i == 0);
    tag->setCheckable(i == 1);
    tag->setRound(i == 2);
    QObject::connect(tag, &ETag::closed, tag, &QWidget::hide);
    row->addWidget(tag);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *tag = new ETag(preview);
            tag->setText("EUI");
            tag->setIconSource(int(EIcons::IconType::HOUSE));
            preview->addWidget(tag);
            cases.append({tr("PrimeTagCase1"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tag = new ETag(preview);
tag->setText("EUI");
tag->setIconSource(int(EIcons::IconType::HOUSE));
preview->addWidget(tag);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tag = new ETag(preview);
tag->setText("EUI");
tag->setIconSource(int(EIcons::IconType::HOUSE));
preview->addWidget(tag);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *tag = new ETag(preview);
            tag->setText("EUI");
            tag->setAvatarSource(":/example/images/gallery/avatar-02.jpg");
            preview->addWidget(tag);
            cases.append({tr("PrimeTagCase2"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tag = new ETag(preview);
tag->setText("EUI");
tag->setAvatarSource(":/example/images/gallery/avatar-02.jpg");
preview->addWidget(tag);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *tag = new ETag(preview);
tag->setText("EUI");
tag->setAvatarSource(":/example/images/gallery/avatar-02.jpg");
preview->addWidget(tag);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EChip")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(12);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *chip = new EChip(row);
            chip->setText("EUI");
            row->addWidget(chip);
            cases.append({tr("PrimeChipCase1"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *chip = new EChip(row);
chip->setText("EUI");
row->addWidget(chip);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *chip = new EChip(row);
chip->setText("EUI");
row->addWidget(chip);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(12);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *chip = new EChip(row);
            chip->setText("EUI");
            chip->setIconSource(int(EIcons::IconType::HOUSE));
            row->addWidget(chip);
            cases.append({tr("PrimeChipCase2"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *chip = new EChip(row);
chip->setText("EUI");
chip->setIconSource(int(EIcons::IconType::HOUSE));
row->addWidget(chip);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *chip = new EChip(row);
chip->setText("EUI");
chip->setIconSource(int(EIcons::IconType::HOUSE));
row->addWidget(chip);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(12);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *chip = new EChip(row);
            chip->setText("EUI");
            chip->setAvatarSource(":/example/images/gallery/avatar-01.jpg");
            row->addWidget(chip);
            cases.append({tr("PrimeChipCase3"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *chip = new EChip(row);
chip->setText("EUI");
chip->setAvatarSource(":/example/images/gallery/avatar-01.jpg");
row->addWidget(chip);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *chip = new EChip(row);
chip->setText("EUI");
chip->setAvatarSource(":/example/images/gallery/avatar-01.jpg");
row->addWidget(chip);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(12);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *chip = new EChip(row);
            chip->setText("EUI");
            chip->setClosable(true);
            QObject::connect(chip, &EChip::closed, chip, &QWidget::hide);
            row->addWidget(chip);
            cases.append({tr("PrimeChipCase4"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *chip = new EChip(row);
chip->setText("EUI");
chip->setClosable(true);
QObject::connect(chip, &EChip::closed, chip, &QWidget::hide);
row->addWidget(chip);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *chip = new EChip(row);
chip->setText("EUI");
chip->setClosable(true);
QObject::connect(chip, &EChip::closed, chip, &QWidget::hide);
row->addWidget(chip);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(12);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *chip = new EChip(row);
            chip->setText("EUI");
            chip->setSize(ESize::Large);
            chip->setStyleType(EStyle::Success);
            row->addWidget(chip);
            cases.append({tr("PrimeChipCase5"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *chip = new EChip(row);
chip->setText("EUI");
chip->setSize(ESize::Large);
chip->setStyleType(EStyle::Success);
row->addWidget(chip);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(12);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *chip = new EChip(row);
chip->setText("EUI");
chip->setSize(ESize::Large);
chip->setStyleType(EStyle::Success);
row->addWidget(chip);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "ECard")
    {
        QList<ExampleCase> cases;
        const char *titles[]{
            "BasicUsage", "HeaderAndFooter", "CardShadows", "CustomCardHeader", "HoverShadowsHeaderAndFooterDelegates"};
        for (int group = 0; group < 5; ++group)
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            QString code = "#include <EUI.h>\n\nauto *preview = new EUI::EContainer(parent);\n"
                           "preview->contentLayout()->setContentsMargins(0, 0, 0, 0);\n"
                           "preview->contentLayout()->setAlignment(Qt::AlignTop);\n";
            if (group == 2)
            {
                auto *row = new ESpace(preview);
                row->setSize(16);
                row->setAlignment(Qt::AlignTop);
                preview->addWidget(row);
                code += "auto *row = new "
                        "EUI::ESpace(preview);\nrow->setSize(16);\nrow->setAlignment(Qt::AlignTop);\npreview->"
                        "addWidget(row);\n";
                for (const auto &shadow : QStringList{"always", "hover", "never"})
                {
                    auto *card = new ECard(row);
                    card->setHeader(tr("Project"));
                    card->setFixedWidth(220);
                    card->setShadow(shadow);
                    row->addWidget(card);
                }
                code += "for (const auto &shadow : QStringList{\"always\", \"hover\", \"never\"})\n{\n"
                        "    auto *card = new EUI::ECard(row);\n    card->setFixedWidth(220);\n"
                        "    card->setShadow(shadow);\n    card->setHeader(QStringLiteral(\"" +
                        tr("Project") + "\"));\n    row->addWidget(card);\n}\n";
            }
            else
            {
                auto *card = new ECard(preview);
                preview->addWidget(card);
                code += "auto *card = new EUI::ECard(preview);\npreview->addWidget(card);\n";
                if (group > 0)
                {
                    card->setMaximumWidth(480);
                    code += "card->setMaximumWidth(480);\n";
                }
                if (group == 0 || group == 1)
                {
                    const auto header = tr(group == 0 ? "ProjectStatus" : "ProjectDetails");
                    card->setHeader(header);
                    card->setFooter(tr("UpdatedToday"));
                    code += "card->setHeader(QStringLiteral(\"" + header + "\"));\ncard->setFooter(QStringLiteral(\"" +
                            tr("UpdatedToday") + "\"));\n";
                }
                else
                {
                    auto *header = new ESpace(card);
                    header->setSize(12);
                    header->setAlignment(Qt::AlignTop);
                    auto *title = new EText(tr(group == 3 ? "TaskList" : "ProjectActivity"), header);
                    auto font   = title->font();
                    font.setBold(true);
                    title->setFont(font);
                    title->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
                    header->addWidget(title);
                    code += "auto *header = new "
                            "EUI::ESpace(card);\nheader->setSize(12);\nheader->setAlignment(Qt::AlignTop);\n"
                            "auto *title = new EUI::EText(QStringLiteral(\"" +
                            title->text() +
                            "\"), header);\n"
                            "auto font = title->font();\nfont.setBold(true);\ntitle->setFont(font);\n"
                            "title->setSizePolicy(QSizePolicy::Preferred, "
                            "QSizePolicy::Fixed);\nheader->addWidget(title);\n";
                    if (group == 3)
                    {
                        auto *add = new EButton(tr("Add"), header);
                        add->setSize(ESize::Small);
                        header->addWidget(add);
                        code += "auto *add = new EUI::EButton(QStringLiteral(\"" + tr("Add") +
                                "\"), header);\nadd->setSize(EUI::ESize::Small);\nheader->addWidget(add);\n";
                    }
                    else
                    {
                        auto *tag = new ETag(header);
                        tag->setText(tr("InProgress"));
                        tag->setStyleType(EStyle::Success);
                        header->addWidget(tag);
                        card->setShadow("hover");
                        card->setFooter(tr("Updated20261010"));
                        code += "auto *tag = new EUI::ETag(header);\ntag->setText(QStringLiteral(\"" + tag->text() +
                                "\"));\n"
                                "tag->setStyleType(EUI::EStyle::Success);\nheader->addWidget(tag);\ncard->setShadow("
                                "\"hover\");\n"
                                "card->setFooter(QStringLiteral(\"" +
                                tr("Updated20261010") + "\"));\n";
                    }
                    card->setHeaderWidget(header);
                    code += "card->setHeaderWidget(header);\n";
                }
                if (group == 0)
                {
                    auto *row = new ESpace(card);
                    row->setSize(16);
                    auto *tag = new ETag(row);
                    tag->setStyleType(EStyle::Success);
                    tag->setText(tr("Completed"));
                    row->addWidget(tag);
                    auto *text = new EText(tr("AllTasksAreComplete"), row);
                    text->setProperty("galleryRegular", true);
                    text->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
                    row->addWidget(text);
                    card->addWidget(row);
                    code += "auto *row = new EUI::ESpace(card);\nrow->setSize(16);\nauto *tag = new EUI::ETag(row);\n"
                            "tag->setStyleType(EUI::EStyle::Success);\ntag->setText(QStringLiteral(\"" +
                            tr("Completed") +
                            "\"));\nrow->addWidget(tag);\n"
                            "auto *text = new EUI::EText(QStringLiteral(\"" +
                            text->text() +
                            "\"), row);\n"
                            "text->setColor(EUI::ETheme::instance()->text());\ntext->setSizePolicy(QSizePolicy::"
                            "Preferred, QSizePolicy::Fixed);\n"
                            "row->addWidget(text);\ncard->addWidget(row);\n";
                }
                else
                {
                    const auto text = tr(group == 1   ? "CardsCanContainATitleBodyAndFooter"
                                         : group == 3 ? "TheHeaderCanContainFiltersActionsAndStatus"
                                                      : "CardsPreserveTheBodyContentAPIAndSupport");
                    auto *body      = new EText(text, card);
                    body->setWordWrap(true);
                    card->addWidget(body);
                    code += "auto *body = new EUI::EText(QStringLiteral(\"" + text +
                            "\"), card);\nbody->setWordWrap(true);\ncard->addWidget(body);\n";
                }
            }
            cases.append({tr(titles[group]), code, preview});
        }
        cases.prepend(cases.takeLast());
        return cases;
    }
    if (name == "EBadge")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(36);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *messages = new EBadge(row);
            messages->setValue(12);
            messages->setColor(QColor("#409eff"));
            messages->setOffset(QPointF(4, 2));
            messages->setContent(new EButton(tr("Messages"), messages));
            row->addWidget(messages);
            auto *notifications = new EBadge(row);
            notifications->setDot(true);
            notifications->setOffset(QPointF(-4, 4));
            notifications->setContent(new EButton(tr("Notifications"), notifications));
            row->addWidget(notifications);
            cases.append({tr("CustomColorsAndOffsets"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(36);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *messages = new EBadge(row);
messages->setValue(12);
messages->setColor(QColor("#409eff"));
messages->setOffset(QPointF(4, 2));
messages->setContent(new EButton(QStringLiteral("消息"), messages));
row->addWidget(messages);
auto *notifications = new EBadge(row);
notifications->setDot(true);
notifications->setOffset(QPointF(-4, 4));
notifications->setContent(new EButton(QStringLiteral("通知"), notifications));
row->addWidget(notifications);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(36);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *messages = new EBadge(row);
messages->setValue(12);
messages->setColor(QColor("#409eff"));
messages->setOffset(QPointF(4, 2));
messages->setContent(new EButton(QStringLiteral("Messages"), messages));
row->addWidget(messages);
auto *notifications = new EBadge(row);
notifications->setDot(true);
notifications->setOffset(QPointF(-4, 4));
notifications->setContent(new EButton(QStringLiteral("Notifications"), notifications));
row->addWidget(notifications);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(36);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (int index = 0; index < 3; ++index)
            {
                auto *badge = new EBadge(row);
                badge->setValue(index == 0 ? 12 : 120);
                badge->setDot(index == 2);
                badge->setContent(new EButton(index == 0   ? tr("Comments")
                                              : index == 1 ? tr("Messages")
                                                           : tr("Updates"),
                                              badge));
                row->addWidget(badge);
            }
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(36);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int index = 0; index < 3; ++index)
{
    auto *badge = new EBadge(row);
    badge->setValue(index == 0 ? 12 : 120);
    badge->setDot(index == 2);
    badge->setContent(new EButton(index == 0 ? QStringLiteral("评论") : index == 1 ? QStringLiteral("消息") : QStringLiteral("更新"), badge));
    row->addWidget(badge);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(36);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int index = 0; index < 3; ++index)
{
    auto *badge = new EBadge(row);
    badge->setValue(index == 0 ? 12 : 120);
    badge->setDot(index == 2);
    badge->setContent(new EButton(index == 0 ? QStringLiteral("Comments") : index == 1 ? QStringLiteral("Messages") : QStringLiteral("Updates"), badge));
    row->addWidget(badge);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (int value : {0, 8, 120})
            {
                auto *badge = new EBadge(row);
                badge->setMaximum(99);
                badge->setValue(value);
                badge->setContent(new EButton(tr("Messages"), badge));
                row->addWidget(badge);
            }
            cases.append({tr("CountLimits"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int value : {0, 8, 120})
{
    auto *badge = new EBadge(row);
    badge->setMaximum(99);
    badge->setValue(value);
    badge->setContent(new EButton(QStringLiteral("消息"), badge));
    row->addWidget(badge);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (int value : {0, 8, 120})
{
    auto *badge = new EBadge(row);
    badge->setMaximum(99);
    badge->setValue(value);
    badge->setContent(new EButton(QStringLiteral("Messages"), badge));
    row->addWidget(badge);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            auto *dot = new EBadge(row);
            dot->setDot(true);
            dot->setColor(QColor("#67c23a"));
            dot->setOffset(QPointF(4, -4));
            auto *avatar = new EAvatar(dot);
            avatar->setText("UI");
            dot->setContent(avatar);
            row->addWidget(dot);
            auto *version = new EBadge(row);
            version->setValue("NEW");
            version->setStyleType(EStyle::Warning);
            version->setContent(new EButton(tr("Version"), version));
            row->addWidget(version);
            cases.append({tr("DotsAndText"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *dot = new EBadge(row);
dot->setDot(true);
dot->setColor(QColor("#67c23a"));
dot->setOffset(QPointF(4, -4));
auto *avatar = new EAvatar(dot);
avatar->setText("UI");
dot->setContent(avatar);
row->addWidget(dot);
auto *version = new EBadge(row);
version->setValue("NEW");
version->setStyleType(EStyle::Warning);
version->setContent(new EButton(QStringLiteral("版本"), version));
row->addWidget(version);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
auto *dot = new EBadge(row);
dot->setDot(true);
dot->setColor(QColor("#67c23a"));
dot->setOffset(QPointF(4, -4));
auto *avatar = new EAvatar(dot);
avatar->setText("UI");
dot->setContent(avatar);
row->addWidget(dot);
auto *version = new EBadge(row);
version->setValue("NEW");
version->setStyleType(EStyle::Warning);
version->setContent(new EButton(QStringLiteral("Version"), version));
row->addWidget(version);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *hide = new ESwitch(preview);
            hide->setText(tr("HideBadge"));
            preview->addWidget(hide);
            auto *badge = new EBadge(preview);
            badge->setValue(12);
            badge->setContent(new EButton(tr("Notifications"), badge));
            QObject::connect(hide, &ESwitch::toggled, badge, &EBadge::setBadgeHidden);
            preview->addWidget(badge);
            cases.append({tr("BadgeVisibility"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *hide = new ESwitch(preview);
hide->setText(QStringLiteral("隐藏徽标"));
preview->addWidget(hide);
auto *badge = new EBadge(preview);
badge->setValue(12);
badge->setContent(new EButton(QStringLiteral("通知"), badge));
QObject::connect(hide, &ESwitch::toggled, badge, &EBadge::setBadgeHidden);
preview->addWidget(badge);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *hide = new ESwitch(preview);
hide->setText(QStringLiteral("Hide badge"));
preview->addWidget(hide);
auto *badge = new EBadge(preview);
badge->setValue(12);
badge->setContent(new EButton(QStringLiteral("Notifications"), badge));
QObject::connect(hide, &ESwitch::toggled, badge, &EBadge::setBadgeHidden);
preview->addWidget(badge);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EDescriptions")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(12);
            auto *vertical = new ECheckBox(tr("VerticalLabels"), preview);
            preview->addWidget(vertical);
            auto *details = new EDescriptions(preview);
            details->setColumns(3);
            details->setExtra(tr("Verified"));
            details->setTitle(tr("ProjectDetails2"));
            details->setModel({QVariantMap{{"label", tr("Name2")}, {"value", tr("EUIComponentLibrary")}, {"span", 2}},
                               QVariantMap{{"label", tr("Version")}, {"value", "3.0"}},
                               QVariantMap{{"label", tr("Maintainer")}, {"value", tr("ProductTeam")}, {"rowspan", 2}},
                               QVariantMap{{"label", tr("Platform")}, {"value", "Desktop"}, {"span", 2}},
                               QVariantMap{{"label", tr("Description")}, {"value", tr("ThemesKeyboardAndCustomContent")}, {"span", 2}}});
            preview->addWidget(details);
            QObject::connect(vertical, &ECheckBox::toggled, details, [details](bool checked) { details->setDirection(checked ? "vertical" : "horizontal"); });
            cases.append({tr("ColumnAndRowSpansVerticalLabelsAndExtra"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(12);
auto *vertical = new ECheckBox(QStringLiteral("纵向标签"), preview);
preview->addWidget(vertical);
auto *details = new EDescriptions(preview);
details->setColumns(3);
details->setExtra(QStringLiteral("已验证"));
details->setTitle(QStringLiteral("项目资料"));
details->setModel({QVariantMap{{"label", QStringLiteral("名称")}, {"value", QStringLiteral("EUI 组件库")}, {"span", 2}},
                   QVariantMap{{"label", QStringLiteral("版本")}, {"value", "3.0"}},
                   QVariantMap{{"label", QStringLiteral("维护方")}, {"value", QStringLiteral("产品团队")}, {"rowspan", 2}},
                   QVariantMap{{"label", QStringLiteral("平台")}, {"value", "Desktop"}, {"span", 2}},
                   QVariantMap{{"label", QStringLiteral("说明")}, {"value", QStringLiteral("支持主题、键盘和自定义内容")}, {"span", 2}}});
preview->addWidget(details);
QObject::connect(vertical, &ECheckBox::toggled, details, [details](bool checked) { details->setDirection(checked ? "vertical" : "horizontal"); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(12);
auto *vertical = new ECheckBox(QStringLiteral("Vertical labels"), preview);
preview->addWidget(vertical);
auto *details = new EDescriptions(preview);
details->setColumns(3);
details->setExtra(QStringLiteral("Verified"));
details->setTitle(QStringLiteral("Project details"));
details->setModel({QVariantMap{{"label", QStringLiteral("Name")}, {"value", QStringLiteral("EUI component library")}, {"span", 2}},
                   QVariantMap{{"label", QStringLiteral("Version")}, {"value", "3.0"}},
                   QVariantMap{{"label", QStringLiteral("Maintainer")}, {"value", QStringLiteral("Product team")}, {"rowspan", 2}},
                   QVariantMap{{"label", QStringLiteral("Platform")}, {"value", "Desktop"}, {"span", 2}},
                   QVariantMap{{"label", QStringLiteral("Description")}, {"value", QStringLiteral("Themes, keyboard and custom content")}, {"span", 2}}});
preview->addWidget(details);
QObject::connect(vertical, &ECheckBox::toggled, details, [details](bool checked) { details->setDirection(checked ? "vertical" : "horizontal"); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *details = new EDescriptions(preview);
            details->setColumns(2);
            details->setTitle(tr("UserInformation"));
            details->setModel({QVariantMap{{"label", tr("Name")}, {"value", tr("Alice")}},
                               QVariantMap{{"label", tr("City")}, {"value", tr("Shanghai")}},
                               QVariantMap{{"label", tr("Role")}, {"value", tr("Administrator")}},
                               QVariantMap{{"label", tr("Status")}, {"value", tr("Enabled")}}});
            preview->addWidget(details);
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *details = new EDescriptions(preview);
details->setColumns(2);
details->setTitle(QStringLiteral("用户信息"));
details->setModel({QVariantMap{{"label", QStringLiteral("Name")}, {"value", QStringLiteral("Alice")}},
                   QVariantMap{{"label", QStringLiteral("City")}, {"value", QStringLiteral("上海")}},
                   QVariantMap{{"label", QStringLiteral("Role")}, {"value", QStringLiteral("Administrator")}},
                   QVariantMap{{"label", QStringLiteral("状态")}, {"value", QStringLiteral("Enabled")}}});
preview->addWidget(details);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *details = new EDescriptions(preview);
details->setColumns(2);
details->setTitle(QStringLiteral("User information"));
details->setModel({QVariantMap{{"label", QStringLiteral("Name")}, {"value", QStringLiteral("Alice")}},
                   QVariantMap{{"label", QStringLiteral("City")}, {"value", QStringLiteral("Shanghai")}},
                   QVariantMap{{"label", QStringLiteral("Role")}, {"value", QStringLiteral("Administrator")}},
                   QVariantMap{{"label", QStringLiteral("Status")}, {"value", QStringLiteral("Enabled")}}});
preview->addWidget(details);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *details = new EDescriptions(preview);
            details->setColumns(2);
            details->setTitle(tr("ProjectDetails2"));
            details->setModel({QVariantMap{{"label", tr("Name2")}, {"value", "EUI"}},
                               QVariantMap{{"label", tr("Version")}, {"value", "1.0"}},
                               QVariantMap{{"label", tr("Platform")}, {"value", "Windows / macOS"}, {"span", 2}}});
            details->setDirection("vertical");
            preview->addWidget(details);
            cases.append({tr("VerticalDescriptions"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *details = new EDescriptions(preview);
details->setColumns(2);
details->setTitle(QStringLiteral("项目资料"));
details->setModel({QVariantMap{{"label", QStringLiteral("名称")}, {"value", "EUI"}},
                   QVariantMap{{"label", QStringLiteral("版本")}, {"value", "1.0"}},
                   QVariantMap{{"label", QStringLiteral("平台")}, {"value", "Windows / macOS"}, {"span", 2}}});
details->setDirection("vertical");
preview->addWidget(details);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *details = new EDescriptions(preview);
details->setColumns(2);
details->setTitle(QStringLiteral("Project details"));
details->setModel({QVariantMap{{"label", QStringLiteral("Name")}, {"value", "EUI"}},
                   QVariantMap{{"label", QStringLiteral("Version")}, {"value", "1.0"}},
                   QVariantMap{{"label", QStringLiteral("Platform")}, {"value", "Windows / macOS"}, {"span", 2}}});
details->setDirection("vertical");
preview->addWidget(details);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *details = new EDescriptions(preview);
            details->setColumns(2);
            details->setTitle(tr("ProjectDetails2"));
            details->setModel({QVariantMap{{"label", tr("Name2")}, {"value", "EUI"}},
                               QVariantMap{{"label", tr("Version")}, {"value", "1.0"}},
                               QVariantMap{{"label", tr("Platform")}, {"value", "Windows / macOS"}, {"span", 2}}});
            details->setColumns(1);
            details->setBordered(false);
            details->setLabelWidth(80);
            details->setSize(ESize::Small);
            details->setTitle("");
            preview->addWidget(details);
            cases.append({tr("CompactDescriptions"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *details = new EDescriptions(preview);
details->setColumns(2);
details->setTitle(QStringLiteral("项目资料"));
details->setModel({QVariantMap{{"label", QStringLiteral("名称")}, {"value", "EUI"}},
                   QVariantMap{{"label", QStringLiteral("版本")}, {"value", "1.0"}},
                   QVariantMap{{"label", QStringLiteral("平台")}, {"value", "Windows / macOS"}, {"span", 2}}});
details->setColumns(1);
details->setBordered(false);
details->setLabelWidth(80);
details->setSize(ESize::Small);
details->setTitle("");
preview->addWidget(details);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *details = new EDescriptions(preview);
details->setColumns(2);
details->setTitle(QStringLiteral("Project details"));
details->setModel({QVariantMap{{"label", QStringLiteral("Name")}, {"value", "EUI"}},
                   QVariantMap{{"label", QStringLiteral("Version")}, {"value", "1.0"}},
                   QVariantMap{{"label", QStringLiteral("Platform")}, {"value", "Windows / macOS"}, {"span", 2}}});
details->setColumns(1);
details->setBordered(false);
details->setLabelWidth(80);
details->setSize(ESize::Small);
details->setTitle("");
preview->addWidget(details);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *details = new EDescriptions(preview);
            details->setColumns(2);
            details->setExtra(tr("Published"));
            details->setTitle(tr("ProjectDetails2"));
            details->setModel({QVariantMap{{"label", tr("Project")}, {"value", "EUI"}, {"rowspan", 2}},
                               QVariantMap{{"label", tr("Version")}, {"value", "1.0"}},
                               QVariantMap{{"label", tr("Platform")}, {"value", "Qt Quick"}}});
            preview->addWidget(details);
            cases.append({tr("DescriptionSpans"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *details = new EDescriptions(preview);
details->setColumns(2);
details->setExtra(QStringLiteral("已发布"));
details->setTitle(QStringLiteral("项目资料"));
details->setModel({QVariantMap{{"label", QStringLiteral("项目")}, {"value", "EUI"}, {"rowspan", 2}},
                   QVariantMap{{"label", QStringLiteral("版本")}, {"value", "1.0"}},
                   QVariantMap{{"label", QStringLiteral("平台")}, {"value", "Qt Quick"}}});
preview->addWidget(details);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *details = new EDescriptions(preview);
details->setColumns(2);
details->setExtra(QStringLiteral("Published"));
details->setTitle(QStringLiteral("Project details"));
details->setModel({QVariantMap{{"label", QStringLiteral("Project")}, {"value", "EUI"}, {"rowspan", 2}},
                   QVariantMap{{"label", QStringLiteral("Version")}, {"value", "1.0"}},
                   QVariantMap{{"label", QStringLiteral("Platform")}, {"value", "Qt Quick"}}});
preview->addWidget(details);)CPP"), preview});
        }
        return cases;
    }
    if (name == "EEmpty")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *empty = new EEmpty(preview);
            empty->setDescription(tr("NoProjectsYet"));
            auto *icon = new EIcon(empty);
            icon->setIconSize(64);
            icon->setIconSource(int(EIcons::IconType::FOLDER_OPEN));
            icon->setColor(ETheme::instance()->primary());
            empty->setImageWidget(icon);
            auto *create = new EButton(tr("CreateProject"), empty);
            create->setStyleType(EStyle::Primary);
            empty->addAction(create);
            preview->addWidget(empty);
            cases.append({tr("CustomEmptyStateContent"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *empty = new EEmpty(preview);
empty->setDescription(QStringLiteral("暂无项目"));
auto *icon = new EIcon(empty);
icon->setIconSize(64);
icon->setIconSource(int(EIcons::IconType::FOLDER_OPEN));
icon->setColor(ETheme::instance()->primary());
empty->setImageWidget(icon);
auto *create = new EButton(QStringLiteral("创建项目"), empty);
create->setStyleType(EStyle::Primary);
empty->addAction(create);
preview->addWidget(empty);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *empty = new EEmpty(preview);
empty->setDescription(QStringLiteral("No projects yet"));
auto *icon = new EIcon(empty);
icon->setIconSize(64);
icon->setIconSource(int(EIcons::IconType::FOLDER_OPEN));
icon->setColor(ETheme::instance()->primary());
empty->setImageWidget(icon);
auto *create = new EButton(QStringLiteral("Create project"), empty);
create->setStyleType(EStyle::Primary);
empty->addAction(create);
preview->addWidget(empty);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *empty = new EEmpty(preview);
            empty->setDescription(tr("NoMatchingResults"));
            auto *search = new EButton(tr("SearchAgain"), empty);
            search->setStyleType(EStyle::Primary);
            QObject::connect(search,
                             &EButton::clicked,
                             preview,
                             [preview, message = tr("SearchRefreshed")]
                             { preview->setProperty("lastSelection", message); });
            empty->addAction(search);
            preview->addWidget(empty);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *empty = new EEmpty(preview);
empty->setDescription(QStringLiteral("没有匹配的结果"));
auto *search = new EButton(QStringLiteral("重新搜索"), empty);
search->setStyleType(EStyle::Primary);
QObject::connect(search, &EButton::clicked, preview, [preview, message = QStringLiteral("已重新搜索")] { preview->setProperty("lastSelection", message); });
empty->addAction(search);
preview->addWidget(empty);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *empty = new EEmpty(preview);
empty->setDescription(QStringLiteral("No matching results"));
auto *search = new EButton(QStringLiteral("Search again"), empty);
search->setStyleType(EStyle::Primary);
QObject::connect(search, &EButton::clicked, preview, [preview, message = QStringLiteral("Search refreshed")] { preview->setProperty("lastSelection", message); });
empty->addAction(search);
preview->addWidget(empty);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *empty = new EEmpty(preview);
            empty->setFixedWidth(480);
            empty->setDescription(tr("NoProjectsYet2"));
            auto *create = new EButton(tr("CreateProject"), empty);
            create->setStyleType(EStyle::Primary);
            empty->addAction(create);
            preview->addWidget(empty);
            cases.append({tr("EmptyAction"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *empty = new EEmpty(preview);
empty->setFixedWidth(480);
empty->setDescription(QStringLiteral("还没有项目"));
auto *create = new EButton(QStringLiteral("创建项目"), empty);
create->setStyleType(EStyle::Primary);
empty->addAction(create);
preview->addWidget(empty);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *empty = new EEmpty(preview);
empty->setFixedWidth(480);
empty->setDescription(QStringLiteral("No projects yet"));
auto *create = new EButton(QStringLiteral("Create project"), empty);
create->setStyleType(EStyle::Primary);
empty->addAction(create);
preview->addWidget(empty);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *empty = new EEmpty(preview);
            empty->setFixedWidth(480);
            empty->setImageSize(64);
            empty->setDescription(tr("NoSearchResults"));
            auto *icon = new EIcon(empty);
            icon->setIconSize(64);
            icon->setColor(QColor("#409eff"));
            icon->setIconSource(int(EIcons::IconType::MAGNIFIER));
            empty->setImageWidget(icon);
            preview->addWidget(empty);
            cases.append({tr("EmptyIllustration"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *empty = new EEmpty(preview);
empty->setFixedWidth(480);
empty->setImageSize(64);
empty->setDescription(QStringLiteral("没有搜索结果"));
auto *icon = new EIcon(empty);
icon->setIconSize(64);
icon->setColor(QColor("#409eff"));
icon->setIconSource(int(EIcons::IconType::MAGNIFIER));
empty->setImageWidget(icon);
preview->addWidget(empty);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *empty = new EEmpty(preview);
empty->setFixedWidth(480);
empty->setImageSize(64);
empty->setDescription(QStringLiteral("No search results"));
auto *icon = new EIcon(empty);
icon->setIconSize(64);
icon->setColor(QColor("#409eff"));
icon->setIconSource(int(EIcons::IconType::MAGNIFIER));
empty->setImageWidget(icon);
preview->addWidget(empty);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *empty = new EEmpty(preview);
            empty->setFixedWidth(240);
            empty->setImageSize(48);
            empty->setDescription(tr("NoRecords"));
            preview->addWidget(empty);
            cases.append({tr("CompactEmptyState"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *empty = new EEmpty(preview);
empty->setFixedWidth(240);
empty->setImageSize(48);
empty->setDescription(QStringLiteral("暂无记录"));
preview->addWidget(empty);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *empty = new EEmpty(preview);
empty->setFixedWidth(240);
empty->setImageSize(48);
empty->setDescription(QStringLiteral("No records"));
preview->addWidget(empty);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EResult")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *result = new EResult(preview);
            result->setTitle(tr("PublishedSuccessfully"));
            result->setSubTitle(tr("AllTasksAreCompleteYouCanNowView"));
            result->addAction(new EButton(tr("Back"), result));
            auto *details = new EButton(tr("ViewDetails2"), result);
            details->setStyleType(EStyle::Primary);
            result->addAction(details);
            preview->addWidget(result);
            cases.append({tr("ResultTitlesAndActions"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *result = new EResult(preview);
result->setTitle(QStringLiteral("发布成功"));
result->setSubTitle(QStringLiteral("所有任务均已完成，可以查看发布详情。"));
result->addAction(new EButton(QStringLiteral("返回"), result));
auto *details = new EButton(QStringLiteral("查看详情"), result);
details->setStyleType(EStyle::Primary);
result->addAction(details);
preview->addWidget(result);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *result = new EResult(preview);
result->setTitle(QStringLiteral("Published successfully"));
result->setSubTitle(QStringLiteral("All tasks are complete. You can now view the release details."));
result->addAction(new EButton(QStringLiteral("Back"), result));
auto *details = new EButton(QStringLiteral("View details"), result);
details->setStyleType(EStyle::Primary);
result->addAction(details);
preview->addWidget(result);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *result = new EResult(preview);
            result->setTitle(tr("Success3"));
            result->setSubTitle(tr("YourChangesAreSavedYouCanContinue"));
            auto *back = new EButton(tr("Back"), result);
            back->setStyleType(EStyle::Primary);
            result->addAction(back);
            preview->addWidget(result);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *result = new EResult(preview);
result->setTitle(QStringLiteral("操作成功"));
result->setSubTitle(QStringLiteral("修改已保存，可以继续下一步。"));
auto *back = new EButton(QStringLiteral("返回"), result);
back->setStyleType(EStyle::Primary);
result->addAction(back);
preview->addWidget(result);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *result = new EResult(preview);
result->setTitle(QStringLiteral("Success"));
result->setSubTitle(QStringLiteral("Your changes are saved. You can continue."));
auto *back = new EButton(QStringLiteral("Back"), result);
back->setStyleType(EStyle::Primary);
result->addAction(back);
preview->addWidget(result);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *result = new EResult(preview);
            result->setFixedWidth(480);
            result->setTitle(tr("CoreSampleSaved"));
            result->setSubTitle(tr("TheProjectHasBeenUpdated"));
            result->addAction(new EButton(tr("BackToProject"), result));
            preview->addWidget(result);
            cases.append({tr("SuccessAction"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *result = new EResult(preview);
result->setFixedWidth(480);
result->setTitle(QStringLiteral("保存成功"));
result->setSubTitle(QStringLiteral("项目已经更新。"));
result->addAction(new EButton(QStringLiteral("返回项目"), result));
preview->addWidget(result);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *result = new EResult(preview);
result->setFixedWidth(480);
result->setTitle(QStringLiteral("Saved successfully"));
result->setSubTitle(QStringLiteral("The project has been updated."));
result->addAction(new EButton(QStringLiteral("Back to project"), result));
preview->addWidget(result);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (const auto style : {EStyle::Warning, EStyle::Danger, EStyle::Info})
            {
                auto *result = new EResult(row);
                result->setFixedWidth(300);
                result->setStyleType(style);
                result->setTitle(tr("ActionResult"));
                result->setSubTitle(tr("ViewTheDetailedDescription"));
                row->addWidget(result);
            }
            cases.append({tr("ResultStates"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto style : {EStyle::Warning, EStyle::Danger, EStyle::Info})
{
    auto *result = new EResult(row);
    result->setFixedWidth(300);
    result->setStyleType(style);
    result->setTitle(QStringLiteral("操作结果"));
    result->setSubTitle(QStringLiteral("请查看详细说明。"));
    row->addWidget(result);
})CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto style : {EStyle::Warning, EStyle::Danger, EStyle::Info})
{
    auto *result = new EResult(row);
    result->setFixedWidth(300);
    result->setStyleType(style);
    result->setTitle(QStringLiteral("Action result"));
    result->setSubTitle(QStringLiteral("View the detailed description."));
    row->addWidget(result);
})CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *result = new EResult(preview);
            result->setFixedWidth(480);
            result->setTitle(tr("Ready2"));
            result->setSubTitle(tr("CustomIconAndDescription"));
            auto *icon = new EIcon(result);
            icon->setIconSize(56);
            icon->setColor(QColor("#67c23a"));
            icon->setIconSource(int(EIcons::IconType::PALETTE));
            result->setIconWidget(icon);
            preview->addWidget(result);
            cases.append({tr("CustomResultIcon"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *result = new EResult(preview);
result->setFixedWidth(480);
result->setTitle(QStringLiteral("准备就绪"));
result->setSubTitle(QStringLiteral("自定义图标和说明。"));
auto *icon = new EIcon(result);
icon->setIconSize(56);
icon->setColor(QColor("#67c23a"));
icon->setIconSource(int(EIcons::IconType::PALETTE));
result->setIconWidget(icon);
preview->addWidget(result);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *result = new EResult(preview);
result->setFixedWidth(480);
result->setTitle(QStringLiteral("Ready"));
result->setSubTitle(QStringLiteral("Custom icon and description."));
auto *icon = new EIcon(result);
icon->setIconSize(56);
icon->setColor(QColor("#67c23a"));
icon->setIconSource(int(EIcons::IconType::PALETTE));
result->setIconWidget(icon);
preview->addWidget(result);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "ESkeleton")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *toggle = new ESwitch(preview);
            toggle->setText(tr("Loading"));
            toggle->setChecked(true);
            preview->addWidget(toggle);
            auto *skeleton = new ESkeleton(preview);
            skeleton->setFixedWidth(480);
            skeleton->setRows(2);
            skeleton->setAnimated(true);
            skeleton->setCount(2);
            skeleton->setThrottle(250, 150);
            auto *content = new EText(tr("LoadedContentHeightFollowsTheActualContentWhen"), skeleton);
            content->setWordWrap(true);
            content->setFixedHeight(80);
            skeleton->setContent(content);
            preview->addWidget(skeleton);
            QObject::connect(toggle, &ESwitch::toggled, skeleton, &ESkeleton::setLoading);
            cases.append({tr("MultipleSkeletonsThrottledVisibilityAndLoadedContent"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *toggle = new ESwitch(preview);
toggle->setText(QStringLiteral("加载中"));
toggle->setChecked(true);
preview->addWidget(toggle);
auto *skeleton = new ESkeleton(preview);
skeleton->setFixedWidth(480);
skeleton->setRows(2);
skeleton->setAnimated(true);
skeleton->setCount(2);
skeleton->setThrottle(250, 150);
auto *content = new EText(QStringLiteral("加载完成。切换加载状态后，内容高度保持由实际内容决定。"), skeleton);
content->setWordWrap(true);
content->setFixedHeight(80);
skeleton->setContent(content);
preview->addWidget(skeleton);
QObject::connect(toggle, &ESwitch::toggled, skeleton, &ESkeleton::setLoading);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *toggle = new ESwitch(preview);
toggle->setText(QStringLiteral("Loading"));
toggle->setChecked(true);
preview->addWidget(toggle);
auto *skeleton = new ESkeleton(preview);
skeleton->setFixedWidth(480);
skeleton->setRows(2);
skeleton->setAnimated(true);
skeleton->setCount(2);
skeleton->setThrottle(250, 150);
auto *content = new EText(QStringLiteral("Loaded. Content height follows the actual content when the loading state changes."), skeleton);
content->setWordWrap(true);
content->setFixedHeight(80);
skeleton->setContent(content);
preview->addWidget(skeleton);
QObject::connect(toggle, &ESwitch::toggled, skeleton, &ESkeleton::setLoading);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(20);
            auto *toggle = new ESwitch(preview);
            toggle->setText(tr("Loading"));
            toggle->setChecked(true);
            preview->addWidget(toggle);
            auto *skeleton = new ESkeleton(preview);
            skeleton->setRows(3);
            skeleton->setAnimated(true);
            auto *content = new EText(tr("DataIsLoadedYouCanContinue"), skeleton);
            content->setWordWrap(true);
            skeleton->setContent(content);
            preview->addWidget(skeleton);
            QObject::connect(toggle, &ESwitch::toggled, skeleton, &ESkeleton::setLoading);
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *toggle = new ESwitch(preview);
toggle->setText(QStringLiteral("加载中"));
toggle->setChecked(true);
preview->addWidget(toggle);
auto *skeleton = new ESkeleton(preview);
skeleton->setRows(3);
skeleton->setAnimated(true);
auto *content = new EText(QStringLiteral("数据已加载，可以继续操作。"), skeleton);
content->setWordWrap(true);
skeleton->setContent(content);
preview->addWidget(skeleton);
QObject::connect(toggle, &ESwitch::toggled, skeleton, &ESkeleton::setLoading);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *toggle = new ESwitch(preview);
toggle->setText(QStringLiteral("Loading"));
toggle->setChecked(true);
preview->addWidget(toggle);
auto *skeleton = new ESkeleton(preview);
skeleton->setRows(3);
skeleton->setAnimated(true);
auto *content = new EText(QStringLiteral("Data is loaded. You can continue."), skeleton);
content->setWordWrap(true);
skeleton->setContent(content);
preview->addWidget(skeleton);
QObject::connect(toggle, &ESwitch::toggled, skeleton, &ESkeleton::setLoading);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *toggle = new ESwitch(preview);
            toggle->setText(tr("Loading"));
            toggle->setChecked(true);
            preview->addWidget(toggle);
            auto *skeleton = new ESkeleton(preview);
            skeleton->setFixedWidth(480);
            skeleton->setRows(3);
            skeleton->setAnimated(true);
            auto *content = new EText(tr("ShowTheActualContentWhenLoadingFinishes"), skeleton);
            content->setWordWrap(true);
            skeleton->setContent(content);
            preview->addWidget(skeleton);
            QObject::connect(toggle, &ESwitch::toggled, skeleton, &ESkeleton::setLoading);
            cases.append({tr("LoadingTransition"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *toggle = new ESwitch(preview);
toggle->setText(QStringLiteral("加载中"));
toggle->setChecked(true);
preview->addWidget(toggle);
auto *skeleton = new ESkeleton(preview);
skeleton->setFixedWidth(480);
skeleton->setRows(3);
skeleton->setAnimated(true);
auto *content = new EText(QStringLiteral("加载完成后展示真实内容。"), skeleton);
content->setWordWrap(true);
skeleton->setContent(content);
preview->addWidget(skeleton);
QObject::connect(toggle, &ESwitch::toggled, skeleton, &ESkeleton::setLoading);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *toggle = new ESwitch(preview);
toggle->setText(QStringLiteral("Loading"));
toggle->setChecked(true);
preview->addWidget(toggle);
auto *skeleton = new ESkeleton(preview);
skeleton->setFixedWidth(480);
skeleton->setRows(3);
skeleton->setAnimated(true);
auto *content = new EText(QStringLiteral("Show the actual content when loading finishes."), skeleton);
content->setWordWrap(true);
skeleton->setContent(content);
preview->addWidget(skeleton);
QObject::connect(toggle, &ESwitch::toggled, skeleton, &ESkeleton::setLoading);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *skeleton = new ESkeleton(preview);
            skeleton->setFixedWidth(480);
            skeleton->setRows(2);
            skeleton->setCount(3);
            skeleton->setThrottle(200, 200);
            preview->addWidget(skeleton);
            cases.append({tr("MultipleSkeletons"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *skeleton = new ESkeleton(preview);
skeleton->setFixedWidth(480);
skeleton->setRows(2);
skeleton->setCount(3);
skeleton->setThrottle(200, 200);
preview->addWidget(skeleton);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *skeleton = new ESkeleton(preview);
skeleton->setFixedWidth(480);
skeleton->setRows(2);
skeleton->setCount(3);
skeleton->setThrottle(200, 200);
preview->addWidget(skeleton);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *skeleton = new ESkeleton(preview);
            skeleton->setFixedWidth(480);
            skeleton->setAnimated(false);
            skeleton->setTemplate([](int, QWidget *owner) {
                auto *column = new EContainer(owner);
                column->contentLayout()->setContentsMargins(0, 0, 0, 0);
                column->contentLayout()->setAlignment(Qt::AlignTop);
                column->setSpacing(12);
                auto *avatar = new ESkeletonItem(column);
                avatar->setVariant("circle");
                avatar->setFixedSize(64, 64);
                column->addWidget(avatar);
                auto *line = new ESkeletonItem(column);
                line->setFixedHeight(20);
                column->addWidget(line);
                return column;
            });
            preview->addWidget(skeleton);
            cases.append({tr("SkeletonTemplate"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *skeleton = new ESkeleton(preview);
skeleton->setFixedWidth(480);
skeleton->setAnimated(false);
skeleton->setTemplate([](int, QWidget *owner) {
    auto *column = new EContainer(owner);
    column->contentLayout()->setContentsMargins(0, 0, 0, 0);
    column->contentLayout()->setAlignment(Qt::AlignTop);
    column->setSpacing(12);
    auto *avatar = new ESkeletonItem(column);
    avatar->setVariant("circle");
    avatar->setFixedSize(64, 64);
    column->addWidget(avatar);
    auto *line = new ESkeletonItem(column);
    line->setFixedHeight(20);
    column->addWidget(line);
    return column;
});
preview->addWidget(skeleton);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *skeleton = new ESkeleton(preview);
skeleton->setFixedWidth(480);
skeleton->setAnimated(false);
skeleton->setTemplate([](int, QWidget *owner) {
    auto *column = new EContainer(owner);
    column->contentLayout()->setContentsMargins(0, 0, 0, 0);
    column->contentLayout()->setAlignment(Qt::AlignTop);
    column->setSpacing(12);
    auto *avatar = new ESkeletonItem(column);
    avatar->setVariant("circle");
    avatar->setFixedSize(64, 64);
    column->addWidget(avatar);
    auto *line = new ESkeletonItem(column);
    line->setFixedHeight(20);
    column->addWidget(line);
    return column;
});
preview->addWidget(skeleton);)CPP"), preview});
        }
        return cases;
    }
    if (name == "ESkeletonItem")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (const auto &variant : {QString("circle"), QString("image"), QString("button")})
            {
                auto *item = new ESkeletonItem(row);
                item->setVariant(variant);
                item->setAnimated(true);
                row->addWidget(item);
            }
            cases.append({tr("CustomSkeletonVariants"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto &variant : {QString("circle"), QString("image"), QString("button")})
{
    auto *item = new ESkeletonItem(row);
    item->setVariant(variant);
    item->setAnimated(true);
    row->addWidget(item);
})CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto &variant : {QString("circle"), QString("image"), QString("button")})
{
    auto *item = new ESkeletonItem(row);
    item->setVariant(variant);
    item->setAnimated(true);
    row->addWidget(item);
})CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *row = new ESpace(preview);
            row->setWrap(true);
            row->setSize(16);
            row->setAlignment(Qt::AlignTop);
            preview->addWidget(row);
            for (const auto &variant : {QString("text"), QString("circle"), QString("rect"), QString("button")})
            {
                auto *item = new ESkeletonItem(row);
                item->setVariant(variant);
                item->setFixedSize(100, 40);
                row->addWidget(item);
            }
            cases.append({tr("PlaceholderShapes"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto &variant : {QString("text"), QString("circle"), QString("rect"), QString("button")})
{
    auto *item = new ESkeletonItem(row);
    item->setVariant(variant);
    item->setFixedSize(100, 40);
    row->addWidget(item);
})CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *row = new ESpace(preview);
row->setWrap(true);
row->setSize(16);
row->setAlignment(Qt::AlignTop);
preview->addWidget(row);
for (const auto &variant : {QString("text"), QString("circle"), QString("rect"), QString("button")})
{
    auto *item = new ESkeletonItem(row);
    item->setVariant(variant);
    item->setFixedSize(100, 40);
    row->addWidget(item);
})CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *item = new ESkeletonItem(preview);
            item->setVariant("rect");
            item->setFixedSize(480, 72);
            preview->addWidget(item);
            cases.append({tr("StaticPlaceholder"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *item = new ESkeletonItem(preview);
item->setVariant("rect");
item->setFixedSize(480, 72);
preview->addWidget(item);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *item = new ESkeletonItem(preview);
item->setVariant("rect");
item->setFixedSize(480, 72);
preview->addWidget(item);)CPP"), preview});
        }
        {
            auto *preview = new ESpace(parent);
            preview->setWrap(true);
            preview->setSize(16);
            preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            auto *row = preview;
            auto *avatar = new ESkeletonItem(row);
            avatar->setVariant("circle");
            avatar->setFixedSize(48, 48);
            row->addWidget(avatar);
            auto *column = new EContainer(row);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            column->contentLayout()->setAlignment(Qt::AlignTop);
            column->setSpacing(16);
            column->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
            row->addWidget(column);
            for (const int width : {260, 180})
            {
                auto *line = new ESkeletonItem(column);
                line->setFixedSize(width, 18);
                column->addWidget(line);
            }
            cases.append({tr("AvatarPlaceholder2"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new ESpace(parent);
preview->setWrap(true);
preview->setSize(16);
preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *row = preview;
auto *avatar = new ESkeletonItem(row);
avatar->setVariant("circle");
avatar->setFixedSize(48, 48);
row->addWidget(avatar);
auto *column = new EContainer(row);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
column->contentLayout()->setAlignment(Qt::AlignTop);
column->setSpacing(16);
            column->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
row->addWidget(column);
for (const int width : {260, 180})
{
    auto *line = new ESkeletonItem(column);
    line->setFixedSize(width, 18);
    column->addWidget(line);
})CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new ESpace(parent);
preview->setWrap(true);
preview->setSize(16);
preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *row = preview;
auto *avatar = new ESkeletonItem(row);
avatar->setVariant("circle");
avatar->setFixedSize(48, 48);
row->addWidget(avatar);
auto *column = new EContainer(row);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
column->contentLayout()->setAlignment(Qt::AlignTop);
column->setSpacing(16);
            column->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
row->addWidget(column);
for (const int width : {260, 180})
{
    auto *line = new ESkeletonItem(column);
    line->setFixedSize(width, 18);
    column->addWidget(line);
})CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *item = new ESkeletonItem(preview);
            item->setVariant("image");
            item->setFixedSize(360, 160);
            preview->addWidget(item);
            cases.append({tr("ImagePlaceholder"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *item = new ESkeletonItem(preview);
item->setVariant("image");
item->setFixedSize(360, 160);
preview->addWidget(item);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *item = new ESkeletonItem(preview);
item->setVariant("image");
item->setFixedSize(360, 160);
preview->addWidget(item);)CPP"), preview});
        }
        return cases;
    }
    if (name == "EStatusView")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(20);
            auto *select = new ESegmented(preview);
            select->setModel({QVariantMap{{"label", tr("GalleryStatusContent")}, {"value", "normal"}},
                              QVariantMap{{"label", tr("GalleryStatusLoading")}, {"value", "loading"}},
                              QVariantMap{{"label", tr("GalleryStatusEmpty")}, {"value", "empty"}},
                              QVariantMap{{"label", tr("GalleryStatusError")}, {"value", "error"}}});
            preview->addWidget(select);
            auto *state = new EStatusView(preview);
            state->setFixedHeight(240);
            state->setErrorText(tr("GalleryStatusErrorText"));
            auto *content = new EText(tr("GalleryContentReady"), state);
            content->setAlignment(Qt::AlignCenter);
            content->setColor(ETheme::instance()->text());
            QObject::connect(ETheme::instance(), &ETheme::changed, content, [content] { content->setColor(ETheme::instance()->text()); });
            state->setContent(content);
            preview->addWidget(state);
            QObject::connect(select, &ESegmented::changed, state, &EStatusView::setStateName);
            QObject::connect(state, &EStatusView::retry, select, [select] {
                select->setCurrentIndex(1);
                QTimer::singleShot(1000, select, [select] { select->setCurrentIndex(0); });
            });
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *select = new ESegmented(preview);
select->setModel({QVariantMap{{"label", QStringLiteral("内容")}, {"value", "normal"}},
                  QVariantMap{{"label", QStringLiteral("加载")}, {"value", "loading"}},
                  QVariantMap{{"label", QStringLiteral("空")}, {"value", "empty"}},
                  QVariantMap{{"label", QStringLiteral("错误")}, {"value", "error"}}});
preview->addWidget(select);
auto *state = new EStatusView(preview);
state->setFixedHeight(240);
state->setErrorText(QStringLiteral("请求未完成，请尝试重新加载内容。"));
auto *content = new EText(QStringLiteral("内容已就绪"), state);
content->setAlignment(Qt::AlignCenter);
            content->setColor(ETheme::instance()->text());
            QObject::connect(ETheme::instance(), &ETheme::changed, content, [content] { content->setColor(ETheme::instance()->text()); });
state->setContent(content);
preview->addWidget(state);
QObject::connect(select, &ESegmented::changed, state, &EStatusView::setStateName);
QObject::connect(state, &EStatusView::retry, select, [select] {
    select->setCurrentIndex(1);
    QTimer::singleShot(1000, select, [select] { select->setCurrentIndex(0); });
});)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *select = new ESegmented(preview);
select->setModel({QVariantMap{{"label", QStringLiteral("Content")}, {"value", "normal"}},
                  QVariantMap{{"label", QStringLiteral("Loading")}, {"value", "loading"}},
                  QVariantMap{{"label", QStringLiteral("Empty")}, {"value", "empty"}},
                  QVariantMap{{"label", QStringLiteral("Error")}, {"value", "error"}}});
preview->addWidget(select);
auto *state = new EStatusView(preview);
state->setFixedHeight(240);
state->setErrorText(QStringLiteral("The request could not be completed. Try loading the content again."));
auto *content = new EText(QStringLiteral("Content is ready"), state);
content->setAlignment(Qt::AlignCenter);
            content->setColor(ETheme::instance()->text());
            QObject::connect(ETheme::instance(), &ETheme::changed, content, [content] { content->setColor(ETheme::instance()->text()); });
state->setContent(content);
preview->addWidget(state);
QObject::connect(select, &ESegmented::changed, state, &EStatusView::setStateName);
QObject::connect(state, &EStatusView::retry, select, [select] {
    select->setCurrentIndex(1);
    QTimer::singleShot(1000, select, [select] { select->setCurrentIndex(0); });
});)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *state = new EStatusView(preview);
            state->setFixedSize(480, 220);
            state->setErrorTitle(tr("UnableToLoadRightNow"));
            state->setErrorText(tr("CheckTheDataAndTryAgain"));
            auto *content = new EText(tr("TheProjectContentIsReady"), state);
            content->setWordWrap(true);
            state->setContent(content);
            state->setStateName("normal");
            preview->addWidget(state);
            cases.append({tr("NormalState"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *state = new EStatusView(preview);
state->setFixedSize(480, 220);
state->setErrorTitle(QStringLiteral("暂时无法加载"));
state->setErrorText(QStringLiteral("请检查数据后重试。"));
auto *content = new EText(QStringLiteral("项目内容已经就绪。"), state);
content->setWordWrap(true);
state->setContent(content);
state->setStateName("normal");
preview->addWidget(state);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *state = new EStatusView(preview);
state->setFixedSize(480, 220);
state->setErrorTitle(QStringLiteral("Unable to load right now"));
state->setErrorText(QStringLiteral("Check the data and try again."));
auto *content = new EText(QStringLiteral("The project content is ready."), state);
content->setWordWrap(true);
state->setContent(content);
state->setStateName("normal");
preview->addWidget(state);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *state = new EStatusView(preview);
            state->setFixedSize(480, 220);
            state->setErrorTitle(tr("UnableToLoadRightNow"));
            state->setErrorText(tr("CheckTheDataAndTryAgain"));
            auto *content = new EText(tr("TheProjectContentIsReady"), state);
            content->setWordWrap(true);
            state->setContent(content);
            state->setStateName("loading");
            preview->addWidget(state);
            cases.append({tr("LoadingState"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *state = new EStatusView(preview);
state->setFixedSize(480, 220);
state->setErrorTitle(QStringLiteral("暂时无法加载"));
state->setErrorText(QStringLiteral("请检查数据后重试。"));
auto *content = new EText(QStringLiteral("项目内容已经就绪。"), state);
content->setWordWrap(true);
state->setContent(content);
state->setStateName("loading");
preview->addWidget(state);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *state = new EStatusView(preview);
state->setFixedSize(480, 220);
state->setErrorTitle(QStringLiteral("Unable to load right now"));
state->setErrorText(QStringLiteral("Check the data and try again."));
auto *content = new EText(QStringLiteral("The project content is ready."), state);
content->setWordWrap(true);
state->setContent(content);
state->setStateName("loading");
preview->addWidget(state);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *state = new EStatusView(preview);
            state->setFixedSize(480, 220);
            state->setErrorTitle(tr("UnableToLoadRightNow"));
            state->setErrorText(tr("CheckTheDataAndTryAgain"));
            auto *content = new EText(tr("TheProjectContentIsReady"), state);
            content->setWordWrap(true);
            state->setContent(content);
            state->setStateName("empty");
            preview->addWidget(state);
            cases.append({tr("EmptyState"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *state = new EStatusView(preview);
state->setFixedSize(480, 220);
state->setErrorTitle(QStringLiteral("暂时无法加载"));
state->setErrorText(QStringLiteral("请检查数据后重试。"));
auto *content = new EText(QStringLiteral("项目内容已经就绪。"), state);
content->setWordWrap(true);
state->setContent(content);
state->setStateName("empty");
preview->addWidget(state);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *state = new EStatusView(preview);
state->setFixedSize(480, 220);
state->setErrorTitle(QStringLiteral("Unable to load right now"));
state->setErrorText(QStringLiteral("Check the data and try again."));
auto *content = new EText(QStringLiteral("The project content is ready."), state);
content->setWordWrap(true);
state->setContent(content);
state->setStateName("empty");
preview->addWidget(state);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *state = new EStatusView(preview);
            state->setFixedSize(480, 220);
            state->setErrorTitle(tr("UnableToLoadRightNow"));
            state->setErrorText(tr("CheckTheDataAndTryAgain"));
            auto *content = new EText(tr("TheProjectContentIsReady"), state);
            content->setWordWrap(true);
            state->setContent(content);
            state->setStateName("error");
            preview->addWidget(state);
            QObject::connect(state, &EStatusView::retry, state, [state] { state->setStateName("normal"); });
            cases.append({tr("ErrorAndRetry"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *state = new EStatusView(preview);
state->setFixedSize(480, 220);
state->setErrorTitle(QStringLiteral("暂时无法加载"));
state->setErrorText(QStringLiteral("请检查数据后重试。"));
auto *content = new EText(QStringLiteral("项目内容已经就绪。"), state);
content->setWordWrap(true);
state->setContent(content);
state->setStateName("error");
preview->addWidget(state);
QObject::connect(state, &EStatusView::retry, state, [state] { state->setStateName("normal"); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *state = new EStatusView(preview);
state->setFixedSize(480, 220);
state->setErrorTitle(QStringLiteral("Unable to load right now"));
state->setErrorText(QStringLiteral("Check the data and try again."));
auto *content = new EText(QStringLiteral("The project content is ready."), state);
content->setWordWrap(true);
state->setContent(content);
state->setStateName("error");
preview->addWidget(state);
QObject::connect(state, &EStatusView::retry, state, [state] { state->setStateName("normal"); });)CPP"), preview});
        }
        return cases;
    }
    if (name == "EInplace")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *inplace = new EInplace(preview);
            inplace->setFixedWidth(320);
            inplace->setText(tr("PrimeInplaceCase1"));
            inplace->setEditorFactory([value = tr("DemoEditableValue")](QWidget *owner) {
                auto *editor = new EInput(owner);
                editor->setText(value);
                return editor;
            });
            preview->addWidget(inplace);
            cases.append({tr("PrimeInplaceCase1"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *inplace = new EInplace(preview);
inplace->setFixedWidth(320);
inplace->setText(QStringLiteral("点击编辑"));
inplace->setEditorFactory([value = QStringLiteral("可编辑内容")](QWidget *owner) {
    auto *editor = new EInput(owner);
    editor->setText(value);
    return editor;
});
preview->addWidget(inplace);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *inplace = new EInplace(preview);
inplace->setFixedWidth(320);
inplace->setText(QStringLiteral("Click to edit"));
inplace->setEditorFactory([value = QStringLiteral("Editable value")](QWidget *owner) {
    auto *editor = new EInput(owner);
    editor->setText(value);
    return editor;
});
preview->addWidget(inplace);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *inplace = new EInplace(preview);
            inplace->setFixedWidth(320);
            inplace->setText(tr("PrimeInplaceCase1"));
            inplace->setEditorFactory([value = tr("DemoEditableValue")](QWidget *owner) {
                auto *editor = new EInput(owner);
                editor->setText(value);
                return editor;
            });
            preview->addWidget(inplace);
            inplace->setClosable(true);
            cases.append({tr("PrimeInplaceCase2"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *inplace = new EInplace(preview);
inplace->setFixedWidth(320);
inplace->setText(QStringLiteral("点击编辑"));
inplace->setEditorFactory([value = QStringLiteral("可编辑内容")](QWidget *owner) {
    auto *editor = new EInput(owner);
    editor->setText(value);
    return editor;
});
preview->addWidget(inplace);
inplace->setClosable(true);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *inplace = new EInplace(preview);
inplace->setFixedWidth(320);
inplace->setText(QStringLiteral("Click to edit"));
inplace->setEditorFactory([value = QStringLiteral("Editable value")](QWidget *owner) {
    auto *editor = new EInput(owner);
    editor->setText(value);
    return editor;
});
preview->addWidget(inplace);
inplace->setClosable(true);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *inplace = new EInplace(preview);
            inplace->setFixedWidth(320);
            inplace->setText(tr("PrimeInplaceCase1"));
            inplace->setEditorFactory([value = tr("DemoEditableValue")](QWidget *owner) {
                auto *editor = new EInput(owner);
                editor->setText(value);
                return editor;
            });
            preview->addWidget(inplace);
            inplace->open();
            cases.append({tr("PrimeInplaceCase3"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *inplace = new EInplace(preview);
inplace->setFixedWidth(320);
inplace->setText(QStringLiteral("点击编辑"));
inplace->setEditorFactory([value = QStringLiteral("可编辑内容")](QWidget *owner) {
    auto *editor = new EInput(owner);
    editor->setText(value);
    return editor;
});
preview->addWidget(inplace);
inplace->open();)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *inplace = new EInplace(preview);
inplace->setFixedWidth(320);
inplace->setText(QStringLiteral("Click to edit"));
inplace->setEditorFactory([value = QStringLiteral("Editable value")](QWidget *owner) {
    auto *editor = new EInput(owner);
    editor->setText(value);
    return editor;
});
preview->addWidget(inplace);
inplace->open();)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *inplace = new EInplace(preview);
            inplace->setFixedWidth(320);
            inplace->setText(tr("PrimeInplaceCase1"));
            inplace->setEditorFactory([value = tr("DemoEditableValue")](QWidget *owner) {
                auto *editor = new EInput(owner);
                editor->setText(value);
                return editor;
            });
            preview->addWidget(inplace);
            auto *tag = new ETag(inplace);
            tag->setText("Edit account");
            tag->setIconSource(int(EIcons::IconType::PENCIL));
            inplace->setDisplayWidget(tag);
            cases.append({tr("PrimeInplaceCase4"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *inplace = new EInplace(preview);
inplace->setFixedWidth(320);
inplace->setText(QStringLiteral("点击编辑"));
inplace->setEditorFactory([value = QStringLiteral("可编辑内容")](QWidget *owner) {
    auto *editor = new EInput(owner);
    editor->setText(value);
    return editor;
});
preview->addWidget(inplace);
auto *tag = new ETag(inplace);
tag->setText("Edit account");
tag->setIconSource(int(EIcons::IconType::PENCIL));
inplace->setDisplayWidget(tag);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *inplace = new EInplace(preview);
inplace->setFixedWidth(320);
inplace->setText(QStringLiteral("Click to edit"));
inplace->setEditorFactory([value = QStringLiteral("Editable value")](QWidget *owner) {
    auto *editor = new EInput(owner);
    editor->setText(value);
    return editor;
});
preview->addWidget(inplace);
auto *tag = new ETag(inplace);
tag->setText("Edit account");
tag->setIconSource(int(EIcons::IconType::PENCIL));
inplace->setDisplayWidget(tag);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *inplace = new EInplace(preview);
            inplace->setFixedWidth(320);
            inplace->setText(tr("PrimeInplaceCase1"));
            inplace->setEditorFactory([value = tr("DemoEditableValue")](QWidget *owner) {
                auto *editor = new EInput(owner);
                editor->setText(value);
                return editor;
            });
            preview->addWidget(inplace);
            inplace->setEnabled(false);
            cases.append({tr("PrimeInplaceCase5"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *inplace = new EInplace(preview);
inplace->setFixedWidth(320);
inplace->setText(QStringLiteral("点击编辑"));
inplace->setEditorFactory([value = QStringLiteral("可编辑内容")](QWidget *owner) {
    auto *editor = new EInput(owner);
    editor->setText(value);
    return editor;
});
preview->addWidget(inplace);
inplace->setEnabled(false);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *inplace = new EInplace(preview);
inplace->setFixedWidth(320);
inplace->setText(QStringLiteral("Click to edit"));
inplace->setEditorFactory([value = QStringLiteral("Editable value")](QWidget *owner) {
    auto *editor = new EInput(owner);
    editor->setText(value);
    return editor;
});
preview->addWidget(inplace);
inplace->setEnabled(false);)CPP"), preview});
        }
        return cases;
    }
    if (name == "EOrderList")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *order = new EOrderList(preview);
            order->setFixedSize(460, 240);
            order->setModel(
                {QVariantMap{{"label", chinese ? QStringLiteral("设计") : QString("Design")}, {"value", "design"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("研发") : QString("Develop")}, {"value", "develop"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("评审") : QString("Review")}, {"value", "review"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("发布") : QString("Release")}, {"value", "release"}}});
            preview->addWidget(order);
            order->setValues({"develop"});
            cases.append(
                {tr("PrimeOrderListCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *order = new "
                     "EOrderList(preview);order->setFixedSize(460,240);order->setModel({QVariantMap{{\"label\",chinese "
                     "? QStringLiteral(\"设计\") : "
                     "QString(\"Design\")},{\"value\",\"design\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"研发\") : "
                     "QString(\"Develop\")},{\"value\",\"develop\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"评审\") : "
                     "QString(\"Review\")},{\"value\",\"review\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"发布\") : "
                     "QString(\"Release\")},{\"value\",\"release\"}}});preview->addWidget(order);\norder->setValues({"
                     "\"develop\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *order = new EOrderList(preview);
            order->setFixedSize(460, 240);
            order->setModel(
                {QVariantMap{{"label", chinese ? QStringLiteral("设计") : QString("Design")}, {"value", "design"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("研发") : QString("Develop")}, {"value", "develop"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("评审") : QString("Review")}, {"value", "review"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("发布") : QString("Release")}, {"value", "release"}}});
            preview->addWidget(order);
            order->setValues({"develop", "review"});
            cases.append(
                {tr("PrimeOrderListCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *order = new "
                     "EOrderList(preview);order->setFixedSize(460,240);order->setModel({QVariantMap{{\"label\",chinese "
                     "? QStringLiteral(\"设计\") : "
                     "QString(\"Design\")},{\"value\",\"design\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"研发\") : "
                     "QString(\"Develop\")},{\"value\",\"develop\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"评审\") : "
                     "QString(\"Review\")},{\"value\",\"review\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"发布\") : "
                     "QString(\"Release\")},{\"value\",\"release\"}}});preview->addWidget(order);\norder->setValues({"
                     "\"develop\",\"review\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *order = new EOrderList(preview);
            order->setFixedSize(460, 240);
            order->setModel(
                {QVariantMap{{"label", chinese ? QStringLiteral("设计") : QString("Design")}, {"value", "design"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("研发") : QString("Develop")}, {"value", "develop"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("评审") : QString("Review")}, {"value", "review"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("发布") : QString("Release")}, {"value", "release"}}});
            preview->addWidget(order);
            order->setFilterable(true);
            cases.append(
                {tr("PrimeOrderListCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *order = new "
                     "EOrderList(preview);order->setFixedSize(460,240);order->setModel({QVariantMap{{\"label\",chinese "
                     "? QStringLiteral(\"设计\") : "
                     "QString(\"Design\")},{\"value\",\"design\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"研发\") : "
                     "QString(\"Develop\")},{\"value\",\"develop\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"评审\") : "
                     "QString(\"Review\")},{\"value\",\"review\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"发布\") : "
                     "QString(\"Release\")},{\"value\",\"release\"}}});preview->addWidget(order);\norder->"
                     "setFilterable(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *order = new EOrderList(preview);
            order->setFixedSize(460, 240);
            order->setModel(
                {QVariantMap{{"label", chinese ? QStringLiteral("设计") : QString("Design")}, {"value", "design"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("研发") : QString("Develop")}, {"value", "develop"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("评审") : QString("Review")}, {"value", "review"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("发布") : QString("Release")}, {"value", "release"}}});
            preview->addWidget(order);
            order->setValues({"design", "release"});
            cases.append(
                {tr("PrimeOrderListCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *order = new "
                     "EOrderList(preview);order->setFixedSize(460,240);order->setModel({QVariantMap{{\"label\",chinese "
                     "? QStringLiteral(\"设计\") : "
                     "QString(\"Design\")},{\"value\",\"design\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"研发\") : "
                     "QString(\"Develop\")},{\"value\",\"develop\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"评审\") : "
                     "QString(\"Review\")},{\"value\",\"review\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"发布\") : "
                     "QString(\"Release\")},{\"value\",\"release\"}}});preview->addWidget(order);\norder->setValues({"
                     "\"design\",\"release\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *order = new EOrderList(preview);
            order->setFixedSize(460, 240);
            order->setModel(
                {QVariantMap{{"label", chinese ? QStringLiteral("设计") : QString("Design")}, {"value", "design"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("研发") : QString("Develop")}, {"value", "develop"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("评审") : QString("Review")}, {"value", "review"}},
                 QVariantMap{{"label", chinese ? QStringLiteral("发布") : QString("Release")}, {"value", "release"}}});
            preview->addWidget(order);
            order->setValues({"design"});
            order->setEnabled(false);
            cases.append(
                {tr("PrimeOrderListCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *order = new "
                     "EOrderList(preview);order->setFixedSize(460,240);order->setModel({QVariantMap{{\"label\",chinese "
                     "? QStringLiteral(\"设计\") : "
                     "QString(\"Design\")},{\"value\",\"design\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"研发\") : "
                     "QString(\"Develop\")},{\"value\",\"develop\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"评审\") : "
                     "QString(\"Review\")},{\"value\",\"review\"}},QVariantMap{{\"label\",chinese ? "
                     "QStringLiteral(\"发布\") : "
                     "QString(\"Release\")},{\"value\",\"release\"}}});preview->addWidget(order);\norder->setValues({"
                     "\"design\"});order->setEnabled(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ETerminal")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *terminal = new ETerminal(preview);
            terminal->setFixedSize(600, 260);
            preview->addWidget(terminal);
            terminal->setWelcome(chinese ? QStringLiteral("欢迎使用终端。输入 help 查看命令。")
                                         : QString("Welcome. Type help to list commands."));
            terminal->execute("help");
            cases.append(
                {tr("PrimeTerminalCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *terminal = new "
                     "ETerminal(preview);terminal->setFixedSize(600,260);preview->addWidget(terminal);\nterminal->"
                     "setWelcome(chinese ? QStringLiteral(\"欢迎使用终端。输入 help 查看命令。\") : QString(\"Welcome. "
                     "Type help to list commands.\"));terminal->execute(\"help\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *terminal = new ETerminal(preview);
            terminal->setFixedSize(600, 260);
            preview->addWidget(terminal);
            terminal->setWelcome("Try status");
            terminal->setCommandHandler(
                [](const QString &command) -> QVariant
                { return command == "status" ? QString("Ready") : QString("Unknown: ") + command; });
            terminal->execute("status");
            cases.append(
                {tr("PrimeTerminalCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *terminal = new "
                     "ETerminal(preview);terminal->setFixedSize(600,260);preview->addWidget(terminal);\nterminal->"
                     "setWelcome(\"Try status\");terminal->setCommandHandler([](const QString "
                     "&command)->QVariant{return command==\"status\" ? QString(\"Ready\") : QString(\"Unknown: "
                     "\")+command;});terminal->execute(\"status\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *terminal = new ETerminal(preview);
            terminal->setFixedSize(600, 260);
            preview->addWidget(terminal);
            terminal->setWelcome("Try any command");
            terminal->setAsyncCommandHandler(
                [terminal](const QString &command, std::function<void(const QString &, bool)> finish)
                { QTimer::singleShot(500, terminal, [finish, command] { finish("Done: " + command, false); }); });
            terminal->execute("status");
            cases.append(
                {tr("PrimeTerminalCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *terminal = new "
                     "ETerminal(preview);terminal->setFixedSize(600,260);preview->addWidget(terminal);\nterminal->"
                     "setWelcome(\"Try any command\");terminal->setAsyncCommandHandler([terminal](const QString "
                     "&command,std::function<void(const QString &,bool)> "
                     "finish){QTimer::singleShot(500,terminal,[finish,command]{finish(\"Done: "
                     "\"+command,false);});});terminal->execute(\"status\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *terminal = new ETerminal(preview);
            terminal->setFixedSize(600, 260);
            preview->addWidget(terminal);
            terminal->setAsyncCommandHandler(
                [terminal](const QString &command, std::function<void(const QString &, bool)> finish)
                { QTimer::singleShot(500, terminal, [finish, command] { finish("Failed: " + command, true); }); });
            terminal->execute("status");
            cases.append(
                {tr("PrimeTerminalCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *terminal = new "
                     "ETerminal(preview);terminal->setFixedSize(600,260);preview->addWidget(terminal);\nterminal->"
                     "setAsyncCommandHandler([terminal](const QString &command,std::function<void(const QString "
                     "&,bool)> finish){QTimer::singleShot(500,terminal,[finish,command]{finish(\"Failed: "
                     "\"+command,true);});});terminal->execute(\"status\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *terminal = new ETerminal(preview);
            terminal->setFixedSize(600, 260);
            preview->addWidget(terminal);
            terminal->setPrompt("eui >");
            terminal->setHistoryLimit(20);
            terminal->execute("echo Ready");
            cases.append(
                {tr("PrimeTerminalCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *terminal = new "
                     "ETerminal(preview);terminal->setFixedSize(600,260);preview->addWidget(terminal);\nterminal->"
                     "setPrompt(\"eui >\");terminal->setHistoryLimit(20);terminal->execute(\"echo Ready\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EDeferred")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *scroll = new EScrollbar(preview);
            scroll->setFixedSize(360, 180);
            auto *body = new QWidget;
            body->setFixedSize(340, 500);
            auto *hint = new EText(
                chinese ? QStringLiteral("向下滚动查看延迟内容") : QString("Scroll down to load content"), body);
            hint->setGeometry(12, 16, 320, 32);
            auto *deferred = new EDeferred(body);
            deferred->setGeometry(0, 240, 320, 100);
            deferred->setPlaceholderHeight(100);
            deferred->setFactory(
                [chinese]
                {
                    auto *text = new EText(chinese ? QStringLiteral("内容已进入视口并加载")
                                                   : QString("Content loaded in the viewport"));
                    text->setAlignment(Qt::AlignCenter);
                    return text;
                });
            scroll->setWidget(body);
            preview->addWidget(scroll);
            auto *show = new EButton(chinese ? QStringLiteral("滚动到内容") : QString("Scroll to content"), preview);
            preview->addWidget(show);
            QObject::connect(
                show, &EButton::clicked, scroll, [scroll] { scroll->setScrollTop(scroll->scrollTop() > 0 ? 0 : 220); });
            cases.append({tr("PrimeDeferredCase1"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new "
                              "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                              "*scroll = new EScrollbar(preview);scroll->setFixedSize(360,180);auto *body = new "
                              "QWidget;body->setFixedSize(340,500);auto *hint = new EText(chinese ? "
                              "QStringLiteral(\"向下滚动查看延迟内容\") : QString(\"Scroll down to load "
                              "content\"),body);hint->setGeometry(12,16,320,32);auto *deferred = new "
                              "EDeferred(body);deferred->setGeometry(0,240,320,100);deferred->setPlaceholderHeight(100)"
                              ";deferred->setFactory([chinese]{auto *text = new EText(chinese ? "
                              "QStringLiteral(\"内容已进入视口并加载\") : QString(\"Content loaded in the "
                              "viewport\"));text->setAlignment(Qt::AlignCenter);return "
                              "text;});scroll->setWidget(body);preview->addWidget(scroll);auto *show = new "
                              "EButton(chinese ? QStringLiteral(\"滚动到内容\") : QString(\"Scroll to "
                              "content\"),preview);preview->addWidget(show);QObject::connect(show,&EButton::clicked,"
                              "scroll,[scroll]{scroll->setScrollTop(scroll->scrollTop()>0 ? 0 : 220);});\n")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *scroll = new EScrollbar(preview);
            scroll->setFixedSize(360, 180);
            auto *body = new QWidget;
            body->setFixedSize(340, 500);
            auto *hint = new EText(
                chinese ? QStringLiteral("向下滚动查看延迟内容") : QString("Scroll down to load content"), body);
            hint->setGeometry(12, 16, 320, 32);
            auto *deferred = new EDeferred(body);
            deferred->setGeometry(0, 240, 320, 100);
            deferred->setPlaceholderHeight(100);
            deferred->setFactory(
                [chinese]
                {
                    auto *text = new EText(chinese ? QStringLiteral("内容已进入视口并加载")
                                                   : QString("Content loaded in the viewport"));
                    text->setAlignment(Qt::AlignCenter);
                    return text;
                });
            scroll->setWidget(body);
            preview->addWidget(scroll);
            auto *show = new EButton(chinese ? QStringLiteral("滚动到内容") : QString("Scroll to content"), preview);
            preview->addWidget(show);
            QObject::connect(
                show, &EButton::clicked, scroll, [scroll] { scroll->setScrollTop(scroll->scrollTop() > 0 ? 0 : 220); });
            deferred->setOnce(false);
            cases.append(
                {tr("PrimeDeferredCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *scroll = new "
                     "EScrollbar(preview);scroll->setFixedSize(360,180);auto *body = new "
                     "QWidget;body->setFixedSize(340,500);auto *hint = new EText(chinese ? "
                     "QStringLiteral(\"向下滚动查看延迟内容\") : QString(\"Scroll down to load "
                     "content\"),body);hint->setGeometry(12,16,320,32);auto *deferred = new "
                     "EDeferred(body);deferred->setGeometry(0,240,320,100);deferred->setPlaceholderHeight(100);"
                     "deferred->setFactory([chinese]{auto *text = new EText(chinese ? "
                     "QStringLiteral(\"内容已进入视口并加载\") : QString(\"Content loaded in the "
                     "viewport\"));text->setAlignment(Qt::AlignCenter);return "
                     "text;});scroll->setWidget(body);preview->addWidget(scroll);auto *show = new EButton(chinese ? "
                     "QStringLiteral(\"滚动到内容\") : QString(\"Scroll to "
                     "content\"),preview);preview->addWidget(show);QObject::connect(show,&EButton::clicked,scroll,["
                     "scroll]{scroll->setScrollTop(scroll->scrollTop()>0 ? 0 : 220);});\ndeferred->setOnce(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *scroll = new EScrollbar(preview);
            scroll->setFixedSize(360, 180);
            auto *body = new QWidget;
            body->setFixedSize(340, 500);
            auto *hint = new EText(
                chinese ? QStringLiteral("向下滚动查看延迟内容") : QString("Scroll down to load content"), body);
            hint->setGeometry(12, 16, 320, 32);
            auto *deferred = new EDeferred(body);
            deferred->setGeometry(0, 240, 320, 100);
            deferred->setPlaceholderHeight(100);
            deferred->setFactory(
                [chinese]
                {
                    auto *text = new EText(chinese ? QStringLiteral("内容已进入视口并加载")
                                                   : QString("Content loaded in the viewport"));
                    text->setAlignment(Qt::AlignCenter);
                    return text;
                });
            scroll->setWidget(body);
            preview->addWidget(scroll);
            auto *show = new EButton(chinese ? QStringLiteral("滚动到内容") : QString("Scroll to content"), preview);
            preview->addWidget(show);
            QObject::connect(
                show, &EButton::clicked, scroll, [scroll] { scroll->setScrollTop(scroll->scrollTop() > 0 ? 0 : 220); });
            deferred->setOnce(true);
            cases.append(
                {tr("PrimeDeferredCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *scroll = new "
                     "EScrollbar(preview);scroll->setFixedSize(360,180);auto *body = new "
                     "QWidget;body->setFixedSize(340,500);auto *hint = new EText(chinese ? "
                     "QStringLiteral(\"向下滚动查看延迟内容\") : QString(\"Scroll down to load "
                     "content\"),body);hint->setGeometry(12,16,320,32);auto *deferred = new "
                     "EDeferred(body);deferred->setGeometry(0,240,320,100);deferred->setPlaceholderHeight(100);"
                     "deferred->setFactory([chinese]{auto *text = new EText(chinese ? "
                     "QStringLiteral(\"内容已进入视口并加载\") : QString(\"Content loaded in the "
                     "viewport\"));text->setAlignment(Qt::AlignCenter);return "
                     "text;});scroll->setWidget(body);preview->addWidget(scroll);auto *show = new EButton(chinese ? "
                     "QStringLiteral(\"滚动到内容\") : QString(\"Scroll to "
                     "content\"),preview);preview->addWidget(show);QObject::connect(show,&EButton::clicked,scroll,["
                     "scroll]{scroll->setScrollTop(scroll->scrollTop()>0 ? 0 : 220);});\ndeferred->setOnce(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *scroll = new EScrollbar(preview);
            scroll->setFixedSize(360, 180);
            auto *body = new QWidget;
            body->setFixedSize(340, 500);
            auto *hint = new EText(
                chinese ? QStringLiteral("向下滚动查看延迟内容") : QString("Scroll down to load content"), body);
            hint->setGeometry(12, 16, 320, 32);
            auto *deferred = new EDeferred(body);
            deferred->setGeometry(0, 240, 320, 100);
            deferred->setPlaceholderHeight(100);
            deferred->setFactory(
                [chinese]
                {
                    auto *text = new EText(chinese ? QStringLiteral("内容已进入视口并加载")
                                                   : QString("Content loaded in the viewport"));
                    text->setAlignment(Qt::AlignCenter);
                    return text;
                });
            scroll->setWidget(body);
            preview->addWidget(scroll);
            auto *show = new EButton(chinese ? QStringLiteral("滚动到内容") : QString("Scroll to content"), preview);
            preview->addWidget(show);
            QObject::connect(
                show, &EButton::clicked, scroll, [scroll] { scroll->setScrollTop(scroll->scrollTop() > 0 ? 0 : 220); });
            deferred->setViewport(scroll->viewport());
            deferred->setAsynchronous(true);
            cases.append({tr("PrimeDeferredCase4"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new "
                              "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                              "*scroll = new EScrollbar(preview);scroll->setFixedSize(360,180);auto *body = new "
                              "QWidget;body->setFixedSize(340,500);auto *hint = new EText(chinese ? "
                              "QStringLiteral(\"向下滚动查看延迟内容\") : QString(\"Scroll down to load "
                              "content\"),body);hint->setGeometry(12,16,320,32);auto *deferred = new "
                              "EDeferred(body);deferred->setGeometry(0,240,320,100);deferred->setPlaceholderHeight(100)"
                              ";deferred->setFactory([chinese]{auto *text = new EText(chinese ? "
                              "QStringLiteral(\"内容已进入视口并加载\") : QString(\"Content loaded in the "
                              "viewport\"));text->setAlignment(Qt::AlignCenter);return "
                              "text;});scroll->setWidget(body);preview->addWidget(scroll);auto *show = new "
                              "EButton(chinese ? QStringLiteral(\"滚动到内容\") : QString(\"Scroll to "
                              "content\"),preview);preview->addWidget(show);QObject::connect(show,&EButton::clicked,"
                              "scroll,[scroll]{scroll->setScrollTop(scroll->scrollTop()>0 ? 0 : "
                              "220);});\ndeferred->setViewport(scroll->viewport());deferred->setAsynchronous(true);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *scroll = new EScrollbar(preview);
            scroll->setFixedSize(360, 180);
            auto *body = new QWidget;
            body->setFixedSize(340, 500);
            auto *hint = new EText(
                chinese ? QStringLiteral("向下滚动查看延迟内容") : QString("Scroll down to load content"), body);
            hint->setGeometry(12, 16, 320, 32);
            auto *deferred = new EDeferred(body);
            deferred->setGeometry(0, 240, 320, 100);
            deferred->setPlaceholderHeight(100);
            deferred->setFactory(
                [chinese]
                {
                    auto *text = new EText(chinese ? QStringLiteral("内容已进入视口并加载")
                                                   : QString("Content loaded in the viewport"));
                    text->setAlignment(Qt::AlignCenter);
                    return text;
                });
            scroll->setWidget(body);
            preview->addWidget(scroll);
            auto *show = new EButton(chinese ? QStringLiteral("滚动到内容") : QString("Scroll to content"), preview);
            preview->addWidget(show);
            QObject::connect(
                show, &EButton::clicked, scroll, [scroll] { scroll->setScrollTop(scroll->scrollTop() > 0 ? 0 : 220); });
            deferred->setMargin(80);
            cases.append(
                {tr("PrimeDeferredCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *scroll = new "
                     "EScrollbar(preview);scroll->setFixedSize(360,180);auto *body = new "
                     "QWidget;body->setFixedSize(340,500);auto *hint = new EText(chinese ? "
                     "QStringLiteral(\"向下滚动查看延迟内容\") : QString(\"Scroll down to load "
                     "content\"),body);hint->setGeometry(12,16,320,32);auto *deferred = new "
                     "EDeferred(body);deferred->setGeometry(0,240,320,100);deferred->setPlaceholderHeight(100);"
                     "deferred->setFactory([chinese]{auto *text = new EText(chinese ? "
                     "QStringLiteral(\"内容已进入视口并加载\") : QString(\"Content loaded in the "
                     "viewport\"));text->setAlignment(Qt::AlignCenter);return "
                     "text;});scroll->setWidget(body);preview->addWidget(scroll);auto *show = new EButton(chinese ? "
                     "QStringLiteral(\"滚动到内容\") : QString(\"Scroll to "
                     "content\"),preview);preview->addWidget(show);QObject::connect(show,&EButton::clicked,scroll,["
                     "scroll]{scroll->setScrollTop(scroll->scrollTop()>0 ? 0 : 220);});\ndeferred->setMargin(80);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EInfiniteScroll")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *scroll = new EInfiniteScroll(preview);
            scroll->setFixedSize(360, 260);
            QVariantList rows;
            for (int index = 0; index < 8; ++index)
                rows.append(QString("Item %1").arg(index + 1));
            scroll->setModel(rows);
            preview->addWidget(scroll);
            scroll->setDelay(800);
            scroll->setDistance(72);
            QObject::connect(scroll,
                             &EInfiniteScroll::loadMore,
                             scroll,
                             [scroll]
                             {
                                 QTimer::singleShot(500,
                                                    scroll,
                                                    [scroll]
                                                    {
                                                        QVariantList next;
                                                        const int count = scroll->model().size();
                                                        for (int index = 0; index < 5; ++index)
                                                            next.append(QString("Item %1").arg(count + index + 1));
                                                        scroll->appendItems(next);
                                                        scroll->finishLoad(scroll->model().size() >= 28);
                                                    });
                             });
            cases.append(
                {tr("ThrottledLoadingAndExplicitCompletion"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *scroll = new "
                     "EInfiniteScroll(preview);scroll->setFixedSize(360,260);QVariantList rows;for(int "
                     "index=0;index<8;++index)rows.append(QString(\"Item "
                     "%1\").arg(index+1));scroll->setModel(rows);preview->addWidget(scroll);\nscroll->setDelay(800);"
                     "scroll->setDistance(72);QObject::connect(scroll,&EInfiniteScroll::loadMore,scroll,[scroll]{"
                     "QTimer::singleShot(500,scroll,[scroll]{QVariantList next;const int "
                     "count=scroll->model().size();for(int index=0;index<5;++index)next.append(QString(\"Item "
                     "%1\").arg(count+index+1));scroll->appendItems(next);scroll->finishLoad(scroll->model().size()>="
                     "28);});});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *scroll = new EInfiniteScroll(preview);
            scroll->setFixedSize(360, 260);
            QVariantList rows;
            for (int index = 0; index < 8; ++index)
                rows.append(QString("Item %1").arg(index + 1));
            scroll->setModel(rows);
            preview->addWidget(scroll);
            QObject::connect(scroll,
                             &EInfiniteScroll::loadMore,
                             scroll,
                             [scroll]
                             {
                                 QTimer::singleShot(500,
                                                    scroll,
                                                    [scroll]
                                                    {
                                                        QVariantList next;
                                                        const int count = scroll->model().size();
                                                        for (int index = 0; index < 5; ++index)
                                                            next.append(QString("Item %1").arg(count + index + 1));
                                                        scroll->appendItems(next);
                                                        scroll->finishLoad(scroll->model().size() >= 28);
                                                    });
                             });
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include "
                                   "<QJsonArray>\n#include <QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing "
                                   "namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                                   "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                                   "*scroll = new EInfiniteScroll(preview);scroll->setFixedSize(360,260);QVariantList "
                                   "rows;for(int index=0;index<8;++index)rows.append(QString(\"Item "
                                   "%1\").arg(index+1));scroll->setModel(rows);preview->addWidget(scroll);\nQObject::"
                                   "connect(scroll,&EInfiniteScroll::loadMore,scroll,[scroll]{QTimer::singleShot(500,"
                                   "scroll,[scroll]{QVariantList next;const int count=scroll->model().size();for(int "
                                   "index=0;index<5;++index)next.append(QString(\"Item "
                                   "%1\").arg(count+index+1));scroll->appendItems(next);scroll->finishLoad(scroll->"
                                   "model().size()>=28);});});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *scroll = new EInfiniteScroll(preview);
            scroll->setFixedSize(360, 260);
            QVariantList rows;
            for (int index = 0; index < 8; ++index)
                rows.append(QString("Item %1").arg(index + 1));
            scroll->setModel(rows);
            preview->addWidget(scroll);
            scroll->setImmediate(false);
            QObject::connect(scroll,
                             &EInfiniteScroll::loadMore,
                             scroll,
                             [scroll]
                             {
                                 QTimer::singleShot(500,
                                                    scroll,
                                                    [scroll]
                                                    {
                                                        QVariantList next;
                                                        const int count = scroll->model().size();
                                                        for (int index = 0; index < 5; ++index)
                                                            next.append(QString("Item %1").arg(count + index + 1));
                                                        scroll->appendItems(next);
                                                        scroll->finishLoad(scroll->model().size() >= 28);
                                                    });
                             });
            cases.append({tr("LoadOnScroll"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new "
                              "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                              "*scroll = new EInfiniteScroll(preview);scroll->setFixedSize(360,260);QVariantList "
                              "rows;for(int index=0;index<8;++index)rows.append(QString(\"Item "
                              "%1\").arg(index+1));scroll->setModel(rows);preview->addWidget(scroll);\nscroll->"
                              "setImmediate(false);QObject::connect(scroll,&EInfiniteScroll::loadMore,scroll,[scroll]{"
                              "QTimer::singleShot(500,scroll,[scroll]{QVariantList next;const int "
                              "count=scroll->model().size();for(int index=0;index<5;++index)next.append(QString(\"Item "
                              "%1\").arg(count+index+1));scroll->appendItems(next);scroll->finishLoad(scroll->model()."
                              "size()>=28);});});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *scroll = new EInfiniteScroll(preview);
            scroll->setFixedSize(360, 260);
            QVariantList rows;
            for (int index = 0; index < 8; ++index)
                rows.append(QString("Item %1").arg(index + 1));
            scroll->setModel(rows);
            preview->addWidget(scroll);
            scroll->finishLoad(true);
            cases.append(
                {tr("FinishedList"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include "
                                   "<QJsonArray>\n#include <QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing "
                                   "namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                                   "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                                   "*scroll = new EInfiniteScroll(preview);scroll->setFixedSize(360,260);QVariantList "
                                   "rows;for(int index=0;index<8;++index)rows.append(QString(\"Item "
                                   "%1\").arg(index+1));scroll->setModel(rows);preview->addWidget(scroll);\nscroll->"
                                   "finishLoad(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *scroll = new EInfiniteScroll(preview);
            scroll->setFixedSize(360, 260);
            QVariantList rows;
            for (int index = 0; index < 8; ++index)
                rows.append(QString("Item %1").arg(index + 1));
            scroll->setModel(rows);
            preview->addWidget(scroll);
            scroll->setLoading(true);
            cases.append(
                {tr("LoadingList"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include "
                                   "<QJsonArray>\n#include <QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing "
                                   "namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                                   "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                                   "*scroll = new EInfiniteScroll(preview);scroll->setFixedSize(360,260);QVariantList "
                                   "rows;for(int index=0;index<8;++index)rows.append(QString(\"Item "
                                   "%1\").arg(index+1));scroll->setModel(rows);preview->addWidget(scroll);\nscroll->"
                                   "setLoading(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EChart")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *chart = new EChart(preview);
            chart->setMinimumHeight(260);
            chart->setModel({12, 28, 18, 42, 32, 54, 38});
            preview->addWidget(chart);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\n"
                     "preview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *chart = new EChart(preview);\n"
                     "chart->setMinimumHeight(260);\nchart->setModel({12, 28, 18, 42, 32, 54, 38});\n"
                     "preview->addWidget(chart);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *chart = new EChart(preview);
            chart->setFixedHeight(220);
            chart->setMaximumWidth(640);
            chart->setModel({QVariantMap{{"label", "Mon"}, {"value", 30}},
                             QVariantMap{{"label", "Tue"}, {"value", 55}},
                             QVariantMap{{"label", "Wed"}, {"value", 42}},
                             QVariantMap{{"label", "Thu"}, {"value", 80}}});
            chart->setType(EChart::Area);
            chart->setColor(QColor("#67c23a"));
            preview->addWidget(chart);
            cases.append(
                {tr("AreaChart"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\n"
                     "preview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *chart = new EChart(preview);\n"
                     "chart->setFixedHeight(220);\nchart->setMaximumWidth(640);\n"
                     "chart->setModel({QVariantMap{{\"label\", \"Mon\"}, {\"value\", 30}},\n                 "
                     "QVariantMap{{\"label\", \"Tue\"}, {\"value\", 55}},\n                 QVariantMap{{\"label\", "
                     "\"Wed\"}, {\"value\", 42}},\n                 QVariantMap{{\"label\", \"Thu\"}, {\"value\", "
                     "80}}});\nchart->setType(EChart::Area);\nchart->setColor(QColor(\"#67c23a\"));\n"
                     "preview->addWidget(chart);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *chart = new EChart(preview);
            chart->setFixedHeight(220);
            chart->setMaximumWidth(640);
            chart->setModel({QVariantMap{{"label", "Mon"}, {"value", 30}},
                             QVariantMap{{"label", "Tue"}, {"value", 55}},
                             QVariantMap{{"label", "Wed"}, {"value", 42}},
                             QVariantMap{{"label", "Thu"}, {"value", 80}}});
            chart->setType(EChart::Bar);
            chart->setColor(QColor("#e6a23c"));
            preview->addWidget(chart);
            cases.append(
                {tr("BarChart2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\n"
                     "preview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *chart = new EChart(preview);\n"
                     "chart->setFixedHeight(220);\nchart->setMaximumWidth(640);\n"
                     "chart->setModel({QVariantMap{{\"label\", \"Mon\"}, {\"value\", 30}},\n                 "
                     "QVariantMap{{\"label\", \"Tue\"}, {\"value\", 55}},\n                 QVariantMap{{\"label\", "
                     "\"Wed\"}, {\"value\", 42}},\n                 QVariantMap{{\"label\", \"Thu\"}, {\"value\", "
                     "80}}});\nchart->setType(EChart::Bar);\nchart->setColor(QColor(\"#e6a23c\"));\n"
                     "preview->addWidget(chart);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *chart = new EChart(preview);
            chart->setFixedHeight(220);
            chart->setMaximumWidth(640);
            chart->setModel({});
            preview->addWidget(chart);
            cases.append(
                {tr("EmptyChart"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\n"
                     "preview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *chart = new EChart(preview);\n"
                     "chart->setFixedHeight(220);\nchart->setMaximumWidth(640);\nchart->setModel({});\n"
                     "preview->addWidget(chart);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *chart = new EChart(preview);
            chart->setFixedHeight(220);
            chart->setMaximumWidth(640);
            chart->setModel({QVariantMap{{"label", "Mon"}, {"value", 30}},
                             QVariantMap{{"label", "Tue"}, {"value", 55}},
                             QVariantMap{{"label", "Wed"}, {"value", 42}},
                             QVariantMap{{"label", "Thu"}, {"value", 80}}});
            preview->addWidget(chart);
            auto *button = new EButton(chinese ? QStringLiteral("更新数据") : QString("Update data"), preview);
            preview->addWidget(button);
            QObject::connect(button,
                             &EButton::clicked,
                             chart,
                             [chart]
                             {
                                 chart->setModel({QVariantMap{{"label", "Mon"}, {"value", 80}},
                                                  QVariantMap{{"label", "Tue"}, {"value", 30}},
                                                  QVariantMap{{"label", "Wed"}, {"value", 65}},
                                                  QVariantMap{{"label", "Thu"}, {"value", 45}}});
                             });
            cases.append(
                {tr("ChartUpdates"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new EContainer(parent);\n"
                     "preview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *chart = new EChart(preview);\n"
                     "chart->setFixedHeight(220);\nchart->setMaximumWidth(640);\n"
                     "chart->setModel({QVariantMap{{\"label\", \"Mon\"}, {\"value\", 30}},\n                 "
                     "QVariantMap{{\"label\", \"Tue\"}, {\"value\", 55}},\n                 QVariantMap{{\"label\", "
                     "\"Wed\"}, {\"value\", 42}},\n                 QVariantMap{{\"label\", \"Thu\"}, {\"value\", "
                     "80}}});\npreview->addWidget(chart);\nauto *button = new EButton(chinese ? "
                     "QStringLiteral(\"更新数据\") : QString(\"Update data\"), preview);\npreview->addWidget(button);\n"
                     "QObject::connect(button,\n                 &EButton::clicked,\n                 "
                     "chart,\n                 [chart]\n                 {\n                     "
                     "chart->setModel({QVariantMap{{\"label\", \"Mon\"}, {\"value\", "
                     "80}},\n                                      QVariantMap{{\"label\", \"Tue\"}, {\"value\", "
                     "30}},\n                                      QVariantMap{{\"label\", \"Wed\"}, {\"value\", "
                     "65}},\n                                      QVariantMap{{\"label\", \"Thu\"}, {\"value\", "
                     "45}}});\n                 });\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EQRCode")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *qr = new EQRCode(preview);
            qr->setFixedSize(180, 180);
            qr->setText("https://example.com/eui");
            preview->addWidget(qr);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *qr = new "
                     "EQRCode(preview);qr->setFixedSize(180,180);qr->setText(\"https://example.com/"
                     "eui\");preview->addWidget(qr);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *row = new ESpace(preview);
            for (int size : {100, 140, 180})
            {
                auto *qr = new EQRCode(row);
                qr->setFixedSize(size, size);
                qr->setText("https://example.com/eui");
                row->addWidget(qr);
            }
            preview->addWidget(row);
            cases.append(
                {tr("QRSizes"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include "
                                   "<QJsonArray>\n#include <QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing "
                                   "namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                                   "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                                   "*row = new ESpace(preview);for(int size:{100,140,180}){auto *qr=new "
                                   "EQRCode(row);qr->setFixedSize(size,size);qr->setText(\"https://example.com/"
                                   "eui\");row->addWidget(qr);}preview->addWidget(row);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *qr = new EQRCode(preview);
            qr->setFixedSize(180, 180);
            qr->setText("https://example.com/eui");
            preview->addWidget(qr);
            qr->setQuietZone(6);
            qr->setColor(QColor("#173958"));
            qr->setBackgroundColor(QColor("#e7f0ff"));
            qr->setText("EUI Design System");
            cases.append(
                {tr("QRColorsAndQuietZone"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *qr = new "
                     "EQRCode(preview);qr->setFixedSize(180,180);qr->setText(\"https://example.com/"
                     "eui\");preview->addWidget(qr);\nqr->setQuietZone(6);qr->setColor(QColor(\"#173958\"));qr->"
                     "setBackgroundColor(QColor(\"#e7f0ff\"));qr->setText(\"EUI Design System\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *row = new ESpace(preview);
            for (int correction = 0; correction < 4; ++correction)
            {
                auto *qr = new EQRCode(row);
                qr->setFixedSize(140, 140);
                qr->setErrorCorrection(correction);
                qr->setText("EUI / Qt Widgets");
                row->addWidget(qr);
            }
            preview->addWidget(row);
            cases.append({tr("ErrorCorrection"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new "
                              "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                              "*row=new ESpace(preview);for(int correction=0;correction<4;++correction){auto *qr=new "
                              "EQRCode(row);qr->setFixedSize(140,140);qr->setErrorCorrection(correction);qr->setText("
                              "\"EUI / Qt Widgets\");row->addWidget(qr);}preview->addWidget(row);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *qr = new EQRCode(preview);
            qr->setFixedSize(180, 180);
            qr->setText("https://example.com/eui");
            preview->addWidget(qr);
            auto *input = new EInput(preview);
            input->setText(qr->text());
            preview->addWidget(input);
            QObject::connect(input, &EInput::textChanged, qr, [qr](const QString &text) { qr->setText(text); });
            cases.append(
                {tr("LiveQRContent"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *qr = new "
                     "EQRCode(preview);qr->setFixedSize(180,180);qr->setText(\"https://example.com/"
                     "eui\");preview->addWidget(qr);\nauto *input=new "
                     "EInput(preview);input->setText(qr->text());preview->addWidget(input);QObject::connect(input,&"
                     "EInput::textChanged,qr,[qr](const QString &text){qr->setText(text);});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ECodeView")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *code = new ECodeView(preview);
            code->setFixedSize(600, 200);
            code->setCode(QString::fromUtf8("import EUI 1.0\n\nEButton {\n    text: \"Hello\"\n}"));
            preview->addWidget(code);
            cases.append(
                {tr("CodeViewBasicExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *code = new "
                     "ECodeView(preview);code->setFixedSize(600,200);code->setCode(QString::fromUtf8(\"import EUI "
                     "1.0\\n\\nEButton {\\n    text: \\\"Hello\\\"\\n}\"));preview->addWidget(code);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *code = new ECodeView(preview);
            code->setFixedSize(600, 200);
            code->setCode(QString::fromUtf8("import EUI 1.0\n\nEButton {\n    text: \"Hello\"\n}"));
            preview->addWidget(code);
            code->setShowLineNumbers(false);
            cases.append(
                {tr("CodeViewNumbersExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *code = new "
                     "ECodeView(preview);code->setFixedSize(600,200);code->setCode(QString::fromUtf8(\"import EUI "
                     "1.0\\n\\nEButton {\\n    text: "
                     "\\\"Hello\\\"\\n}\"));preview->addWidget(code);\ncode->setShowLineNumbers(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *code = new ECodeView(preview);
            code->setFixedSize(600, 200);
            code->setCode(QString::fromUtf8("import EUI 1.0\n\nEButton {\n    text: \"Hello\"\n}"));
            preview->addWidget(code);
            code->setShowCopy(false);
            cases.append(
                {tr("CodeViewCopyExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *code = new "
                     "ECodeView(preview);code->setFixedSize(600,200);code->setCode(QString::fromUtf8(\"import EUI "
                     "1.0\\n\\nEButton {\\n    text: "
                     "\\\"Hello\\\"\\n}\"));preview->addWidget(code);\ncode->setShowCopy(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *code = new ECodeView(preview);
            code->setFixedSize(600, 200);
            code->setCode(QString::fromUtf8("import EUI 1.0\n\nEButton {\n    text: \"Hello\"\n}"));
            preview->addWidget(code);
            code->setLanguage("javascript");
            code->setCode("const items = [1, 2, 3];\nfunction total() {\n    return items.reduce((sum, item) => sum + "
                          "item, 0);\n}");
            code->setSyntaxColors({{"keyword", QColor("#e6a23c")}, {"number", QColor("#67c23a")}});
            cases.append(
                {tr("CodeViewJsExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *code = new "
                     "ECodeView(preview);code->setFixedSize(600,200);code->setCode(QString::fromUtf8(\"import EUI "
                     "1.0\\n\\nEButton {\\n    text: "
                     "\\\"Hello\\\"\\n}\"));preview->addWidget(code);\ncode->setLanguage(\"javascript\");code->setCode("
                     "\"const items = [1, 2, 3];\\nfunction total() {\\n    return items.reduce((sum, item) => sum + "
                     "item, "
                     "0);\\n}\");code->setSyntaxColors({{\"keyword\",QColor(\"#e6a23c\")},{\"number\",QColor(\"#"
                     "67c23a\")}});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *code = new ECodeView(preview);
            code->setFixedSize(600, 200);
            code->setCode(QString::fromUtf8("import EUI 1.0\n\nEButton {\n    text: \"Hello\"\n}"));
            preview->addWidget(code);
            code->setHighlight(false);
            code->setLineHeight(28);
            cases.append(
                {tr("CodeViewPlainExample"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *code = new "
                     "ECodeView(preview);code->setFixedSize(600,200);code->setCode(QString::fromUtf8(\"import EUI "
                     "1.0\\n\\nEButton {\\n    text: "
                     "\\\"Hello\\\"\\n}\"));preview->addWidget(code);\ncode->setHighlight(false);code->setLineHeight("
                     "28);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ETaskBoard")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *board = new ETaskBoard(preview);
            board->setMinimumHeight(380);
            board->setTasks(
                {QVariantMap{{"key", "a"},
                             {"title", chinese ? QStringLiteral("设计系统") : QString("Design system")},
                             {"status", "todo"}},
                 QVariantMap{{"key", "b"},
                             {"title", chinese ? QStringLiteral("实现组件") : QString("Implement components")},
                             {"status", "doing"}},
                 QVariantMap{{"key", "c"},
                             {"title", chinese ? QStringLiteral("建立工程") : QString("Create project")},
                             {"status", "done"}}});
            preview->addWidget(board);
            cases.append(
                {tr("PrimeTaskBoardCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *board = new "
                     "ETaskBoard(preview);board->setMinimumHeight(380);board->setTasks({QVariantMap{{\"key\",\"a\"},{"
                     "\"title\",chinese ? QStringLiteral(\"设计系统\") : QString(\"Design "
                     "system\")},{\"status\",\"todo\"}},QVariantMap{{\"key\",\"b\"},{\"title\",chinese ? "
                     "QStringLiteral(\"实现组件\") : QString(\"Implement "
                     "components\")},{\"status\",\"doing\"}},QVariantMap{{\"key\",\"c\"},{\"title\",chinese ? "
                     "QStringLiteral(\"建立工程\") : QString(\"Create "
                     "project\")},{\"status\",\"done\"}}});preview->addWidget(board);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *board = new ETaskBoard(preview);
            board->setMinimumHeight(380);
            board->setTasks(
                {QVariantMap{{"key", "a"},
                             {"title", chinese ? QStringLiteral("设计系统") : QString("Design system")},
                             {"status", "todo"}},
                 QVariantMap{{"key", "b"},
                             {"title", chinese ? QStringLiteral("实现组件") : QString("Implement components")},
                             {"status", "doing"}},
                 QVariantMap{{"key", "c"},
                             {"title", chinese ? QStringLiteral("建立工程") : QString("Create project")},
                             {"status", "done"}}});
            preview->addWidget(board);
            board->setFilterable(true);
            cases.append(
                {tr("PrimeTaskBoardCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *board = new "
                     "ETaskBoard(preview);board->setMinimumHeight(380);board->setTasks({QVariantMap{{\"key\",\"a\"},{"
                     "\"title\",chinese ? QStringLiteral(\"设计系统\") : QString(\"Design "
                     "system\")},{\"status\",\"todo\"}},QVariantMap{{\"key\",\"b\"},{\"title\",chinese ? "
                     "QStringLiteral(\"实现组件\") : QString(\"Implement "
                     "components\")},{\"status\",\"doing\"}},QVariantMap{{\"key\",\"c\"},{\"title\",chinese ? "
                     "QStringLiteral(\"建立工程\") : QString(\"Create "
                     "project\")},{\"status\",\"done\"}}});preview->addWidget(board);\nboard->setFilterable(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *board = new ETaskBoard(preview);
            board->setMinimumHeight(380);
            board->setTasks(
                {QVariantMap{{"key", "a"},
                             {"title", chinese ? QStringLiteral("设计系统") : QString("Design system")},
                             {"status", "todo"}},
                 QVariantMap{{"key", "b"},
                             {"title", chinese ? QStringLiteral("实现组件") : QString("Implement components")},
                             {"status", "doing"}},
                 QVariantMap{{"key", "c"},
                             {"title", chinese ? QStringLiteral("建立工程") : QString("Create project")},
                             {"status", "done"}}});
            preview->addWidget(board);
            board->setReadOnly(true);
            cases.append(
                {tr("PrimeTaskBoardCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *board = new "
                     "ETaskBoard(preview);board->setMinimumHeight(380);board->setTasks({QVariantMap{{\"key\",\"a\"},{"
                     "\"title\",chinese ? QStringLiteral(\"设计系统\") : QString(\"Design "
                     "system\")},{\"status\",\"todo\"}},QVariantMap{{\"key\",\"b\"},{\"title\",chinese ? "
                     "QStringLiteral(\"实现组件\") : QString(\"Implement "
                     "components\")},{\"status\",\"doing\"}},QVariantMap{{\"key\",\"c\"},{\"title\",chinese ? "
                     "QStringLiteral(\"建立工程\") : QString(\"Create "
                     "project\")},{\"status\",\"done\"}}});preview->addWidget(board);\nboard->setReadOnly(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *board = new ETaskBoard(preview);
            board->setMinimumHeight(380);
            board->setTasks(
                {QVariantMap{{"key", "a"},
                             {"title", chinese ? QStringLiteral("设计系统") : QString("Design system")},
                             {"status", "todo"}},
                 QVariantMap{{"key", "b"},
                             {"title", chinese ? QStringLiteral("实现组件") : QString("Implement components")},
                             {"status", "doing"}},
                 QVariantMap{{"key", "c"},
                             {"title", chinese ? QStringLiteral("建立工程") : QString("Create project")},
                             {"status", "done"}}});
            preview->addWidget(board);
            board->setColumns({QVariantMap{{"key", "todo"}, {"title", "Todo"}},
                               QVariantMap{{"key", "doing"}, {"title", "Doing"}, {"limit", 1}},
                               QVariantMap{{"key", "done"}, {"title", "Done"}}});
            board->setBeforeMove([](const QVariantMap &, const QVariant &status, int) { return status != "done"; });
            auto *hint = new EText(
                chinese ? QStringLiteral("进行中最多一项，已完成列由移动拦截保护。")
                        : QString("Doing is limited to one item; the Done column is protected by a move guard."),
                preview);
            preview->addWidget(hint);
            cases.append(
                {tr("PrimeTaskBoardCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *board = new "
                     "ETaskBoard(preview);board->setMinimumHeight(380);board->setTasks({QVariantMap{{\"key\",\"a\"},{"
                     "\"title\",chinese ? QStringLiteral(\"设计系统\") : QString(\"Design "
                     "system\")},{\"status\",\"todo\"}},QVariantMap{{\"key\",\"b\"},{\"title\",chinese ? "
                     "QStringLiteral(\"实现组件\") : QString(\"Implement "
                     "components\")},{\"status\",\"doing\"}},QVariantMap{{\"key\",\"c\"},{\"title\",chinese ? "
                     "QStringLiteral(\"建立工程\") : QString(\"Create "
                     "project\")},{\"status\",\"done\"}}});preview->addWidget(board);\nboard->setColumns({QVariantMap{{"
                     "\"key\",\"todo\"},{\"title\",\"Todo\"}},QVariantMap{{\"key\",\"doing\"},{\"title\",\"Doing\"},{"
                     "\"limit\",1}},QVariantMap{{\"key\",\"done\"},{\"title\",\"Done\"}}});board->setBeforeMove([]("
                     "const QVariantMap &,const QVariant &status,int){return status!=\"done\";});auto *hint=new "
                     "EText(chinese ? QStringLiteral(\"进行中最多一项，已完成列由移动拦截保护。\") : QString(\"Doing "
                     "is limited to one item; the Done column is protected by a move "
                     "guard.\"),preview);preview->addWidget(hint);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *board = new ETaskBoard(preview);
            board->setMinimumHeight(380);
            board->setTasks(
                {QVariantMap{{"key", "a"},
                             {"title", chinese ? QStringLiteral("设计系统") : QString("Design system")},
                             {"status", "todo"}},
                 QVariantMap{{"key", "b"},
                             {"title", chinese ? QStringLiteral("实现组件") : QString("Implement components")},
                             {"status", "doing"}},
                 QVariantMap{{"key", "c"},
                             {"title", chinese ? QStringLiteral("建立工程") : QString("Create project")},
                             {"status", "done"}}});
            preview->addWidget(board);
            board->setCardFactory(
                [](const QVariantMap &task, QWidget *parent)
                {
                    auto *card = new EContainer(parent);
                    card->addWidget(new EText(task.value("title").toString(), card));
                    auto *tag = new ETag(card);
                    tag->setText(task.value("status").toString());
                    card->addWidget(tag);
                    return card;
                });
            auto *status = new EText(preview);
            preview->addWidget(status);
            QObject::connect(board,
                             &ETaskBoard::taskClicked,
                             status,
                             [status](const QVariantMap &task) { status->setText(task.value("title").toString()); });
            cases.append(
                {tr("PrimeTaskBoardCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *board = new "
                     "ETaskBoard(preview);board->setMinimumHeight(380);board->setTasks({QVariantMap{{\"key\",\"a\"},{"
                     "\"title\",chinese ? QStringLiteral(\"设计系统\") : QString(\"Design "
                     "system\")},{\"status\",\"todo\"}},QVariantMap{{\"key\",\"b\"},{\"title\",chinese ? "
                     "QStringLiteral(\"实现组件\") : QString(\"Implement "
                     "components\")},{\"status\",\"doing\"}},QVariantMap{{\"key\",\"c\"},{\"title\",chinese ? "
                     "QStringLiteral(\"建立工程\") : QString(\"Create "
                     "project\")},{\"status\",\"done\"}}});preview->addWidget(board);\nboard->setCardFactory([](const "
                     "QVariantMap &task,QWidget *parent){auto *card=new EContainer(parent);card->addWidget(new "
                     "EText(task.value(\"title\").toString(),card));auto *tag=new "
                     "ETag(card);tag->setText(task.value(\"status\").toString());card->addWidget(tag);return "
                     "card;});auto *status=new "
                     "EText(preview);preview->addWidget(status);QObject::connect(board,&ETaskBoard::taskClicked,status,"
                     "[status](const QVariantMap &task){status->setText(task.value(\"title\").toString());});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EStatistic")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new ESpace(parent);
            preview->setWrap(false);
            preview->setSpacing(48);
            preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            auto *statistic = new EStatistic(preview);
            statistic->setTitle(chinese ? QStringLiteral("本月收入") : QString("Monthly revenue"));
            statistic->setValue(12680.25);
            statistic->setPrecision(2);
            statistic->setPrefix(QString::fromUtf8("¥ "));
            preview->addWidget(statistic);
            auto *countdown = new EStatistic(preview);
            countdown->setCountdown(true);
            countdown->setFormat("HH:mm:ss");
            countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 3600000);
            countdown->setTitle(chinese ? QStringLiteral("距离下一次更新") : QString("Next update in"));
            preview->addWidget(countdown);
            cases.append({tr("FormattedValuesAndCountdown"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new ESpace(parent);
preview->setWrap(false);
preview->setSpacing(48);
preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *statistic = new EStatistic(preview);
statistic->setTitle(chinese ? QStringLiteral("本月收入") : QString("Monthly revenue"));
statistic->setValue(12680.25);
statistic->setPrecision(2);
statistic->setPrefix(QString::fromUtf8("¥ "));
preview->addWidget(statistic);
auto *countdown = new EStatistic(preview);
countdown->setCountdown(true);
countdown->setFormat("HH:mm:ss");
countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 3600000);
countdown->setTitle(chinese ? QStringLiteral("距离下一次更新") : QString("Next update in"));
preview->addWidget(countdown);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new ESpace(parent);
            preview->setWrap(false);
            preview->setSpacing(48);
            preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            auto *users = new EStatistic(preview);
            users->setTitle(chinese ? QStringLiteral("活跃用户") : QString("Active users"));
            users->setValue(268500);
            preview->addWidget(users);
            auto *sales = new EStatistic(preview);
            sales->setTitle(chinese ? QStringLiteral("今日成交") : QString("Today's sales"));
            sales->setValue(12345.67);
            sales->setPrecision(2);
            sales->setPrefix(chinese ? QStringLiteral("¥ ") : QString("¥ "));
            preview->addWidget(sales);
            auto *completion = new EStatistic(preview);
            completion->setTitle(chinese ? QStringLiteral("完成率") : QString("Completion rate"));
            completion->setValue(98.6);
            completion->setPrecision(1);
            completion->setSuffix(chinese ? QStringLiteral("%") : QString("%"));
            preview->addWidget(completion);
            cases.append({tr("BasicUsage"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new ESpace(parent);
preview->setWrap(false);
preview->setSpacing(48);
preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *users = new EStatistic(preview);
users->setTitle(chinese ? QStringLiteral("活跃用户") : QString("Active users"));
users->setValue(268500);
preview->addWidget(users);
auto *sales = new EStatistic(preview);
sales->setTitle(chinese ? QStringLiteral("今日成交") : QString("Today's sales"));
sales->setValue(12345.67);
sales->setPrecision(2);
sales->setPrefix(chinese ? QStringLiteral("¥ ") : QString("¥ "));
preview->addWidget(sales);
auto *completion = new EStatistic(preview);
completion->setTitle(chinese ? QStringLiteral("完成率") : QString("Completion rate"));
completion->setValue(98.6);
completion->setPrecision(1);
completion->setSuffix(chinese ? QStringLiteral("%") : QString("%"));
preview->addWidget(completion);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview   = new EContainer(parent);
            auto *statistic = new EStatistic(preview);
            statistic->setTitle(chinese ? QStringLiteral("累计金额") : QString("Total amount"));
            statistic->setValue(1234567.89);
            statistic->setPrecision(2);
            statistic->setPrefix("$");
            statistic->setSeparators(",", ".");
            preview->addWidget(statistic);
            cases.append({tr("CurrencyStatistic"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *statistic = new EStatistic(preview);
statistic->setTitle(chinese ? QStringLiteral("累计金额") : QString("Total amount"));
statistic->setValue(1234567.89);
statistic->setPrecision(2);
statistic->setPrefix("$");
statistic->setSeparators(",", ".");
preview->addWidget(statistic);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview   = new EContainer(parent);
            auto *statistic = new EStatistic(preview);
            statistic->setTitle(chinese ? QStringLiteral("总访问量") : QString("Total visits"));
            statistic->setValue(2560000);
            statistic->setFormatter([](const QVariant &value)
                                    { return QString::number(value.toDouble() / 1000000., 'f', 2) + " M"; });
            preview->addWidget(statistic);
            cases.append({tr("FormattedStatistic"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *statistic = new EStatistic(preview);
statistic->setTitle(chinese ? QStringLiteral("总访问量") : QString("Total visits"));
statistic->setValue(2560000);
statistic->setFormatter([](const QVariant &value) { return QString::number(value.toDouble() / 1000000., 'f', 2) + " M"; });
preview->addWidget(statistic);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview   = new EContainer(parent);
            auto *statistic = new EStatistic(preview);
            statistic->setTitle(chinese ? QStringLiteral("完成率") : QString("Completion rate"));
            statistic->setValue(98.6);
            statistic->setPrecision(1);
            statistic->setSuffix("%");
            auto *prefix = new EIcon(statistic);
            prefix->setIconSize(24);
            prefix->setColor(QColor("#67c23a"));
            prefix->setIconSource(int(EIcons::IconType::CHECK));
            statistic->setPrefixWidget(prefix);
            preview->addWidget(statistic);
            cases.append({tr("StatisticSuffix"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *statistic = new EStatistic(preview);
statistic->setTitle(chinese ? QStringLiteral("完成率") : QString("Completion rate"));
statistic->setValue(98.6);
statistic->setPrecision(1);
statistic->setSuffix("%");
auto *prefix = new EIcon(statistic);
prefix->setIconSize(24);
prefix->setColor(QColor("#67c23a"));
prefix->setIconSource(int(EIcons::IconType::CHECK));
statistic->setPrefixWidget(prefix);
preview->addWidget(statistic);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        return cases;
    }
    if (name == "ECountdown")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *countdown = new ECountdown(preview);
            countdown->setTitle(tr("NextUpdateIn"));
            countdown->setFormat("mm:ss");
            countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 600000);
            preview->addWidget(countdown);
            cases.append({tr("StandaloneCountdown"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *countdown = new ECountdown(preview);
countdown->setTitle(QStringLiteral("距离更新"));
countdown->setFormat("mm:ss");
countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 600000);
preview->addWidget(countdown);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *countdown = new ECountdown(preview);
countdown->setTitle(QStringLiteral("Next update in"));
countdown->setFormat("mm:ss");
countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 600000);
preview->addWidget(countdown);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *countdown = new ECountdown(preview);
            countdown->setTitle(tr("Countdown"));
            countdown->setFormat("mm:ss");
            countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 120000);
            preview->addWidget(countdown);
            cases.append({tr("MinuteCountdown"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *countdown = new ECountdown(preview);
countdown->setTitle(QStringLiteral("倒计时"));
countdown->setFormat("mm:ss");
countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 120000);
preview->addWidget(countdown);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *countdown = new ECountdown(preview);
countdown->setTitle(QStringLiteral("Countdown"));
countdown->setFormat("mm:ss");
countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 120000);
preview->addWidget(countdown);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *countdown = new ECountdown(preview);
            countdown->setTitle(tr("WaitingTime"));
            countdown->setFormat("ss");
            countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 15000);
            preview->addWidget(countdown);
            auto *result = new EText(tr("WaitingForTheCountdownToFinish"), preview);
            preview->addWidget(result);
            QObject::connect(countdown, &ECountdown::finish, result, [result, expired = tr("Expired")] { result->setText(expired); });
            cases.append({tr("CountdownCompletion"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *countdown = new ECountdown(preview);
countdown->setTitle(QStringLiteral("等待时间"));
countdown->setFormat("ss");
countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 15000);
preview->addWidget(countdown);
auto *result = new EText(QStringLiteral("等待计时结束"), preview);
preview->addWidget(result);
QObject::connect(countdown, &ECountdown::finish, result, [result, expired = QStringLiteral("已到期")] { result->setText(expired); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *countdown = new ECountdown(preview);
countdown->setTitle(QStringLiteral("Waiting time"));
countdown->setFormat("ss");
countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 15000);
preview->addWidget(countdown);
auto *result = new EText(QStringLiteral("Waiting for the countdown to finish"), preview);
preview->addWidget(result);
QObject::connect(countdown, &ECountdown::finish, result, [result, expired = QStringLiteral("Expired")] { result->setText(expired); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *countdown = new ECountdown(preview);
            countdown->setFormat("mm:ss");
            countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 60000);
            preview->addWidget(countdown);
            auto *restart = new EButton(tr("RestartCountdown2"), preview);
            preview->addWidget(restart);
            QObject::connect(restart, &EButton::clicked, countdown, [countdown] { countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 60000); });
            cases.append({tr("RestartCountdown"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *countdown = new ECountdown(preview);
countdown->setFormat("mm:ss");
countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 60000);
preview->addWidget(countdown);
auto *restart = new EButton(QStringLiteral("重新计时"), preview);
preview->addWidget(restart);
QObject::connect(restart, &EButton::clicked, countdown, [countdown] { countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 60000); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *countdown = new ECountdown(preview);
countdown->setFormat("mm:ss");
countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 60000);
preview->addWidget(countdown);
auto *restart = new EButton(QStringLiteral("Restart countdown"), preview);
preview->addWidget(restart);
QObject::connect(restart, &EButton::clicked, countdown, [countdown] { countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 60000); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *countdown = new ECountdown(preview);
            countdown->setTitle(tr("TimeUntilRelease"));
            countdown->setFormat(tr("DDDaysHHMmSs"));
            countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 93600000);
            preview->addWidget(countdown);
            cases.append({tr("DayCountdown"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *countdown = new ECountdown(preview);
countdown->setTitle(QStringLiteral("距发布还有"));
countdown->setFormat(QStringLiteral("DD [天] HH:mm:ss"));
countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 93600000);
preview->addWidget(countdown);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *countdown = new ECountdown(preview);
countdown->setTitle(QStringLiteral("Time until release"));
countdown->setFormat(QStringLiteral("DD [days] HH:mm:ss"));
countdown->setValue(QDateTime::currentMSecsSinceEpoch() + 93600000);
preview->addWidget(countdown);)CPP"), preview});
        }
        return cases;
    }
    if (name == "ETimeline")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *timeline = new ETimeline(preview);
            timeline->setFixedWidth(600);
            timeline->setMode("alternate");
            timeline->setModel({QVariantMap{{"content", tr("RequirementsConfirmed")}, {"timestamp", "2026-10-01"}, {"placement", "top"}, {"styleType", int(EStyle::Success)}},
                                QVariantMap{{"content", tr("DevelopmentComplete")}, {"timestamp", "2026-10-05"}, {"icon", int(EIcons::IconType::CHECK)}, {"size", "large"}},
                                QVariantMap{{"content", tr("ReadyToRelease")}, {"timestamp", "2026-10-10"}, {"hollow", true}, {"styleType", int(EStyle::Warning)}}});
            preview->addWidget(timeline);
            cases.append({tr("AlternatingLayoutIconsAndTimestampPositions"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *timeline = new ETimeline(preview);
timeline->setFixedWidth(600);
timeline->setMode("alternate");
timeline->setModel({QVariantMap{{"content", QStringLiteral("需求确认")}, {"timestamp", "2026-10-01"}, {"placement", "top"}, {"styleType", int(EStyle::Success)}},
                    QVariantMap{{"content", QStringLiteral("开发完成")}, {"timestamp", "2026-10-05"}, {"icon", int(EIcons::IconType::CHECK)}, {"size", "large"}},
                    QVariantMap{{"content", QStringLiteral("准备发布")}, {"timestamp", "2026-10-10"}, {"hollow", true}, {"styleType", int(EStyle::Warning)}}});
preview->addWidget(timeline);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *timeline = new ETimeline(preview);
timeline->setFixedWidth(600);
timeline->setMode("alternate");
timeline->setModel({QVariantMap{{"content", QStringLiteral("Requirements confirmed")}, {"timestamp", "2026-10-01"}, {"placement", "top"}, {"styleType", int(EStyle::Success)}},
                    QVariantMap{{"content", QStringLiteral("Development complete")}, {"timestamp", "2026-10-05"}, {"icon", int(EIcons::IconType::CHECK)}, {"size", "large"}},
                    QVariantMap{{"content", QStringLiteral("Ready to release")}, {"timestamp", "2026-10-10"}, {"hollow", true}, {"styleType", int(EStyle::Warning)}}});
preview->addWidget(timeline);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *timeline = new ETimeline(preview);
            timeline->setFixedWidth(600);
            timeline->setModel({QVariantMap{{"content", tr("GalleryTimelinePublished")}, {"timestamp", "2026-10-10 12:00"}, {"styleType", int(EStyle::Success)}},
                                QVariantMap{{"content", tr("GalleryTimelineReviewed")}, {"timestamp", "2026-10-10 10:30"}},
                                QVariantMap{{"content", tr("GalleryTimelineCreated")}, {"timestamp", "2026-10-09 09:00"}, {"hollow", true}}});
            preview->addWidget(timeline);
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *timeline = new ETimeline(preview);
timeline->setFixedWidth(600);
timeline->setModel({QVariantMap{{"content", QStringLiteral("发布成功")}, {"timestamp", "2026-10-10 12:00"}, {"styleType", int(EStyle::Success)}},
                    QVariantMap{{"content", QStringLiteral("完成代码检查")}, {"timestamp", "2026-10-10 10:30"}},
                    QVariantMap{{"content", QStringLiteral("创建项目")}, {"timestamp", "2026-10-09 09:00"}, {"hollow", true}}});
preview->addWidget(timeline);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *timeline = new ETimeline(preview);
timeline->setFixedWidth(600);
timeline->setModel({QVariantMap{{"content", QStringLiteral("Published successfully")}, {"timestamp", "2026-10-10 12:00"}, {"styleType", int(EStyle::Success)}},
                    QVariantMap{{"content", QStringLiteral("Code review completed")}, {"timestamp", "2026-10-10 10:30"}},
                    QVariantMap{{"content", QStringLiteral("Project created")}, {"timestamp", "2026-10-09 09:00"}, {"hollow", true}}});
preview->addWidget(timeline);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *timeline = new ETimeline(preview);
            timeline->setFixedWidth(480);
            timeline->setModel({QVariantMap{{"timestamp", "09:00"}, {"content", tr("CreateProject")}, {"styleType", int(EStyle::Primary)}},
                                QVariantMap{{"timestamp", "10:30"}, {"content", tr("DesignCompleted")}, {"styleType", int(EStyle::Success)}},
                                QVariantMap{{"timestamp", "12:00"}, {"content", tr("AwaitingReview")}, {"styleType", int(EStyle::Warning)}}});
            timeline->setMode("alternate");
            preview->addWidget(timeline);
            cases.append({tr("AlternatingTimeline"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *timeline = new ETimeline(preview);
timeline->setFixedWidth(480);
timeline->setModel({QVariantMap{{"timestamp", "09:00"}, {"content", QStringLiteral("创建项目")}, {"styleType", int(EStyle::Primary)}},
                    QVariantMap{{"timestamp", "10:30"}, {"content", QStringLiteral("完成设计")}, {"styleType", int(EStyle::Success)}},
                    QVariantMap{{"timestamp", "12:00"}, {"content", QStringLiteral("等待审核")}, {"styleType", int(EStyle::Warning)}}});
timeline->setMode("alternate");
preview->addWidget(timeline);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *timeline = new ETimeline(preview);
timeline->setFixedWidth(480);
timeline->setModel({QVariantMap{{"timestamp", "09:00"}, {"content", QStringLiteral("Create project")}, {"styleType", int(EStyle::Primary)}},
                    QVariantMap{{"timestamp", "10:30"}, {"content", QStringLiteral("Design completed")}, {"styleType", int(EStyle::Success)}},
                    QVariantMap{{"timestamp", "12:00"}, {"content", QStringLiteral("Awaiting review")}, {"styleType", int(EStyle::Warning)}}});
timeline->setMode("alternate");
preview->addWidget(timeline);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *timeline = new ETimeline(preview);
            timeline->setFixedWidth(480);
            timeline->setReverse(true);
            timeline->setModel({QVariantMap{{"content", tr("PendingReview")}, {"timestamp", "12:00"}, {"hollow", true}, {"size", "large"}, {"styleType", int(EStyle::Warning)}},
                                QVariantMap{{"content", tr("Saved2")}, {"timestamp", "11:00"}, {"icon", int(EIcons::IconType::CHECK)}, {"styleType", int(EStyle::Success)}}});
            preview->addWidget(timeline);
            cases.append({tr("ReverseTimeline"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *timeline = new ETimeline(preview);
timeline->setFixedWidth(480);
timeline->setReverse(true);
timeline->setModel({QVariantMap{{"content", QStringLiteral("待审核")}, {"timestamp", "12:00"}, {"hollow", true}, {"size", "large"}, {"styleType", int(EStyle::Warning)}},
                    QVariantMap{{"content", QStringLiteral("已保存")}, {"timestamp", "11:00"}, {"icon", int(EIcons::IconType::CHECK)}, {"styleType", int(EStyle::Success)}}});
preview->addWidget(timeline);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *timeline = new ETimeline(preview);
timeline->setFixedWidth(480);
timeline->setReverse(true);
timeline->setModel({QVariantMap{{"content", QStringLiteral("Pending review")}, {"timestamp", "12:00"}, {"hollow", true}, {"size", "large"}, {"styleType", int(EStyle::Warning)}},
                    QVariantMap{{"content", QStringLiteral("Saved")}, {"timestamp", "11:00"}, {"icon", int(EIcons::IconType::CHECK)}, {"styleType", int(EStyle::Success)}}});
preview->addWidget(timeline);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *timeline = new ETimeline(preview);
            timeline->setFixedWidth(480);
            timeline->setModel({QVariantMap{{"timestamp", "09:00"}, {"content", tr("CreateProject")}, {"styleType", int(EStyle::Primary)}},
                                QVariantMap{{"timestamp", "10:30"}, {"content", tr("DesignCompleted")}, {"styleType", int(EStyle::Success)}},
                                QVariantMap{{"timestamp", "12:00"}, {"content", tr("AwaitingReview")}, {"styleType", int(EStyle::Warning)}}});
            timeline->setDotFactory([](const QVariantMap &, QWidget *owner) {
                auto *icon = new EIcon(owner);
                icon->setIconSize(20);
                icon->setColor(QColor("#67c23a"));
                icon->setIconSource(int(EIcons::IconType::CHECK));
                return icon;
            });
            preview->addWidget(timeline);
            cases.append({tr("TimelineDots"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *timeline = new ETimeline(preview);
timeline->setFixedWidth(480);
timeline->setModel({QVariantMap{{"timestamp", "09:00"}, {"content", QStringLiteral("创建项目")}, {"styleType", int(EStyle::Primary)}},
                    QVariantMap{{"timestamp", "10:30"}, {"content", QStringLiteral("完成设计")}, {"styleType", int(EStyle::Success)}},
                    QVariantMap{{"timestamp", "12:00"}, {"content", QStringLiteral("等待审核")}, {"styleType", int(EStyle::Warning)}}});
timeline->setDotFactory([](const QVariantMap &, QWidget *owner) {
    auto *icon = new EIcon(owner);
    icon->setIconSize(20);
    icon->setColor(QColor("#67c23a"));
    icon->setIconSource(int(EIcons::IconType::CHECK));
    return icon;
});
preview->addWidget(timeline);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *timeline = new ETimeline(preview);
timeline->setFixedWidth(480);
timeline->setModel({QVariantMap{{"timestamp", "09:00"}, {"content", QStringLiteral("Create project")}, {"styleType", int(EStyle::Primary)}},
                    QVariantMap{{"timestamp", "10:30"}, {"content", QStringLiteral("Design completed")}, {"styleType", int(EStyle::Success)}},
                    QVariantMap{{"timestamp", "12:00"}, {"content", QStringLiteral("Awaiting review")}, {"styleType", int(EStyle::Warning)}}});
timeline->setDotFactory([](const QVariantMap &, QWidget *owner) {
    auto *icon = new EIcon(owner);
    icon->setIconSize(20);
    icon->setColor(QColor("#67c23a"));
    icon->setIconSource(int(EIcons::IconType::CHECK));
    return icon;
});
preview->addWidget(timeline);)CPP"), preview});
        }
        return cases;
    }
    if (name == "ECollapse")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *collapse = new ECollapse(preview);
            collapse->setFixedWidth(600);
            collapse->setExpandIconPosition("left");
            collapse->setModel({QVariantMap{{"name", "overview"}, {"title", tr("ProjectOverview")}, {"content", tr("MultiplePanelsAccordionAndAsyncBeforeCollapseValidation")}},
                                 QVariantMap{{"name", "locked"}, {"title", tr("ChangeBlockedByValidation")}, {"content", tr("ThisPanelRemainsClosed")}},
                                 QVariantMap{{"name", "details"}, {"title", tr("InteractionDetails")}, {"content", tr("TitlesAndContentCanUseComponentDelegates")}}});
            collapse->setActiveNames({"overview"});
            collapse->setBeforeCollapse([](const QString &name, bool) { return name != "locked"; });
            preview->addWidget(collapse);
            cases.append({tr("BeforeChangeValidationAndCustomContent"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *collapse = new ECollapse(preview);
collapse->setFixedWidth(600);
collapse->setExpandIconPosition("left");
collapse->setModel({QVariantMap{{"name", "overview"}, {"title", QStringLiteral("项目概况")}, {"content", QStringLiteral("支持多面板、手风琴和异步 beforeCollapse 校验。")}},
                     QVariantMap{{"name", "locked"}, {"title", QStringLiteral("校验拒绝切换")}, {"content", QStringLiteral("此项不会打开。")}},
                     QVariantMap{{"name", "details"}, {"title", QStringLiteral("交互详情")}, {"content", QStringLiteral("标题和内容可使用 Component delegate。")}}});
collapse->setActiveNames({"overview"});
collapse->setBeforeCollapse([](const QString &name, bool) { return name != "locked"; });
preview->addWidget(collapse);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *collapse = new ECollapse(preview);
collapse->setFixedWidth(600);
collapse->setExpandIconPosition("left");
collapse->setModel({QVariantMap{{"name", "overview"}, {"title", QStringLiteral("Project overview")}, {"content", QStringLiteral("Multiple panels, accordion and async beforeCollapse validation.")}},
                     QVariantMap{{"name", "locked"}, {"title", QStringLiteral("Change blocked by validation")}, {"content", QStringLiteral("This panel remains closed.")}},
                     QVariantMap{{"name", "details"}, {"title", QStringLiteral("Interaction details")}, {"content", QStringLiteral("Titles and content can use Component delegates.")}}});
collapse->setActiveNames({"overview"});
collapse->setBeforeCollapse([](const QString &name, bool) { return name != "locked"; });
preview->addWidget(collapse);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *collapse = new ECollapse(preview);
            collapse->setAccordion(true);
            collapse->setModel({QVariantMap{{"name", "consistency"}, {"title", tr("Consistency")}, {"content", tr("KeepColorsSizesTypographyAndInteractionRules")}},
                                 QVariantMap{{"name", "feedback"}, {"title", tr("Feedback")}, {"content", tr("ProvideClearVisualFeedbackForEveryAction")}},
                                 QVariantMap{{"name", "disabled"}, {"disabled", true}, {"title", tr("DisabledPanel")}, {"content", tr("ThisPanelCannotBeExpanded")}}});
            collapse->setActiveNames({"consistency"});
            preview->addWidget(collapse);
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *collapse = new ECollapse(preview);
collapse->setAccordion(true);
collapse->setModel({QVariantMap{{"name", "consistency"}, {"title", QStringLiteral("一致性")}, {"content", QStringLiteral("颜色、尺寸、排版和交互规则保持一致，让用户快速理解界面。")}},
                     QVariantMap{{"name", "feedback"}, {"title", QStringLiteral("反馈")}, {"content", QStringLiteral("每次操作均提供明确的视觉反馈。")}},
                     QVariantMap{{"name", "disabled"}, {"disabled", true}, {"title", QStringLiteral("禁用面板")}, {"content", QStringLiteral("此项不可展开。")}}});
collapse->setActiveNames({"consistency"});
preview->addWidget(collapse);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *collapse = new ECollapse(preview);
collapse->setAccordion(true);
collapse->setModel({QVariantMap{{"name", "consistency"}, {"title", QStringLiteral("Consistency")}, {"content", QStringLiteral("Keep colors, sizes, typography, and interaction rules consistent so users can understand the interface quickly.")}},
                     QVariantMap{{"name", "feedback"}, {"title", QStringLiteral("Feedback")}, {"content", QStringLiteral("Provide clear visual feedback for every action.")}},
                     QVariantMap{{"name", "disabled"}, {"disabled", true}, {"title", QStringLiteral("Disabled panel")}, {"content", QStringLiteral("This panel cannot be expanded.")}}});
collapse->setActiveNames({"consistency"});
preview->addWidget(collapse);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *collapse = new ECollapse(preview);
            collapse->setFixedWidth(480);
            collapse->setAccordion(true);
            collapse->setModel({QVariantMap{{"name", "design"}, {"title", tr("DesignGuidelines")}, {"content", tr("FontsColorsAndSpacing")}},
                                 QVariantMap{{"name", "dev"}, {"title", tr("DevelopmentGuidelines")}, {"content", tr("QMLAndC")}},
                                 QVariantMap{{"name", "locked"}, {"title", tr("Archived")}, {"disabled", true}}});
            collapse->setActiveNames({"design"});
            preview->addWidget(collapse);
            cases.append({tr("AccordionCollapse"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *collapse = new ECollapse(preview);
collapse->setFixedWidth(480);
collapse->setAccordion(true);
collapse->setModel({QVariantMap{{"name", "design"}, {"title", QStringLiteral("设计规范")}, {"content", QStringLiteral("字体、颜色和间距")}},
                     QVariantMap{{"name", "dev"}, {"title", QStringLiteral("开发规范")}, {"content", QStringLiteral("QML 与 C++")}},
                     QVariantMap{{"name", "locked"}, {"title", QStringLiteral("归档")}, {"disabled", true}}});
collapse->setActiveNames({"design"});
preview->addWidget(collapse);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *collapse = new ECollapse(preview);
collapse->setFixedWidth(480);
collapse->setAccordion(true);
collapse->setModel({QVariantMap{{"name", "design"}, {"title", QStringLiteral("Design guidelines")}, {"content", QStringLiteral("Fonts, colors, and spacing")}},
                     QVariantMap{{"name", "dev"}, {"title", QStringLiteral("Development guidelines")}, {"content", QStringLiteral("QML and C++")}},
                     QVariantMap{{"name", "locked"}, {"title", QStringLiteral("Archived")}, {"disabled", true}}});
collapse->setActiveNames({"design"});
preview->addWidget(collapse);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *collapse = new ECollapse(preview);
            collapse->setFixedWidth(480);
            collapse->setExpandIconPosition("left");
            collapse->setModel({QVariantMap{{"name", "a"}, {"title", tr("BasicInformation")}, {"content", tr("ProjectNameAndDescription")}},
                                 QVariantMap{{"name", "b"}, {"title", tr("AdvancedSettings")}, {"content", tr("ComponentThemeAndConfiguration")}}});
            collapse->setActiveNames({"a", "b"});
            preview->addWidget(collapse);
            cases.append({tr("MultipleExpandedPanels"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *collapse = new ECollapse(preview);
collapse->setFixedWidth(480);
collapse->setExpandIconPosition("left");
collapse->setModel({QVariantMap{{"name", "a"}, {"title", QStringLiteral("基本信息")}, {"content", QStringLiteral("项目名称与描述")}},
                     QVariantMap{{"name", "b"}, {"title", QStringLiteral("高级设置")}, {"content", QStringLiteral("组件主题与配置")}}});
collapse->setActiveNames({"a", "b"});
preview->addWidget(collapse);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *collapse = new ECollapse(preview);
collapse->setFixedWidth(480);
collapse->setExpandIconPosition("left");
collapse->setModel({QVariantMap{{"name", "a"}, {"title", QStringLiteral("Basic information")}, {"content", QStringLiteral("Project name and description")}},
                     QVariantMap{{"name", "b"}, {"title", QStringLiteral("Advanced settings")}, {"content", QStringLiteral("Component theme and configuration")}}});
collapse->setActiveNames({"a", "b"});
preview->addWidget(collapse);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *allow = new ESwitch(preview);
            allow->setChecked(true);
            allow->setText(tr("AllowExpansion"));
            preview->addWidget(allow);
            auto *collapse = new ECollapse(preview);
            collapse->setFixedWidth(480);
            collapse->setModel({QVariantMap{{"name", "a"}, {"title", tr("AdvancedSettings")}, {"content", tr("CheckPermissionsBeforeExpanding")}}});
            collapse->setBeforeCollapse([allow](const QString &, bool) { return allow->isChecked(); });
            preview->addWidget(collapse);
            cases.append({tr("CollapseGuard"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *allow = new ESwitch(preview);
allow->setChecked(true);
allow->setText(QStringLiteral("允许展开"));
preview->addWidget(allow);
auto *collapse = new ECollapse(preview);
collapse->setFixedWidth(480);
collapse->setModel({QVariantMap{{"name", "a"}, {"title", QStringLiteral("高级设置")}, {"content", QStringLiteral("展开前先验证权限。")}}});
collapse->setBeforeCollapse([allow](const QString &, bool) { return allow->isChecked(); });
preview->addWidget(collapse);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *allow = new ESwitch(preview);
allow->setChecked(true);
allow->setText(QStringLiteral("Allow expansion"));
preview->addWidget(allow);
auto *collapse = new ECollapse(preview);
collapse->setFixedWidth(480);
collapse->setModel({QVariantMap{{"name", "a"}, {"title", QStringLiteral("Advanced settings")}, {"content", QStringLiteral("Check permissions before expanding.")}}});
collapse->setBeforeCollapse([allow](const QString &, bool) { return allow->isChecked(); });
preview->addWidget(collapse);)CPP"), preview});
        }
        return cases;
    }
    if (name == "ESegmented")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(12);
            auto *segmented = new ESegmented(preview);
            segmented->setFixedWidth(360);
            segmented->setBlock(true);
            segmented->setModel({QVariantMap{{"label", tr("Day")}, {"value", "day"}},
                                  QVariantMap{{"label", tr("Week")}, {"value", "week"}},
                                  QVariantMap{{"label", tr("Month")}, {"value", "month"}},
                                  QVariantMap{{"label", tr("Year")}, {"value", "year"}, {"disabled", true}}});
            segmented->setValue("day");
            preview->addWidget(segmented);
            auto *value = new EText(tr("CurrentValue") + segmented->value(), preview);
            preview->addWidget(value);
            QObject::connect(segmented, &ESegmented::changed, value, [value, prefix = tr("CurrentValue")](const QString &selected) { value->setText(prefix + selected); });
            cases.append({tr("ValueBindingDisabledOptionsAndKeyboardNavigation"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(12);
auto *segmented = new ESegmented(preview);
segmented->setFixedWidth(360);
segmented->setBlock(true);
segmented->setModel({QVariantMap{{"label", QStringLiteral("日")}, {"value", "day"}},
                      QVariantMap{{"label", QStringLiteral("周")}, {"value", "week"}},
                      QVariantMap{{"label", QStringLiteral("月")}, {"value", "month"}},
                      QVariantMap{{"label", QStringLiteral("年")}, {"value", "year"}, {"disabled", true}}});
segmented->setValue("day");
preview->addWidget(segmented);
auto *value = new EText(QStringLiteral("当前值：") + segmented->value(), preview);
preview->addWidget(value);
QObject::connect(segmented, &ESegmented::changed, value, [value, prefix = QStringLiteral("当前值：")](const QString &selected) { value->setText(prefix + selected); });)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(12);
auto *segmented = new ESegmented(preview);
segmented->setFixedWidth(360);
segmented->setBlock(true);
segmented->setModel({QVariantMap{{"label", QStringLiteral("Day")}, {"value", "day"}},
                      QVariantMap{{"label", QStringLiteral("Week")}, {"value", "week"}},
                      QVariantMap{{"label", QStringLiteral("Month")}, {"value", "month"}},
                      QVariantMap{{"label", QStringLiteral("Year")}, {"value", "year"}, {"disabled", true}}});
segmented->setValue("day");
preview->addWidget(segmented);
auto *value = new EText(QStringLiteral("Current value: ") + segmented->value(), preview);
preview->addWidget(value);
QObject::connect(segmented, &ESegmented::changed, value, [value, prefix = QStringLiteral("Current value: ")](const QString &selected) { value->setText(prefix + selected); });)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setSpacing(20);
            auto *period = new ESegmented(preview);
            period->setOptions({tr("Day"), tr("Week"), tr("Month"), tr("Year")});
            preview->addWidget(period);
            auto *mode = new ESegmented(preview);
            mode->setModel({QVariantMap{{"label", tr("List")}, {"value", "list"}}, QVariantMap{{"label", tr("Grid")}, {"value", "grid"}}, QVariantMap{{"label", tr("Disabled2")}, {"value", "disabled"}, {"disabled", true}}});
            preview->addWidget(mode);
            cases.append({tr("BasicUsage"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *period = new ESegmented(preview);
period->setOptions({QStringLiteral("日"), QStringLiteral("周"), QStringLiteral("月"), QStringLiteral("年")});
preview->addWidget(period);
auto *mode = new ESegmented(preview);
mode->setModel({QVariantMap{{"label", QStringLiteral("列表")}, {"value", "list"}}, QVariantMap{{"label", QStringLiteral("网格")}, {"value", "grid"}}, QVariantMap{{"label", QStringLiteral("禁用")}, {"value", "disabled"}, {"disabled", true}}});
preview->addWidget(mode);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setSpacing(20);
auto *period = new ESegmented(preview);
period->setOptions({QStringLiteral("Day"), QStringLiteral("Week"), QStringLiteral("Month"), QStringLiteral("Year")});
preview->addWidget(period);
auto *mode = new ESegmented(preview);
mode->setModel({QVariantMap{{"label", QStringLiteral("List")}, {"value", "list"}}, QVariantMap{{"label", QStringLiteral("Grid")}, {"value", "grid"}}, QVariantMap{{"label", QStringLiteral("Disabled")}, {"value", "disabled"}, {"disabled", true}}});
preview->addWidget(mode);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *segmented = new ESegmented(preview);
            segmented->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}}, QVariantMap{{"label", "Qt"}, {"value", "qt"}}, QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
            segmented->setFixedWidth(480);
            segmented->setBlock(true);
            preview->addWidget(segmented);
            cases.append({tr("BlockSegmentedControl"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *segmented = new ESegmented(preview);
segmented->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}}, QVariantMap{{"label", "Qt"}, {"value", "qt"}}, QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
segmented->setFixedWidth(480);
segmented->setBlock(true);
preview->addWidget(segmented);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *segmented = new ESegmented(preview);
segmented->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}}, QVariantMap{{"label", "Qt"}, {"value", "qt"}}, QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
segmented->setFixedWidth(480);
segmented->setBlock(true);
preview->addWidget(segmented);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *segmented = new ESegmented(preview);
            segmented->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}}, QVariantMap{{"label", "Qt"}, {"value", "qt"}}, QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
            segmented->setCurrentIndex(1);
            segmented->setDirection(Qt::Vertical);
            preview->addWidget(segmented);
            cases.append({tr("VerticalSegmentedControl"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *segmented = new ESegmented(preview);
segmented->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}}, QVariantMap{{"label", "Qt"}, {"value", "qt"}}, QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
segmented->setCurrentIndex(1);
segmented->setDirection(Qt::Vertical);
preview->addWidget(segmented);)CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *segmented = new ESegmented(preview);
segmented->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}}, QVariantMap{{"label", "Qt"}, {"value", "qt"}}, QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
segmented->setCurrentIndex(1);
segmented->setDirection(Qt::Vertical);
preview->addWidget(segmented);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
            {
                auto *segmented = new ESegmented(preview);
                segmented->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}}, QVariantMap{{"label", "Qt"}, {"value", "qt"}}, QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
                segmented->setSize(size);
                preview->addWidget(segmented);
            }
            cases.append({tr("SegmentSizes"), chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
{
    auto *segmented = new ESegmented(preview);
    segmented->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}}, QVariantMap{{"label", "Qt"}, {"value", "qt"}}, QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
    segmented->setSize(size);
    preview->addWidget(segmented);
})CPP")
                : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
for (const auto size : {ESize::Small, ESize::Medium, ESize::Large})
{
    auto *segmented = new ESegmented(preview);
    segmented->setModel({QVariantMap{{"label", "QML"}, {"value", "qml"}}, QVariantMap{{"label", "Qt"}, {"value", "qt"}}, QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
    segmented->setSize(size);
    preview->addWidget(segmented);
})CPP"), preview});
        }
        return cases;
    }
    if (name == "EImage")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            auto *image   = new EImage(preview);
            image->setFixedSize(240, 160);
            image->setSource(":/example/images/gallery/lake.jpg");
            image->setPreview(true);
            image->setMinScale(.25);
            image->setMaxScale(4);
            image->setShowProgress(true);
            image->setPreviewSrcList({":/example/images/gallery/lake.jpg",
                                      ":/example/images/gallery/neon-red.jpg",
                                      ":/example/images/gallery/neon-purple.jpg",
                                      ":/example/images/gallery/tree.jpg",
                                      ":/example/images/gallery/ocean.jpg"});
            preview->addWidget(image);
            cases.append({tr("MultiplePreviewsZoomRotationAndKeyboardNavigation"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *image = new EImage(preview);
image->setFixedSize(240, 160);
image->setSource(":/example/images/gallery/lake.jpg");
image->setPreview(true);
image->setMinScale(.25);
image->setMaxScale(4);
image->setShowProgress(true);
image->setPreviewSrcList({":/example/images/gallery/lake.jpg", ":/example/images/gallery/neon-red.jpg", ":/example/images/gallery/neon-purple.jpg", ":/example/images/gallery/tree.jpg", ":/example/images/gallery/ocean.jpg"});
preview->addWidget(image);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new ESpace(parent);
            preview->setWrap(false);
            preview->setSpacing(16);
            preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            auto *image = new EImage(preview);
            image->setFixedSize(200, 160);
            image->setPreview(true);
            image->setSource(":/example/images/gallery/lake.jpg");
            preview->addWidget(image);
            auto *empty = new EImage(preview);
            empty->setFixedSize(200, 160);
            empty->setErrorText(chinese ? QStringLiteral("请设置图片来源") : QString("Set an image source"));
            preview->addWidget(empty);
            cases.append({tr("BasicUsage"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new ESpace(parent);
preview->setWrap(false);
preview->setSpacing(16);
preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *image = new EImage(preview);
image->setFixedSize(200, 160);
image->setPreview(true);
image->setSource(":/example/images/gallery/lake.jpg");
preview->addWidget(image);
auto *empty = new EImage(preview);
empty->setFixedSize(200, 160);
empty->setErrorText(chinese ? QStringLiteral("请设置图片来源") : QString("Set an image source"));
preview->addWidget(empty);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new ESpace(parent);
            for (int mode : {int(EImage::PreserveAspectFit), int(EImage::PreserveAspectCrop), int(EImage::Stretch)})
            {
                auto *image = new EImage(preview);
                image->setFixedSize(140, 100);
                image->setFillMode(mode);
                image->setSource(":/example/images/gallery/tree.jpg");
                preview->addWidget(image);
            }
            cases.append({tr("ImageFitModes"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new ESpace(parent);
for (int mode : {int(EImage::PreserveAspectFit), int(EImage::PreserveAspectCrop), int(EImage::Stretch)})
{
    auto *image = new EImage(preview);
    image->setFixedSize(140, 100);
    image->setFillMode(mode);
    image->setSource(":/example/images/gallery/tree.jpg");
    preview->addWidget(image);
}
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setFixedWidth(240);
            preview->setSpacing(12);
            auto *image = new EImage(preview);
            image->setFixedSize(240, 140);
            image->setErrorText(chinese ? QStringLiteral("图片不可用") : QString("Image unavailable"));
            image->setSource(":/example/images/gallery/lake.jpg");
            preview->addWidget(image);
            auto *fail =
                new EButton(chinese ? QStringLiteral("模拟图片加载失败") : QString("Simulate image error"), preview);
            preview->addWidget(fail);
            QObject::connect(
                fail, &EButton::clicked, image, [image] { image->setSource(":/example/missing-image.png"); });
            cases.append({tr("ImageError"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setFixedWidth(240);
preview->setSpacing(12);
auto *image = new EImage(preview);
image->setFixedSize(240, 140);
image->setErrorText(chinese ? QStringLiteral("图片不可用") : QString("Image unavailable"));
image->setSource(":/example/images/gallery/lake.jpg");
preview->addWidget(image);
auto *fail = new EButton(chinese ? QStringLiteral("模拟图片加载失败") : QString("Simulate image error"), preview);
preview->addWidget(fail);
QObject::connect(fail, &EButton::clicked, image, [image] { image->setSource(":/example/missing-image.png"); });
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *image   = new EImage(preview);
            image->setFixedSize(180, 140);
            image->setSource(":/example/images/gallery/lake.jpg");
            image->setPreview(true);
            image->setMinScale(.5);
            image->setMaxScale(3);
            image->setZoomRate(1.2);
            image->setPreviewSrcList({":/example/images/gallery/lake.jpg",
                                      ":/example/images/gallery/neon-red.jpg",
                                      ":/example/images/gallery/neon-purple.jpg",
                                      ":/example/images/gallery/tree.jpg",
                                      ":/example/images/gallery/ocean.jpg"});
            preview->addWidget(image);
            cases.append({tr("ImagePreview"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *image = new EImage(preview);
image->setFixedSize(180, 140);
image->setSource(":/example/images/gallery/lake.jpg");
image->setPreview(true);
image->setMinScale(.5);
image->setMaxScale(3);
image->setZoomRate(1.2);
image->setPreviewSrcList({":/example/images/gallery/lake.jpg", ":/example/images/gallery/neon-red.jpg", ":/example/images/gallery/neon-purple.jpg", ":/example/images/gallery/tree.jpg", ":/example/images/gallery/ocean.jpg"});
preview->addWidget(image);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *image   = new EImage(preview);
            image->setFixedSize(260, 160);
            image->setSource(":/example/images/gallery/lake.jpg");
            image->setPreview(true);
            image->setShowThumbnails(true);
            image->setPreviewSrcList({":/example/images/gallery/lake.jpg",
                                      ":/example/images/gallery/neon-red.jpg",
                                      ":/example/images/gallery/neon-purple.jpg",
                                      ":/example/images/gallery/tree.jpg",
                                      ":/example/images/gallery/ocean.jpg"});
            preview->addWidget(image);
            cases.append({tr("PrimeImageCase1"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *image = new EImage(preview);
image->setFixedSize(260, 160);
image->setSource(":/example/images/gallery/lake.jpg");
image->setPreview(true);
image->setShowThumbnails(true);
image->setPreviewSrcList({":/example/images/gallery/lake.jpg", ":/example/images/gallery/neon-red.jpg", ":/example/images/gallery/neon-purple.jpg", ":/example/images/gallery/tree.jpg", ":/example/images/gallery/ocean.jpg"});
preview->addWidget(image);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *image   = new EImage(preview);
            image->setFixedSize(260, 160);
            image->setSource(":/example/images/gallery/lake.jpg");
            image->setPreview(true);
            image->setShowThumbnails(true);
            image->setAllowDownload(false);
            image->setPreviewSrcList({":/example/images/gallery/lake.jpg",
                                      ":/example/images/gallery/neon-red.jpg",
                                      ":/example/images/gallery/neon-purple.jpg",
                                      ":/example/images/gallery/tree.jpg",
                                      ":/example/images/gallery/ocean.jpg"});
            preview->addWidget(image);
            cases.append({tr("PrimeImageCase2"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *image = new EImage(preview);
image->setFixedSize(260, 160);
image->setSource(":/example/images/gallery/lake.jpg");
image->setPreview(true);
image->setShowThumbnails(true);
image->setAllowDownload(false);
image->setPreviewSrcList({":/example/images/gallery/lake.jpg", ":/example/images/gallery/neon-red.jpg", ":/example/images/gallery/neon-purple.jpg", ":/example/images/gallery/tree.jpg", ":/example/images/gallery/ocean.jpg"});
preview->addWidget(image);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        return cases;
    }
    if (name == "EImageViewer")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList(QStringList{":/example/images/gallery/lake.jpg",
                                           ":/example/images/gallery/neon-red.jpg",
                                           ":/example/images/gallery/neon-purple.jpg",
                                           ":/example/images/gallery/tree.jpg",
                                           ":/example/images/gallery/ocean.jpg"});
            auto *button =
                new EButton(chinese ? QStringLiteral("打开图片预览") : QString("Open image viewer"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(); });
            cases.append(
                {tr("StandaloneImageViewer"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *viewer=new "
                     "EImageViewer(preview);viewer->setUrlList(QStringList{\":/example/images/gallery/lake.jpg\",\":/"
                     "example/images/gallery/neon-red.jpg\",\":/example/images/gallery/neon-purple.jpg\",\":/example/"
                     "images/gallery/tree.jpg\",\":/example/images/gallery/ocean.jpg\"});auto *button=new "
                     "EButton(chinese ? QStringLiteral(\"打开图片预览\") : QString(\"Open image "
                     "viewer\"),preview);preview->addWidget(button);QObject::connect(button,&EButton::clicked,viewer,["
                     "viewer]{viewer->openPreview();});\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList(QStringList{":/example/images/gallery/lake.jpg",
                                           ":/example/images/gallery/neon-red.jpg",
                                           ":/example/images/gallery/neon-purple.jpg",
                                           ":/example/images/gallery/tree.jpg",
                                           ":/example/images/gallery/ocean.jpg"});
            auto *button =
                new EButton(chinese ? QStringLiteral("打开图片预览") : QString("Open image viewer"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(); });
            viewer->setShowThumbnails(true);
            cases.append(
                {tr("PrimeImageViewerCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *viewer=new "
                     "EImageViewer(preview);viewer->setUrlList(QStringList{\":/example/images/gallery/lake.jpg\",\":/"
                     "example/images/gallery/neon-red.jpg\",\":/example/images/gallery/neon-purple.jpg\",\":/example/"
                     "images/gallery/tree.jpg\",\":/example/images/gallery/ocean.jpg\"});auto *button=new "
                     "EButton(chinese ? QStringLiteral(\"打开图片预览\") : QString(\"Open image "
                     "viewer\"),preview);preview->addWidget(button);QObject::connect(button,&EButton::clicked,viewer,["
                     "viewer]{viewer->openPreview();});\nviewer->setShowThumbnails(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList(QStringList{":/example/images/gallery/lake.jpg",
                                           ":/example/images/gallery/neon-red.jpg",
                                           ":/example/images/gallery/neon-purple.jpg",
                                           ":/example/images/gallery/tree.jpg",
                                           ":/example/images/gallery/ocean.jpg"});
            auto *button =
                new EButton(chinese ? QStringLiteral("打开图片预览") : QString("Open image viewer"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(); });
            viewer->setToolbarWidget(new EText(chinese ? QStringLiteral("自定义工具栏 · ESC 关闭")
                                                       : QString("Custom toolbar · ESC to close"),
                                               viewer));
            viewer->setAllowDownload(false);
            cases.append(
                {tr("PrimeImageViewerCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *viewer=new "
                     "EImageViewer(preview);viewer->setUrlList(QStringList{\":/example/images/gallery/lake.jpg\",\":/"
                     "example/images/gallery/neon-red.jpg\",\":/example/images/gallery/neon-purple.jpg\",\":/example/"
                     "images/gallery/tree.jpg\",\":/example/images/gallery/ocean.jpg\"});auto *button=new "
                     "EButton(chinese ? QStringLiteral(\"打开图片预览\") : QString(\"Open image "
                     "viewer\"),preview);preview->addWidget(button);QObject::connect(button,&EButton::clicked,viewer,["
                     "viewer]{viewer->openPreview();});\nviewer->setToolbarWidget(new EText(chinese ? "
                     "QStringLiteral(\"自定义工具栏 · ESC 关闭\") : QString(\"Custom toolbar · ESC to "
                     "close\"),viewer));viewer->setAllowDownload(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList(QStringList{":/example/images/gallery/lake.jpg",
                                           ":/example/images/gallery/neon-red.jpg",
                                           ":/example/images/gallery/neon-purple.jpg",
                                           ":/example/images/gallery/tree.jpg",
                                           ":/example/images/gallery/ocean.jpg"});
            auto *button =
                new EButton(chinese ? QStringLiteral("打开图片预览") : QString("Open image viewer"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(); });
            viewer->setUrlList({":/example/images/gallery/lake.jpg"});
            cases.append(
                {tr("SingleImageViewer"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *viewer=new "
                     "EImageViewer(preview);viewer->setUrlList(QStringList{\":/example/images/gallery/lake.jpg\",\":/"
                     "example/images/gallery/neon-red.jpg\",\":/example/images/gallery/neon-purple.jpg\",\":/example/"
                     "images/gallery/tree.jpg\",\":/example/images/gallery/ocean.jpg\"});auto *button=new "
                     "EButton(chinese ? QStringLiteral(\"打开图片预览\") : QString(\"Open image "
                     "viewer\"),preview);preview->addWidget(button);QObject::connect(button,&EButton::clicked,viewer,["
                     "viewer]{viewer->openPreview();});\nviewer->setUrlList({\":/example/images/gallery/lake.jpg\"});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList(QStringList{":/example/images/gallery/lake.jpg",
                                           ":/example/images/gallery/neon-red.jpg",
                                           ":/example/images/gallery/neon-purple.jpg",
                                           ":/example/images/gallery/tree.jpg",
                                           ":/example/images/gallery/ocean.jpg"});
            auto *button =
                new EButton(chinese ? QStringLiteral("打开图片预览") : QString("Open image viewer"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(); });
            viewer->setInitialIndex(1);
            viewer->setInfinite(false);
            cases.append(
                {tr("GalleryStartIndex"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *viewer=new "
                     "EImageViewer(preview);viewer->setUrlList(QStringList{\":/example/images/gallery/lake.jpg\",\":/"
                     "example/images/gallery/neon-red.jpg\",\":/example/images/gallery/neon-purple.jpg\",\":/example/"
                     "images/gallery/tree.jpg\",\":/example/images/gallery/ocean.jpg\"});auto *button=new "
                     "EButton(chinese ? QStringLiteral(\"打开图片预览\") : QString(\"Open image "
                     "viewer\"),preview);preview->addWidget(button);QObject::connect(button,&EButton::clicked,viewer,["
                     "viewer]{viewer->openPreview();});\nviewer->setInitialIndex(1);viewer->setInfinite(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList(QStringList{":/example/images/gallery/lake.jpg",
                                           ":/example/images/gallery/neon-red.jpg",
                                           ":/example/images/gallery/neon-purple.jpg",
                                           ":/example/images/gallery/tree.jpg",
                                           ":/example/images/gallery/ocean.jpg"});
            auto *button =
                new EButton(chinese ? QStringLiteral("打开图片预览") : QString("Open image viewer"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(); });
            viewer->setMinScale(.5);
            viewer->setMaxScale(2);
            viewer->setShowProgress(false);
            viewer->setHideOnClickModal(false);
            cases.append(
                {tr("ViewerOptions"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *viewer=new "
                     "EImageViewer(preview);viewer->setUrlList(QStringList{\":/example/images/gallery/lake.jpg\",\":/"
                     "example/images/gallery/neon-red.jpg\",\":/example/images/gallery/neon-purple.jpg\",\":/example/"
                     "images/gallery/tree.jpg\",\":/example/images/gallery/ocean.jpg\"});auto *button=new "
                     "EButton(chinese ? QStringLiteral(\"打开图片预览\") : QString(\"Open image "
                     "viewer\"),preview);preview->addWidget(button);QObject::connect(button,&EButton::clicked,viewer,["
                     "viewer]{viewer->openPreview();});\nviewer->setMinScale(.5);viewer->setMaxScale(2);viewer->"
                     "setShowProgress(false);viewer->setHideOnClickModal(false);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList(QStringList{":/example/images/gallery/lake.jpg",
                                           ":/example/images/gallery/neon-red.jpg",
                                           ":/example/images/gallery/neon-purple.jpg",
                                           ":/example/images/gallery/tree.jpg",
                                           ":/example/images/gallery/ocean.jpg"});
            auto *button =
                new EButton(chinese ? QStringLiteral("打开图片预览") : QString("Open image viewer"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(); });
            viewer->setZoomRate(1.5);
            viewer->setCloseOnPressEscape(true);
            cases.append(
                {tr("ViewerZoomSteps"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *viewer=new "
                     "EImageViewer(preview);viewer->setUrlList(QStringList{\":/example/images/gallery/lake.jpg\",\":/"
                     "example/images/gallery/neon-red.jpg\",\":/example/images/gallery/neon-purple.jpg\",\":/example/"
                     "images/gallery/tree.jpg\",\":/example/images/gallery/ocean.jpg\"});auto *button=new "
                     "EButton(chinese ? QStringLiteral(\"打开图片预览\") : QString(\"Open image "
                     "viewer\"),preview);preview->addWidget(button);QObject::connect(button,&EButton::clicked,viewer,["
                     "viewer]{viewer->openPreview();});\nviewer->setZoomRate(1.5);viewer->setCloseOnPressEscape(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ECompare")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *compare = new ECompare(preview);
            compare->setFixedSize(540, 260);
            compare->setBeforeSource(":/example/images/gallery/neon-red.jpg");
            compare->setAfterSource(":/example/images/gallery/neon-purple.jpg");
            preview->addWidget(compare);
            cases.append(
                {tr("PrimeCompareCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *compare=new "
                     "ECompare(preview);compare->setFixedSize(540,260);compare->setBeforeSource(\":/example/images/"
                     "gallery/neon-red.jpg\");compare->setAfterSource(\":/example/images/gallery/"
                     "neon-purple.jpg\");preview->addWidget(compare);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *compare = new ECompare(preview);
            compare->setFixedSize(540, 260);
            compare->setBeforeSource(":/example/images/gallery/neon-red.jpg");
            compare->setAfterSource(":/example/images/gallery/neon-purple.jpg");
            preview->addWidget(compare);
            compare->setHover(true);
            cases.append(
                {tr("PrimeCompareCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *compare=new "
                     "ECompare(preview);compare->setFixedSize(540,260);compare->setBeforeSource(\":/example/images/"
                     "gallery/neon-red.jpg\");compare->setAfterSource(\":/example/images/gallery/"
                     "neon-purple.jpg\");preview->addWidget(compare);\ncompare->setHover(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *compare = new ECompare(preview);
            compare->setFixedSize(540, 260);
            compare->setBeforeSource(":/example/images/gallery/neon-red.jpg");
            compare->setAfterSource(":/example/images/gallery/neon-purple.jpg");
            preview->addWidget(compare);
            compare->setVertical(true);
            cases.append(
                {tr("PrimeCompareCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *compare=new "
                     "ECompare(preview);compare->setFixedSize(540,260);compare->setBeforeSource(\":/example/images/"
                     "gallery/neon-red.jpg\");compare->setAfterSource(\":/example/images/gallery/"
                     "neon-purple.jpg\");preview->addWidget(compare);\ncompare->setVertical(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *compare = new ECompare(preview);
            compare->setFixedSize(540, 260);
            compare->setBeforeSource(":/example/images/gallery/neon-red.jpg");
            compare->setAfterSource(":/example/images/gallery/neon-purple.jpg");
            preview->addWidget(compare);
            auto *handle = new EText(QString::fromUtf8("◆"), compare);
            handle->setAlignment(Qt::AlignCenter);
            handle->setColor(QColor("#409eff"));
            compare->setHandleWidget(handle);
            cases.append(
                {tr("PrimeCompareCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *compare=new "
                     "ECompare(preview);compare->setFixedSize(540,260);compare->setBeforeSource(\":/example/images/"
                     "gallery/neon-red.jpg\");compare->setAfterSource(\":/example/images/gallery/"
                     "neon-purple.jpg\");preview->addWidget(compare);\nauto *handle=new "
                     "EText(QString::fromUtf8(\"◆\"),compare);handle->setAlignment(Qt::AlignCenter);handle->setColor("
                     "QColor(\"#409eff\"));compare->setHandleWidget(handle);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *compare = new ECompare(preview);
            compare->setFixedSize(540, 260);
            compare->setBeforeSource(":/example/images/gallery/neon-red.jpg");
            compare->setAfterSource(":/example/images/gallery/neon-purple.jpg");
            preview->addWidget(compare);
            compare->setValue(0);
            auto *value = new EText("0%", preview);
            preview->addWidget(value);
            QObject::connect(compare,
                             &ECompare::moved,
                             value,
                             [value](double progress) { value->setText(QString::number(progress, 'f', 0) + "%"); });
            preview->addWidget(
                new EText(chinese ? QStringLiteral("聚焦后使用方向键、Home 和 End 调整分界位置。")
                                  : QString("Focus the comparison, then use arrows, Home and End to move the divider."),
                          preview));
            cases.append(
                {tr("PrimeCompareCase5"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *compare=new "
                     "ECompare(preview);compare->setFixedSize(540,260);compare->setBeforeSource(\":/example/images/"
                     "gallery/neon-red.jpg\");compare->setAfterSource(\":/example/images/gallery/"
                     "neon-purple.jpg\");preview->addWidget(compare);\ncompare->setValue(0);auto *value=new "
                     "EText(\"0%\",preview);preview->addWidget(value);QObject::connect(compare,&ECompare::moved,value,["
                     "value](double "
                     "progress){value->setText(QString::number(progress,'f',0)+\"%\");});preview->addWidget(new "
                     "EText(chinese ? QStringLiteral(\"聚焦后使用方向键、Home 和 End 调整分界位置。\") : "
                     "QString(\"Focus the comparison, then use arrows, Home and End to move the divider.\"),preview));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ECarousel")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *carousel = new ECarousel(preview);
            carousel->setFixedSize(600, 260);
            carousel->setModel({QVariantMap{{"name", "design"},
                                            {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                                            {"source", ":/example/images/gallery/lake.jpg"}},
                                QVariantMap{{"name", "build"},
                                            {"label", chinese ? QStringLiteral("开发") : QString("Build")},
                                            {"source", ":/example/images/gallery/neon-red.jpg"}},
                                QVariantMap{{"name", "ship"},
                                            {"label", chinese ? QStringLiteral("交付") : QString("Ship")},
                                            {"source", ":/example/images/gallery/neon-purple.jpg"}}});
            preview->addWidget(carousel);
            carousel->setType("card");
            carousel->setArrow("hover");
            carousel->setTrigger("hover");
            carousel->setPauseOnHover(true);
            auto *locate = new EButton(chinese ? QStringLiteral("查看开发页") : QString("Open Build slide"), preview);
            preview->addWidget(locate);
            QObject::connect(locate, &EButton::clicked, carousel, [carousel] { carousel->setActiveItem("build"); });
            cases.append(
                {tr("CardCarouselHoverPauseAndNamedSlides"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *carousel=new "
                     "ECarousel(preview);carousel->setFixedSize(600,260);carousel->setModel({QVariantMap{{\"name\","
                     "\"design\"},{\"label\",chinese ? QStringLiteral(\"设计\") : "
                     "QString(\"Design\")},{\"source\",\":/example/images/gallery/"
                     "lake.jpg\"}},QVariantMap{{\"name\",\"build\"},{\"label\",chinese ? QStringLiteral(\"开发\") : "
                     "QString(\"Build\")},{\"source\",\":/example/images/gallery/"
                     "neon-red.jpg\"}},QVariantMap{{\"name\",\"ship\"},{\"label\",chinese ? QStringLiteral(\"交付\") : "
                     "QString(\"Ship\")},{\"source\",\":/example/images/gallery/"
                     "neon-purple.jpg\"}}});preview->addWidget(carousel);\ncarousel->setType(\"card\");carousel->"
                     "setArrow(\"hover\");carousel->setTrigger(\"hover\");carousel->setPauseOnHover(true);auto "
                     "*locate=new EButton(chinese ? QStringLiteral(\"查看开发页\") : QString(\"Open Build "
                     "slide\"),preview);preview->addWidget(locate);QObject::connect(locate,&EButton::clicked,carousel,["
                     "carousel]{carousel->setActiveItem(\"build\");});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *carousel = new ECarousel(preview);
            carousel->setFixedSize(600, 260);
            carousel->setModel({QVariantMap{{"name", "design"},
                                            {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                                            {"source", ":/example/images/gallery/lake.jpg"}},
                                QVariantMap{{"name", "build"},
                                            {"label", chinese ? QStringLiteral("开发") : QString("Build")},
                                            {"source", ":/example/images/gallery/neon-red.jpg"}},
                                QVariantMap{{"name", "ship"},
                                            {"label", chinese ? QStringLiteral("交付") : QString("Ship")},
                                            {"source", ":/example/images/gallery/neon-purple.jpg"}}});
            preview->addWidget(carousel);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *carousel=new "
                     "ECarousel(preview);carousel->setFixedSize(600,260);carousel->setModel({QVariantMap{{\"name\","
                     "\"design\"},{\"label\",chinese ? QStringLiteral(\"设计\") : "
                     "QString(\"Design\")},{\"source\",\":/example/images/gallery/"
                     "lake.jpg\"}},QVariantMap{{\"name\",\"build\"},{\"label\",chinese ? QStringLiteral(\"开发\") : "
                     "QString(\"Build\")},{\"source\",\":/example/images/gallery/"
                     "neon-red.jpg\"}},QVariantMap{{\"name\",\"ship\"},{\"label\",chinese ? QStringLiteral(\"交付\") : "
                     "QString(\"Ship\")},{\"source\",\":/example/images/gallery/"
                     "neon-purple.jpg\"}}});preview->addWidget(carousel);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *carousel = new ECarousel(preview);
            carousel->setFixedSize(600, 260);
            carousel->setModel({QVariantMap{{"name", "design"},
                                            {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                                            {"source", ":/example/images/gallery/lake.jpg"}},
                                QVariantMap{{"name", "build"},
                                            {"label", chinese ? QStringLiteral("开发") : QString("Build")},
                                            {"source", ":/example/images/gallery/neon-red.jpg"}},
                                QVariantMap{{"name", "ship"},
                                            {"label", chinese ? QStringLiteral("交付") : QString("Ship")},
                                            {"source", ":/example/images/gallery/neon-purple.jpg"}}});
            preview->addWidget(carousel);
            carousel->setType("card");
            carousel->setCardScale(.75);
            carousel->setAutoplay(false);
            carousel->setSlideFactory(
                [](const QVariant &data, int index, QWidget *parent)
                {
                    auto *card = new ECard(parent);
                    card->setTitle(QString("Project %1").arg(index + 1));
                    auto *image = new EImage(card);
                    image->setSource(data.toMap().value("source").toString());
                    image->setFillMode(EImage::PreserveAspectCrop);
                    card->addWidget(image, 1);
                    return card;
                });
            cases.append(
                {tr("CardCarousel"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *carousel=new "
                     "ECarousel(preview);carousel->setFixedSize(600,260);carousel->setModel({QVariantMap{{\"name\","
                     "\"design\"},{\"label\",chinese ? QStringLiteral(\"设计\") : "
                     "QString(\"Design\")},{\"source\",\":/example/images/gallery/"
                     "lake.jpg\"}},QVariantMap{{\"name\",\"build\"},{\"label\",chinese ? QStringLiteral(\"开发\") : "
                     "QString(\"Build\")},{\"source\",\":/example/images/gallery/"
                     "neon-red.jpg\"}},QVariantMap{{\"name\",\"ship\"},{\"label\",chinese ? QStringLiteral(\"交付\") : "
                     "QString(\"Ship\")},{\"source\",\":/example/images/gallery/"
                     "neon-purple.jpg\"}}});preview->addWidget(carousel);\ncarousel->setType(\"card\");carousel->"
                     "setCardScale(.75);carousel->setAutoplay(false);carousel->setSlideFactory([](const QVariant "
                     "&data,int index,QWidget *parent){auto *card=new ECard(parent);card->setTitle(QString(\"Project "
                     "%1\").arg(index+1));auto *image=new "
                     "EImage(card);image->setSource(data.toMap().value(\"source\").toString());image->setFillMode("
                     "EImage::PreserveAspectCrop);card->addWidget(image,1);return card;});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *carousel = new ECarousel(preview);
            carousel->setFixedSize(600, 260);
            carousel->setModel({QVariantMap{{"name", "design"},
                                            {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                                            {"source", ":/example/images/gallery/lake.jpg"}},
                                QVariantMap{{"name", "build"},
                                            {"label", chinese ? QStringLiteral("开发") : QString("Build")},
                                            {"source", ":/example/images/gallery/neon-red.jpg"}},
                                QVariantMap{{"name", "ship"},
                                            {"label", chinese ? QStringLiteral("交付") : QString("Ship")},
                                            {"source", ":/example/images/gallery/neon-purple.jpg"}}});
            preview->addWidget(carousel);
            carousel->setDirection("vertical");
            carousel->setMotionBlur(true);
            carousel->setIndicatorPosition("outside");
            cases.append(
                {tr("VerticalCarousel"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *carousel=new "
                     "ECarousel(preview);carousel->setFixedSize(600,260);carousel->setModel({QVariantMap{{\"name\","
                     "\"design\"},{\"label\",chinese ? QStringLiteral(\"设计\") : "
                     "QString(\"Design\")},{\"source\",\":/example/images/gallery/"
                     "lake.jpg\"}},QVariantMap{{\"name\",\"build\"},{\"label\",chinese ? QStringLiteral(\"开发\") : "
                     "QString(\"Build\")},{\"source\",\":/example/images/gallery/"
                     "neon-red.jpg\"}},QVariantMap{{\"name\",\"ship\"},{\"label\",chinese ? QStringLiteral(\"交付\") : "
                     "QString(\"Ship\")},{\"source\",\":/example/images/gallery/"
                     "neon-purple.jpg\"}}});preview->addWidget(carousel);\ncarousel->setDirection(\"vertical\");"
                     "carousel->setMotionBlur(true);carousel->setIndicatorPosition(\"outside\");")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *carousel = new ECarousel(preview);
            carousel->setFixedSize(600, 260);
            carousel->setModel({QVariantMap{{"name", "design"},
                                            {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                                            {"source", ":/example/images/gallery/lake.jpg"}},
                                QVariantMap{{"name", "build"},
                                            {"label", chinese ? QStringLiteral("开发") : QString("Build")},
                                            {"source", ":/example/images/gallery/neon-red.jpg"}},
                                QVariantMap{{"name", "ship"},
                                            {"label", chinese ? QStringLiteral("交付") : QString("Ship")},
                                            {"source", ":/example/images/gallery/neon-purple.jpg"}}});
            preview->addWidget(carousel);
            carousel->setLoop(false);
            carousel->setAutoplay(false);
            carousel->setArrow("never");
            auto *row      = new ESpace(preview);
            auto *previous = new EButton(chinese ? QStringLiteral("上一项") : QString("Previous"), row);
            auto *next     = new EButton(chinese ? QStringLiteral("下一项") : QString("Next"), row);
            auto *status   = new EText("1 / 3", row);
            row->addWidget(previous);
            row->addWidget(next);
            row->addWidget(status);
            preview->addWidget(row);
            QObject::connect(previous, &EButton::clicked, carousel, &ECarousel::previous);
            QObject::connect(next, &EButton::clicked, carousel, &ECarousel::next);
            QObject::connect(carousel,
                             &ECarousel::changed,
                             status,
                             [status](int index) { status->setText(QString("%1 / 3").arg(index + 1)); });
            cases.append(
                {tr("CarouselNavigation"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *carousel=new "
                     "ECarousel(preview);carousel->setFixedSize(600,260);carousel->setModel({QVariantMap{{\"name\","
                     "\"design\"},{\"label\",chinese ? QStringLiteral(\"设计\") : "
                     "QString(\"Design\")},{\"source\",\":/example/images/gallery/"
                     "lake.jpg\"}},QVariantMap{{\"name\",\"build\"},{\"label\",chinese ? QStringLiteral(\"开发\") : "
                     "QString(\"Build\")},{\"source\",\":/example/images/gallery/"
                     "neon-red.jpg\"}},QVariantMap{{\"name\",\"ship\"},{\"label\",chinese ? QStringLiteral(\"交付\") : "
                     "QString(\"Ship\")},{\"source\",\":/example/images/gallery/"
                     "neon-purple.jpg\"}}});preview->addWidget(carousel);\ncarousel->setLoop(false);carousel->"
                     "setAutoplay(false);carousel->setArrow(\"never\");auto *row=new ESpace(preview);auto "
                     "*previous=new EButton(chinese ? QStringLiteral(\"上一项\") : QString(\"Previous\"),row);auto "
                     "*next=new EButton(chinese ? QStringLiteral(\"下一项\") : QString(\"Next\"),row);auto *status=new "
                     "EText(\"1 / "
                     "3\",row);row->addWidget(previous);row->addWidget(next);row->addWidget(status);preview->addWidget("
                     "row);QObject::connect(previous,&EButton::clicked,carousel,&ECarousel::previous);QObject::connect("
                     "next,&EButton::clicked,carousel,&ECarousel::next);QObject::connect(carousel,&ECarousel::changed,"
                     "status,[status](int index){status->setText(QString(\"%1 / 3\").arg(index+1));});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EMediaPlayer")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *source = new EInput(preview);
            source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件路径或媒体 URL")
                                               : QString("Enter a local file path or media URL"));
            preview->addWidget(source);
            auto *player = new EMediaPlayer(preview);
            player->setFixedSize(600, 300);
            preview->addWidget(player);
            QObject::connect(source,
                             &EInput::textChanged,
                             player,
                             [player](const QString &text)
                             { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
            auto *row   = new ESpace(preview);
            auto *play  = new EButton(chinese ? QStringLiteral("播放") : QString("Play"), row);
            auto *pause = new EButton(chinese ? QStringLiteral("暂停") : QString("Pause"), row);
            auto *stop  = new EButton(chinese ? QStringLiteral("停止") : QString("Stop"), row);
            row->addWidget(play);
            row->addWidget(pause);
            row->addWidget(stop);
            preview->addWidget(row);
            QObject::connect(play, &EButton::clicked, player, &EMediaPlayer::play);
            QObject::connect(pause, &EButton::clicked, player, &EMediaPlayer::pause);
            QObject::connect(stop, &EButton::clicked, player, &EMediaPlayer::stop);
            cases.append({tr("BasicUsage"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new "
                              "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto "
                              "*source=new EInput(preview);source->setPlaceholderText(chinese ? "
                              "QStringLiteral(\"输入本地文件路径或媒体 URL\") : QString(\"Enter a local file path or "
                              "media URL\"));preview->addWidget(source);auto *player=new "
                              "EMediaPlayer(preview);player->setFixedSize(600,300);preview->addWidget(player);QObject::"
                              "connect(source,&EInput::textChanged,player,[player](const QString "
                              "&text){player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text));});\nauto "
                              "*row=new ESpace(preview);auto *play=new EButton(chinese ? QStringLiteral(\"播放\") : "
                              "QString(\"Play\"),row);auto *pause=new EButton(chinese ? QStringLiteral(\"暂停\") : "
                              "QString(\"Pause\"),row);auto *stop=new EButton(chinese ? QStringLiteral(\"停止\") : "
                              "QString(\"Stop\"),row);row->addWidget(play);row->addWidget(pause);row->addWidget(stop);"
                              "preview->addWidget(row);QObject::connect(play,&EButton::clicked,player,&EMediaPlayer::"
                              "play);QObject::connect(pause,&EButton::clicked,player,&EMediaPlayer::pause);QObject::"
                              "connect(stop,&EButton::clicked,player,&EMediaPlayer::stop);\n")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *source = new EInput(preview);
            source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件路径或媒体 URL")
                                               : QString("Enter a local file path or media URL"));
            preview->addWidget(source);
            auto *player = new EMediaPlayer(preview);
            player->setFixedSize(600, 300);
            preview->addWidget(player);
            QObject::connect(source,
                             &EInput::textChanged,
                             player,
                             [player](const QString &text)
                             { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
            auto *row   = new ESpace(preview);
            auto *play  = new EButton(chinese ? QStringLiteral("播放") : QString("Play"), row);
            auto *pause = new EButton(chinese ? QStringLiteral("暂停") : QString("Pause"), row);
            auto *stop  = new EButton(chinese ? QStringLiteral("停止") : QString("Stop"), row);
            row->addWidget(play);
            row->addWidget(pause);
            row->addWidget(stop);
            preview->addWidget(row);
            QObject::connect(play, &EButton::clicked, player, &EMediaPlayer::play);
            QObject::connect(pause, &EButton::clicked, player, &EMediaPlayer::pause);
            QObject::connect(stop, &EButton::clicked, player, &EMediaPlayer::stop);
            auto *autoplay = new ECheckBox(
                chinese ? QStringLiteral("切换媒体后自动播放") : QString("Autoplay when the source changes"), preview);
            preview->addWidget(autoplay);
            QObject::connect(autoplay, &ECheckBox::toggled, player, &EMediaPlayer::setAutoPlay);
            cases.append(
                {tr("PlaybackControls"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *source=new "
                     "EInput(preview);source->setPlaceholderText(chinese ? QStringLiteral(\"输入本地文件路径或媒体 "
                     "URL\") : QString(\"Enter a local file path or media URL\"));preview->addWidget(source);auto "
                     "*player=new "
                     "EMediaPlayer(preview);player->setFixedSize(600,300);preview->addWidget(player);QObject::connect("
                     "source,&EInput::textChanged,player,[player](const QString "
                     "&text){player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text));});\nauto *row=new "
                     "ESpace(preview);auto *play=new EButton(chinese ? QStringLiteral(\"播放\") : "
                     "QString(\"Play\"),row);auto *pause=new EButton(chinese ? QStringLiteral(\"暂停\") : "
                     "QString(\"Pause\"),row);auto *stop=new EButton(chinese ? QStringLiteral(\"停止\") : "
                     "QString(\"Stop\"),row);row->addWidget(play);row->addWidget(pause);row->addWidget(stop);preview->"
                     "addWidget(row);QObject::connect(play,&EButton::clicked,player,&EMediaPlayer::play);QObject::"
                     "connect(pause,&EButton::clicked,player,&EMediaPlayer::pause);QObject::connect(stop,&EButton::"
                     "clicked,player,&EMediaPlayer::stop);\nauto *autoplay=new ECheckBox(chinese ? "
                     "QStringLiteral(\"切换媒体后自动播放\") : QString(\"Autoplay when the source "
                     "changes\"),preview);preview->addWidget(autoplay);QObject::connect(autoplay,&ECheckBox::toggled,"
                     "player,&EMediaPlayer::setAutoPlay);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *source = new EInput(preview);
            source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件路径或媒体 URL")
                                               : QString("Enter a local file path or media URL"));
            preview->addWidget(source);
            auto *player = new EMediaPlayer(preview);
            player->setFixedSize(600, 300);
            preview->addWidget(player);
            QObject::connect(source,
                             &EInput::textChanged,
                             player,
                             [player](const QString &text)
                             { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
            auto *volume = new ESlider(preview);
            volume->setNumberRange(0, 1);
            volume->setNumberStep(.05);
            volume->setNumberValue(.5);
            player->setVolume(.5);
            preview->addWidget(volume);
            QObject::connect(volume, &ESlider::moved, player, &EMediaPlayer::setVolume);
            auto *mute = new ECheckBox(chinese ? QStringLiteral("静音") : QString("Mute"), preview);
            preview->addWidget(mute);
            QObject::connect(mute, &ECheckBox::toggled, player, &EMediaPlayer::setMuted);
            cases.append(
                {tr("VolumeAndMute"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *source=new "
                     "EInput(preview);source->setPlaceholderText(chinese ? QStringLiteral(\"输入本地文件路径或媒体 "
                     "URL\") : QString(\"Enter a local file path or media URL\"));preview->addWidget(source);auto "
                     "*player=new "
                     "EMediaPlayer(preview);player->setFixedSize(600,300);preview->addWidget(player);QObject::connect("
                     "source,&EInput::textChanged,player,[player](const QString "
                     "&text){player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text));});\nauto "
                     "*volume=new "
                     "ESlider(preview);volume->setNumberRange(0,1);volume->setNumberStep(.05);volume->setNumberValue(."
                     "5);player->setVolume(.5);preview->addWidget(volume);QObject::connect(volume,&ESlider::moved,"
                     "player,&EMediaPlayer::setVolume);auto *mute=new ECheckBox(chinese ? QStringLiteral(\"静音\") : "
                     "QString(\"Mute\"),preview);preview->addWidget(mute);QObject::connect(mute,&ECheckBox::toggled,"
                     "player,&EMediaPlayer::setMuted);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *source = new EInput(preview);
            source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件路径或媒体 URL")
                                               : QString("Enter a local file path or media URL"));
            preview->addWidget(source);
            auto *player = new EMediaPlayer(preview);
            player->setFixedSize(600, 300);
            preview->addWidget(player);
            QObject::connect(source,
                             &EInput::textChanged,
                             player,
                             [player](const QString &text)
                             { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
            auto *row   = new ESpace(preview);
            auto *play  = new EButton(chinese ? QStringLiteral("播放") : QString("Play"), row);
            auto *pause = new EButton(chinese ? QStringLiteral("暂停") : QString("Pause"), row);
            auto *stop  = new EButton(chinese ? QStringLiteral("停止") : QString("Stop"), row);
            row->addWidget(play);
            row->addWidget(pause);
            row->addWidget(stop);
            preview->addWidget(row);
            QObject::connect(play, &EButton::clicked, player, &EMediaPlayer::play);
            QObject::connect(pause, &EButton::clicked, player, &EMediaPlayer::pause);
            QObject::connect(stop, &EButton::clicked, player, &EMediaPlayer::stop);
            player->setControlsVisible(false);
            auto *seek = new ESlider(preview);
            seek->setEnabled(false);
            preview->addWidget(seek);
            QObject::connect(player,
                             &EMediaPlayer::durationChanged,
                             seek,
                             [seek](qint64 duration)
                             {
                                 seek->setNumberRange(0, double(duration));
                                 seek->setEnabled(duration > 0);
                             });
            QObject::connect(player,
                             &EMediaPlayer::positionChanged,
                             seek,
                             [seek](qint64 position)
                             {
                                 if (!seek->isSliderDown())
                                     seek->setNumberValue(double(position));
                             });
            QObject::connect(
                seek, &ESlider::moved, player, [player](double position) { player->seek(qint64(position)); });
            cases.append(
                {tr("CustomSeeking"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *source=new "
                     "EInput(preview);source->setPlaceholderText(chinese ? QStringLiteral(\"输入本地文件路径或媒体 "
                     "URL\") : QString(\"Enter a local file path or media URL\"));preview->addWidget(source);auto "
                     "*player=new "
                     "EMediaPlayer(preview);player->setFixedSize(600,300);preview->addWidget(player);QObject::connect("
                     "source,&EInput::textChanged,player,[player](const QString "
                     "&text){player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text));});\nauto *row=new "
                     "ESpace(preview);auto *play=new EButton(chinese ? QStringLiteral(\"播放\") : "
                     "QString(\"Play\"),row);auto *pause=new EButton(chinese ? QStringLiteral(\"暂停\") : "
                     "QString(\"Pause\"),row);auto *stop=new EButton(chinese ? QStringLiteral(\"停止\") : "
                     "QString(\"Stop\"),row);row->addWidget(play);row->addWidget(pause);row->addWidget(stop);preview->"
                     "addWidget(row);QObject::connect(play,&EButton::clicked,player,&EMediaPlayer::play);QObject::"
                     "connect(pause,&EButton::clicked,player,&EMediaPlayer::pause);QObject::connect(stop,&EButton::"
                     "clicked,player,&EMediaPlayer::stop);\nplayer->setControlsVisible(false);auto *seek=new "
                     "ESlider(preview);seek->setEnabled(false);preview->addWidget(seek);QObject::connect(player,&"
                     "EMediaPlayer::durationChanged,seek,[seek](qint64 "
                     "duration){seek->setNumberRange(0,double(duration));seek->setEnabled(duration>0);});QObject::"
                     "connect(player,&EMediaPlayer::positionChanged,seek,[seek](qint64 "
                     "position){if(!seek->isSliderDown())seek->setNumberValue(double(position));});QObject::connect("
                     "seek,&ESlider::moved,player,[player](double position){player->seek(qint64(position));});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *source = new EInput(preview);
            source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件路径或媒体 URL")
                                               : QString("Enter a local file path or media URL"));
            preview->addWidget(source);
            auto *player = new EMediaPlayer(preview);
            player->setFixedSize(600, 300);
            preview->addWidget(player);
            QObject::connect(source,
                             &EInput::textChanged,
                             player,
                             [player](const QString &text)
                             { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
            auto *row   = new ESpace(preview);
            auto *play  = new EButton(chinese ? QStringLiteral("播放") : QString("Play"), row);
            auto *pause = new EButton(chinese ? QStringLiteral("暂停") : QString("Pause"), row);
            auto *stop  = new EButton(chinese ? QStringLiteral("停止") : QString("Stop"), row);
            row->addWidget(play);
            row->addWidget(pause);
            row->addWidget(stop);
            preview->addWidget(row);
            QObject::connect(play, &EButton::clicked, player, &EMediaPlayer::play);
            QObject::connect(pause, &EButton::clicked, player, &EMediaPlayer::pause);
            QObject::connect(stop, &EButton::clicked, player, &EMediaPlayer::stop);
            auto *error = new EText(preview);
            error->setWordWrap(true);
            error->setColor(QColor("#f56c6c"));
            preview->addWidget(error);
            QObject::connect(player, &EMediaPlayer::failed, error, &EText::setText);
            auto *invalid =
                new EButton(chinese ? QStringLiteral("加载不存在的文件") : QString("Load a missing file"), preview);
            preview->addWidget(invalid);
            QObject::connect(invalid,
                             &EButton::clicked,
                             player,
                             [player]
                             {
                                 player->setSource(QUrl::fromLocalFile("/eui-missing-media/example.mp4"));
                                 player->play();
                             });
            cases.append(
                {tr("MediaErrors"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *source=new "
                     "EInput(preview);source->setPlaceholderText(chinese ? QStringLiteral(\"输入本地文件路径或媒体 "
                     "URL\") : QString(\"Enter a local file path or media URL\"));preview->addWidget(source);auto "
                     "*player=new "
                     "EMediaPlayer(preview);player->setFixedSize(600,300);preview->addWidget(player);QObject::connect("
                     "source,&EInput::textChanged,player,[player](const QString "
                     "&text){player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text));});\nauto *row=new "
                     "ESpace(preview);auto *play=new EButton(chinese ? QStringLiteral(\"播放\") : "
                     "QString(\"Play\"),row);auto *pause=new EButton(chinese ? QStringLiteral(\"暂停\") : "
                     "QString(\"Pause\"),row);auto *stop=new EButton(chinese ? QStringLiteral(\"停止\") : "
                     "QString(\"Stop\"),row);row->addWidget(play);row->addWidget(pause);row->addWidget(stop);preview->"
                     "addWidget(row);QObject::connect(play,&EButton::clicked,player,&EMediaPlayer::play);QObject::"
                     "connect(pause,&EButton::clicked,player,&EMediaPlayer::pause);QObject::connect(stop,&EButton::"
                     "clicked,player,&EMediaPlayer::stop);\nauto *error=new "
                     "EText(preview);error->setWordWrap(true);error->setColor(QColor(\"#f56c6c\"));preview->addWidget("
                     "error);QObject::connect(player,&EMediaPlayer::failed,error,&EText::setText);auto *invalid=new "
                     "EButton(chinese ? QStringLiteral(\"加载不存在的文件\") : QString(\"Load a missing "
                     "file\"),preview);preview->addWidget(invalid);QObject::connect(invalid,&EButton::clicked,player,["
                     "player]{player->setSource(QUrl::fromLocalFile(\"/eui-missing-media/"
                     "example.mp4\"));player->play();});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EECharts")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            QFile file(":/example/echarts-options.json");
            file.open(QIODevice::ReadOnly);
            const auto options = QJsonDocument::fromJson(file.readAll()).object();
            auto *select       = new ESelect(preview);
            select->setTextRole("label");
            select->setValueRole("value");
            select->setOptions(QVariantList{
                QVariantMap{{"value", "line"}, {"label", chinese ? QStringLiteral("折线图") : QString("Line")}},
                QVariantMap{{"value", "bar"},
                            {"label", chinese ? QStringLiteral("分组柱状图") : QString("Grouped bar")}},
                QVariantMap{{"value", "doughnut"}, {"label", chinese ? QStringLiteral("圆环图") : QString("Doughnut")}},
                QVariantMap{{"value", "scatter"}, {"label", chinese ? QStringLiteral("散点图") : QString("Scatter")}},
                QVariantMap{{"value", "area"}, {"label", chinese ? QStringLiteral("面积图") : QString("Area")}},
                QVariantMap{{"value", "stackedLine"},
                            {"label", chinese ? QStringLiteral("堆叠面积图") : QString("Stacked area")}},
                QVariantMap{{"value", "stepLine"},
                            {"label", chinese ? QStringLiteral("阶梯折线图") : QString("Step line")}},
                QVariantMap{{"value", "horizontalBar"},
                            {"label", chinese ? QStringLiteral("横向条形图") : QString("Horizontal bar")}},
                QVariantMap{{"value", "stackedBar"},
                            {"label", chinese ? QStringLiteral("堆叠柱状图") : QString("Stacked bar")}},
                QVariantMap{{"value", "negativeBar"},
                            {"label", chinese ? QStringLiteral("正负条形图") : QString("Positive and negative bar")}},
                QVariantMap{
                    {"value", "mixed"},
                    {"label", chinese ? QStringLiteral("柱线双轴组合图") : QString("Bar and line with dual axes")}},
                QVariantMap{{"value", "pie"}, {"label", chinese ? QStringLiteral("饼图") : QString("Pie")}},
                QVariantMap{{"value", "rose"},
                            {"label", chinese ? QStringLiteral("南丁格尔玫瑰图") : QString("Nightingale rose")}},
                QVariantMap{{"value", "nestedPie"},
                            {"label", chinese ? QStringLiteral("多层圆环图") : QString("Nested rings")}},
                QVariantMap{{"value", "bubble"}, {"label", chinese ? QStringLiteral("气泡图") : QString("Bubble")}},
                QVariantMap{{"value", "effectScatter"},
                            {"label", chinese ? QStringLiteral("涟漪散点图") : QString("Ripple scatter")}},
                QVariantMap{{"value", "radar"}, {"label", chinese ? QStringLiteral("雷达图") : QString("Radar")}},
                QVariantMap{{"value", "gauge"}, {"label", chinese ? QStringLiteral("仪表盘") : QString("Gauge")}},
                QVariantMap{{"value", "progressGauge"},
                            {"label", chinese ? QStringLiteral("进度仪表盘") : QString("Progress gauge")}},
                QVariantMap{{"value", "funnel"}, {"label", chinese ? QStringLiteral("漏斗图") : QString("Funnel")}},
                QVariantMap{{"value", "heatmap"},
                            {"label", chinese ? QStringLiteral("笛卡尔热力图") : QString("Cartesian heatmap")}},
                QVariantMap{{"value", "calendar"},
                            {"label", chinese ? QStringLiteral("日历热力图") : QString("Calendar heatmap")}},
                QVariantMap{{"value", "candlestick"},
                            {"label", chinese ? QStringLiteral("K 线图") : QString("Candlestick")}},
                QVariantMap{{"value", "boxplot"}, {"label", chinese ? QStringLiteral("箱线图") : QString("Boxplot")}},
                QVariantMap{{"value", "graph"}, {"label", chinese ? QStringLiteral("关系图") : QString("Graph")}},
                QVariantMap{{"value", "tree"}, {"label", chinese ? QStringLiteral("树形图") : QString("Tree")}},
                QVariantMap{{"value", "radialTree"},
                            {"label", chinese ? QStringLiteral("径向树图") : QString("Radial tree")}},
                QVariantMap{{"value", "treemap"}, {"label", chinese ? QStringLiteral("矩形树图") : QString("Treemap")}},
                QVariantMap{{"value", "sunburst"}, {"label", chinese ? QStringLiteral("旭日图") : QString("Sunburst")}},
                QVariantMap{{"value", "sankey"}, {"label", chinese ? QStringLiteral("桑基图") : QString("Sankey")}},
                QVariantMap{{"value", "parallel"},
                            {"label", chinese ? QStringLiteral("平行坐标图") : QString("Parallel coordinates")}},
                QVariantMap{{"value", "themeRiver"},
                            {"label", chinese ? QStringLiteral("主题河流图") : QString("Theme river")}},
                QVariantMap{{"value", "polarBar"},
                            {"label", chinese ? QStringLiteral("极坐标柱状图") : QString("Polar bar")}},
                QVariantMap{{"value", "pictorialBar"},
                            {"label", chinese ? QStringLiteral("象形柱图") : QString("Pictorial bar")}},
                QVariantMap{{"value", "lines"},
                            {"label", chinese ? QStringLiteral("路径流向图") : QString("Flow lines")}},
                QVariantMap{
                    {"value", "dataset"},
                    {"label", chinese ? QStringLiteral("Dataset 与编码映射") : QString("Dataset and encode")}}});
            select->selectValue("line");
            preview->addWidget(select);
            auto *chart = new EECharts(preview);
            chart->setFixedSize(640, 360);
            chart->setLanguage(chinese ? "zh" : "en");
            chart->setOption(options.value("line").toObject());
            preview->addWidget(chart);
            QObject::connect(select,
                             QOverload<int>::of(&QComboBox::currentIndexChanged),
                             chart,
                             [chart, select, options](int)
                             { chart->setOption(options.value(select->currentData().toString()).toObject()); });
            auto *status = new EText(preview);
            preview->addWidget(status);
            QObject::connect(
                chart,
                &EECharts::clicked,
                status,
                [status](const QVariantMap &point)
                { status->setText(point.value("name").toString() + ": " + point.value("value").toString()); });
            auto *update = new EButton(chinese ? QStringLiteral("更新数据") : QString("Update data"), preview);
            preview->addWidget(update);
            QObject::connect(update,
                             &EButton::clicked,
                             chart,
                             [chart]
                             {
                                 auto option = chart->option();
                                 auto series = option.value("series").toArray();
                                 for (int i = 0; i < series.size(); ++i)
                                 {
                                     auto row  = series[i].toObject();
                                     auto data = row.value("data").toArray();
                                     for (int j = 0; j < data.size(); ++j)
                                         if (data[j].isDouble())
                                             data[j] = qMax(1., data[j].toDouble() + ((j % 2) ? 10 : -5));
                                     row["data"] = data;
                                     series[i]   = row;
                                 }
                                 option["series"] = series;
                                 chart->setOption(option);
                             });
            cases.append(
                {tr("EChartsExplorer"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nQFile "
                     "file(\":/example/echarts-options.json\");file.open(QIODevice::ReadOnly);const auto "
                     "options=QJsonDocument::fromJson(file.readAll()).object();auto *select=new "
                     "ESelect(preview);select->setTextRole(\"label\");select->setValueRole(\"value\");select->"
                     "setOptions(QVariantList{QVariantMap{{\"value\",\"line\"},{\"label\",chinese ? "
                     "QStringLiteral(\"折线图\") : "
                     "QString(\"Line\")}},QVariantMap{{\"value\",\"bar\"},{\"label\",chinese ? "
                     "QStringLiteral(\"分组柱状图\") : QString(\"Grouped "
                     "bar\")}},QVariantMap{{\"value\",\"doughnut\"},{\"label\",chinese ? QStringLiteral(\"圆环图\") : "
                     "QString(\"Doughnut\")}},QVariantMap{{\"value\",\"scatter\"},{\"label\",chinese ? "
                     "QStringLiteral(\"散点图\") : "
                     "QString(\"Scatter\")}},QVariantMap{{\"value\",\"area\"},{\"label\",chinese ? "
                     "QStringLiteral(\"面积图\") : "
                     "QString(\"Area\")}},QVariantMap{{\"value\",\"stackedLine\"},{\"label\",chinese ? "
                     "QStringLiteral(\"堆叠面积图\") : QString(\"Stacked "
                     "area\")}},QVariantMap{{\"value\",\"stepLine\"},{\"label\",chinese ? "
                     "QStringLiteral(\"阶梯折线图\") : QString(\"Step "
                     "line\")}},QVariantMap{{\"value\",\"horizontalBar\"},{\"label\",chinese ? "
                     "QStringLiteral(\"横向条形图\") : QString(\"Horizontal "
                     "bar\")}},QVariantMap{{\"value\",\"stackedBar\"},{\"label\",chinese ? "
                     "QStringLiteral(\"堆叠柱状图\") : QString(\"Stacked "
                     "bar\")}},QVariantMap{{\"value\",\"negativeBar\"},{\"label\",chinese ? "
                     "QStringLiteral(\"正负条形图\") : QString(\"Positive and negative "
                     "bar\")}},QVariantMap{{\"value\",\"mixed\"},{\"label\",chinese ? "
                     "QStringLiteral(\"柱线双轴组合图\") : QString(\"Bar and line with dual "
                     "axes\")}},QVariantMap{{\"value\",\"pie\"},{\"label\",chinese ? QStringLiteral(\"饼图\") : "
                     "QString(\"Pie\")}},QVariantMap{{\"value\",\"rose\"},{\"label\",chinese ? "
                     "QStringLiteral(\"南丁格尔玫瑰图\") : QString(\"Nightingale "
                     "rose\")}},QVariantMap{{\"value\",\"nestedPie\"},{\"label\",chinese ? "
                     "QStringLiteral(\"多层圆环图\") : QString(\"Nested "
                     "rings\")}},QVariantMap{{\"value\",\"bubble\"},{\"label\",chinese ? QStringLiteral(\"气泡图\") : "
                     "QString(\"Bubble\")}},QVariantMap{{\"value\",\"effectScatter\"},{\"label\",chinese ? "
                     "QStringLiteral(\"涟漪散点图\") : QString(\"Ripple "
                     "scatter\")}},QVariantMap{{\"value\",\"radar\"},{\"label\",chinese ? QStringLiteral(\"雷达图\") : "
                     "QString(\"Radar\")}},QVariantMap{{\"value\",\"gauge\"},{\"label\",chinese ? "
                     "QStringLiteral(\"仪表盘\") : "
                     "QString(\"Gauge\")}},QVariantMap{{\"value\",\"progressGauge\"},{\"label\",chinese ? "
                     "QStringLiteral(\"进度仪表盘\") : QString(\"Progress "
                     "gauge\")}},QVariantMap{{\"value\",\"funnel\"},{\"label\",chinese ? QStringLiteral(\"漏斗图\") : "
                     "QString(\"Funnel\")}},QVariantMap{{\"value\",\"heatmap\"},{\"label\",chinese ? "
                     "QStringLiteral(\"笛卡尔热力图\") : QString(\"Cartesian "
                     "heatmap\")}},QVariantMap{{\"value\",\"calendar\"},{\"label\",chinese ? "
                     "QStringLiteral(\"日历热力图\") : QString(\"Calendar "
                     "heatmap\")}},QVariantMap{{\"value\",\"candlestick\"},{\"label\",chinese ? QStringLiteral(\"K "
                     "线图\") : QString(\"Candlestick\")}},QVariantMap{{\"value\",\"boxplot\"},{\"label\",chinese ? "
                     "QStringLiteral(\"箱线图\") : "
                     "QString(\"Boxplot\")}},QVariantMap{{\"value\",\"graph\"},{\"label\",chinese ? "
                     "QStringLiteral(\"关系图\") : "
                     "QString(\"Graph\")}},QVariantMap{{\"value\",\"tree\"},{\"label\",chinese ? "
                     "QStringLiteral(\"树形图\") : "
                     "QString(\"Tree\")}},QVariantMap{{\"value\",\"radialTree\"},{\"label\",chinese ? "
                     "QStringLiteral(\"径向树图\") : QString(\"Radial "
                     "tree\")}},QVariantMap{{\"value\",\"treemap\"},{\"label\",chinese ? QStringLiteral(\"矩形树图\") "
                     ": QString(\"Treemap\")}},QVariantMap{{\"value\",\"sunburst\"},{\"label\",chinese ? "
                     "QStringLiteral(\"旭日图\") : "
                     "QString(\"Sunburst\")}},QVariantMap{{\"value\",\"sankey\"},{\"label\",chinese ? "
                     "QStringLiteral(\"桑基图\") : "
                     "QString(\"Sankey\")}},QVariantMap{{\"value\",\"parallel\"},{\"label\",chinese ? "
                     "QStringLiteral(\"平行坐标图\") : QString(\"Parallel "
                     "coordinates\")}},QVariantMap{{\"value\",\"themeRiver\"},{\"label\",chinese ? "
                     "QStringLiteral(\"主题河流图\") : QString(\"Theme "
                     "river\")}},QVariantMap{{\"value\",\"polarBar\"},{\"label\",chinese ? "
                     "QStringLiteral(\"极坐标柱状图\") : QString(\"Polar "
                     "bar\")}},QVariantMap{{\"value\",\"pictorialBar\"},{\"label\",chinese ? "
                     "QStringLiteral(\"象形柱图\") : QString(\"Pictorial "
                     "bar\")}},QVariantMap{{\"value\",\"lines\"},{\"label\",chinese ? QStringLiteral(\"路径流向图\") : "
                     "QString(\"Flow lines\")}},QVariantMap{{\"value\",\"dataset\"},{\"label\",chinese ? "
                     "QStringLiteral(\"Dataset 与编码映射\") : QString(\"Dataset and "
                     "encode\")}}});select->selectValue(\"line\");preview->addWidget(select);auto *chart=new "
                     "EECharts(preview);chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(options.value(\"line\").toObject());preview->addWidget(chart);QObject::"
                     "connect(select,QOverload<int>::of(&QComboBox::currentIndexChanged),chart,[chart,select,options]("
                     "int){chart->setOption(options.value(select->currentData().toString()).toObject());});auto "
                     "*status=new "
                     "EText(preview);preview->addWidget(status);QObject::connect(chart,&EECharts::clicked,status,["
                     "status](const QVariantMap &point){status->setText(point.value(\"name\").toString()+\": "
                     "\"+point.value(\"value\").toString());});auto *update=new EButton(chinese ? "
                     "QStringLiteral(\"更新数据\") : QString(\"Update "
                     "data\"),preview);preview->addWidget(update);QObject::connect(update,&EButton::clicked,chart,["
                     "chart]{auto option=chart->option();auto series=option.value(\"series\").toArray();for(int "
                     "i=0;i<series.size();++i){auto row=series[i].toObject();auto "
                     "data=row.value(\"data\").toArray();for(int "
                     "j=0;j<data.size();++j)if(data[j].isDouble())data[j]=qMax(1.,data[j].toDouble()+((j%2)?10:-5));"
                     "row[\"data\"]=data;series[i]=row;}option[\"series\"]=series;chart->setOption(option);});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri","Sat","Sun"]},"yAxis":{"type":"value"},"dataZoom":[{"type":"inside"},{"type":"slider","height":20,"bottom":12}],"series":[{"name":"Mobile","type":"line","smooth":true,"data":[120,182,191,234,290,330,310]},{"name":"Desktop","type":"line","smooth":true,"data":[90,132,151,184,240,270,290]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartLine"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"category\",\"data\":[\"Mon\",\"Tue\",\"Wed\",\"Thu\",\"Fri\",\"Sat\","
                     "\"Sun\"]},\"yAxis\":{\"type\":\"value\"},\"dataZoom\":[{\"type\":\"inside\"},{\"type\":"
                     "\"slider\",\"height\":20,\"bottom\":12}],\"series\":[{\"name\":\"Mobile\",\"type\":\"line\","
                     "\"smooth\":true,\"data\":[120,182,191,234,290,330,310]},{\"name\":\"Desktop\",\"type\":\"line\","
                     "\"smooth\":true,\"data\":[90,132,151,184,240,270,290]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri","Sat","Sun"]},"yAxis":{"type":"value"},"dataZoom":[{"type":"inside"},{"type":"slider","height":20,"bottom":12}],"series":[{"name":"Mobile","type":"bar","barMaxWidth":28,"data":[120,182,191,234,290,330,310]},{"name":"Desktop","type":"bar","barMaxWidth":28,"data":[90,132,151,184,240,270,290]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartBar"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"category\",\"data\":[\"Mon\",\"Tue\",\"Wed\",\"Thu\",\"Fri\",\"Sat\","
                     "\"Sun\"]},\"yAxis\":{\"type\":\"value\"},\"dataZoom\":[{\"type\":\"inside\"},{\"type\":"
                     "\"slider\",\"height\":20,\"bottom\":12}],\"series\":[{\"name\":\"Mobile\",\"type\":\"bar\","
                     "\"barMaxWidth\":28,\"data\":[120,182,191,234,290,330,310]},{\"name\":\"Desktop\",\"type\":"
                     "\"bar\",\"barMaxWidth\":28,\"data\":[90,132,151,184,240,270,290]}]})chart\").object();auto "
                     "*deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"item"},"legend":{"bottom":12},"series":[{"type":"pie","radius":["42%","68%"],"center":["50%","46%"],"label":{"show":true},"data":[{"value":1048,"name":"Search"},{"value":735,"name":"Direct"},{"value":580,"name":"Referral"},{"value":484,"name":"Social"}]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartDoughnut"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"item\"},\"legend\":{"
                     "\"bottom\":12},\"series\":[{\"type\":\"pie\",\"radius\":[\"42%\",\"68%\"],\"center\":[\"50%\","
                     "\"46%\"],\"label\":{\"show\":true},\"data\":[{\"value\":1048,\"name\":\"Search\"},{\"value\":735,"
                     "\"name\":\"Direct\"},{\"value\":580,\"name\":\"Referral\"},{\"value\":484,\"name\":\"Social\"}]}]"
                     "})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"item"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"value"},"yAxis":{"type":"value"},"dataZoom":[{"type":"inside"},{"type":"slider","height":20,"bottom":12}],"series":[{"name":"Mobile","type":"scatter","symbolSize":14,"data":[[10,12],[18,24],[26,19],[34,42],[42,36],[50,58],[58,52]]},{"name":"Desktop","type":"scatter","symbolSize":14,"data":[[12,20],[20,14],[28,31],[36,28],[44,49],[52,42],[60,64]]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartScatter"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"item\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"value\"},\"yAxis\":{\"type\":\"value\"},\"dataZoom\":[{\"type\":"
                     "\"inside\"},{\"type\":\"slider\",\"height\":20,\"bottom\":12}],\"series\":[{\"name\":\"Mobile\","
                     "\"type\":\"scatter\",\"symbolSize\":14,\"data\":[[10,12],[18,24],[26,19],[34,42],[42,36],[50,58],"
                     "[58,52]]},{\"name\":\"Desktop\",\"type\":\"scatter\",\"symbolSize\":14,\"data\":[[12,20],[20,14],"
                     "[28,31],[36,28],[44,49],[52,42],[60,64]]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri","Sat","Sun"]},"yAxis":{"type":"value"},"dataZoom":[{"type":"inside"},{"type":"slider","height":20,"bottom":12}],"series":[{"name":"Mobile","type":"line","smooth":true,"data":[120,182,191,234,290,330,310],"areaStyle":{"opacity":0.2}},{"name":"Desktop","type":"line","smooth":true,"data":[90,132,151,184,240,270,290],"areaStyle":{"opacity":0.2}}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartArea"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"category\",\"data\":[\"Mon\",\"Tue\",\"Wed\",\"Thu\",\"Fri\",\"Sat\","
                     "\"Sun\"]},\"yAxis\":{\"type\":\"value\"},\"dataZoom\":[{\"type\":\"inside\"},{\"type\":"
                     "\"slider\",\"height\":20,\"bottom\":12}],\"series\":[{\"name\":\"Mobile\",\"type\":\"line\","
                     "\"smooth\":true,\"data\":[120,182,191,234,290,330,310],\"areaStyle\":{\"opacity\":0.2}},{"
                     "\"name\":\"Desktop\",\"type\":\"line\",\"smooth\":true,\"data\":[90,132,151,184,240,270,290],"
                     "\"areaStyle\":{\"opacity\":0.2}}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri","Sat","Sun"]},"yAxis":{"type":"value"},"dataZoom":[{"type":"inside"},{"type":"slider","height":20,"bottom":12}],"series":[{"name":"Mobile","type":"line","smooth":true,"data":[120,182,191,234,290,330,310],"areaStyle":{"opacity":0.2},"stack":"total"},{"name":"Desktop","type":"line","smooth":true,"data":[90,132,151,184,240,270,290],"areaStyle":{"opacity":0.2},"stack":"total"}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartStackedLine"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"category\",\"data\":[\"Mon\",\"Tue\",\"Wed\",\"Thu\",\"Fri\",\"Sat\","
                     "\"Sun\"]},\"yAxis\":{\"type\":\"value\"},\"dataZoom\":[{\"type\":\"inside\"},{\"type\":"
                     "\"slider\",\"height\":20,\"bottom\":12}],\"series\":[{\"name\":\"Mobile\",\"type\":\"line\","
                     "\"smooth\":true,\"data\":[120,182,191,234,290,330,310],\"areaStyle\":{\"opacity\":0.2},\"stack\":"
                     "\"total\"},{\"name\":\"Desktop\",\"type\":\"line\",\"smooth\":true,\"data\":[90,132,151,184,240,"
                     "270,290],\"areaStyle\":{\"opacity\":0.2},\"stack\":\"total\"}]})chart\").object();auto "
                     "*deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri","Sat","Sun"]},"yAxis":{"type":"value"},"dataZoom":[{"type":"inside"},{"type":"slider","height":20,"bottom":12}],"series":[{"name":"Mobile","type":"line","smooth":false,"data":[120,182,191,234,290,330,310],"step":"middle"},{"name":"Desktop","type":"line","smooth":false,"data":[90,132,151,184,240,270,290],"step":"middle"}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartStepLine"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"category\",\"data\":[\"Mon\",\"Tue\",\"Wed\",\"Thu\",\"Fri\",\"Sat\","
                     "\"Sun\"]},\"yAxis\":{\"type\":\"value\"},\"dataZoom\":[{\"type\":\"inside\"},{\"type\":"
                     "\"slider\",\"height\":20,\"bottom\":12}],\"series\":[{\"name\":\"Mobile\",\"type\":\"line\","
                     "\"smooth\":false,\"data\":[120,182,191,234,290,330,310],\"step\":\"middle\"},{\"name\":"
                     "\"Desktop\",\"type\":\"line\",\"smooth\":false,\"data\":[90,132,151,184,240,270,290],\"step\":"
                     "\"middle\"}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"value"},"yAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri","Sat","Sun"]},"series":[{"name":"Mobile","type":"bar","barMaxWidth":28,"data":[120,182,191,234,290,330,310]},{"name":"Desktop","type":"bar","barMaxWidth":28,"data":[90,132,151,184,240,270,290]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartHorizontalBar"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"value\"},\"yAxis\":{\"type\":\"category\",\"data\":[\"Mon\",\"Tue\","
                     "\"Wed\",\"Thu\",\"Fri\",\"Sat\",\"Sun\"]},\"series\":[{\"name\":\"Mobile\",\"type\":\"bar\","
                     "\"barMaxWidth\":28,\"data\":[120,182,191,234,290,330,310]},{\"name\":\"Desktop\",\"type\":"
                     "\"bar\",\"barMaxWidth\":28,\"data\":[90,132,151,184,240,270,290]}]})chart\").object();auto "
                     "*deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri","Sat","Sun"]},"yAxis":{"type":"value"},"dataZoom":[{"type":"inside"},{"type":"slider","height":20,"bottom":12}],"series":[{"name":"Mobile","type":"bar","barMaxWidth":28,"data":[120,182,191,234,290,330,310],"stack":"total"},{"name":"Desktop","type":"bar","barMaxWidth":28,"data":[90,132,151,184,240,270,290],"stack":"total"}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartStackedBar"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"category\",\"data\":[\"Mon\",\"Tue\",\"Wed\",\"Thu\",\"Fri\",\"Sat\","
                     "\"Sun\"]},\"yAxis\":{\"type\":\"value\"},\"dataZoom\":[{\"type\":\"inside\"},{\"type\":"
                     "\"slider\",\"height\":20,\"bottom\":12}],\"series\":[{\"name\":\"Mobile\",\"type\":\"bar\","
                     "\"barMaxWidth\":28,\"data\":[120,182,191,234,290,330,310],\"stack\":\"total\"},{\"name\":"
                     "\"Desktop\",\"type\":\"bar\",\"barMaxWidth\":28,\"data\":[90,132,151,184,240,270,290],\"stack\":"
                     "\"total\"}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"value"},"yAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri","Sat","Sun"]},"series":[{"name":"Mobile","type":"bar","barMaxWidth":28,"data":[120,182,191,234,290,330,310]},{"name":"Desktop","type":"bar","barMaxWidth":28,"data":[-90,-132,-151,-184,-240,-270,-290]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartNegativeBar"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"value\"},\"yAxis\":{\"type\":\"category\",\"data\":[\"Mon\",\"Tue\","
                     "\"Wed\",\"Thu\",\"Fri\",\"Sat\",\"Sun\"]},\"series\":[{\"name\":\"Mobile\",\"type\":\"bar\","
                     "\"barMaxWidth\":28,\"data\":[120,182,191,234,290,330,310]},{\"name\":\"Desktop\",\"type\":"
                     "\"bar\",\"barMaxWidth\":28,\"data\":[-90,-132,-151,-184,-240,-270,-290]}]})chart\").object();"
                     "auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri","Sat","Sun"]},"yAxis":[{"type":"value"},{"type":"value","max":100}],"dataZoom":[{"type":"inside"},{"type":"slider","height":20,"bottom":12}],"series":[{"name":"Mobile","type":"bar","barMaxWidth":28,"data":[120,182,191,234,290,330,310]},{"name":"Desktop","type":"line","barMaxWidth":28,"data":[32,48,45,60,76,90,85],"yAxisIndex":1}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartMixed"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"category\",\"data\":[\"Mon\",\"Tue\",\"Wed\",\"Thu\",\"Fri\",\"Sat\","
                     "\"Sun\"]},\"yAxis\":[{\"type\":\"value\"},{\"type\":\"value\",\"max\":100}],\"dataZoom\":[{"
                     "\"type\":\"inside\"},{\"type\":\"slider\",\"height\":20,\"bottom\":12}],\"series\":[{\"name\":"
                     "\"Mobile\",\"type\":\"bar\",\"barMaxWidth\":28,\"data\":[120,182,191,234,290,330,310]},{\"name\":"
                     "\"Desktop\",\"type\":\"line\",\"barMaxWidth\":28,\"data\":[32,48,45,60,76,90,85],\"yAxisIndex\":"
                     "1}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"item"},"legend":{"bottom":12},"series":[{"type":"pie","radius":"65%","center":["50%","46%"],"label":{"show":true},"data":[{"value":1048,"name":"Search"},{"value":735,"name":"Direct"},{"value":580,"name":"Referral"},{"value":484,"name":"Social"}]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartPie"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"item\"},\"legend\":{"
                     "\"bottom\":12},\"series\":[{\"type\":\"pie\",\"radius\":\"65%\",\"center\":[\"50%\",\"46%\"],"
                     "\"label\":{\"show\":true},\"data\":[{\"value\":1048,\"name\":\"Search\"},{\"value\":735,\"name\":"
                     "\"Direct\"},{\"value\":580,\"name\":\"Referral\"},{\"value\":484,\"name\":\"Social\"}]}]})"
                     "chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"item"},"legend":{"bottom":12},"series":[{"type":"pie","radius":["20%","68%"],"center":["50%","46%"],"label":{"show":true},"data":[{"value":1048,"name":"Search"},{"value":735,"name":"Direct"},{"value":580,"name":"Referral"},{"value":484,"name":"Social"}],"roseType":"area"}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartRose"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"item\"},\"legend\":{"
                     "\"bottom\":12},\"series\":[{\"type\":\"pie\",\"radius\":[\"20%\",\"68%\"],\"center\":[\"50%\","
                     "\"46%\"],\"label\":{\"show\":true},\"data\":[{\"value\":1048,\"name\":\"Search\"},{\"value\":735,"
                     "\"name\":\"Direct\"},{\"value\":580,\"name\":\"Referral\"},{\"value\":484,\"name\":\"Social\"}],"
                     "\"roseType\":\"area\"}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"item"},"legend":{"bottom":12},"series":[{"type":"pie","radius":["48%","68%"],"center":["50%","46%"],"label":{"show":true},"data":[{"value":1048,"name":"Search"},{"value":735,"name":"Direct"},{"value":580,"name":"Referral"},{"value":484,"name":"Social"}]},{"type":"pie","radius":["20%","38%"],"center":["50%","46%"],"label":{"position":"inside"},"data":[{"name":"Mobile","value":60},{"name":"Desktop","value":40}]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartNestedPie"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"item\"},\"legend\":{"
                     "\"bottom\":12},\"series\":[{\"type\":\"pie\",\"radius\":[\"48%\",\"68%\"],\"center\":[\"50%\","
                     "\"46%\"],\"label\":{\"show\":true},\"data\":[{\"value\":1048,\"name\":\"Search\"},{\"value\":735,"
                     "\"name\":\"Direct\"},{\"value\":580,\"name\":\"Referral\"},{\"value\":484,\"name\":\"Social\"}]},"
                     "{\"type\":\"pie\",\"radius\":[\"20%\",\"38%\"],\"center\":[\"50%\",\"46%\"],\"label\":{"
                     "\"position\":\"inside\"},\"data\":[{\"name\":\"Mobile\",\"value\":60},{\"name\":\"Desktop\","
                     "\"value\":40}]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"item"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"value"},"yAxis":{"type":"value"},"dataZoom":[{"type":"inside"},{"type":"slider","height":20,"bottom":12}],"series":[{"name":"Mobile","type":"scatter","symbolSize":14,"data":[{"value":[10,12],"symbolSize":12},{"value":[18,24],"symbolSize":18},{"value":[26,19],"symbolSize":24},{"value":[34,42],"symbolSize":30},{"value":[42,36],"symbolSize":36},{"value":[50,58],"symbolSize":42},{"value":[58,52],"symbolSize":48}]},{"name":"Desktop","type":"scatter","symbolSize":14,"data":[{"value":[12,20],"symbolSize":12},{"value":[20,14],"symbolSize":18},{"value":[28,31],"symbolSize":24},{"value":[36,28],"symbolSize":30},{"value":[44,49],"symbolSize":36},{"value":[52,42],"symbolSize":42},{"value":[60,64],"symbolSize":48}]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartBubble"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"item\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"value\"},\"yAxis\":{\"type\":\"value\"},\"dataZoom\":[{\"type\":"
                     "\"inside\"},{\"type\":\"slider\",\"height\":20,\"bottom\":12}],\"series\":[{\"name\":\"Mobile\","
                     "\"type\":\"scatter\",\"symbolSize\":14,\"data\":[{\"value\":[10,12],\"symbolSize\":12},{"
                     "\"value\":[18,24],\"symbolSize\":18},{\"value\":[26,19],\"symbolSize\":24},{\"value\":[34,42],"
                     "\"symbolSize\":30},{\"value\":[42,36],\"symbolSize\":36},{\"value\":[50,58],\"symbolSize\":42},{"
                     "\"value\":[58,52],\"symbolSize\":48}]},{\"name\":\"Desktop\",\"type\":\"scatter\",\"symbolSize\":"
                     "14,\"data\":[{\"value\":[12,20],\"symbolSize\":12},{\"value\":[20,14],\"symbolSize\":18},{"
                     "\"value\":[28,31],\"symbolSize\":24},{\"value\":[36,28],\"symbolSize\":30},{\"value\":[44,49],"
                     "\"symbolSize\":36},{\"value\":[52,42],\"symbolSize\":42},{\"value\":[60,64],\"symbolSize\":48}]}]"
                     "})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"item"},"legend":{"top":8,"data":["Mobile","Desktop"]},"grid":{"left":48,"right":24,"top":56,"bottom":72},"xAxis":{"type":"value"},"yAxis":{"type":"value"},"dataZoom":[{"type":"inside"},{"type":"slider","height":20,"bottom":12}],"series":[{"name":"Mobile","type":"effectScatter","symbolSize":14,"data":[[10,12],[18,24],[26,19],[34,42],[42,36],[50,58],[58,52]],"rippleEffect":{"scale":3,"brushType":"stroke"}},{"name":"Desktop","type":"effectScatter","symbolSize":14,"data":[[12,20],[20,14],[28,31],[36,28],[44,49],[52,42],[60,64]],"rippleEffect":{"scale":3,"brushType":"stroke"}}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartEffectScatter"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"item\"},\"legend\":{\"top\":"
                     "8,\"data\":[\"Mobile\",\"Desktop\"]},\"grid\":{\"left\":48,\"right\":24,\"top\":56,\"bottom\":72}"
                     ",\"xAxis\":{\"type\":\"value\"},\"yAxis\":{\"type\":\"value\"},\"dataZoom\":[{\"type\":"
                     "\"inside\"},{\"type\":\"slider\",\"height\":20,\"bottom\":12}],\"series\":[{\"name\":\"Mobile\","
                     "\"type\":\"effectScatter\",\"symbolSize\":14,\"data\":[[10,12],[18,24],[26,19],[34,42],[42,36],["
                     "50,58],[58,52]],\"rippleEffect\":{\"scale\":3,\"brushType\":\"stroke\"}},{\"name\":\"Desktop\","
                     "\"type\":\"effectScatter\",\"symbolSize\":14,\"data\":[[12,20],[20,14],[28,31],[36,28],[44,49],["
                     "52,42],[60,64]],\"rippleEffect\":{\"scale\":3,\"brushType\":\"stroke\"}}]})chart\").object();"
                     "auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"legend":{"bottom":0},"radar":{"radius":"65%","indicator":[{"name":"Speed","max":100},{"name":"Quality","max":100},{"name":"Cost","max":100},{"name":"Reliability","max":100},{"name":"Coverage","max":100}]},"series":[{"type":"radar","areaStyle":{"opacity":0.15},"data":[{"name":"Mobile","value":[90,80,60,85,75]},{"name":"Desktop","value":[70,95,80,90,60]}]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartRadar"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"legend\":{\"bottom\":0},\"radar\":{"
                     "\"radius\":\"65%\",\"indicator\":[{\"name\":\"Speed\",\"max\":100},{\"name\":\"Quality\",\"max\":"
                     "100},{\"name\":\"Cost\",\"max\":100},{\"name\":\"Reliability\",\"max\":100},{\"name\":"
                     "\"Coverage\",\"max\":100}]},\"series\":[{\"type\":\"radar\",\"areaStyle\":{\"opacity\":0.15},"
                     "\"data\":[{\"name\":\"Mobile\",\"value\":[90,80,60,85,75]},{\"name\":\"Desktop\",\"value\":[70,"
                     "95,80,90,60]}]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"series":[{"type":"gauge","min":0,"max":100,"radius":"80%","detail":{"formatter":"{value}%"},"data":[{"name":"Completion","value":72}]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartGauge"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"series\":[{\"type\":\"gauge\",\"min\":"
                     "0,\"max\":100,\"radius\":\"80%\",\"detail\":{\"formatter\":\"{value}%\"},\"data\":[{\"name\":"
                     "\"Completion\",\"value\":72}]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"series":[{"type":"gauge","min":0,"max":100,"radius":"80%","detail":{"formatter":"{value}%"},"data":[{"name":"Completion","value":72}],"startAngle":90,"endAngle":-270,"progress":{"show":true,"roundCap":true},"pointer":{"show":false},"axisLine":{"lineStyle":{"width":20}},"axisTick":{"show":false},"splitLine":{"show":false},"axisLabel":{"show":false}}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartProgressGauge"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"series\":[{\"type\":\"gauge\",\"min\":"
                     "0,\"max\":100,\"radius\":\"80%\",\"detail\":{\"formatter\":\"{value}%\"},\"data\":[{\"name\":"
                     "\"Completion\",\"value\":72}],\"startAngle\":90,\"endAngle\":-270,\"progress\":{\"show\":true,"
                     "\"roundCap\":true},\"pointer\":{\"show\":false},\"axisLine\":{\"lineStyle\":{\"width\":20}},"
                     "\"axisTick\":{\"show\":false},\"splitLine\":{\"show\":false},\"axisLabel\":{\"show\":false}}]})"
                     "chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"item"},"legend":{"bottom":0},"series":[{"type":"funnel","top":20,"bottom":50,"left":"15%","width":"70%","label":{"position":"inside"},"data":[{"name":"Visitors","value":100},{"name":"Signups","value":82},{"name":"Trials","value":64},{"name":"Orders","value":46},{"name":"Renewals","value":28}]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartFunnel"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"item\"},\"legend\":{"
                     "\"bottom\":0},\"series\":[{\"type\":\"funnel\",\"top\":20,\"bottom\":50,\"left\":\"15%\","
                     "\"width\":\"70%\",\"label\":{\"position\":\"inside\"},\"data\":[{\"name\":\"Visitors\",\"value\":"
                     "100},{\"name\":\"Signups\",\"value\":82},{\"name\":\"Trials\",\"value\":64},{\"name\":\"Orders\","
                     "\"value\":46},{\"name\":\"Renewals\",\"value\":28}]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"grid":{"left":55,"right":25,"top":25,"bottom":75},"xAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri","Sat","Sun"]},"yAxis":{"type":"category","data":["00:00","06:00","12:00","18:00"]},"visualMap":{"min":0,"max":100,"orient":"horizontal","left":"center","bottom":0},"series":[{"type":"heatmap","label":{"show":true},"data":[[0,0,0],[0,1,23],[0,2,46],[0,3,69],[1,0,19],[1,1,42],[1,2,65],[1,3,88],[2,0,38],[2,1,61],[2,2,84],[2,3,6],[3,0,57],[3,1,80],[3,2,2],[3,3,25],[4,0,76],[4,1,99],[4,2,21],[4,3,44],[5,0,95],[5,1,17],[5,2,40],[5,3,63],[6,0,13],[6,1,36],[6,2,59],[6,3,82]]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartHeatmap"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"grid\":{\"left\":55,\"right\":25,"
                     "\"top\":25,\"bottom\":75},\"xAxis\":{\"type\":\"category\",\"data\":[\"Mon\",\"Tue\",\"Wed\","
                     "\"Thu\",\"Fri\",\"Sat\",\"Sun\"]},\"yAxis\":{\"type\":\"category\",\"data\":[\"00:00\",\"06:00\","
                     "\"12:00\",\"18:00\"]},\"visualMap\":{\"min\":0,\"max\":100,\"orient\":\"horizontal\",\"left\":"
                     "\"center\",\"bottom\":0},\"series\":[{\"type\":\"heatmap\",\"label\":{\"show\":true},\"data\":[["
                     "0,0,0],[0,1,23],[0,2,46],[0,3,69],[1,0,19],[1,1,42],[1,2,65],[1,3,88],[2,0,38],[2,1,61],[2,2,84],"
                     "[2,3,6],[3,0,57],[3,1,80],[3,2,2],[3,3,25],[4,0,76],[4,1,99],[4,2,21],[4,3,44],[5,0,95],[5,1,17],"
                     "[5,2,40],[5,3,63],[6,0,13],[6,1,36],[6,2,59],[6,3,82]]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"calendar":{"top":65,"left":60,"right":30,"range":"2026-10","cellSize":["auto","auto"],"yearLabel":{"show":false},"bottom":70},"visualMap":{"min":0,"max":100,"orient":"horizontal","left":"center","bottom":0},"series":[{"type":"heatmap","coordinateSystem":"calendar","data":[["2026-10-01",17],["2026-10-02",34],["2026-10-03",51],["2026-10-04",68],["2026-10-05",85],["2026-10-06",1],["2026-10-07",18],["2026-10-08",35],["2026-10-09",52],["2026-10-10",69],["2026-10-11",86],["2026-10-12",2],["2026-10-13",19],["2026-10-14",36],["2026-10-15",53],["2026-10-16",70],["2026-10-17",87],["2026-10-18",3],["2026-10-19",20],["2026-10-20",37],["2026-10-21",54],["2026-10-22",71],["2026-10-23",88],["2026-10-24",4],["2026-10-25",21],["2026-10-26",38],["2026-10-27",55],["2026-10-28",72],["2026-10-29",89],["2026-10-30",5],["2026-10-31",22]]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartCalendar"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"calendar\":{\"top\":65,\"left\":60,"
                     "\"right\":30,\"range\":\"2026-10\",\"cellSize\":[\"auto\",\"auto\"],\"yearLabel\":{\"show\":"
                     "false},\"bottom\":70},\"visualMap\":{\"min\":0,\"max\":100,\"orient\":\"horizontal\",\"left\":"
                     "\"center\",\"bottom\":0},\"series\":[{\"type\":\"heatmap\",\"coordinateSystem\":\"calendar\","
                     "\"data\":[[\"2026-10-01\",17],[\"2026-10-02\",34],[\"2026-10-03\",51],[\"2026-10-04\",68],["
                     "\"2026-10-05\",85],[\"2026-10-06\",1],[\"2026-10-07\",18],[\"2026-10-08\",35],[\"2026-10-09\",52]"
                     ",[\"2026-10-10\",69],[\"2026-10-11\",86],[\"2026-10-12\",2],[\"2026-10-13\",19],[\"2026-10-14\","
                     "36],[\"2026-10-15\",53],[\"2026-10-16\",70],[\"2026-10-17\",87],[\"2026-10-18\",3],[\"2026-10-"
                     "19\",20],[\"2026-10-20\",37],[\"2026-10-21\",54],[\"2026-10-22\",71],[\"2026-10-23\",88],[\"2026-"
                     "10-24\",4],[\"2026-10-25\",21],[\"2026-10-26\",38],[\"2026-10-27\",55],[\"2026-10-28\",72],["
                     "\"2026-10-29\",89],[\"2026-10-30\",5],[\"2026-10-31\",22]]}]})chart\").object();auto "
                     "*deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"grid":{"left":55,"right":25,"top":25,"bottom":65},"xAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri","Sat","Sun"]},"yAxis":{"scale":true},"dataZoom":[{"type":"inside"},{"type":"slider","height":20,"bottom":0}],"series":[{"type":"candlestick","data":[[20,25,18,28],[25,23,20,29],[23,30,21,32],[30,28,26,34],[28,35,27,38],[35,33,31,39],[33,40,32,42]]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartCandlestick"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"grid\":{\"left\":"
                     "55,\"right\":25,\"top\":25,\"bottom\":65},\"xAxis\":{\"type\":\"category\",\"data\":[\"Mon\","
                     "\"Tue\",\"Wed\",\"Thu\",\"Fri\",\"Sat\",\"Sun\"]},\"yAxis\":{\"scale\":true},\"dataZoom\":[{"
                     "\"type\":\"inside\"},{\"type\":\"slider\",\"height\":20,\"bottom\":0}],\"series\":[{\"type\":"
                     "\"candlestick\",\"data\":[[20,25,18,28],[25,23,20,29],[23,30,21,32],[30,28,26,34],[28,35,27,38],["
                     "35,33,31,39],[33,40,32,42]]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"item"},"grid":{"left":50,"right":25,"top":25,"bottom":40},"xAxis":{"type":"category","data":["Mobile","Desktop","Search","Social"]},"yAxis":{"type":"value"},"series":[{"type":"boxplot","data":[[5,15,25,35,50],[10,25,40,55,70],[8,20,32,48,65],[12,30,45,62,85]]},{"type":"scatter","data":[[0,65],[2,80],[3,95]]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartBoxplot"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"item\"},\"grid\":{\"left\":"
                     "50,\"right\":25,\"top\":25,\"bottom\":40},\"xAxis\":{\"type\":\"category\",\"data\":[\"Mobile\","
                     "\"Desktop\",\"Search\",\"Social\"]},\"yAxis\":{\"type\":\"value\"},\"series\":[{\"type\":"
                     "\"boxplot\",\"data\":[[5,15,25,35,50],[10,25,40,55,70],[8,20,32,48,65],[12,30,45,62,85]]},{"
                     "\"type\":\"scatter\",\"data\":[[0,65],[2,80],[3,95]]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"series":[{"type":"graph","layout":"circular","roam":true,"symbolSize":64,"label":{"show":true},"edgeSymbol":["none","arrow"],"lineStyle":{"curveness":0.15},"data":[{"name":"Client"},{"name":"Gateway"},{"name":"Service"},{"name":"Storage"},{"name":"Cache"}],"links":[{"source":"Client","target":"Gateway"},{"source":"Gateway","target":"Service"},{"source":"Service","target":"Storage"},{"source":"Service","target":"Cache"},{"source":"Client","target":"Cache"}],"top":35,"bottom":35}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartGraph"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"series\":[{\"type\":\"graph\","
                     "\"layout\":\"circular\",\"roam\":true,\"symbolSize\":64,\"label\":{\"show\":true},\"edgeSymbol\":"
                     "[\"none\",\"arrow\"],\"lineStyle\":{\"curveness\":0.15},\"data\":[{\"name\":\"Client\"},{"
                     "\"name\":\"Gateway\"},{\"name\":\"Service\"},{\"name\":\"Storage\"},{\"name\":\"Cache\"}],"
                     "\"links\":[{\"source\":\"Client\",\"target\":\"Gateway\"},{\"source\":\"Gateway\",\"target\":"
                     "\"Service\"},{\"source\":\"Service\",\"target\":\"Storage\"},{\"source\":\"Service\",\"target\":"
                     "\"Cache\"},{\"source\":\"Client\",\"target\":\"Cache\"}],\"top\":35,\"bottom\":35}]})chart\")."
                     "object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"series":[{"type":"tree","top":30,"bottom":30,"left":"12%","right":"18%","symbolSize":12,"initialTreeDepth":-1,"label":{"position":"left"},"leaves":{"label":{"position":"right"}},"data":[{"name":"EUI","children":[{"name":"Interface","children":[{"name":"QML"},{"name":"Controls"}]},{"name":"Engine","children":[{"name":"C++"},{"name":"Rendering"}]}]}]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartTree"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"series\":[{\"type\":\"tree\",\"top\":"
                     "30,\"bottom\":30,\"left\":\"12%\",\"right\":\"18%\",\"symbolSize\":12,\"initialTreeDepth\":-1,"
                     "\"label\":{\"position\":\"left\"},\"leaves\":{\"label\":{\"position\":\"right\"}},\"data\":[{"
                     "\"name\":\"EUI\",\"children\":[{\"name\":\"Interface\",\"children\":[{\"name\":\"QML\"},{"
                     "\"name\":\"Controls\"}]},{\"name\":\"Engine\",\"children\":[{\"name\":\"C++\"},{\"name\":"
                     "\"Rendering\"}]}]}]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"series":[{"type":"tree","top":30,"bottom":30,"left":"10%","right":"10%","symbolSize":12,"initialTreeDepth":-1,"label":{"position":"right","distance":8},"leaves":{"label":{"position":"right"}},"data":[{"name":"EUI","children":[{"name":"Interface","children":[{"name":"QML"},{"name":"Controls"}]},{"name":"Engine","children":[{"name":"C++"},{"name":"Rendering"}]}]}],"layout":"radial"}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartRadialTree"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"series\":[{\"type\":\"tree\",\"top\":"
                     "30,\"bottom\":30,\"left\":\"10%\",\"right\":\"10%\",\"symbolSize\":12,\"initialTreeDepth\":-1,"
                     "\"label\":{\"position\":\"right\",\"distance\":8},\"leaves\":{\"label\":{\"position\":\"right\"}}"
                     ",\"data\":[{\"name\":\"EUI\",\"children\":[{\"name\":\"Interface\",\"children\":[{\"name\":"
                     "\"QML\"},{\"name\":\"Controls\"}]},{\"name\":\"Engine\",\"children\":[{\"name\":\"C++\"},{"
                     "\"name\":\"Rendering\"}]}]}],\"layout\":\"radial\"}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"series":[{"type":"treemap","top":15,"bottom":35,"left":10,"right":10,"upperLabel":{"show":true,"height":24,"color":"#303133"},"data":[{"name":"Mobile","value":60,"children":[{"name":"Search","value":35},{"name":"Social","value":25}]},{"name":"Desktop","value":40,"children":[{"name":"Direct","value":25},{"name":"Referral","value":15}]}],"itemStyle":{"borderColor":"#e8edf4","borderWidth":3,"gapWidth":3}}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartTreemap"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"series\":[{\"type\":\"treemap\","
                     "\"top\":15,\"bottom\":35,\"left\":10,\"right\":10,\"upperLabel\":{\"show\":true,\"height\":24,"
                     "\"color\":\"#303133\"},\"data\":[{\"name\":\"Mobile\",\"value\":60,\"children\":[{\"name\":"
                     "\"Search\",\"value\":35},{\"name\":\"Social\",\"value\":25}]},{\"name\":\"Desktop\",\"value\":40,"
                     "\"children\":[{\"name\":\"Direct\",\"value\":25},{\"name\":\"Referral\",\"value\":15}]}],"
                     "\"itemStyle\":{\"borderColor\":\"#e8edf4\",\"borderWidth\":3,\"gapWidth\":3}}]})chart\").object()"
                     ";auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"series":[{"type":"sunburst","radius":["15%","80%"],"label":{"rotate":"radial"},"data":[{"name":"Mobile","value":60,"children":[{"name":"Search","value":35},{"name":"Social","value":25}]},{"name":"Desktop","value":40,"children":[{"name":"Direct","value":25},{"name":"Referral","value":15}]}]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartSunburst"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"series\":[{\"type\":\"sunburst\","
                     "\"radius\":[\"15%\",\"80%\"],\"label\":{\"rotate\":\"radial\"},\"data\":[{\"name\":\"Mobile\","
                     "\"value\":60,\"children\":[{\"name\":\"Search\",\"value\":35},{\"name\":\"Social\",\"value\":25}]"
                     "},{\"name\":\"Desktop\",\"value\":40,\"children\":[{\"name\":\"Direct\",\"value\":25},{\"name\":"
                     "\"Referral\",\"value\":15}]}]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"item"},"series":[{"type":"sankey","left":35,"right":90,"top":25,"bottom":25,"lineStyle":{"color":"source","curveness":0.5},"data":[{"name":"Search"},{"name":"Social"},{"name":"Mobile"},{"name":"Desktop"},{"name":"Orders"}],"links":[{"source":"Search","target":"Mobile","value":40},{"source":"Search","target":"Desktop","value":25},{"source":"Social","target":"Mobile","value":30},{"source":"Social","target":"Desktop","value":15},{"source":"Mobile","target":"Orders","value":55},{"source":"Desktop","target":"Orders","value":30}]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartSankey"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"item\"},\"series\":[{"
                     "\"type\":\"sankey\",\"left\":35,\"right\":90,\"top\":25,\"bottom\":25,\"lineStyle\":{\"color\":"
                     "\"source\",\"curveness\":0.5},\"data\":[{\"name\":\"Search\"},{\"name\":\"Social\"},{\"name\":"
                     "\"Mobile\"},{\"name\":\"Desktop\"},{\"name\":\"Orders\"}],\"links\":[{\"source\":\"Search\","
                     "\"target\":\"Mobile\",\"value\":40},{\"source\":\"Search\",\"target\":\"Desktop\",\"value\":25},{"
                     "\"source\":\"Social\",\"target\":\"Mobile\",\"value\":30},{\"source\":\"Social\",\"target\":"
                     "\"Desktop\",\"value\":15},{\"source\":\"Mobile\",\"target\":\"Orders\",\"value\":55},{\"source\":"
                     "\"Desktop\",\"target\":\"Orders\",\"value\":30}]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"parallel":{"left":55,"right":55,"top":40,"bottom":35},"parallelAxis":[{"dim":0,"name":"Speed","min":0,"max":100},{"dim":1,"name":"Quality","min":0,"max":100},{"dim":2,"name":"Cost","min":0,"max":100},{"dim":3,"name":"Reliability","min":0,"max":100},{"dim":4,"name":"Coverage","min":0,"max":100}],"series":[{"type":"parallel","lineStyle":{"width":2,"opacity":0.6},"data":[[90,80,60,85,75],[70,95,80,90,60],[60,70,95,65,90],[85,65,70,95,80]]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartParallel"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"parallel\":{\"left\":55,\"right\":55,\"top\":40,"
                     "\"bottom\":35},\"parallelAxis\":[{\"dim\":0,\"name\":\"Speed\",\"min\":0,\"max\":100},{\"dim\":1,"
                     "\"name\":\"Quality\",\"min\":0,\"max\":100},{\"dim\":2,\"name\":\"Cost\",\"min\":0,\"max\":100},{"
                     "\"dim\":3,\"name\":\"Reliability\",\"min\":0,\"max\":100},{\"dim\":4,\"name\":\"Coverage\","
                     "\"min\":0,\"max\":100}],\"series\":[{\"type\":\"parallel\",\"lineStyle\":{\"width\":2,"
                     "\"opacity\":0.6},\"data\":[[90,80,60,85,75],[70,95,80,90,60],[60,70,95,65,90],[85,65,70,95,80]]}]"
                     "})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"legend":{"bottom":0},"singleAxis":{"type":"time","top":30,"bottom":60},"series":[{"type":"themeRiver","data":[["2026-10-01",23,"Mobile"],["2026-10-01",24,"Desktop"],["2026-10-01",25,"Search"],["2026-10-02",26,"Mobile"],["2026-10-02",28,"Desktop"],["2026-10-02",30,"Search"],["2026-10-03",29,"Mobile"],["2026-10-03",32,"Desktop"],["2026-10-03",35,"Search"],["2026-10-04",32,"Mobile"],["2026-10-04",36,"Desktop"],["2026-10-04",40,"Search"],["2026-10-05",35,"Mobile"],["2026-10-05",40,"Desktop"],["2026-10-05",45,"Search"],["2026-10-06",38,"Mobile"],["2026-10-06",44,"Desktop"],["2026-10-06",50,"Search"],["2026-10-07",41,"Mobile"],["2026-10-07",48,"Desktop"],["2026-10-07",20,"Search"],["2026-10-08",44,"Mobile"],["2026-10-08",52,"Desktop"],["2026-10-08",25,"Search"],["2026-10-09",47,"Mobile"],["2026-10-09",21,"Desktop"],["2026-10-09",30,"Search"],["2026-10-10",50,"Mobile"],["2026-10-10",25,"Desktop"],["2026-10-10",35,"Search"],["2026-10-11",53,"Mobile"],["2026-10-11",29,"Desktop"],["2026-10-11",40,"Search"],["2026-10-12",21,"Mobile"],["2026-10-12",33,"Desktop"],["2026-10-12",45,"Search"],["2026-10-13",24,"Mobile"],["2026-10-13",37,"Desktop"],["2026-10-13",50,"Search"],["2026-10-14",27,"Mobile"],["2026-10-14",41,"Desktop"],["2026-10-14",20,"Search"]],"label":{"show":false}}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartThemeRiver"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"legend\":{"
                     "\"bottom\":0},\"singleAxis\":{\"type\":\"time\",\"top\":30,\"bottom\":60},\"series\":[{\"type\":"
                     "\"themeRiver\",\"data\":[[\"2026-10-01\",23,\"Mobile\"],[\"2026-10-01\",24,\"Desktop\"],[\"2026-"
                     "10-01\",25,\"Search\"],[\"2026-10-02\",26,\"Mobile\"],[\"2026-10-02\",28,\"Desktop\"],[\"2026-10-"
                     "02\",30,\"Search\"],[\"2026-10-03\",29,\"Mobile\"],[\"2026-10-03\",32,\"Desktop\"],[\"2026-10-"
                     "03\",35,\"Search\"],[\"2026-10-04\",32,\"Mobile\"],[\"2026-10-04\",36,\"Desktop\"],[\"2026-10-"
                     "04\",40,\"Search\"],[\"2026-10-05\",35,\"Mobile\"],[\"2026-10-05\",40,\"Desktop\"],[\"2026-10-"
                     "05\",45,\"Search\"],[\"2026-10-06\",38,\"Mobile\"],[\"2026-10-06\",44,\"Desktop\"],[\"2026-10-"
                     "06\",50,\"Search\"],[\"2026-10-07\",41,\"Mobile\"],[\"2026-10-07\",48,\"Desktop\"],[\"2026-10-"
                     "07\",20,\"Search\"],[\"2026-10-08\",44,\"Mobile\"],[\"2026-10-08\",52,\"Desktop\"],[\"2026-10-"
                     "08\",25,\"Search\"],[\"2026-10-09\",47,\"Mobile\"],[\"2026-10-09\",21,\"Desktop\"],[\"2026-10-"
                     "09\",30,\"Search\"],[\"2026-10-10\",50,\"Mobile\"],[\"2026-10-10\",25,\"Desktop\"],[\"2026-10-"
                     "10\",35,\"Search\"],[\"2026-10-11\",53,\"Mobile\"],[\"2026-10-11\",29,\"Desktop\"],[\"2026-10-"
                     "11\",40,\"Search\"],[\"2026-10-12\",21,\"Mobile\"],[\"2026-10-12\",33,\"Desktop\"],[\"2026-10-"
                     "12\",45,\"Search\"],[\"2026-10-13\",24,\"Mobile\"],[\"2026-10-13\",37,\"Desktop\"],[\"2026-10-"
                     "13\",50,\"Search\"],[\"2026-10-14\",27,\"Mobile\"],[\"2026-10-14\",41,\"Desktop\"],[\"2026-10-"
                     "14\",20,\"Search\"]],\"label\":{\"show\":false}}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"legend":{"bottom":0},"polar":{"radius":"70%"},"angleAxis":{"type":"category","data":["Mon","Tue","Wed","Thu","Fri"]},"radiusAxis":{},"series":[{"name":"Mobile","type":"bar","coordinateSystem":"polar","stack":"total","data":[12,18,15,25,20]},{"name":"Desktop","type":"bar","coordinateSystem":"polar","stack":"total","data":[8,12,10,15,18]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartPolarBar"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"legend\":{\"bottom\":0},\"polar\":{"
                     "\"radius\":\"70%\"},\"angleAxis\":{\"type\":\"category\",\"data\":[\"Mon\",\"Tue\",\"Wed\","
                     "\"Thu\",\"Fri\"]},\"radiusAxis\":{},\"series\":[{\"name\":\"Mobile\",\"type\":\"bar\","
                     "\"coordinateSystem\":\"polar\",\"stack\":\"total\",\"data\":[12,18,15,25,20]},{\"name\":"
                     "\"Desktop\",\"type\":\"bar\",\"coordinateSystem\":\"polar\",\"stack\":\"total\",\"data\":[8,12,"
                     "10,15,18]}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"grid":{"left":50,"right":25,"top":25,"bottom":40},"xAxis":{"type":"category","data":["QML","C++","Qt"]},"yAxis":{"type":"value"},"series":[{"type":"pictorialBar","symbol":"roundRect","symbolRepeat":true,"symbolSize":[35,10],"symbolMargin":3,"data":[75,92,86]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartPictorialBar"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"grid\":{\"left\":50,\"right\":25,"
                     "\"top\":25,\"bottom\":40},\"xAxis\":{\"type\":\"category\",\"data\":[\"QML\",\"C++\",\"Qt\"]},"
                     "\"yAxis\":{\"type\":\"value\"},\"series\":[{\"type\":\"pictorialBar\",\"symbol\":\"roundRect\","
                     "\"symbolRepeat\":true,\"symbolSize\":[35,10],\"symbolMargin\":3,\"data\":[75,92,86]}]})chart\")."
                     "object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{},"grid":{"left":35,"right":35,"top":25,"bottom":30},"xAxis":{"min":0,"max":100},"yAxis":{"min":0,"max":100},"series":[{"type":"lines","coordinateSystem":"cartesian2d","effect":{"show":true,"symbolSize":6},"lineStyle":{"width":2,"curveness":0.2},"data":[{"coords":[[10,20],[90,80]]},{"coords":[[10,80],[90,20]]},{"coords":[[10,50],[90,50]]}]}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartLines"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{},\"grid\":{\"left\":35,\"right\":35,"
                     "\"top\":25,\"bottom\":30},\"xAxis\":{\"min\":0,\"max\":100},\"yAxis\":{\"min\":0,\"max\":100},"
                     "\"series\":[{\"type\":\"lines\",\"coordinateSystem\":\"cartesian2d\",\"effect\":{\"show\":true,"
                     "\"symbolSize\":6},\"lineStyle\":{\"width\":2,\"curveness\":0.2},\"data\":[{\"coords\":[[10,20],["
                     "90,80]]},{\"coords\":[[10,80],[90,20]]},{\"coords\":[[10,50],[90,50]]}]}]})chart\").object();"
                     "auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            const auto option =
                QJsonDocument::fromJson(
                    R"chart({"tooltip":{"trigger":"axis"},"legend":{"bottom":0},"grid":{"left":50,"right":25,"top":25,"bottom":65},"dataset":{"source":[["Product","Mobile","Desktop"],["QML",75,90],["C++",85,70],["Qt",95,80]]},"xAxis":{"type":"category"},"yAxis":{},"series":[{"type":"bar","encode":{"x":"Product","y":"Mobile"}},{"type":"bar","encode":{"x":"Product","y":"Desktop"}}]})chart")
                    .object();
            auto *deferred = new EDeferred(preview);
            deferred->setPlaceholderHeight(360);
            deferred->setFactory(
                [option, chinese]
                {
                    auto *chart = new EECharts;
                    chart->setFixedSize(640, 360);
                    chart->setLanguage(chinese ? "zh" : "en");
                    chart->setOption(option);
                    return chart;
                });
            preview->addWidget(deferred);
            cases.append(
                {tr("ApacheChartDataset"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nconst auto "
                     "option=QJsonDocument::fromJson(R\"chart({\"tooltip\":{\"trigger\":\"axis\"},\"legend\":{"
                     "\"bottom\":0},\"grid\":{\"left\":50,\"right\":25,\"top\":25,\"bottom\":65},\"dataset\":{"
                     "\"source\":[[\"Product\",\"Mobile\",\"Desktop\"],[\"QML\",75,90],[\"C++\",85,70],[\"Qt\",95,80]]}"
                     ",\"xAxis\":{\"type\":\"category\"},\"yAxis\":{},\"series\":[{\"type\":\"bar\",\"encode\":{\"x\":"
                     "\"Product\",\"y\":\"Mobile\"}},{\"type\":\"bar\",\"encode\":{\"x\":\"Product\",\"y\":\"Desktop\"}"
                     "}]})chart\").object();auto *deferred=new "
                     "EDeferred(preview);deferred->setPlaceholderHeight(360);deferred->setFactory([option,chinese]{"
                     "auto *chart=new EECharts;chart->setFixedSize(640,360);chart->setLanguage(chinese ? \"zh\" : "
                     "\"en\");chart->setOption(option);return chart;});preview->addWidget(deferred);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ETour")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *actions = new ESpace(preview);
            actions->setSize(12);
            actions->setWrap(false);
            auto *target = new EButton(chinese ? QStringLiteral("开始引导") : QString("Start tour"), actions);
            target->setObjectName("tourStart");
            target->setStyleType(EStyle::Primary);
            auto *nextTarget = new EButton(chinese ? QStringLiteral("下一步操作") : QString("Next action"), actions);
            nextTarget->setObjectName("tourNextAction");
            actions->addWidget(target);
            actions->addWidget(nextTarget);
            preview->addWidget(actions);
            auto *tour = new ETour(preview);
            tour->setLocale(QLocale(chinese ? QLocale::Chinese : QLocale::English));
            tour->setSteps(
                {QVariantMap{{"target", QVariant::fromValue<QObject *>(target)},
                             {"title", chinese ? QStringLiteral("欢迎") : QString("Welcome")},
                             {"description",
                              chinese ? QStringLiteral("此按钮可以开始界面引导。")
                                      : QString("This button starts the guided tour.")}},
                 QVariantMap{{"target", QVariant::fromValue<QObject *>(nextTarget)},
                             {"title", chinese ? QStringLiteral("继续操作") : QString("Continue")},
                             {"description",
                              chinese ? QStringLiteral("您已经了解主要操作，点击完成结束引导。")
                                      : QString("You have learned the main actions. Click Finish to end the tour.")}}});
            QObject::connect(target, &EButton::clicked, tour, &ETour::start);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLocale>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *previ"
                     "ew = new EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *actions = ne"
                     "w ESpace(preview);\nactions->setSize(12);\nactions->setWrap(false);\nauto *target = new EButton(chinese"
                     " ? QStringLiteral(\"开始引导\") : QString(\"Start tour\"), actions);\ntarget->setObjectName(\"tourStart\");"
                     "\ntarget->setStyleType(EStyle::Primary);\nauto *nextTarget = new EButton(chinese ? QStringLiteral(\"下一步"
                     "操作\") : QString(\"Next action\"), actions);\nnextTarget->setObjectName(\"tourNextAction\");\nactions->a"
                     "ddWidget(target);\nactions->addWidget(nextTarget);\npreview->addWidget(actions);\nauto *tour = new ETou"
                     "r(preview);\ntour->setLocale(QLocale(chinese ? QLocale::Chinese : QLocale::English));\ntour->setSteps(\n"
                     "    {QVariantMap{{\"target\", QVariant::fromValue<QObject *>(target)},\n                 {\"title\", ch"
                     "inese ? QStringLiteral(\"欢迎\") : QString(\"Welcome\")},\n                 {\"description\",\n          "
                     "        chinese ? QStringLiteral(\"此按钮可以开始界面引导。\")\n                          : QString(\"This button s"
                     "tarts the guided tour.\")}},\n     QVariantMap{{\"target\", QVariant::fromValue<QObject *>(nextTarget)}"
                     ",\n                 {\"title\", chinese ? QStringLiteral(\"继续操作\") : QString(\"Continue\")},\n         "
                     "        {\"description\",\n                  chinese ? QStringLiteral(\"您已经了解主要操作，点击完成结束引导。\")\n       "
                     "                   : QString(\"You have learned the main actions. Click Finish to end the tour.\")}}});"
                     "\nQObject::connect(target, &EButton::clicked, tour, &ETour::start);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *target = new EButton(chinese ? QStringLiteral("启动引导") : QString("Start tour"), preview);
            target->setObjectName("tourAction");
            preview->addWidget(target);
            auto *tour = new ETour(preview);
            tour->setLocale(QLocale(chinese ? QLocale::Chinese : QLocale::English));
            tour->setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(target)},
                                        {"title", chinese ? QStringLiteral("操作入口") : QString("Action entry")},
                                        {"description",
                                         chinese ? QStringLiteral("引导期间仍可点击目标。")
                                                 : QString("The target remains clickable during the tour.")}},
                            QVariantMap{{"title", chinese ? QStringLiteral("完成") : QString("Done")},
                                        {"description",
                                         chinese ? QStringLiteral("空目标的引导卡片自动居中。")
                                                 : QString("A tour card without a target appears in the center.")}}});
            QObject::connect(target, &EButton::clicked, tour, &ETour::start);
            tour->setPlacement("bottom-start");
            tour->setTargetAreaClickable(true);
            tour->setGap({{"offset", 8}, {"radius", 6}});
            cases.append(
                {tr("PlacementMasksAndTargetInteraction"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLocale>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *previ"
                     "ew = new EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target = new"
                     " EButton(chinese ? QStringLiteral(\"启动引导\") : QString(\"Start tour\"), preview);\ntarget->setObjectName"
                     "(\"tourAction\");\npreview->addWidget(target);\nauto *tour = new ETour(preview);\ntour->setLocale(QLoca"
                     "le(chinese ? QLocale::Chinese : QLocale::English));\ntour->setSteps({QVariantMap{{\"target\", QVariant:"
                     ":fromValue<QObject *>(target)},\n                            {\"title\", chinese ? QStringLiteral(\"操作入"
                     "口\") : QString(\"Action entry\")},\n                            {\"description\",\n                    "
                     "         chinese ? QStringLiteral(\"引导期间仍可点击目标。\")\n                                     : QString(\"Th"
                     "e target remains clickable during the tour.\")}},\n                QVariantMap{{\"title\", chinese ? QS"
                     "tringLiteral(\"完成\") : QString(\"Done\")},\n                            {\"description\",\n            "
                     "                 chinese ? QStringLiteral(\"空目标的引导卡片自动居中。\")\n                                     : QS"
                     "tring(\"A tour card without a target appears in the center.\")}}});\nQObject::connect(target, &EButton:"
                     ":clicked, tour, &ETour::start);\ntour->setPlacement(\"bottom-start\");\ntour->setTargetAreaClickable(tr"
                     "ue);\ntour->setGap({{\"offset\", 8}, {\"radius\", 6}});\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *target = new EButton(chinese ? QStringLiteral("操作入口") : QString("Action entry"), preview);
            target->setObjectName("tourAction");
            preview->addWidget(target);
            auto *tour = new ETour(preview);
            tour->setLocale(QLocale(chinese ? QLocale::Chinese : QLocale::English));
            tour->setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(target)},
                                        {"title", chinese ? QStringLiteral("操作入口") : QString("Action entry")},
                                        {"description",
                                         chinese ? QStringLiteral("引导跟随目标的位置和尺寸变化。")
                                                 : QString("The tour follows the target position and size.")}},
                            QVariantMap{{"title", chinese ? QStringLiteral("完成") : QString("Done")},
                                        {"description",
                                         chinese ? QStringLiteral("没有目标的步骤显示在窗口中央。")
                                                 : QString("A step without a target is centered in the window.")}}});
            QObject::connect(target, &EButton::clicked, tour, &ETour::start);
            auto *start = new EButton(chinese ? QStringLiteral("开始引导") : QString("Start tour"), preview);
            preview->addWidget(start);
            QObject::connect(start, &EButton::clicked, tour, &ETour::start);
            tour->setType("primary");
            tour->setPlacement("right-start");
            auto steps               = tour->steps();
            auto first               = steps[0].toMap();
            first["nextButtonProps"] = QVariantMap{{"text", chinese ? QStringLiteral("继续") : QString("Continue")}};
            first["prevButtonProps"] = QVariantMap{{"visible", false}};
            steps[0]                 = first;
            tour->setSteps(steps);
            tour->setShowClose(false);
            cases.append(
                {tr("TourPrimaryAndButtons"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLocale>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *previ"
                     "ew = new EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target = new"
                     " EButton(chinese ? QStringLiteral(\"操作入口\") : QString(\"Action entry\"), preview);\ntarget->setObjectNa"
                     "me(\"tourAction\");\npreview->addWidget(target);\nauto *tour = new ETour(preview);\ntour->setLocale(QLo"
                     "cale(chinese ? QLocale::Chinese : QLocale::English));\ntour->setSteps({QVariantMap{{\"target\", QVarian"
                     "t::fromValue<QObject *>(target)},\n                            {\"title\", chinese ? QStringLiteral(\"操"
                     "作入口\") : QString(\"Action entry\")},\n                            {\"description\",\n                  "
                     "           chinese ? QStringLiteral(\"引导跟随目标的位置和尺寸变化。\")\n                                     : QStrin"
                     "g(\"The tour follows the target position and size.\")}},\n                QVariantMap{{\"title\", chine"
                     "se ? QStringLiteral(\"完成\") : QString(\"Done\")},\n                            {\"description\",\n     "
                     "                        chinese ? QStringLiteral(\"没有目标的步骤显示在窗口中央。\")\n                                "
                     "     : QString(\"A step without a target is centered in the window.\")}}});\nQObject::connect(target, &"
                     "EButton::clicked, tour, &ETour::start);\nauto *start = new EButton(chinese ? QStringLiteral(\"开始引导\") :"
                     " QString(\"Start tour\"), preview);\npreview->addWidget(start);\nQObject::connect(start, &EButton::clic"
                     "ked, tour, &ETour::start);\ntour->setType(\"primary\");\ntour->setPlacement(\"right-start\");\nauto ste"
                     "ps               = tour->steps();\nauto first               = steps[0].toMap();\nfirst[\"nextButtonProp"
                     "s\"] = QVariantMap{{\"text\", chinese ? QStringLiteral(\"继续\") : QString(\"Continue\")}};\nfirst[\"prev"
                     "ButtonProps\"] = QVariantMap{{\"visible\", false}};\nsteps[0]                 = first;\ntour->setSteps("
                     "steps);\ntour->setShowClose(false);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *target = new EButton(chinese ? QStringLiteral("操作入口") : QString("Action entry"), preview);
            target->setObjectName("tourAction");
            preview->addWidget(target);
            auto *tour = new ETour(preview);
            tour->setLocale(QLocale(chinese ? QLocale::Chinese : QLocale::English));
            tour->setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(target)},
                                        {"title", chinese ? QStringLiteral("操作入口") : QString("Action entry")},
                                        {"description",
                                         chinese ? QStringLiteral("引导跟随目标的位置和尺寸变化。")
                                                 : QString("The tour follows the target position and size.")}},
                            QVariantMap{{"title", chinese ? QStringLiteral("完成") : QString("Done")},
                                        {"description",
                                         chinese ? QStringLiteral("没有目标的步骤显示在窗口中央。")
                                                 : QString("A step without a target is centered in the window.")}}});
            QObject::connect(target, &EButton::clicked, tour, &ETour::start);
            auto *start = new EButton(chinese ? QStringLiteral("开始引导") : QString("Start tour"), preview);
            preview->addWidget(start);
            QObject::connect(start, &EButton::clicked, tour, &ETour::start);
            tour->setHeaderFactory(
                [chinese](const QVariantMap &step, QWidget *parent)
                {
                    auto *header = new EText((chinese ? QStringLiteral("指南：") : QString("Guide: ")) +
                                                 step.value("title").toString(),
                                             parent);
                    header->setType("primary");
                    return header;
                });
            tour->setDescriptionFactory(
                [chinese](const QVariantMap &, QWidget *parent)
                {
                    auto *content = new EText(
                        chinese ? QStringLiteral("自定义内容支持任何 QWidget，包括图像、表单和按钮。")
                                : QString("Custom content accepts any QWidget, including images, forms and buttons."),
                        parent);
                    content->setWordWrap(true);
                    return content;
                });
            tour->setIndicatorsFactory(
                [](int current, int total, QWidget *parent)
                {
                    auto *value = new EText(QString("%1 / %2").arg(current + 1).arg(total), parent);
                    value->setType("success");
                    return value;
                });
            cases.append(
                {tr("TourCustomContent"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLocale>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *previ"
                     "ew = new EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target = new"
                     " EButton(chinese ? QStringLiteral(\"操作入口\") : QString(\"Action entry\"), preview);\ntarget->setObjectNa"
                     "me(\"tourAction\");\npreview->addWidget(target);\nauto *tour = new ETour(preview);\ntour->setLocale(QLo"
                     "cale(chinese ? QLocale::Chinese : QLocale::English));\ntour->setSteps({QVariantMap{{\"target\", QVarian"
                     "t::fromValue<QObject *>(target)},\n                            {\"title\", chinese ? QStringLiteral(\"操"
                     "作入口\") : QString(\"Action entry\")},\n                            {\"description\",\n                  "
                     "           chinese ? QStringLiteral(\"引导跟随目标的位置和尺寸变化。\")\n                                     : QStrin"
                     "g(\"The tour follows the target position and size.\")}},\n                QVariantMap{{\"title\", chine"
                     "se ? QStringLiteral(\"完成\") : QString(\"Done\")},\n                            {\"description\",\n     "
                     "                        chinese ? QStringLiteral(\"没有目标的步骤显示在窗口中央。\")\n                                "
                     "     : QString(\"A step without a target is centered in the window.\")}}});\nQObject::connect(target, &"
                     "EButton::clicked, tour, &ETour::start);\nauto *start = new EButton(chinese ? QStringLiteral(\"开始引导\") :"
                     " QString(\"Start tour\"), preview);\npreview->addWidget(start);\nQObject::connect(start, &EButton::clic"
                     "ked, tour, &ETour::start);\ntour->setHeaderFactory(\n    [chinese](const QVariantMap &step, QWidget *pa"
                     "rent)\n    {\n        auto *header = new EText((chinese ? QStringLiteral(\"指南：\") : QString(\"Guide: \""
                     ")) +\n                                     step.value(\"title\").toString(),\n                         "
                     "        parent);\n        header->setType(\"primary\");\n        return header;\n    });\ntour->setDesc"
                     "riptionFactory(\n    [chinese](const QVariantMap &, QWidget *parent)\n    {\n        auto *content = ne"
                     "w EText(\n            chinese ? QStringLiteral(\"自定义内容支持任何 QWidget，包括图像、表单和按钮。\")\n                    "
                     ": QString(\"Custom content accepts any QWidget, including images, forms and buttons.\"),\n            p"
                     "arent);\n        content->setWordWrap(true);\n        return content;\n    });\ntour->setIndicatorsFact"
                     "ory(\n    [](int current, int total, QWidget *parent)\n    {\n        auto *value = new EText(QString(\""
                     "%1 / %2\").arg(current + 1).arg(total), parent);\n        value->setType(\"success\");\n        return "
                     "value;\n    });\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *target = new EButton(chinese ? QStringLiteral("操作入口") : QString("Action entry"), preview);
            target->setObjectName("tourAction");
            preview->addWidget(target);
            auto *tour = new ETour(preview);
            tour->setLocale(QLocale(chinese ? QLocale::Chinese : QLocale::English));
            tour->setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(target)},
                                        {"title", chinese ? QStringLiteral("操作入口") : QString("Action entry")},
                                        {"description",
                                         chinese ? QStringLiteral("引导跟随目标的位置和尺寸变化。")
                                                 : QString("The tour follows the target position and size.")}},
                            QVariantMap{{"title", chinese ? QStringLiteral("完成") : QString("Done")},
                                        {"description",
                                         chinese ? QStringLiteral("没有目标的步骤显示在窗口中央。")
                                                 : QString("A step without a target is centered in the window.")}}});
            QObject::connect(target, &EButton::clicked, tour, &ETour::start);
            auto *start = new EButton(chinese ? QStringLiteral("开始引导") : QString("Start tour"), preview);
            preview->addWidget(start);
            QObject::connect(start, &EButton::clicked, tour, &ETour::start);
            auto *scroll = new EScrollbar(preview);
            scroll->setFixedSize(600, 240);
            auto *content = new EContainer;
            content->setMinimumHeight(1000);
            content->contentLayout()->addStretch();
            auto *distant =
                new EButton(chinese ? QStringLiteral("远处的操作入口") : QString("Distant action entry"), content);
            content->addWidget(distant);
            scroll->setWidget(content);
            preview->addWidget(scroll);
            tour->setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(distant)},
                                        {"title", chinese ? QStringLiteral("滚动定位") : QString("Scroll into view")},
                                        {"description",
                                         chinese ? QStringLiteral("自动滚动到目标，并持续跟随滚动位置。")
                                                 : QString("Scroll to the target and track its position.")}}});
            tour->setScrollIntoViewOptions({{"block", "center"}, {"inline", "nearest"}, {"behavior", "smooth"}});
            cases.append(
                {tr("TourScrollIntoView"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QLocale>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *previ"
                     "ew = new EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *target = new"
                     " EButton(chinese ? QStringLiteral(\"操作入口\") : QString(\"Action entry\"), preview);\ntarget->setObjectNa"
                     "me(\"tourAction\");\npreview->addWidget(target);\nauto *tour = new ETour(preview);\ntour->setLocale(QLo"
                     "cale(chinese ? QLocale::Chinese : QLocale::English));\ntour->setSteps({QVariantMap{{\"target\", QVarian"
                     "t::fromValue<QObject *>(target)},\n                            {\"title\", chinese ? QStringLiteral(\"操"
                     "作入口\") : QString(\"Action entry\")},\n                            {\"description\",\n                  "
                     "           chinese ? QStringLiteral(\"引导跟随目标的位置和尺寸变化。\")\n                                     : QStrin"
                     "g(\"The tour follows the target position and size.\")}},\n                QVariantMap{{\"title\", chine"
                     "se ? QStringLiteral(\"完成\") : QString(\"Done\")},\n                            {\"description\",\n     "
                     "                        chinese ? QStringLiteral(\"没有目标的步骤显示在窗口中央。\")\n                                "
                     "     : QString(\"A step without a target is centered in the window.\")}}});\nQObject::connect(target, &"
                     "EButton::clicked, tour, &ETour::start);\nauto *start = new EButton(chinese ? QStringLiteral(\"开始引导\") :"
                     " QString(\"Start tour\"), preview);\npreview->addWidget(start);\nQObject::connect(start, &EButton::clic"
                     "ked, tour, &ETour::start);\nauto *scroll = new EScrollbar(preview);\nscroll->setFixedSize(600, 240);\na"
                     "uto *content = new EContainer;\ncontent->setMinimumHeight(1000);\ncontent->contentLayout()->addStretch("
                     ");\nauto *distant =\n    new EButton(chinese ? QStringLiteral(\"远处的操作入口\") : QString(\"Distant action e"
                     "ntry\"), content);\ncontent->addWidget(distant);\nscroll->setWidget(content);\npreview->addWidget(scrol"
                     "l);\ntour->setSteps({QVariantMap{{\"target\", QVariant::fromValue<QObject *>(distant)},\n              "
                     "              {\"title\", chinese ? QStringLiteral(\"滚动定位\") : QString(\"Scroll into view\")},\n       "
                     "                     {\"description\",\n                             chinese ? QStringLiteral(\"自动滚动到目标"
                     "，并持续跟随滚动位置。\")\n                                     : QString(\"Scroll to the target and track its pos"
                     "ition.\")}}});\ntour->setScrollIntoViewOptions({{\"block\", \"center\"}, {\"inline\", \"nearest\"}, {\""
                     "behavior\", \"smooth\"}});\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    return {};
}
