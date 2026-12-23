#include <QFile>
#include <QTimer>
#include <QtMath>
#include <QPainter>
#include <QScroller>
#include <QJsonArray>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QFontMetricsF>
#include <QJsonDocument>
#include <QRandomGenerator>
#include <QStyledItemDelegate>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"
#include "../../source/style/EControlStyle.h"

using namespace EUI;

namespace
{
QJsonObject chartOptions(bool chinese)
{
    QFile file(":/example/echarts-options.json");
    if (!file.open(QIODevice::ReadOnly))
        return {};
    auto json = file.readAll();
    if (chinese)
    {
        const QPair<QByteArray, QByteArray> labels[] = {
            {"Fri", "周五"},
            {"Mon", "周一"},
            {"Sat", "周六"},
            {"Sun", "周日"},
            {"Thu", "周四"},
            {"Tue", "周二"},
            {"Wed", "周三"},
            {"Cost", "成本"},
            {"Cache", "缓存"},
            {"Speed", "速度"},
            {"Engine", "引擎"},
            {"Orders", "订单"},
            {"Search", "搜索"},
            {"Social", "社交"},
            {"Trials", "试用"},
            {"Client", "客户端"},
            {"Gateway", "网关"},
            {"Mobile", "移动端"},
            {"Product", "产品"},
            {"Quality", "质量"},
            {"Service", "服务"},
            {"Signups", "注册"},
            {"Storage", "存储"},
            {"Controls", "控件"},
            {"Desktop", "桌面端"},
            {"Direct", "直接访问"},
            {"Referral", "外链"},
            {"Renewals", "续费"},
            {"Visitors", "访问"},
            {"Coverage", "覆盖率"},
            {"Interface", "界面"},
            {"Rendering", "渲染"},
            {"Completion", "完成率"},
            {"Reliability", "可靠性"},
        };
        for (const auto &label : labels)
            json.replace('"' + label.first + '"', '"' + label.second + '"');
    }
    return QJsonDocument::fromJson(json).object();
}

QString chartSource(const QJsonObject &option, bool chinese)
{
    return QStringLiteral("#include <EUI.h>\n#include <QJsonDocument>\n\nusing namespace EUI;\n\n"
                          "auto *chart = new EECharts(parent);\n"
                          "chart->setFixedHeight(360);\n"
                          "chart->setLanguage(\"%1\");\n"
                          "chart->setOption(QJsonDocument::fromJson(R\"chart(")
               .arg(chinese ? "zh" : "en") +
           QString::fromUtf8(QJsonDocument(option).toJson(QJsonDocument::Indented)).trimmed() +
           QStringLiteral(")chart\").object());\n");
}

void updateChartData(EECharts *chart)
{
    auto option = chart->option();
    auto series = option.value("series").toArray();
    const auto next = [](double value, int delta)
    { return qMax(1., value + QRandomGenerator::global()->bounded(-delta, delta + 1)); };
    for (int i = 0; i < series.size(); ++i)
    {
        auto row  = series[i].toObject();
        auto data = row.value("data").toArray();
        for (int j = 0; j < data.size(); ++j)
        {
            const auto point = data.at(j);
            if (point.isDouble())
                data[j] = next(point.toDouble(), 15);
            else if (point.isObject())
            {
                auto item     = point.toObject();
                item["value"] = next(item.value("value").toDouble(), 30);
                data[j]       = item;
            }
            else if (point.isArray())
            {
                auto coordinates = point.toArray();
                if (coordinates.size() > 1)
                {
                    coordinates[1] = next(coordinates.at(1).toDouble(), 5);
                    data[j]        = coordinates;
                }
            }
        }
        row["data"] = data;
        series[i]   = row;
    }
    option["series"] = series;
    chart->setOption(option);
}
}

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
            preview->setSpacing(12);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            struct ResponsivePager : EPagination
            {
                using EPagination::EPagination;

                void resizeEvent(QResizeEvent *event) override
                {
                    EPagination::resizeEvent(event);
                    const bool narrow = width() < 760;
                    const QString layout = narrow ? "total, sizes, ->, jumper" : "total, sizes, prev, pager, next, jumper";
                    if (pageLayout() != layout)
                        setPageLayout(layout);
                    numbers->setVisible(narrow);
                }

                EPagination *numbers = nullptr;
            };
            auto *pages = new ResponsivePager(preview);
            auto *numbers = new EPagination(preview);
            numbers->setObjectName("galleryPageNumbers");
            pages->numbers = numbers;
            pages->setTotal(258);
            pages->setPageSizes({10, 20, 50, 100});
            numbers->setTotal(pages->total());
            numbers->setPageLayout("prev, pager, next");
            numbers->hide();
            preview->addWidget(pages);
            preview->addWidget(numbers);
            QObject::connect(pages, &EPagination::pageChanged, numbers, &EPagination::setPage);
            QObject::connect(pages, &EPagination::pageSizeChanged, numbers, &EPagination::setPageSize);
            QObject::connect(numbers, &EPagination::currentChange, pages, &EPagination::setPage);
            auto *status = new EText(preview);
            preview->addWidget(status);
            const auto update = [pages, status, pattern = text("PageSizeStatus")]
            {
                status->setText(pattern.arg(pages->page()).arg(pages->pageSize()));
            };
            QObject::connect(pages, &EPagination::changed, status, update);
            update();
            cases.append(
                {tr("PageSizeAndPageJump"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
struct ResponsivePager : EPagination
{
    using EPagination::EPagination;

    void resizeEvent(QResizeEvent *event) override
    {
        EPagination::resizeEvent(event);
        const bool narrow = width() < 760;
        const QString layout = narrow ? "total, sizes, ->, jumper" : "total, sizes, prev, pager, next, jumper";
        if (pageLayout() != layout)
            setPageLayout(layout);
        numbers->setVisible(narrow);
    }

    EPagination *numbers = nullptr;
};
auto *pages = new ResponsivePager(preview);
auto *numbers = new EPagination(preview);
numbers->setObjectName("galleryPageNumbers");
pages->numbers = numbers;
pages->setTotal(258);
pages->setPageSizes({10, 20, 50, 100});
numbers->setTotal(pages->total());
numbers->setPageLayout("prev, pager, next");
numbers->hide();
preview->addWidget(pages);
preview->addWidget(numbers);
QObject::connect(pages, &EPagination::pageChanged, numbers, &EPagination::setPage);
QObject::connect(pages, &EPagination::pageSizeChanged, numbers, &EPagination::setPageSize);
QObject::connect(numbers, &EPagination::currentChange, pages, &EPagination::setPage);
auto *status = new EText(preview);
preview->addWidget(status);
const auto update = [pages, status, pattern = text("PageSizeStatus")]
{
    status->setText(pattern.arg(pages->page()).arg(pages->pageSize()));
};
QObject::connect(pages, &EPagination::changed, status, update);
update();
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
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
            struct ResponsivePager : EPagination
            {
                using EPagination::EPagination;

                void resizeEvent(QResizeEvent *event) override
                {
                    EPagination::resizeEvent(event);
                    const QString layout = width() < 760 ? "sizes, prev, pager, next" : "total, sizes, prev, pager, next, jumper";
                    if (pageLayout() != layout)
                        setPageLayout(layout);
                }
            };
            auto *pages = new ResponsivePager(preview);
            pages->setTotal(240);
            pages->setPageSize(20);
            pages->setButtonBackground(true);
            pages->setPageSizes({10, 20, 50});
            preview->addWidget(pages);
            cases.append(
                {tr("FullPagination"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
struct ResponsivePager : EPagination
{
    using EPagination::EPagination;

    void resizeEvent(QResizeEvent *event) override
    {
        EPagination::resizeEvent(event);
        const QString layout = width() < 760 ? "sizes, prev, pager, next" : "total, sizes, prev, pager, next, jumper";
        if (pageLayout() != layout)
            setPageLayout(layout);
    }
};
auto *pages = new ResponsivePager(preview);
pages->setTotal(240);
pages->setPageSize(20);
pages->setButtonBackground(true);
pages->setPageSizes({10, 20, 50});
preview->addWidget(pages);
)CPP"),
                 preview});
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
            pages->setTotal(360);
            pages->setPageSize(20);
            pages->setPage(3);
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
pages->setTotal(360);
pages->setPageSize(20);
pages->setPage(3);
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
pages->setTotal(360);
pages->setPageSize(20);
pages->setPage(3);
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
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->setSpacing(12);
            auto *filter = new EInput(preview);
            filter->setMaximumWidth(360);
            filter->setPlaceholderText(chinese ? QStringLiteral("过滤节点") : QString("Filter nodes"));
            preview->addWidget(filter);
            auto *tree = new ETree(preview);
            tree->setMaximumWidth(440);
            tree->setShowCheckbox(true);
            tree->setDraggable(true);
            tree->setExpandOnClickNode(true);
            tree->setNodes(
                {QVariantMap{
                     {"id", "team"},
                     {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "design"},
                                               {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                                   QVariantMap{{"id", "engineering"},
                                               {"label", chinese ? QStringLiteral("开发") : QString("Engineering")}},
                                   QVariantMap{{"id", "archived"},
                                               {"label", chinese ? QStringLiteral("归档") : QString("Archived")},
                                               {"disabled", true}}}}},
                 QVariantMap{
                     {"id", "operations"},
                     {"label", chinese ? QStringLiteral("运营") : QString("Operations")},
                     {"children",
                      QVariantList{QVariantMap{{"id", "support"},
                                               {"label", chinese ? QStringLiteral("支持") : QString("Support")}}}}}});
            tree->setExpandedKeys({"team"});
            tree->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            preview->addWidget(tree);
            QObject::connect(filter, &EInput::textChanged, tree, &ETree::filter);
            auto *actions = new ESpace(preview);
            actions->setSize(8);
            actions->setWrap(false);
            auto *check = new EButton(chinese ? QStringLiteral("勾选团队") : QString("Check team"), actions);
            auto *clear = new EButton(chinese ? QStringLiteral("清空") : QString("Clear"), actions);
            auto *strict = new ECheckBox(actions);
            strict->setText(chinese ? QStringLiteral("严格勾选") : QString("Strict checking"));
            actions->addWidget(check);
            actions->addWidget(clear);
            actions->addWidget(strict);
            actions->contentLayout()->addStretch();
            preview->addWidget(actions);
            QObject::connect(check, &EButton::clicked, tree, [tree] { tree->setCheckedKeys({"team"}); });
            QObject::connect(clear, &EButton::clicked, tree, [tree] { tree->setCheckedKeys({}); });
            QObject::connect(strict, &ECheckBox::toggled, tree, &ETree::setCheckStrictly);
            auto *status = new EText(preview);
            status->setWordWrap(true);
            preview->addWidget(status);
            const auto refresh = [tree, status, chinese]
            {
                const auto format = chinese ? QStringLiteral("已勾选：%1    半选：%2") : QString("Checked: %1    Partial: %2");
                status->setText(format.arg(QVariant(tree->getCheckedKeys()).toStringList().join(", "),
                                           QVariant(tree->halfCheckedKeys()).toStringList().join(", ")));
            };
            QObject::connect(tree, &ETree::checkedKeysChanged, status, refresh);
            QObject::connect(strict, &ECheckBox::toggled, status, refresh);
            refresh();
            cases.append({tr("CheckingPartialSelectionFilteringAndDragAndDrop"),
                          QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setSpacing(12);
auto *filter = new EInput(preview);
filter->setMaximumWidth(360);
filter->setPlaceholderText(chinese ? QStringLiteral("过滤节点") : QString("Filter nodes"));
preview->addWidget(filter);
auto *tree = new ETree(preview);
tree->setMaximumWidth(440);
tree->setShowCheckbox(true);
tree->setDraggable(true);
tree->setExpandOnClickNode(true);
tree->setNodes(
    {QVariantMap{
         {"id", "team"},
         {"label", chinese ? QStringLiteral("产品团队") : QString("Product team")},
         {"children",
          QVariantList{QVariantMap{{"id", "design"},
                                   {"label", chinese ? QStringLiteral("设计") : QString("Design")}},
                       QVariantMap{{"id", "engineering"},
                                   {"label", chinese ? QStringLiteral("开发") : QString("Engineering")}},
                       QVariantMap{{"id", "archived"},
                                   {"label", chinese ? QStringLiteral("归档") : QString("Archived")},
                                   {"disabled", true}}}}},
     QVariantMap{
         {"id", "operations"},
         {"label", chinese ? QStringLiteral("运营") : QString("Operations")},
         {"children",
          QVariantList{QVariantMap{{"id", "support"},
                                   {"label", chinese ? QStringLiteral("支持") : QString("Support")}}}}}});
tree->setExpandedKeys({"team"});
tree->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
preview->addWidget(tree);
QObject::connect(filter, &EInput::textChanged, tree, &ETree::filter);
auto *actions = new ESpace(preview);
actions->setSize(8);
actions->setWrap(false);
auto *check = new EButton(chinese ? QStringLiteral("勾选团队") : QString("Check team"), actions);
auto *clear = new EButton(chinese ? QStringLiteral("清空") : QString("Clear"), actions);
auto *strict = new ECheckBox(actions);
strict->setText(chinese ? QStringLiteral("严格勾选") : QString("Strict checking"));
actions->addWidget(check);
actions->addWidget(clear);
actions->addWidget(strict);
actions->contentLayout()->addStretch();
preview->addWidget(actions);
QObject::connect(check, &EButton::clicked, tree, [tree] { tree->setCheckedKeys({"team"}); });
QObject::connect(clear, &EButton::clicked, tree, [tree] { tree->setCheckedKeys({}); });
QObject::connect(strict, &ECheckBox::toggled, tree, &ETree::setCheckStrictly);
auto *status = new EText(preview);
status->setWordWrap(true);
preview->addWidget(status);
const auto refresh = [tree, status, chinese]
{
    const auto format = chinese ? QStringLiteral("已勾选：%1    半选：%2") : QString("Checked: %1    Partial: %2");
    status->setText(format.arg(QVariant(tree->getCheckedKeys()).toStringList().join(", "),
                               QVariant(tree->halfCheckedKeys()).toStringList().join(", ")));
};
QObject::connect(tree, &ETree::checkedKeysChanged, status, refresh);
QObject::connect(strict, &ECheckBox::toggled, status, refresh);
refresh();
)CPP")
                          .replace("const bool chinese = true", chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *tree = new ETree(preview);
            const QVariantList files{QVariantMap{{"id", "main"}, {"label", "main.qml"}},
                                     QVariantMap{{"id", "style"}, {"label", "AGENTS.md"}}};
            const QVariantList children{
                QVariantMap{{"id", "src"}, {"label", chinese ? QStringLiteral("源代码") : QString("Source code")}, {"children", files}},
                QVariantMap{{"id", "docs"}, {"label", chinese ? QStringLiteral("文档") : QString("Documentation")}}};
            tree->setNodes({QVariantMap{{"id", "workspace"},
                                        {"label", chinese ? QStringLiteral("工作区") : QString("Workspace")},
                                        {"children", children}},
                            QVariantMap{{"id", "archive"},
                                        {"label", chinese ? QStringLiteral("归档") : QString("Archive")},
                                        {"disabled", true}}});
            tree->setExpandedKeys({"workspace"});
            tree->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            preview->addWidget(tree);
            cases.append({tr("BasicUsage"),
                          QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *tree = new ETree(preview);
const QVariantList files{QVariantMap{{"id", "main"}, {"label", "main.qml"}},
                         QVariantMap{{"id", "style"}, {"label", "AGENTS.md"}}};
const QVariantList children{
    QVariantMap{{"id", "src"}, {"label", chinese ? QStringLiteral("源代码") : QString("Source code")}, {"children", files}},
    QVariantMap{{"id", "docs"}, {"label", chinese ? QStringLiteral("文档") : QString("Documentation")}}};
tree->setNodes({QVariantMap{{"id", "workspace"},
                            {"label", chinese ? QStringLiteral("工作区") : QString("Workspace")},
                            {"children", children}},
                QVariantMap{{"id", "archive"},
                            {"label", chinese ? QStringLiteral("归档") : QString("Archive")},
                            {"disabled", true}}});
tree->setExpandedKeys({"workspace"});
tree->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
preview->addWidget(tree);
)CPP")
                          .replace("const bool chinese = true", chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = deferredPreview(parent, 260, [chinese](EContainer *content)
            {
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                auto *tree = new ETree(content);
                tree->setFixedHeight(260);
                QVariantList nodes;
                nodes.reserve(1000);
                for (int i = 0; i < 1000; ++i)
                    nodes.append(QVariantMap{{"id", QString::number(i)},
                                             {"label", (chinese ? QStringLiteral("节点 %1") : QString("Node %1")).arg(i + 1)}});
                tree->setNodes(nodes);
                content->addWidget(tree);
            });
            cases.append({tr("LargeData"),
                          QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *tree = new ETree(preview);
tree->setFixedHeight(260);
QVariantList nodes;
nodes.reserve(1000);
for (int i = 0; i < 1000; ++i)
    nodes.append(QVariantMap{{"id", QString::number(i)},
                             {"label", (chinese ? QStringLiteral("节点 %1") : QString("Node %1")).arg(i + 1)}});
tree->setNodes(nodes);
preview->addWidget(tree);
)CPP")
                          .replace("const bool chinese = true", chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *tree = new ETree(preview);
            tree->setMaximumWidth(480);
            tree->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            const QVariantList design{QVariantMap{{"id", "icon"}, {"label", chinese ? QStringLiteral("图标") : QString("Icon")}},
                                      QVariantMap{{"id", "theme"}, {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}};
            const QVariantList languages{QVariantMap{{"id", "qml"}, {"label", "QML"}}, QVariantMap{{"id", "cpp"}, {"label", "C++"}}};
            tree->setNodes({QVariantMap{{"id", "design"},
                                        {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                                        {"children", design}},
                            QVariantMap{{"id", "dev"},
                                        {"label", chinese ? QStringLiteral("开发") : QString("Engineering")},
                                        {"children", languages}}});
            tree->setShowCheckbox(true);
            tree->setCheckStrictly(true);
            tree->setDefaultExpandAll(true);
            tree->setCheckedKeys({"icon"});
            preview->addWidget(tree);
            cases.append({tr("IndependentTreeChecks"),
                          QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *tree = new ETree(preview);
tree->setMaximumWidth(480);
tree->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
const QVariantList design{QVariantMap{{"id", "icon"}, {"label", chinese ? QStringLiteral("图标") : QString("Icon")}},
                          QVariantMap{{"id", "theme"}, {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}};
const QVariantList languages{QVariantMap{{"id", "qml"}, {"label", "QML"}}, QVariantMap{{"id", "cpp"}, {"label", "C++"}}};
tree->setNodes({QVariantMap{{"id", "design"},
                            {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                            {"children", design}},
                QVariantMap{{"id", "dev"},
                            {"label", chinese ? QStringLiteral("开发") : QString("Engineering")},
                            {"children", languages}}});
tree->setShowCheckbox(true);
tree->setCheckStrictly(true);
tree->setDefaultExpandAll(true);
tree->setCheckedKeys({"icon"});
preview->addWidget(tree);
)CPP")
                          .replace("const bool chinese = true", chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->setSpacing(16);
            auto *filter = new EInput(preview);
            filter->setMaximumWidth(480);
            filter->setClearable(true);
            filter->setPlaceholderText(chinese ? QStringLiteral("筛选节点") : QString("Filter nodes"));
            preview->addWidget(filter);
            auto *tree = new ETree(preview);
            tree->setMaximumWidth(480);
            tree->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            const QVariantList design{QVariantMap{{"id", "icon"}, {"label", chinese ? QStringLiteral("图标") : QString("Icon")}},
                                      QVariantMap{{"id", "theme"}, {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}};
            const QVariantList languages{QVariantMap{{"id", "qml"}, {"label", "QML"}}, QVariantMap{{"id", "cpp"}, {"label", "C++"}}};
            tree->setNodes({QVariantMap{{"id", "design"},
                                        {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                                        {"children", design}},
                            QVariantMap{{"id", "dev"},
                                        {"label", chinese ? QStringLiteral("开发") : QString("Engineering")},
                                        {"children", languages}}});
            tree->setDefaultExpandAll(true);
            QObject::connect(filter, &EInput::textChanged, tree, &ETree::filter);
            preview->addWidget(tree);
            cases.append({tr("TreeFiltering"),
                          QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setSpacing(16);
auto *filter = new EInput(preview);
filter->setMaximumWidth(480);
filter->setClearable(true);
filter->setPlaceholderText(chinese ? QStringLiteral("筛选节点") : QString("Filter nodes"));
preview->addWidget(filter);
auto *tree = new ETree(preview);
tree->setMaximumWidth(480);
tree->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
const QVariantList design{QVariantMap{{"id", "icon"}, {"label", chinese ? QStringLiteral("图标") : QString("Icon")}},
                          QVariantMap{{"id", "theme"}, {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}};
const QVariantList languages{QVariantMap{{"id", "qml"}, {"label", "QML"}}, QVariantMap{{"id", "cpp"}, {"label", "C++"}}};
tree->setNodes({QVariantMap{{"id", "design"},
                            {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                            {"children", design}},
                QVariantMap{{"id", "dev"},
                            {"label", chinese ? QStringLiteral("开发") : QString("Engineering")},
                            {"children", languages}}});
tree->setDefaultExpandAll(true);
QObject::connect(filter, &EInput::textChanged, tree, &ETree::filter);
preview->addWidget(tree);
)CPP")
                          .replace("const bool chinese = true", chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *tree = new ETree(preview);
            tree->setMaximumWidth(480);
            tree->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            const QVariantList design{QVariantMap{{"id", "icon"}, {"label", chinese ? QStringLiteral("图标") : QString("Icon")}},
                                      QVariantMap{{"id", "theme"}, {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}};
            const QVariantList languages{QVariantMap{{"id", "qml"}, {"label", "QML"}}, QVariantMap{{"id", "cpp"}, {"label", "C++"}}};
            tree->setNodes({QVariantMap{{"id", "design"},
                                        {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                                        {"children", design}},
                            QVariantMap{{"id", "dev"},
                                        {"label", chinese ? QStringLiteral("开发") : QString("Engineering")},
                                        {"children", languages}}});
            tree->setAccordion(true);
            tree->setHighlightCurrent(true);
            tree->setExpandedKeys({"design"});
            tree->setCurrentKey("icon");
            preview->addWidget(tree);
            cases.append({tr("AccordionTree"),
                          QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *tree = new ETree(preview);
tree->setMaximumWidth(480);
tree->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
const QVariantList design{QVariantMap{{"id", "icon"}, {"label", chinese ? QStringLiteral("图标") : QString("Icon")}},
                          QVariantMap{{"id", "theme"}, {"label", chinese ? QStringLiteral("主题") : QString("Theme")}}};
const QVariantList languages{QVariantMap{{"id", "qml"}, {"label", "QML"}}, QVariantMap{{"id", "cpp"}, {"label", "C++"}}};
tree->setNodes({QVariantMap{{"id", "design"},
                            {"label", chinese ? QStringLiteral("设计") : QString("Design")},
                            {"children", design}},
                QVariantMap{{"id", "dev"},
                            {"label", chinese ? QStringLiteral("开发") : QString("Engineering")},
                            {"children", languages}}});
tree->setAccordion(true);
tree->setHighlightCurrent(true);
tree->setExpandedKeys({"design"});
tree->setCurrentKey("icon");
preview->addWidget(tree);
)CPP")
                          .replace("const bool chinese = true", chinese ? "const bool chinese = true" : "const bool chinese = false"),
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
        const auto alpha       = tr("CoreSampleAlpha");
        const auto beta        = chinese ? QStringLiteral("项目 Beta") : QString("Project Beta");
        const auto gamma       = chinese ? QStringLiteral("项目 Gamma") : QString("Project Gamma");
        const auto description = tr("CoreSampleDescription");
        const QVariantList items{QVariantMap{{"key", "a"}, {"title", alpha}, {"description", description}},
                                 QVariantMap{{"key", "b"}, {"title", beta}, {"description", description}},
                                 QVariantMap{{"key", "c"}, {"title", gamma}, {"description", description}}};
        const auto source = QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

const auto alpha       = QStringLiteral("%1");
const auto beta        = QStringLiteral("%2");
const auto gamma       = QStringLiteral("%3");
const auto description = QStringLiteral("%4");
const QVariantList items{QVariantMap{{"key", "a"}, {"title", alpha}, {"description", description}},
                         QVariantMap{{"key", "b"}, {"title", beta}, {"description", description}},
                         QVariantMap{{"key", "c"}, {"title", gamma}, {"description", description}}};

auto *list = new EList(parent);
list->setFixedHeight(270);
)CPP").arg(alpha, beta, gamma, description);
        {
            auto *list = new EList(parent);
            list->setFixedHeight(270);
            list->setBordered(true);
            list->setModelData(items);
            cases.append({tr("CoreListBasic"), source + QString::fromUtf8(R"CPP(list->setBordered(true);)CPP") + QStringLiteral("\nlist->setModelData(items);"), list});
        }
        {
            auto *list = new EList(parent);
            list->setFixedHeight(270);
            list->setHeaderText(alpha);
            list->setFooterText(description);
            list->setModelData(items);
            cases.append({tr("CoreListHeader"), source + QString::fromUtf8(R"CPP(list->setHeaderText(alpha);
list->setFooterText(description);)CPP") + QStringLiteral("\nlist->setModelData(items);"), list});
        }
        {
            auto *list = new EList(parent);
            list->setFixedHeight(270);
            list->setPageSize(2);
            list->setBordered(true);
            list->setPagination(true);
            list->setModelData(items);
            cases.append({tr("CoreListPagination"), source + QString::fromUtf8(R"CPP(list->setPageSize(2);
list->setBordered(true);
list->setPagination(true);)CPP") + QStringLiteral("\nlist->setModelData(items);"), list});
        }
        {
            auto *list = new EList(parent);
            list->setFixedHeight(270);
            list->setSplit(false);
            list->setGrid({{"xs", 1}, {"sm", 2}, {"md", 3}, {"gutter", 12}, {"itemHeight", 130}});
            list->setModelData(items);
            cases.append({tr("CoreListGrid"), source + QString::fromUtf8(R"CPP(list->setSplit(false);
list->setGrid({{"xs", 1}, {"sm", 2}, {"md", 3}, {"gutter", 12}, {"itemHeight", 130}});)CPP") + QStringLiteral("\nlist->setModelData(items);"), list});
        }
        auto *empty = new EList(parent);
        empty->setFixedHeight(270);
        empty->setBordered(true);
        cases.append({tr("CoreListEmpty"), QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *list = new EList(parent);
list->setFixedHeight(270);
list->setBordered(true);)CPP"), empty});
        return cases;
    }
    if (name == "EListy")
    {
        QList<ExampleCase> cases;
        const auto label = tr("CoreSampleAlpha");
        QVariantList items;
        items.reserve(500);
        for (int index = 0; index < 500; ++index)
            items.append(QVariantMap{{"key", index},
                                     {"label", label + " " + QString::number(index)},
                                     {"kind", index < 250 ? "A" : "B"}});
        const auto source = QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

const bool chinese = %1;
const auto label = QStringLiteral("%2");
QVariantList items;
items.reserve(500);
for (int index = 0; index < 500; ++index)
    items.append(QVariantMap{{"key", index},
                             {"label", label + " " + QString::number(index)},
                             {"kind", index < 250 ? "A" : "B"}});

auto *list = new EListy(parent);
list->setFixedHeight(270);
)CPP").arg(chinese ? "true" : "false", label);
        {
            auto *list = new EListy(parent);
            list->setFixedHeight(270);
            list->setOverscan(80);
            list->setModelData(items);
            cases.append({tr("CoreListyVirtual"), source + QString::fromUtf8(R"CPP(list->setOverscan(80);)CPP") + QStringLiteral("\nlist->setModelData(items);"), list});
        }
        {
            auto *list = new EListy(parent);
            list->setFixedHeight(270);
            list->setGroupMethod([](const QVariant &item) { return item.toMap().value("kind"); });
            list->setGroupTitleMethod([](const QVariant &key, const QVariantList &group)
                                      { return key.toString() + QStringLiteral(" · ") + QString::number(group.size()); });
            list->setModelData(items);
            cases.append({tr("CoreListyGroups"), source + QString::fromUtf8(R"CPP(list->setGroupMethod([](const QVariant &item) { return item.toMap().value("kind"); });
list->setGroupTitleMethod([](const QVariant &key, const QVariantList &group)
                          { return key.toString() + QStringLiteral(" · ") + QString::number(group.size()); });)CPP") + QStringLiteral("\nlist->setModelData(items);"), list});
        }
        {
            auto *list = new EListy(parent);
            list->setFixedHeight(270);
            list->setGroup("kind");
            list->setSticky(true);
            list->setModelData(items);
            cases.append({tr("CoreListySticky"), source + QString::fromUtf8(R"CPP(list->setGroup("kind");
list->setSticky(true);)CPP") + QStringLiteral("\nlist->setModelData(items);"), list});
        }
        {
            auto *list = new EListy(parent);
            list->setFixedHeight(270);
            list->setItemFactory(
                [](const QVariant &data, int index, QWidget *parent)
                {
                    auto *row = new EListItem(parent);
                    row->setItemData(data);
                    row->setItemIndex(index);
                    row->setAvatarText("Q");
                    row->setExtra(data.toMap().value("key").toString());
                    return row;
                });
            list->setModelData(items);
            cases.append({tr("CoreListyDelegate"), source + QString::fromUtf8(R"CPP(list->setItemFactory(
    [](const QVariant &data, int index, QWidget *parent)
    {
        auto *row = new EListItem(parent);
        row->setItemData(data);
        row->setItemIndex(index);
        row->setAvatarText("Q");
        row->setExtra(data.toMap().value("key").toString());
        return row;
    });)CPP") + QStringLiteral("\nlist->setModelData(items);"), list});
        }
        {
            auto *list = new EListy(parent);
            list->setFixedHeight(270);
            auto *locate = new EButton(chinese ? QStringLiteral("定位到第 200 项") : QString("Locate item 200"), list);
            locate->setFixedWidth(locate->sizeHint().width());
            list->setHeaderWidget(locate);
            QObject::connect(locate, &EButton::clicked, list, [list] { list->scrollTo({{"key", 200}, {"align", "top"}}); });
            list->setModelData(items);
            cases.append({tr("CoreListyLocate"), source + QString::fromUtf8(R"CPP(auto *locate = new EButton(chinese ? QStringLiteral("定位到第 200 项") : QString("Locate item 200"), list);
locate->setFixedWidth(locate->sizeHint().width());
list->setHeaderWidget(locate);
QObject::connect(locate, &EButton::clicked, list, [list] { list->scrollTo({{"key", 200}, {"align", "top"}}); });)CPP") + QStringLiteral("\nlist->setModelData(items);"), list});
        }
        return cases;
    }
    if (name == "ETable")
    {
        QList<ExampleCase> cases;
        QFile sample(":/example/src/ExampleAvatarTable.cpp");
        if (!sample.open(QIODevice::ReadOnly))
            qFatal("Cannot open the avatar table example");
        const auto source = QString::fromUtf8(sample.readAll());
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            populateAvatarTable(preview, true);
            cases.append({tr("TableEditingExample"), source + "\npopulateAvatarTable(preview, true);\n", preview});
        }
        {
            auto *preview = deferredPreview(parent, 374, [](EContainer *content)
            {
                content->setSpacing(12);
                const auto text = [content](const QString &key) { return EConfigProvider::textFor(content, key); };
                const QVariantList records{
                    QVariantMap{{"id", 1}, {"name", "Alice"}, {"department", "Design"}, {"score", 80}},
                    QVariantMap{{"id", 2}, {"name", "Bob"}, {"department", "Development"}, {"score", 90}},
                    QVariantMap{{"id", 3}, {"name", "Carol"}, {"department", "Design"}, {"score", 70}}};
                auto *table = new ETable(content);
                table->setObjectName("advancedSpreadsheetTable");
                table->setFixedHeight(330);
                table->setRowKey("id");
                table->setEditable(true);
                table->setKeepSource(true);
                table->setShowToolbar(true);
                table->setBorderMode("full");
                table->setRangeSelection(true);
                table->setKeyboardNavigation(true);
                table->setTypingEdit(true);
                table->setEditRules({{"name", QVariantList{QVariantMap{{"required", true}}}},
                                     {"score", QVariantList{QVariantMap{{"type", "number"}, {"min", 0}, {"max", 100}}}}});
                table->setColumnDefinitions({
                    QVariantMap{{"prop", "name"}, {"label", text("Name2")}},
                    QVariantMap{{"prop", "department"}, {"label", text("TableDepartment")}},
                    QVariantMap{{"prop", "score"}, {"label", text("TableScore")}, {"editRender", QVariantMap{{"type", "number"}}}}});
                table->horizontalHeader()->setStretchLastSection(false);
                table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
                table->setRows(records);
                table->selectCell(0, 0);
                content->addWidget(table);
                auto *paste = new EButton(text("TablePasteExample"), content);
                paste->setObjectName("pasteSampleRows");
                content->contentLayout()->addWidget(paste, 0, Qt::AlignLeft);
                QObject::connect(paste, &EButton::clicked, table, [table]
                {
                    table->selectCell(0, 0);
                    table->pasteCellArea("Ada\tDesign\t95\nBen\tDevelopment\t88");
                });
            });
            cases.append(
                {tr("TableSpreadsheetExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QHeaderView>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->setSpacing(12);
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
const QVariantList records{
    QVariantMap{{"id", 1}, {"name", "Alice"}, {"department", "Design"}, {"score", 80}},
    QVariantMap{{"id", 2}, {"name", "Bob"}, {"department", "Development"}, {"score", 90}},
    QVariantMap{{"id", 3}, {"name", "Carol"}, {"department", "Design"}, {"score", 70}}};
auto *table = new ETable(preview);
table->setObjectName("advancedSpreadsheetTable");
table->setFixedHeight(330);
table->setRowKey("id");
table->setEditable(true);
table->setKeepSource(true);
table->setShowToolbar(true);
table->setBorderMode("full");
table->setRangeSelection(true);
table->setKeyboardNavigation(true);
table->setTypingEdit(true);
table->setEditRules({{"name", QVariantList{QVariantMap{{"required", true}}}},
                     {"score", QVariantList{QVariantMap{{"type", "number"}, {"min", 0}, {"max", 100}}}}});
table->setColumnDefinitions({
    QVariantMap{{"prop", "name"}, {"label", text("Name2")}},
    QVariantMap{{"prop", "department"}, {"label", text("TableDepartment")}},
    QVariantMap{{"prop", "score"}, {"label", text("TableScore")}, {"editRender", QVariantMap{{"type", "number"}}}}});
table->horizontalHeader()->setStretchLastSection(false);
table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
table->setRows(records);
table->selectCell(0, 0);
preview->addWidget(table);
auto *paste = new EButton(text("TablePasteExample"), preview);
paste->setObjectName("pasteSampleRows");
preview->contentLayout()->addWidget(paste, 0, Qt::AlignLeft);
QObject::connect(paste, &EButton::clicked, table, [table]
{
    table->selectCell(0, 0);
    table->pasteCellArea("Ada\tDesign\t95\nBen\tDevelopment\t88");
});
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            const int height = 380 + 180 + 220 + 3 * 12 + qCeil(QFontMetricsF(parent->font()).height());
            auto *preview    = deferredPreview(parent, height, [](EContainer *content)
            {
                content->setSpacing(12);
                const auto text = [content](const QString &key) { return EConfigProvider::textFor(content, key); };
                const QVariantList records{
                    QVariantMap{{"id", 1}, {"name", "Alice"}, {"department", "Design"}, {"score", 80}},
                    QVariantMap{{"id", 2}, {"name", "Bob"}, {"department", "Development"}, {"score", 90}},
                    QVariantMap{{"id", 3}, {"name", "Carol"}, {"department", "Design"}, {"score", 70}}};
                auto *table = new ETable(content);
                table->setObjectName("advancedGroupingTable");
                table->setFixedHeight(380);
                table->setMultiSort(true);
                table->setShowFooter(true);
                table->setGroupFields({"department"});
                table->setColumnDefinitions({
                    QVariantMap{{"prop", "department"}, {"label", text("TableDepartment")}, {"sortable", true}},
                    QVariantMap{{"prop", "name"}, {"label", text("Name2")}, {"sortable", true}},
                    QVariantMap{{"prop", "score"}, {"label", text("TableScore")}, {"sortable", true}, {"aggregate", "sum"}}});
                table->horizontalHeader()->setStretchLastSection(false);
                table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
                table->setRows(records);
                table->setMergeFooterCells({QVariantMap{{"row", 0}, {"col", 0}, {"colspan", 2}},
                                            QVariantMap{{"row", 1}, {"col", 0}, {"colspan", 2}}});
                table->setFooterMethod([table, text](const QVariantList &, const QVariantList &rows)
                {
                    const auto total = rows.isEmpty() ? QVariant(0) : table->aggregate("score", "sum", rows);
                    const auto mean  = rows.isEmpty() ? QVariant() : table->aggregate("score", "avg", rows);
                    return QVariantList{QVariant(QVariantList{text("Total"), "", total}),
                                        QVariant(QVariantList{text("TableAverage"), "", mean})};
                });
                table->setSorts({QVariantMap{{"prop", "department"}, {"order", "ascending"}},
                                 QVariantMap{{"prop", "score"}, {"order", "descending"}}});
                content->addWidget(table);
                content->addWidget(new EText(text("TablePivot"), content));
                const auto data = table->pivot({"department"}, "name", "score");
                auto *pivot = new ETable(content);
                pivot->setObjectName("advancedPivotTable");
                pivot->setFixedHeight(180);
                pivot->setColumnDefinitions(data.value("columns").toList());
                pivot->horizontalHeader()->setStretchLastSection(false);
                pivot->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
                pivot->setRows(data.value("rows").toList());
                content->addWidget(pivot);
                auto *chart = new EChart(content);
                chart->setFixedHeight(220);
                chart->setType(EChart::Bar);
                chart->setModel(table->chartData("name", "score", records));
                content->addWidget(chart);
            });
            cases.append(
                {tr("TableGroupingExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QHeaderView>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->setSpacing(12);
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
const QVariantList records{
    QVariantMap{{"id", 1}, {"name", "Alice"}, {"department", "Design"}, {"score", 80}},
    QVariantMap{{"id", 2}, {"name", "Bob"}, {"department", "Development"}, {"score", 90}},
    QVariantMap{{"id", 3}, {"name", "Carol"}, {"department", "Design"}, {"score", 70}}};
auto *table = new ETable(preview);
table->setObjectName("advancedGroupingTable");
table->setFixedHeight(380);
table->setMultiSort(true);
table->setShowFooter(true);
table->setGroupFields({"department"});
table->setColumnDefinitions({
    QVariantMap{{"prop", "department"}, {"label", text("TableDepartment")}, {"sortable", true}},
    QVariantMap{{"prop", "name"}, {"label", text("Name2")}, {"sortable", true}},
    QVariantMap{{"prop", "score"}, {"label", text("TableScore")}, {"sortable", true}, {"aggregate", "sum"}}});
table->horizontalHeader()->setStretchLastSection(false);
table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
table->setRows(records);
table->setMergeFooterCells({QVariantMap{{"row", 0}, {"col", 0}, {"colspan", 2}},
                            QVariantMap{{"row", 1}, {"col", 0}, {"colspan", 2}}});
table->setFooterMethod([table, text](const QVariantList &, const QVariantList &rows)
{
    const auto total = rows.isEmpty() ? QVariant(0) : table->aggregate("score", "sum", rows);
    const auto mean  = rows.isEmpty() ? QVariant() : table->aggregate("score", "avg", rows);
    return QVariantList{QVariant(QVariantList{text("Total"), "", total}),
                        QVariant(QVariantList{text("TableAverage"), "", mean})};
});
table->setSorts({QVariantMap{{"prop", "department"}, {"order", "ascending"}},
                 QVariantMap{{"prop", "score"}, {"order", "descending"}}});
preview->addWidget(table);
preview->addWidget(new EText(text("TablePivot"), preview));
const auto data = table->pivot({"department"}, "name", "score");
auto *pivot = new ETable(preview);
pivot->setObjectName("advancedPivotTable");
pivot->setFixedHeight(180);
pivot->setColumnDefinitions(data.value("columns").toList());
pivot->horizontalHeader()->setStretchLastSection(false);
pivot->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
pivot->setRows(data.value("rows").toList());
preview->addWidget(pivot);
auto *chart = new EChart(preview);
chart->setFixedHeight(220);
chart->setType(EChart::Bar);
chart->setModel(table->chartData("name", "score", records));
preview->addWidget(chart);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 320, [](EContainer *content)
            {
                const auto text = [content](const QString &key) { return EConfigProvider::textFor(content, key); };
                auto *table = new ETable(content);
                table->setFixedHeight(320);
                table->setRowKey("id");
                table->setObjectName("advancedVirtualTable");
                table->setVirtualColumns(true);
                QVariantList columns{QVariantMap{{"prop", "id"}, {"label", text("RecordId")}, {"fixed", "left"}, {"width", 90}}};
                for (int index = 0; index < 80; ++index)
                    columns.append(QVariantMap{{"prop", "score"},
                                               {"columnKey", QString("score-%1").arg(index)},
                                               {"label", QString("C%1").arg(index + 1)},
                                               {"width", 110}});
                columns.append(QVariantMap{{"prop", "name"},
                                           {"label", text("Name2")},
                                           {"fixed", "right"},
                                           {"width", 150}});
                table->setColumnDefinitions(columns);
                QVariantList rows;
                rows.reserve(10000);
                for (int index = 0; index < 10000; ++index)
                    rows.append(QVariantMap{
                        {"id", index + 1}, {"name", QString("Record %1").arg(index + 1)}, {"score", index % 101}});
                table->setRows(rows);
                content->addWidget(table);
            });
            cases.append(
                {tr("TableVirtualExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *table = new ETable(preview);
table->setFixedHeight(320);
table->setRowKey("id");
table->setObjectName("advancedVirtualTable");
table->setVirtualColumns(true);
QVariantList columns{QVariantMap{{"prop", "id"}, {"label", text("RecordId")}, {"fixed", "left"}, {"width", 90}}};
for (int index = 0; index < 80; ++index)
    columns.append(QVariantMap{{"prop", "score"},
                               {"columnKey", QString("score-%1").arg(index)},
                               {"label", QString("C%1").arg(index + 1)},
                               {"width", 110}});
columns.append(QVariantMap{{"prop", "name"},
                           {"label", text("Name2")},
                           {"fixed", "right"},
                           {"width", 150}});
table->setColumnDefinitions(columns);
QVariantList rows;
rows.reserve(10000);
for (int index = 0; index < 10000; ++index)
    rows.append(QVariantMap{
        {"id", index + 1}, {"name", QString("Record %1").arg(index + 1)}, {"score", index % 101}});
table->setRows(rows);
preview->addWidget(table);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 300, [](EContainer *content)
            {
                const auto text = [content](const QString &key) { return EConfigProvider::textFor(content, key); };
                auto *table = new ETable(content);
                table->setObjectName("advancedDragTable");
                table->setFixedHeight(300);
                table->setRowKey("id");
                table->setShowToolbar(true);
                table->setRowDraggable(true);
                table->setColumnDraggable(true);
                table->setShowColumnSettings(true);
                table->setColumnDefinitions({QVariantMap{{"type", "radio"}, {"label", text("TableRadio")}, {"width", 60}},
                                             QVariantMap{{"prop", "id"}, {"label", text("RecordId")}, {"width", 90}},
                                             QVariantMap{{"prop", "name"}, {"label", text("Name2")}},
                                             QVariantMap{{"prop", "department"}, {"label", text("TableDepartment")}}});
                table->horizontalHeader()->setStretchLastSection(false);
                table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
                table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
                table->setRows({QVariantMap{{"id", 1}, {"name", "Alice"}, {"department", "Design"}},
                                QVariantMap{{"id", 2}, {"name", "Bob"}, {"department", "Development"}},
                                QVariantMap{{"id", 3}, {"name", "Carol"}, {"department", "Design"}},
                                QVariantMap{{"id", 4}, {"name", "Dora"}, {"department", "Development"}}});
                table->setLayoutKey("gallery-drag-table");
                content->addWidget(table);
            });
            cases.append(
                {tr("TableDragExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QHeaderView>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *table = new ETable(preview);
table->setObjectName("advancedDragTable");
table->setFixedHeight(300);
table->setRowKey("id");
table->setShowToolbar(true);
table->setRowDraggable(true);
table->setColumnDraggable(true);
table->setShowColumnSettings(true);
table->setColumnDefinitions({QVariantMap{{"type", "radio"}, {"label", text("TableRadio")}, {"width", 60}},
                             QVariantMap{{"prop", "id"}, {"label", text("RecordId")}, {"width", 90}},
                             QVariantMap{{"prop", "name"}, {"label", text("Name2")}},
                             QVariantMap{{"prop", "department"}, {"label", text("TableDepartment")}}});
table->horizontalHeader()->setStretchLastSection(false);
table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
table->setRows({QVariantMap{{"id", 1}, {"name", "Alice"}, {"department", "Design"}},
                QVariantMap{{"id", 2}, {"name", "Bob"}, {"department", "Development"}},
                QVariantMap{{"id", 3}, {"name", "Carol"}, {"department", "Design"}},
                QVariantMap{{"id", 4}, {"name", "Dora"}, {"department", "Development"}}});
table->setLayoutKey("gallery-drag-table");
preview->addWidget(table);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 394, populateAvatarQuery);
            cases.append({tr("TableProxyExample"), source + "\npopulateAvatarQuery(preview);\n", preview});
        }
        {
            auto *preview = deferredPreview(parent, 542, [](EContainer *content) { populateAvatarTable(content, false); });
            cases.append({tr("AvatarTable"), source + "\npopulateAvatarTable(preview, false);\n", preview});
        }
        {
            auto *preview = deferredPreview(parent, 364, [](EContainer *content)
            {
                content->setSpacing(12);
                const auto text = [content](const QString &key) { return EConfigProvider::textFor(content, key); };
                auto *table = new ETable(content);
                table->setObjectName("webTableSelection");
                table->setFixedHeight(320);
                table->setRowKey("id");
                table->setStripe(true);
                table->setBorderMode("full");
                table->setShowColumnSettings(true);
                table->setSelectionReserve(true);
                table->setShowSummary(true);
                const QVariantList filters{QVariantMap{{"text", "Active"}, {"value", "Active"}},
                                           QVariantMap{{"text", "Review"}, {"value", "Review"}},
                                           QVariantMap{{"text", "Paused"}, {"value", "Paused"}}};
                table->setColumnDefinitions({
                    QVariantMap{{"type", "selection"}, {"label", text("Selection")}, {"fixed", "left"}, {"width", 52}},
                    QVariantMap{{"prop", "name"}, {"label", text("Name2")}, {"fixed", "left"}, {"width", 150}, {"sortable", true}},
                    QVariantMap{{"type", "index"}, {"label", "#"}, {"width", 56}},
                    QVariantMap{{"prop", "department"}, {"label", text("Department")}, {"minWidth", 160}},
                    QVariantMap{{"prop", "status"}, {"label", text("Status")}, {"width", 140}, {"filters", filters}},
                    QVariantMap{{"prop", "score"}, {"label", text("Score")}, {"width", 110}, {"align", "right"}, {"sortable", true}},
                    QVariantMap{{"prop", "action"}, {"label", text("Action")}, {"width", 100}, {"fixed", "right"}}});
                table->horizontalHeader()->setStretchLastSection(false);
                table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
                table->setSummaryMethod([table, text](const QVariantList &columns, const QVariantList &rows)
                {
                    QVariantList values;
                    for (const auto &column : columns)
                    {
                        const auto field = column.toMap().value("prop").toString();
                        if (field == "name")
                            values.append(text("Total"));
                        else if (field == "score")
                            values.append(rows.isEmpty() ? QVariant(0) : table->aggregate("score", "sum", rows));
                        else
                            values.append(QString());
                    }
                    return values;
                });
                table->setFormatter("status", [](const QVariant &, const QVariantMap &, int) { return QString(); });
                table->setCellFactory("status", [](const QVariantMap &row, const QVariantMap &, QWidget *parent)
                {
                    auto *host = new QWidget(parent);
                    host->setAttribute(Qt::WA_TransparentForMouseEvents);
                    auto *box = new QHBoxLayout(host);
                    box->setContentsMargins(16, 0, 0, 0);
                    const auto status = row.value("status").toString();
                    auto *tag = new ETag(host);
                    tag->setText(status);
                    tag->setSize(ESize::Small);
                    tag->setStyleType(status == "Active" ? EStyle::Success : status == "Review" ? EStyle::Warning : EStyle::Info);
                    box->addWidget(tag, 0, Qt::AlignLeft | Qt::AlignVCenter);
                    return host;
                });
                table->setCellFactory("action", [text](const QVariantMap &row, const QVariantMap &, QWidget *parent)
                {
                    auto *view = new ETextButton(text("View"), parent);
                    view->setObjectName("tableViewRow");
                    view->setStyleType(EStyle::Primary);
                    view->setEnabled(!row.value("disabled").toBool());
                    QObject::connect(view, &EButton::clicked, view, [view, row]
                    {
                        EMessage::show(view->window(), row.value("name").toString(), 2000);
                    });
                    return view;
                });
                table->setRows({
                    QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"status", "Active"}, {"score", 94}},
                    QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"status", "Review"}, {"score", 87}},
                    QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"status", "Active"}, {"score", 96}},
                    QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"status", "Paused"},
                                {"score", 72}, {"disabled", true}}});
                content->addWidget(table);
                auto *actions = new ESpace(content);
                actions->setSize(12);
                actions->setWrap(true);
                auto *status = new ETag(actions);
                status->setEffect("plain");
                status->setText(text("Selected") + "0");
                auto *clear   = new EButton(text("ClearSelection"), actions);
                auto *filtersOff = new EButton(text("ResetFilters"), actions);
                auto *sortOff = new EButton(text("ResetSort"), actions);
                actions->addWidget(status);
                actions->addWidget(clear);
                actions->addWidget(filtersOff);
                actions->addWidget(sortOff);
                content->addWidget(actions);
                QObject::connect(table, &ETable::selectionChange, status, [status, text](const QVariantList &rows)
                {
                    status->setText(text("Selected") + QString::number(rows.size()));
                });
                QObject::connect(clear, &EButton::clicked, table, &ETable::clearRowSelection);
                QObject::connect(filtersOff, &EButton::clicked, table, &ETable::clearFilter);
                QObject::connect(sortOff, &EButton::clicked, table, &ETable::clearSort);
            });
            cases.append(
                {tr("ColumnsSelectionFiltersAndFixedColumns"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QHeaderView>
#include <QHBoxLayout>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->setSpacing(12);
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *table = new ETable(preview);
table->setObjectName("webTableSelection");
table->setFixedHeight(320);
table->setRowKey("id");
table->setStripe(true);
table->setBorderMode("full");
table->setShowColumnSettings(true);
table->setSelectionReserve(true);
table->setShowSummary(true);
const QVariantList filters{QVariantMap{{"text", "Active"}, {"value", "Active"}},
                           QVariantMap{{"text", "Review"}, {"value", "Review"}},
                           QVariantMap{{"text", "Paused"}, {"value", "Paused"}}};
table->setColumnDefinitions({
    QVariantMap{{"type", "selection"}, {"label", text("Selection")}, {"fixed", "left"}, {"width", 52}},
    QVariantMap{{"prop", "name"}, {"label", text("Name2")}, {"fixed", "left"}, {"width", 150}, {"sortable", true}},
    QVariantMap{{"type", "index"}, {"label", "#"}, {"width", 56}},
    QVariantMap{{"prop", "department"}, {"label", text("Department")}, {"minWidth", 160}},
    QVariantMap{{"prop", "status"}, {"label", text("Status")}, {"width", 140}, {"filters", filters}},
    QVariantMap{{"prop", "score"}, {"label", text("Score")}, {"width", 110}, {"align", "right"}, {"sortable", true}},
    QVariantMap{{"prop", "action"}, {"label", text("Action")}, {"width", 100}, {"fixed", "right"}}});
table->horizontalHeader()->setStretchLastSection(false);
table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
table->setSummaryMethod([table, text](const QVariantList &columns, const QVariantList &rows)
{
    QVariantList values;
    for (const auto &column : columns)
    {
        const auto field = column.toMap().value("prop").toString();
        if (field == "name")
            values.append(text("Total"));
        else if (field == "score")
            values.append(rows.isEmpty() ? QVariant(0) : table->aggregate("score", "sum", rows));
        else
            values.append(QString());
    }
    return values;
});
table->setFormatter("status", [](const QVariant &, const QVariantMap &, int) { return QString(); });
table->setCellFactory("status", [](const QVariantMap &row, const QVariantMap &, QWidget *parent)
{
    auto *host = new QWidget(parent);
    host->setAttribute(Qt::WA_TransparentForMouseEvents);
    auto *box = new QHBoxLayout(host);
    box->setContentsMargins(16, 0, 0, 0);
    const auto status = row.value("status").toString();
    auto *tag = new ETag(host);
    tag->setText(status);
    tag->setSize(ESize::Small);
    tag->setStyleType(status == "Active" ? EStyle::Success : status == "Review" ? EStyle::Warning : EStyle::Info);
    box->addWidget(tag, 0, Qt::AlignLeft | Qt::AlignVCenter);
    return host;
});
table->setCellFactory("action", [text](const QVariantMap &row, const QVariantMap &, QWidget *parent)
{
    auto *view = new ETextButton(text("View"), parent);
    view->setObjectName("tableViewRow");
    view->setStyleType(EStyle::Primary);
    view->setEnabled(!row.value("disabled").toBool());
    QObject::connect(view, &EButton::clicked, view, [view, row]
    {
        EMessage::show(view->window(), row.value("name").toString(), 2000);
    });
    return view;
});
table->setRows({
    QVariantMap{{"id", 1}, {"name", "Aurora"}, {"department", "Design"}, {"status", "Active"}, {"score", 94}},
    QVariantMap{{"id", 2}, {"name", "Atlas"}, {"department", "Engineering"}, {"status", "Review"}, {"score", 87}},
    QVariantMap{{"id", 3}, {"name", "Cedar"}, {"department", "Engineering"}, {"status", "Active"}, {"score", 96}},
    QVariantMap{{"id", 4}, {"name", "Nova"}, {"department", "Operations"}, {"status", "Paused"},
                {"score", 72}, {"disabled", true}}});
preview->addWidget(table);
auto *actions = new ESpace(preview);
actions->setSize(12);
actions->setWrap(true);
auto *status = new ETag(actions);
status->setEffect("plain");
status->setText(text("Selected") + "0");
auto *clear   = new EButton(text("ClearSelection"), actions);
auto *filtersOff = new EButton(text("ResetFilters"), actions);
auto *sortOff = new EButton(text("ResetSort"), actions);
actions->addWidget(status);
actions->addWidget(clear);
actions->addWidget(filtersOff);
actions->addWidget(sortOff);
preview->addWidget(actions);
QObject::connect(table, &ETable::selectionChange, status, [status, text](const QVariantList &rows)
{
    status->setText(text("Selected") + QString::number(rows.size()));
});
QObject::connect(clear, &EButton::clicked, table, &ETable::clearRowSelection);
QObject::connect(filtersOff, &EButton::clicked, table, &ETable::clearFilter);
QObject::connect(sortOff, &EButton::clicked, table, &ETable::clearSort);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 280, [](EContainer *content)
            {
                const auto text = [content](const QString &key) { return EConfigProvider::textFor(content, key); };
                auto *table = new ETable(content);
                table->setObjectName("webTableTree");
                table->setFixedHeight(280);
                table->setRowKey("id");
                table->setLazy(true);
                table->setShowColumnSettings(true);
                const QVariantList project{QVariantMap{{"prop", "name"}, {"label", text("Name2")}, {"minWidth", 220}},
                                           QVariantMap{{"prop", "owner"}, {"label", text("Owner")}, {"minWidth", 130}}};
                table->setColumnDefinitions({
                    QVariantMap{{"label", text("Project")}, {"children", project}},
                    QVariantMap{{"prop", "progress"}, {"label", text("Progress")}, {"minWidth", 140}, {"sortable", true}}});
                table->horizontalHeader()->setStretchLastSection(false);
                table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
                table->setFormatter("progress", [](const QVariant &value, const QVariantMap &, int)
                {
                    return value.toString() + "%";
                });
                const QVariantList tasks{
                    QVariantMap{{"id", "gallery"}, {"name", "Gallery"}, {"owner", "Design"}, {"progress", 95}},
                    QVariantMap{{"id", "controls"}, {"name", "Controls"}, {"owner", "Engineering"}, {"progress", 75}}};
                table->setRows({
                    QVariantMap{{"id", "workspace"}, {"name", "Workspace"}, {"owner", "EUI"}, {"progress", 80}, {"children", tasks}},
                    QVariantMap{{"id", "remote"}, {"name", "Remote workspace"}, {"owner", "Operations"},
                                {"progress", 60}, {"hasChildren", true}}});
                table->setExpandRowKeys({"workspace"});
                table->setLoad([](const QVariantMap &row, auto done)
                {
                    const auto id = row.value("id").toString();
                    done({QVariantMap{{"id", id + "-a"}, {"name", "Loaded task A"}, {"owner", "Operations"}, {"progress", 68}},
                          QVariantMap{{"id", id + "-b"}, {"name", "Loaded task B"}, {"owner", "Support"}, {"progress", 54}}}, {});
                });
                content->addWidget(table);
            });
            cases.append(
                {tr("GroupedHeadersTreeRowsAndLazyLoading"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QHeaderView>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *table = new ETable(preview);
table->setObjectName("webTableTree");
table->setFixedHeight(280);
table->setRowKey("id");
table->setLazy(true);
table->setShowColumnSettings(true);
const QVariantList project{QVariantMap{{"prop", "name"}, {"label", text("Name2")}, {"minWidth", 220}},
                           QVariantMap{{"prop", "owner"}, {"label", text("Owner")}, {"minWidth", 130}}};
table->setColumnDefinitions({
    QVariantMap{{"label", text("Project")}, {"children", project}},
    QVariantMap{{"prop", "progress"}, {"label", text("Progress")}, {"minWidth", 140}, {"sortable", true}}});
table->horizontalHeader()->setStretchLastSection(false);
table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
table->setFormatter("progress", [](const QVariant &value, const QVariantMap &, int)
{
    return value.toString() + "%";
});
const QVariantList tasks{
    QVariantMap{{"id", "gallery"}, {"name", "Gallery"}, {"owner", "Design"}, {"progress", 95}},
    QVariantMap{{"id", "controls"}, {"name", "Controls"}, {"owner", "Engineering"}, {"progress", 75}}};
table->setRows({
    QVariantMap{{"id", "workspace"}, {"name", "Workspace"}, {"owner", "EUI"}, {"progress", 80}, {"children", tasks}},
    QVariantMap{{"id", "remote"}, {"name", "Remote workspace"}, {"owner", "Operations"},
                {"progress", 60}, {"hasChildren", true}}});
table->setExpandRowKeys({"workspace"});
table->setLoad([](const QVariantMap &row, auto done)
{
    const auto id = row.value("id").toString();
    done({QVariantMap{{"id", id + "-a"}, {"name", "Loaded task A"}, {"owner", "Operations"}, {"progress", 68}},
          QVariantMap{{"id", id + "-b"}, {"name", "Loaded task B"}, {"owner", "Support"}, {"progress", 54}}}, {});
});
preview->addWidget(table);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 360, [](EContainer *content)
            {
                content->setSpacing(16);
                auto *table = new ETable(content);
                table->setObjectName("webTableDetails");
                table->setColumnDefinitions({QVariantMap{{"type", "expand"}, {"width", 52}},
                                             QVariantMap{{"prop", "name"}, {"label", "Project"}},
                                             QVariantMap{{"prop", "owner"}, {"label", "Owner"}}});
                table->horizontalHeader()->setStretchLastSection(false);
                table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
                table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
                table->setExpandFactory([](const QVariantMap &row, QWidget *parent)
                {
                    auto *label = new EText(row.value("detail").toString(), parent);
                    label->setContentsMargins(24, 0, 24, 0);
                    label->setWordWrap(true);
                    label->setFixedHeight(70);
                    return label;
                });
                table->setRows({QVariantMap{{"name", "Design system"}, {"owner", "Aurora"},
                                            {"detail", "Tokens, components and accessible interaction."}},
                                QVariantMap{{"name", "Desktop gallery"}, {"owner", "Atlas"},
                                            {"detail", "Qt Quick controls with light and dark themes."}}});
                table->setFixedHeight(166);
                QObject::connect(table, &ETable::expandChange, table, [table]
                {
                    table->setFixedHeight(166 + (table->rowCount() - 2) * 70);
                });
                content->addWidget(table);
                auto *merged = new ETable(content);
                merged->setObjectName("webTableMerged");
                merged->setFixedHeight(178);
                merged->setBorderMode("full");
                merged->setColumnDefinitions({QVariantMap{{"prop", "team"}, {"label", "Team"}},
                                              QVariantMap{{"prop", "name"}, {"label", "Member"}}});
                merged->horizontalHeader()->setStretchLastSection(false);
                merged->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
                merged->setRows({QVariantMap{{"team", "Design"}, {"name", "Aurora"}},
                                 QVariantMap{{"team", "Design"}, {"name", "Nova"}},
                                 QVariantMap{{"team", "Engineering"}, {"name", "Atlas"}}});
                merged->setSpanMethod([](const QVariantMap &, const QVariantMap &, int row, int column)
                {
                    return column == 0 && row == 0 ? QSize(1, 2) : QSize(1, 1);
                });
                content->addWidget(merged);
            });
            cases.append(
                {tr("ExpandedDetailsAndMergedCells"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QHeaderView>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->setSpacing(16);
auto *table = new ETable(preview);
table->setObjectName("webTableDetails");
table->setColumnDefinitions({QVariantMap{{"type", "expand"}, {"width", 52}},
                             QVariantMap{{"prop", "name"}, {"label", "Project"}},
                             QVariantMap{{"prop", "owner"}, {"label", "Owner"}}});
table->horizontalHeader()->setStretchLastSection(false);
table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
table->setExpandFactory([](const QVariantMap &row, QWidget *parent)
{
    auto *label = new EText(row.value("detail").toString(), parent);
    label->setContentsMargins(24, 0, 24, 0);
    label->setWordWrap(true);
    label->setFixedHeight(70);
    return label;
});
table->setRows({QVariantMap{{"name", "Design system"}, {"owner", "Aurora"},
                            {"detail", "Tokens, components and accessible interaction."}},
                QVariantMap{{"name", "Desktop gallery"}, {"owner", "Atlas"},
                            {"detail", "Qt Quick controls with light and dark themes."}}});
table->setFixedHeight(166);
QObject::connect(table, &ETable::expandChange, table, [table]
{
    table->setFixedHeight(166 + (table->rowCount() - 2) * 70);
});
preview->addWidget(table);
auto *merged = new ETable(preview);
merged->setObjectName("webTableMerged");
merged->setFixedHeight(178);
merged->setBorderMode("full");
merged->setColumnDefinitions({QVariantMap{{"prop", "team"}, {"label", "Team"}},
                              QVariantMap{{"prop", "name"}, {"label", "Member"}}});
merged->horizontalHeader()->setStretchLastSection(false);
merged->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
merged->setRows({QVariantMap{{"team", "Design"}, {"name", "Aurora"}},
                 QVariantMap{{"team", "Design"}, {"name", "Nova"}},
                 QVariantMap{{"team", "Engineering"}, {"name", "Atlas"}}});
merged->setSpanMethod([](const QVariantMap &, const QVariantMap &, int row, int column)
{
    return column == 0 && row == 0 ? QSize(1, 2) : QSize(1, 1);
});
preview->addWidget(merged);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 366, [chinese](EContainer *content)
            {
                content->setSpacing(16);
                const auto text = [content](const QString &key) { return EConfigProvider::textFor(content, key); };
                auto *actions = new ESpace(content);
                actions->setSize(10);
                actions->setWrap(true);
                actions->setAlignment(Qt::AlignLeft | Qt::AlignTop);
                auto *count = new ETag(actions);
                auto *selected = new EText(text("NoSelection"), actions);
                selected->setObjectName("galleryTableSelection");
                selected->setFixedHeight(28);
                selected->setType("info");
                auto font = selected->font();
                font.setPixelSize(13);
                selected->setFont(font);
                auto *order = new ETag(actions);
                order->setObjectName("galleryTableSortStatus");
                const auto unsorted = chinese ? QStringLiteral("原始顺序") : QString("Original order");
                order->setText(unsorted);
                for (auto *tag : {count, order})
                {
                    tag->setEffect("plain");
                    tag->setSize(ESize::Small);
                    tag->setStyleType(EStyle::Info);
                }
                auto *clear = new ETextButton(chinese ? QStringLiteral("清除选择") : QString("Clear selection"), actions);
                auto *reset = new ETextButton(chinese ? QStringLiteral("清除排序") : QString("Clear sorting"), actions);
                clear->setObjectName("galleryTableClearSelection");
                reset->setObjectName("galleryTableClearSorting");
                for (auto *button : {clear, reset})
                {
                    button->setSize(ESize::Small);
                    button->setEnabled(false);
                }
                actions->addWidget(count);
                actions->addWidget(selected);
                actions->addWidget(order);
                actions->addWidget(clear);
                actions->addWidget(reset);
                content->addWidget(actions);
                auto *table = new ETable(content);
                table->setObjectName("galleryTable");
                table->setFixedHeight(322);
                table->setStripe(true);
                table->setRowHeight(46);
                table->setColumnDefinitions({
                    QVariantMap{{"prop", "name"}, {"label", chinese ? QStringLiteral("姓名") : QString("Name")}, {"sortable", true}},
                    QVariantMap{{"prop", "date"}, {"label", chinese ? QStringLiteral("日期") : QString("Date")}, {"sortable", true}},
                    QVariantMap{{"prop", "city"}, {"label", chinese ? QStringLiteral("城市") : QString("City")}},
                    QVariantMap{{"prop", "age"}, {"label", chinese ? QStringLiteral("年龄") : QString("Age")},
                                {"width", 90}, {"align", "right"}, {"sortable", true}}});
                table->horizontalHeader()->setStretchLastSection(false);
                for (int column = 0; column < 3; ++column)
                    table->horizontalHeader()->setSectionResizeMode(column, QHeaderView::Stretch);
                const auto record = [](const QString &name, const QString &date, const QString &city, int age, bool disabled = false)
                {
                    return QVariantMap{{"name", name}, {"date", date}, {"city", city}, {"age", age}, {"disabled", disabled}};
                };
                table->setRows({
                    record(chinese ? QStringLiteral("张三") : QString("Alice"), "2026-10-10", text("Shanghai"), 24),
                    record(chinese ? QStringLiteral("李四") : QString("Bob"), "2026-10-08", text("Beijing"), 31),
                    record(chinese ? QStringLiteral("王五") : QString("Carol"), "2026-10-09", text("Hangzhou"), 28),
                    record(chinese ? QStringLiteral("禁用行") : QString("Disabled row"), "2026-10-07",
                           chinese ? QStringLiteral("深圳") : QString("Shenzhen"), 36, true),
                    record("David", "2026-10-08", chinese ? QStringLiteral("广州") : QString("Guangzhou"), 22),
                    record("Charlie", "2026-10-10", chinese ? QStringLiteral("深圳") : QString("Shenzhen"), 42)});
                count->setText((chinese ? QStringLiteral("%1 条记录") : QString("%1 records")).arg(table->rowCount()));
                content->addWidget(table);
                QObject::connect(table, &ETable::currentChange, selected, [chinese, text, selected, clear](const QVariantMap &row)
                {
                    const auto label = chinese ? QStringLiteral("已选择：%1") : QString("Selected: %1");
                    selected->setText(row.isEmpty() ? text("NoSelection") : label.arg(row.value("name").toString()));
                    clear->setEnabled(!row.isEmpty());
                });
                QObject::connect(table, &ETable::sortChange, order, [chinese, unsorted, order, reset](const QVariantList &sorts)
                {
                    const auto ascending  = chinese ? QStringLiteral("升序") : QString("Ascending");
                    const auto descending = chinese ? QStringLiteral("降序") : QString("Descending");
                    order->setText(sorts.isEmpty() ? unsorted : sorts.first().toMap().value("order") == "ascending" ? ascending : descending);
                    reset->setEnabled(!sorts.isEmpty());
                });
                QObject::connect(clear, &EButton::clicked, table, [table]
                {
                    table->clearRowSelection();
                    table->setCurrentRow({});
                });
                QObject::connect(reset, &EButton::clicked, table, &ETable::clearSort);
            });
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QHeaderView>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->setSpacing(16);
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *actions = new ESpace(preview);
actions->setSize(10);
actions->setWrap(true);
actions->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *count = new ETag(actions);
auto *selected = new EText(text("NoSelection"), actions);
selected->setObjectName("galleryTableSelection");
selected->setFixedHeight(28);
selected->setType("info");
auto font = selected->font();
font.setPixelSize(13);
selected->setFont(font);
auto *order = new ETag(actions);
order->setObjectName("galleryTableSortStatus");
const auto unsorted = chinese ? QStringLiteral("原始顺序") : QString("Original order");
order->setText(unsorted);
for (auto *tag : {count, order})
{
    tag->setEffect("plain");
    tag->setSize(ESize::Small);
    tag->setStyleType(EStyle::Info);
}
auto *clear = new ETextButton(chinese ? QStringLiteral("清除选择") : QString("Clear selection"), actions);
auto *reset = new ETextButton(chinese ? QStringLiteral("清除排序") : QString("Clear sorting"), actions);
clear->setObjectName("galleryTableClearSelection");
reset->setObjectName("galleryTableClearSorting");
for (auto *button : {clear, reset})
{
    button->setSize(ESize::Small);
    button->setEnabled(false);
}
actions->addWidget(count);
actions->addWidget(selected);
actions->addWidget(order);
actions->addWidget(clear);
actions->addWidget(reset);
preview->addWidget(actions);
auto *table = new ETable(preview);
table->setObjectName("galleryTable");
table->setFixedHeight(322);
table->setStripe(true);
table->setRowHeight(46);
table->setColumnDefinitions({
    QVariantMap{{"prop", "name"}, {"label", chinese ? QStringLiteral("姓名") : QString("Name")}, {"sortable", true}},
    QVariantMap{{"prop", "date"}, {"label", chinese ? QStringLiteral("日期") : QString("Date")}, {"sortable", true}},
    QVariantMap{{"prop", "city"}, {"label", chinese ? QStringLiteral("城市") : QString("City")}},
    QVariantMap{{"prop", "age"}, {"label", chinese ? QStringLiteral("年龄") : QString("Age")},
                {"width", 90}, {"align", "right"}, {"sortable", true}}});
table->horizontalHeader()->setStretchLastSection(false);
for (int column = 0; column < 3; ++column)
    table->horizontalHeader()->setSectionResizeMode(column, QHeaderView::Stretch);
const auto record = [](const QString &name, const QString &date, const QString &city, int age, bool disabled = false)
{
    return QVariantMap{{"name", name}, {"date", date}, {"city", city}, {"age", age}, {"disabled", disabled}};
};
table->setRows({
    record(chinese ? QStringLiteral("张三") : QString("Alice"), "2026-10-10", text("Shanghai"), 24),
    record(chinese ? QStringLiteral("李四") : QString("Bob"), "2026-10-08", text("Beijing"), 31),
    record(chinese ? QStringLiteral("王五") : QString("Carol"), "2026-10-09", text("Hangzhou"), 28),
    record(chinese ? QStringLiteral("禁用行") : QString("Disabled row"), "2026-10-07",
           chinese ? QStringLiteral("深圳") : QString("Shenzhen"), 36, true),
    record("David", "2026-10-08", chinese ? QStringLiteral("广州") : QString("Guangzhou"), 22),
    record("Charlie", "2026-10-10", chinese ? QStringLiteral("深圳") : QString("Shenzhen"), 42)});
count->setText((chinese ? QStringLiteral("%1 条记录") : QString("%1 records")).arg(table->rowCount()));
preview->addWidget(table);
QObject::connect(table, &ETable::currentChange, selected, [chinese, text, selected, clear](const QVariantMap &row)
{
    const auto label = chinese ? QStringLiteral("已选择：%1") : QString("Selected: %1");
    selected->setText(row.isEmpty() ? text("NoSelection") : label.arg(row.value("name").toString()));
    clear->setEnabled(!row.isEmpty());
});
QObject::connect(table, &ETable::sortChange, order, [chinese, unsorted, order, reset](const QVariantList &sorts)
{
    const auto ascending  = chinese ? QStringLiteral("升序") : QString("Ascending");
    const auto descending = chinese ? QStringLiteral("降序") : QString("Descending");
    order->setText(sorts.isEmpty() ? unsorted : sorts.first().toMap().value("order") == "ascending" ? ascending : descending);
    reset->setEnabled(!sorts.isEmpty());
});
QObject::connect(clear, &EButton::clicked, table, [table]
{
    table->clearRowSelection();
    table->setCurrentRow({});
});
QObject::connect(reset, &EButton::clicked, table, &ETable::clearSort);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 260, [chinese](EContainer *content)
            {
                const auto text = [content](const QString &key) { return EConfigProvider::textFor(content, key); };
                auto *table = new ETable(content);
                table->setObjectName("galleryLargeTable");
                table->setFixedHeight(260);
                table->setStripe(true);
                table->setRowHeight(46);
                table->setColumnDefinitions({
                    QVariantMap{{"prop", "name"}, {"label", text("Name2")}, {"sortable", true}},
                    QVariantMap{{"prop", "value"}, {"label", chinese ? QStringLiteral("数值") : QString("Value")}, {"sortable", true}}});
                table->horizontalHeader()->setStretchLastSection(false);
                table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
                const auto label = chinese ? QStringLiteral("记录 %1") : QString("Record %1");
                QVariantList rows;
                rows.reserve(1000);
                for (int index = 1; index <= 1000; ++index)
                    rows.append(QVariantMap{{"value", index}, {"name", label.arg(index)}});
                table->setRows(rows);
                content->addWidget(table);
            });
            cases.append(
                {tr("LargeData"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QHeaderView>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *table = new ETable(preview);
table->setObjectName("galleryLargeTable");
table->setFixedHeight(260);
table->setStripe(true);
table->setRowHeight(46);
table->setColumnDefinitions({
    QVariantMap{{"prop", "name"}, {"label", text("Name2")}, {"sortable", true}},
    QVariantMap{{"prop", "value"}, {"label", chinese ? QStringLiteral("数值") : QString("Value")}, {"sortable", true}}});
table->horizontalHeader()->setStretchLastSection(false);
table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
const auto label = chinese ? QStringLiteral("记录 %1") : QString("Record %1");
QVariantList rows;
rows.reserve(1000);
for (int index = 1; index <= 1000; ++index)
    rows.append(QVariantMap{{"value", index}, {"name", label.arg(index)}});
table->setRows(rows);
preview->addWidget(table);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 190, [](EContainer *content)
            {
                const auto text = [content](const QString &key) { return EConfigProvider::textFor(content, key); };
                auto *table = new ETable(content);
                table->setObjectName("gallerySummaryTable");
                table->setFixedHeight(190);
                table->setStripe(true);
                table->setRowHeight(32);
                table->setHeaderHeight(36);
                table->setShowSummary(true);
                table->setColumnDefinitions({QVariantMap{{"prop", "name"}, {"label", text("Project")}, {"width", 180}},
                                             QVariantMap{{"prop", "version"}, {"label", text("Version")}, {"width", 120}},
                                             QVariantMap{{"prop", "score"}, {"label", text("Score2")}, {"sortable", true}}});
                table->setRows({QVariantMap{{"id", 1}, {"name", text("Desktop")}, {"version", "1.0"}, {"score", 92}},
                                QVariantMap{{"id", 2}, {"name", text("Web")}, {"version", "2.0"}, {"score", 86}},
                                QVariantMap{{"id", 3}, {"name", text("Mobile")}, {"version", "1.5"}, {"score", 78}}});
                content->addWidget(table);
            });
            cases.append(
                {tr("CompactSummaryTable"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *table = new ETable(preview);
table->setObjectName("gallerySummaryTable");
table->setFixedHeight(190);
table->setStripe(true);
table->setRowHeight(32);
table->setHeaderHeight(36);
table->setShowSummary(true);
table->setColumnDefinitions({QVariantMap{{"prop", "name"}, {"label", text("Project")}, {"width", 180}},
                             QVariantMap{{"prop", "version"}, {"label", text("Version")}, {"width", 120}},
                             QVariantMap{{"prop", "score"}, {"label", text("Score2")}, {"sortable", true}}});
table->setRows({QVariantMap{{"id", 1}, {"name", text("Desktop")}, {"version", "1.0"}, {"score", 92}},
                QVariantMap{{"id", 2}, {"name", text("Web")}, {"version", "2.0"}, {"score", 86}},
                QVariantMap{{"id", 3}, {"name", text("Mobile")}, {"version", "1.5"}, {"score", 78}}});
preview->addWidget(table);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 220, [](EContainer *content)
            {
                const auto text = [content](const QString &key) { return EConfigProvider::textFor(content, key); };
                auto *table = new ETable(content);
                table->setObjectName("galleryCurrentRowTable");
                table->setFixedHeight(220);
                table->setBorderMode("full");
                table->setShowColumnSettings(true);
                table->setRowKey("id");
                table->setColumnDefinitions({QVariantMap{{"prop", "name"}, {"label", text("Project")}, {"width", 180}},
                                             QVariantMap{{"prop", "version"}, {"label", text("Version")}, {"width", 120}},
                                             QVariantMap{{"prop", "score"}, {"label", text("Score2")}, {"sortable", true}}});
                table->setRows({QVariantMap{{"id", 1}, {"name", text("Desktop")}, {"version", "1.0"}, {"score", 92}},
                                QVariantMap{{"id", 2}, {"name", text("Web")}, {"version", "2.0"}, {"score", 86}},
                                QVariantMap{{"id", 3}, {"name", text("Mobile")}, {"version", "1.5"}, {"score", 78}}});
                table->setCurrentRow(2);
                table->selectRow(1);
                content->addWidget(table);
            });
            cases.append(
                {tr("ColumnsAndCurrentRow"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *table = new ETable(preview);
table->setObjectName("galleryCurrentRowTable");
table->setFixedHeight(220);
table->setBorderMode("full");
table->setShowColumnSettings(true);
table->setRowKey("id");
table->setColumnDefinitions({QVariantMap{{"prop", "name"}, {"label", text("Project")}, {"width", 180}},
                             QVariantMap{{"prop", "version"}, {"label", text("Version")}, {"width", 120}},
                             QVariantMap{{"prop", "score"}, {"label", text("Score2")}, {"sortable", true}}});
table->setRows({QVariantMap{{"id", 1}, {"name", text("Desktop")}, {"version", "1.0"}, {"score", 92}},
                QVariantMap{{"id", 2}, {"name", text("Web")}, {"version", "2.0"}, {"score", 86}},
                QVariantMap{{"id", 3}, {"name", text("Mobile")}, {"version", "1.5"}, {"score", 78}}});
table->setCurrentRow(2);
table->selectRow(1);
preview->addWidget(table);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
                {"label", EConfigProvider::textFor(chart, "DemoTeam")},
                {"children",
                 QVariantList{
                     QVariantMap{{"key", "design"}, {"label", EConfigProvider::textFor(chart, "Design")}},
                     QVariantMap{
                         {"key", "dev"},
                         {"label", EConfigProvider::textFor(chart, "DemoDevelopment")},
                         {"children",
                          QVariantList{QVariantMap{
                              {"key", "qa"},
                              {"label", EConfigProvider::textFor(chart, "DemoQualityAssurance")}}}}}}}});
            preview->addWidget(chart);
            cases.append(
                {tr("PrimeOrgChartCase1"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)\n        "
                     "                   : QLocale(QLocale::English, QLocale::UnitedStates));\nauto *chart = new "
                     "EOrgChart(preview);\nchart->setFixedHeight(270);\nchart->setMaximumWidth(700);\nchart->setModel("
                     "QVariantMap{\n    {\"key\", \"team\"},\n    {\"label\", EConfigProvider::textFor(chart, "
                     "\"DemoTeam\")},\n    {\"children\",\n     QVariantList{\n         QVariantMap{{\"key\", "
                     "\"design\"}, {\"label\", EConfigProvider::textFor(chart, \"Design\")}},\n         "
                     "QVariantMap{\n             {\"key\", \"dev\"},\n             {\"label\", "
                     "EConfigProvider::textFor(chart, \"DemoDevelopment\")},\n             {\"children\",\n              "
                     "QVariantList{QVariantMap{\n                  {\"key\", \"qa\"},\n                  {\"label\", "
                     "EConfigProvider::textFor(chart, \"DemoQualityAssurance\")}}}}}}}});\npreview->addWidget(chart);\n")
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
                {"label", EConfigProvider::textFor(chart, "DemoTeam")},
                {"children",
                 QVariantList{
                     QVariantMap{{"key", "design"}, {"label", EConfigProvider::textFor(chart, "Design")}},
                     QVariantMap{
                         {"key", "dev"},
                         {"label", EConfigProvider::textFor(chart, "DemoDevelopment")},
                         {"children",
                          QVariantList{QVariantMap{
                              {"key", "qa"},
                              {"label", EConfigProvider::textFor(chart, "DemoQualityAssurance")}}}}}}}});
            preview->addWidget(chart);
            chart->setCollapsedKeys({"dev"});
            cases.append(
                {tr("PrimeOrgChartCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)\n        "
                     "                   : QLocale(QLocale::English, QLocale::UnitedStates));\nauto *chart = new "
                     "EOrgChart(preview);\nchart->setFixedHeight(270);\nchart->setMaximumWidth(700);\nchart->setModel("
                     "QVariantMap{\n    {\"key\", \"team\"},\n    {\"label\", EConfigProvider::textFor(chart, "
                     "\"DemoTeam\")},\n    {\"children\",\n     QVariantList{\n         QVariantMap{{\"key\", "
                     "\"design\"}, {\"label\", EConfigProvider::textFor(chart, \"Design\")}},\n         "
                     "QVariantMap{\n             {\"key\", \"dev\"},\n             {\"label\", "
                     "EConfigProvider::textFor(chart, \"DemoDevelopment\")},\n             {\"children\",\n              "
                     "QVariantList{QVariantMap{\n                  {\"key\", \"qa\"},\n                  {\"label\", "
                     "EConfigProvider::textFor(chart, \"DemoQualityAssurance\")}}}}}}}});\npreview->addWidget(chart);\n"
                     "chart->setCollapsedKeys({\"dev\"});\n")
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
                {"label", EConfigProvider::textFor(chart, "DemoTeam")},
                {"children",
                 QVariantList{
                     QVariantMap{{"key", "design"}, {"label", EConfigProvider::textFor(chart, "Design")}},
                     QVariantMap{
                         {"key", "dev"},
                         {"label", EConfigProvider::textFor(chart, "DemoDevelopment")},
                         {"children",
                          QVariantList{QVariantMap{
                              {"key", "qa"},
                              {"label", EConfigProvider::textFor(chart, "DemoQualityAssurance")}}}}}}}});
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
                     "QVariantMap{\n    {\"key\", \"team\"},\n    {\"label\", EConfigProvider::textFor(chart, "
                     "\"DemoTeam\")},\n    {\"children\",\n     QVariantList{\n         QVariantMap{{\"key\", "
                     "\"design\"}, {\"label\", EConfigProvider::textFor(chart, \"Design\")}},\n         "
                     "QVariantMap{\n             {\"key\", \"dev\"},\n             {\"label\", "
                     "EConfigProvider::textFor(chart, \"DemoDevelopment\")},\n             {\"children\",\n              "
                     "QVariantList{QVariantMap{\n                  {\"key\", \"qa\"},\n                  {\"label\", "
                     "EConfigProvider::textFor(chart, \"DemoQualityAssurance\")}}}}}}}});\npreview->addWidget(chart);\n"
                     "chart->setSelectionMode(\"multiple\");\nchart->"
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
                {"label", EConfigProvider::textFor(chart, "DemoTeam")},
                {"children",
                 QVariantList{
                     QVariantMap{{"key", "design"}, {"label", EConfigProvider::textFor(chart, "Design")}},
                     QVariantMap{
                         {"key", "dev"},
                         {"label", EConfigProvider::textFor(chart, "DemoDevelopment")},
                         {"children",
                          QVariantList{QVariantMap{
                              {"key", "qa"},
                              {"label", EConfigProvider::textFor(chart, "DemoQualityAssurance")}}}}}}}});
            preview->addWidget(chart);
            chart->setSelectionMode("checkbox");
            cases.append(
                {tr("PrimeOrgChartCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setLocale(chinese ? QLocale(QLocale::Chinese, QLocale::China)\n        "
                     "                   : QLocale(QLocale::English, QLocale::UnitedStates));\nauto *chart = new "
                     "EOrgChart(preview);\nchart->setFixedHeight(270);\nchart->setMaximumWidth(700);\nchart->setModel("
                     "QVariantMap{\n    {\"key\", \"team\"},\n    {\"label\", EConfigProvider::textFor(chart, "
                     "\"DemoTeam\")},\n    {\"children\",\n     QVariantList{\n         QVariantMap{{\"key\", "
                     "\"design\"}, {\"label\", EConfigProvider::textFor(chart, \"Design\")}},\n         "
                     "QVariantMap{\n             {\"key\", \"dev\"},\n             {\"label\", "
                     "EConfigProvider::textFor(chart, \"DemoDevelopment\")},\n             {\"children\",\n              "
                     "QVariantList{QVariantMap{\n                  {\"key\", \"qa\"},\n                  {\"label\", "
                     "EConfigProvider::textFor(chart, \"DemoQualityAssurance\")}}}}}}}});\npreview->addWidget(chart);\n"
                     "chart->setSelectionMode(\"checkbox\");\n")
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
                {"label", EConfigProvider::textFor(chart, "DemoTeam")},
                {"children",
                 QVariantList{
                     QVariantMap{{"key", "design"}, {"label", EConfigProvider::textFor(chart, "Design")}},
                     QVariantMap{
                         {"key", "dev"},
                         {"label", EConfigProvider::textFor(chart, "DemoDevelopment")},
                         {"children",
                          QVariantList{QVariantMap{
                              {"key", "qa"},
                              {"label", EConfigProvider::textFor(chart, "DemoQualityAssurance")}}}}}}}});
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
                     "QVariantMap{\n    {\"key\", \"team\"},\n    {\"label\", EConfigProvider::textFor(chart, "
                     "\"DemoTeam\")},\n    {\"children\",\n     QVariantList{\n         QVariantMap{{\"key\", "
                     "\"design\"}, {\"label\", EConfigProvider::textFor(chart, \"Design\")}},\n         "
                     "QVariantMap{\n             {\"key\", \"dev\"},\n             {\"label\", "
                     "EConfigProvider::textFor(chart, \"DemoDevelopment\")},\n             {\"children\",\n              "
                     "QVariantList{QVariantMap{\n                  {\"key\", \"qa\"},\n                  {\"label\", "
                     "EConfigProvider::textFor(chart, \"DemoQualityAssurance\")}}}}}}}});\npreview->addWidget(chart);\n"
                     "chart->setNodeFactory(\n    [](const QVariantMap "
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
            scheduler->setFixedHeight(500);
            scheduler->setMaximumWidth(860);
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
                              "EScheduler(preview);scheduler->setFixedHeight(500);scheduler->setMaximumWidth(860);scheduler->setDate(QDate(2026,10,"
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
            auto *preview = deferredPreview(parent, 500, [chinese](EContainer *content)
            {
                auto *scheduler = new EScheduler(content);
                scheduler->setFixedHeight(500);
                scheduler->setMaximumWidth(860);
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
                content->addWidget(scheduler);
                scheduler->setView("week");
            });
            cases.append({tr("PrimeSchedulerCase2"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *scheduler = new "
                              "EScheduler(preview);scheduler->setFixedHeight(500);scheduler->setMaximumWidth(860);scheduler->setDate(QDate(2026,10,"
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
            auto *preview = deferredPreview(parent, 500, [chinese](EContainer *content)
            {
                auto *scheduler = new EScheduler(content);
                scheduler->setFixedHeight(500);
                scheduler->setMaximumWidth(860);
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
                content->addWidget(scheduler);
                scheduler->setView("day");
            });
            cases.append({tr("PrimeSchedulerCase3"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *scheduler = new "
                              "EScheduler(preview);scheduler->setFixedHeight(500);scheduler->setMaximumWidth(860);scheduler->setDate(QDate(2026,10,"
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
            auto *preview = deferredPreview(parent, 500, [chinese](EContainer *content)
            {
                auto *scheduler = new EScheduler(content);
                scheduler->setFixedHeight(500);
                scheduler->setMaximumWidth(860);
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
                content->addWidget(scheduler);
                auto *feedback = new EMessage(scheduler);
                feedback->setType(EStyle::Info);
                QObject::connect(scheduler,
                                 &EScheduler::eventClicked,
                                 feedback,
                                 [feedback](const QVariantMap &event) { feedback->open(event.value("title").toString()); });
                QObject::connect(scheduler,
                                 &EScheduler::slotClicked,
                                 feedback,
                                 [feedback](const QDate &day) { feedback->open(day.toString("yyyy-MM-dd")); });
            });
            cases.append({tr("PrimeSchedulerCase4"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *scheduler = new "
                              "EScheduler(preview);scheduler->setFixedHeight(500);scheduler->setMaximumWidth(860);scheduler->setDate(QDate(2026,10,"
                              "15));\nscheduler->setEvents({QVariantMap{{\"key\",\"design\"},{\"title\",chinese ? "
                              "QStringLiteral(\"设计评审\") : QString(\"Design "
                              "review\")},{\"start\",QDateTime(QDate(2026,10,15),QTime(9,0))},{\"end\",QDateTime(QDate("
                              "2026,10,15),QTime(10,0))}},QVariantMap{{\"key\",\"release\"},{\"title\",chinese ? "
                              "QStringLiteral(\"发布\") : "
                              "QString(\"Release\")},{\"start\",QDateTime(QDate(2026,10,16),QTime(0,0))},{\"end\","
                              "QDateTime(QDate(2026,10,18),QTime(0,0))},{\"allDay\",true},{\"color\",\"#67c23a\"}}});"
                              "preview->addWidget(scheduler);\nauto *feedback = new EMessage(scheduler);\n"
                              "feedback->setType(EStyle::Info);\n"
                              "QObject::connect(scheduler,&EScheduler::eventClicked,feedback,[feedback](const "
                              "QVariantMap &event){feedback->open(event.value(\"title\").toString());});\n"
                              "QObject::connect(scheduler,&EScheduler::slotClicked,feedback,[feedback](const QDate "
                              "&day){feedback->open(day.toString(\"yyyy-MM-dd\"));});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = deferredPreview(parent, 500, [chinese](EContainer *content)
            {
                auto *scheduler = new EScheduler(content);
                scheduler->setFixedHeight(500);
                scheduler->setMaximumWidth(860);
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
                content->addWidget(scheduler);
                scheduler->setReadOnly(true);
            });
            cases.append({tr("PrimeSchedulerCase5"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                              "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool "
                              "chinese = true;\n\nauto *preview = new EContainer(parent);\npreview->setLocale(chinese "
                              "? QLocale(QLocale::Chinese,QLocale::China) : "
                              "QLocale(QLocale::English,QLocale::UnitedStates));\nauto *scheduler = new "
                              "EScheduler(preview);scheduler->setFixedHeight(500);scheduler->setMaximumWidth(860);scheduler->setDate(QDate(2026,10,"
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
        const auto alpha       = tr("CoreSampleAlpha");
        const auto beta        = chinese ? QStringLiteral("项目 Beta") : QString("Project Beta");
        const auto gamma       = chinese ? QStringLiteral("项目 Gamma") : QString("Project Gamma");
        const auto description = tr("CoreSampleDescription");
        const auto details     = tr("CoreSampleDetails");
        const auto source = QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

const auto alpha       = QStringLiteral("%1");
const auto beta        = QStringLiteral("%2");
const auto gamma       = QStringLiteral("%3");
const auto description = QStringLiteral("%4");
const auto details     = QStringLiteral("%5");

auto *item = new EListItem(parent);
)CPP").arg(alpha, beta, gamma, description, details);
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setMinimumHeight(80);
            auto *item = new EListItem(preview);
            item->setTitle(alpha);
            item->setDescription(description);
            preview->addWidget(item);
            cases.append({tr("CoreListItemBasic"), source + QString::fromUtf8(R"CPP(item->setTitle(alpha);
item->setDescription(description);)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setMinimumHeight(80);
            auto *item = new EListItem(preview);
            item->setExtra("12:30");
            item->setAvatarText("B");
            item->setTitle(beta);
            item->setAvatarSource(":/example/images/gallery/avatar-03.jpg");
            preview->addWidget(item);
            cases.append({tr("CoreListItemAvatar"), source + QString::fromUtf8(R"CPP(item->setExtra("12:30");
item->setAvatarText("B");
item->setTitle(beta);
item->setAvatarSource(":/example/images/gallery/avatar-03.jpg");)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setMinimumHeight(80);
            auto *item = new EListItem(preview);
            item->setTitle(alpha);
            item->setDescription(description);
            item->addAction(new ETextButton(details, item));
            preview->addWidget(item);
            cases.append({tr("CoreListItemActions"), source + QString::fromUtf8(R"CPP(item->setTitle(alpha);
item->setDescription(description);
item->addAction(new ETextButton(details, item));)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setMinimumHeight(80);
            auto *item = new EListItem(preview);
            item->setAvatarText("G");
            item->setItemData(QVariantMap{{"title", gamma}, {"description", description}});
            item->setAvatarSource(":/example/images/gallery/avatar-04.jpg");
            preview->addWidget(item);
            cases.append({tr("CoreListItemData"), source + QString::fromUtf8(R"CPP(item->setAvatarText("G");
item->setItemData(QVariantMap{{"title", gamma}, {"description", description}});
item->setAvatarSource(":/example/images/gallery/avatar-04.jpg");)CPP"), preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setMinimumHeight(80);
            auto *item = new EListItem(preview);
            item->setExtra("QML");
            item->setSplit(false);
            item->setTitle(alpha);
            preview->addWidget(item);
            cases.append({tr("CoreListItemPlain"), source + QString::fromUtf8(R"CPP(item->setExtra("QML");
item->setSplit(false);
item->setTitle(alpha);)CPP"), preview});
        }
        return cases;
    }
    if (name == "ECalendar")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *calendar = new ECalendar(preview);
            calendar->setValue("2026-10-10");
            calendar->setFixedHeight(480);
            calendar->setMaximumWidth(620);
            calendar->setControllerType("select");
            calendar->setDateCellFactory(
                [](const QVariantMap &context, QWidget *owner)
                {
                    const auto day = context.value("date").toDate();
                    auto *label    = new EText(day.toString("dd"), owner);
                    if (day == QDate(2026, 10, 10))
                        label->setText(label->text() + EConfigProvider::textFor(owner, "Release"));
                    label->setContentsMargins(10, 10, 10, 10);
                    label->setAlignment(Qt::AlignLeft | Qt::AlignTop);
                    label->setColor(context.value("isSelected").toBool() ? ETheme::instance()->primary()
                                                                         : ETheme::instance()->text());
                    return label;
                });
            preview->addWidget(calendar);
            cases.append({tr("BasicUsage"),
                          QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *calendar = new ECalendar(preview);
calendar->setValue("2026-10-10");
calendar->setFixedHeight(480);
calendar->setMaximumWidth(620);
calendar->setControllerType("select");
calendar->setDateCellFactory(
    [](const QVariantMap &context, QWidget *owner)
    {
        const auto day = context.value("date").toDate();
        auto *label    = new EText(day.toString("dd"), owner);
        if (day == QDate(2026, 10, 10))
            label->setText(label->text() + EConfigProvider::textFor(owner, "Release"));
        label->setContentsMargins(10, 10, 10, 10);
        label->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        label->setColor(context.value("isSelected").toBool() ? ETheme::instance()->primary()
                                                             : ETheme::instance()->text());
        return label;
    });
preview->addWidget(calendar);
)CPP")
                          .replace("const bool chinese = true", chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = deferredPreview(parent, 480, [](EContainer *content)
            {
                auto *calendar = new ECalendar(content);
                calendar->setFixedHeight(480);
                calendar->setMaximumWidth(440);
                calendar->setMinimumDate(QDate(2026, 1, 1));
                calendar->setMaximumDate(QDate(2026, 12, 31));
                calendar->setValue("2026-10-10");
                content->addWidget(calendar);
            });
            cases.append(
                {tr("DateRangesAndCustomDateCells"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *calendar = new ECalendar(preview);
calendar->setFixedHeight(480);
calendar->setMaximumWidth(440);
calendar->setMinimumDate(QDate(2026, 1, 1));
calendar->setMaximumDate(QDate(2026, 12, 31));
calendar->setValue("2026-10-10");
preview->addWidget(calendar);
)CPP"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 480, [](EContainer *content)
            {
                auto *calendar = new ECalendar(content);
                calendar->setFixedHeight(480);
                calendar->setMaximumWidth(640);
                calendar->setRange({QDate(2026, 10, 1), QDate(2026, 10, 31)});
                content->addWidget(calendar);
            });
            cases.append(
                {tr("CalendarRange"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *calendar = new ECalendar(preview);
calendar->setFixedHeight(480);
calendar->setMaximumWidth(640);
calendar->setRange({QDate(2026, 10, 1), QDate(2026, 10, 31)});
preview->addWidget(calendar);
)CPP"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 480, [](EContainer *content)
            {
                auto *calendar = new ECalendar(content);
                calendar->setFixedHeight(480);
                calendar->setMaximumWidth(640);
                calendar->setControllerType("select");
                content->addWidget(calendar);
            });
            cases.append(
                {tr("SelectController"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *calendar = new ECalendar(preview);
calendar->setFixedHeight(480);
calendar->setMaximumWidth(640);
calendar->setControllerType("select");
preview->addWidget(calendar);
)CPP"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 480, [](EContainer *content)
            {
                auto *calendar = new ECalendar(content);
                calendar->setFixedHeight(480);
                calendar->setMaximumWidth(640);
                calendar->setDateCellFactory([](const QVariantMap &context, QWidget *owner)
                {
                    auto *label = new EText(QString::number(context.value("date").toDate().day()), owner);
                    label->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
                    label->setColor(context.value("isSelected").toBool() ? QColor("#67c23a") : ETheme::instance()->text());
                    return label;
                });
                content->addWidget(calendar);
            });
            cases.append(
                {tr("CalendarCellContent"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *calendar = new ECalendar(preview);
calendar->setFixedHeight(480);
calendar->setMaximumWidth(640);
calendar->setDateCellFactory([](const QVariantMap &context, QWidget *owner)
{
    auto *label = new EText(QString::number(context.value("date").toDate().day()), owner);
    label->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    label->setColor(context.value("isSelected").toBool() ? QColor("#67c23a") : ETheme::instance()->text());
    return label;
});
preview->addWidget(calendar);
)CPP"),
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
            progress->setFixedHeight(20);
            progress->setMaximumWidth(500);
            progress->setPercentage(68);
            progress->setTextVisible(true);
            progress->setStriped(true);
            progress->setStripedFlow(true);
            progress->setColorStops({QVariantMap{{"color", "#E6A23C"}, {"percentage", 30}},
                                     QVariantMap{{"color", "#409EFF"}, {"percentage", 70}},
                                     QVariantMap{{"color", "#67C23A"}, {"percentage", 100}}});
            preview->addWidget(progress);
            auto *indeterminate = new EProgress(preview);
            indeterminate->setFixedHeight(10);
            indeterminate->setMaximumWidth(500);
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
progress->setFixedHeight(20);
progress->setMaximumWidth(500);
progress->setPercentage(68);
progress->setTextVisible(true);
progress->setStriped(true);
progress->setStripedFlow(true);
progress->setColorStops({QVariantMap{{"color", "#E6A23C"}, {"percentage", 30}},
                       QVariantMap{{"color", "#409EFF"}, {"percentage", 70}},
                       QVariantMap{{"color", "#67C23A"}, {"percentage", 100}}});
preview->addWidget(progress);
auto *indeterminate = new EProgress(preview);
indeterminate->setFixedHeight(10);
indeterminate->setMaximumWidth(500);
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
progress->setFixedHeight(20);
progress->setMaximumWidth(500);
progress->setPercentage(68);
progress->setTextVisible(true);
progress->setStriped(true);
progress->setStripedFlow(true);
progress->setColorStops({QVariantMap{{"color", "#E6A23C"}, {"percentage", 30}},
                       QVariantMap{{"color", "#409EFF"}, {"percentage", 70}},
                       QVariantMap{{"color", "#67C23A"}, {"percentage", 100}}});
preview->addWidget(progress);
auto *indeterminate = new EProgress(preview);
indeterminate->setFixedHeight(10);
indeterminate->setMaximumWidth(500);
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
                progress->setMaximumWidth(560);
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
    progress->setMaximumWidth(560);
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
    progress->setMaximumWidth(560);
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
        const auto add = [&](const char *key, const QString &options)
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *meter = new EMeterGroup(preview);
            meter->setFixedWidth(360);
            const auto segment = [preview](const char *label, int value, const char *color)
            {
                return QVariantMap{{"label", EConfigProvider::textFor(preview, label)},
                                   {"value", value},
                                   {"color", QString::fromLatin1(color)}};
            };
            meter->setValues({segment("DemoUsed", 40, "#409eff"),
                              segment("DemoCache", 25, "#67c23a"),
                              segment("DemoFree", 35, "#909399")});
            preview->addWidget(meter);
            const auto code = QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
auto *meter = new EMeterGroup(parent);
meter->setFixedWidth(360);
meter->setValues({QVariantMap{{"label", "%1"}, {"value", 40}, {"color", "#409eff"}},
                  QVariantMap{{"label", "%2"}, {"value", 25}, {"color", "#67c23a"}},
                  QVariantMap{{"label", "%3"}, {"value", 35}, {"color", "#909399"}}});
%4)CPP")
                                  .arg(EConfigProvider::textFor(preview, "DemoUsed"),
                                       EConfigProvider::textFor(preview, "DemoCache"),
                                       EConfigProvider::textFor(preview, "DemoFree"),
                                       options);
            cases.append({tr(key), code, preview});
            return meter;
        };
        add("PrimeMeterGroupCase1", {});
        add("PrimeMeterGroupCase2", "meter->setLabelsOnTop(true);")->setLabelsOnTop(true);
        auto *vertical = add("PrimeMeterGroupCase3", "meter->setVertical(true);\nmeter->setFixedHeight(180);");
        vertical->setVertical(true);
        vertical->setFixedHeight(180);
        add("PrimeMeterGroupCase4", "meter->setMaximum(200);")->setMaximum(200);
        add("PrimeMeterGroupCase5", "meter->setBarSize(24);")->setBarSize(24);
        auto *ring = add("PrimeMeterGroupCase6",
                         "meter->setCircular(true);\nmeter->setBarSize(16);\nmeter->setDiameter(180);");
        ring->setCircular(true);
        ring->setBarSize(16);
        ring->setDiameter(180);
        auto *total = add("PrimeMeterGroupCase7",
                          "meter->setCircular(true);\nmeter->setMaximum(160);\n"
                          "meter->setDiameter(140);\nmeter->setLabelsOnTop(true);");
        total->setCircular(true);
        total->setMaximum(160);
        total->setDiameter(140);
        total->setLabelsOnTop(true);
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *meter = new EMeterGroup(preview);
            meter->setFixedWidth(360);
            meter->setBarSize(10);
            meter->setValues({QVariantMap{{"label", "Completed"}, {"value", 75}, {"color", "#67c23a"}},
                              QVariantMap{{"label", "Failed"}, {"value", 15}, {"color", "#f56c6c"}},
                              QVariantMap{{"label", "Pending"}, {"value", 3}, {"color", "#e6a23c"}},
                              QVariantMap{{"label", "Running"}, {"value", 3}, {"color", "#409eff"}},
                              QVariantMap{{"label", "Other"}, {"value", 4}, {"color", "#909399"}}});
            preview->addWidget(meter);
            cases.append(
                {tr("PrimeMeterGroupCase8"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *meter = new EMeterGroup(preview);
meter->setFixedWidth(360);
meter->setBarSize(10);
meter->setValues({QVariantMap{{"label", "Completed"}, {"value", 75}, {"color", "#67c23a"}},
                  QVariantMap{{"label", "Failed"}, {"value", 15}, {"color", "#f56c6c"}},
                  QVariantMap{{"label", "Pending"}, {"value", 3}, {"color", "#e6a23c"}},
                  QVariantMap{{"label", "Running"}, {"value", 3}, {"color", "#409eff"}},
                  QVariantMap{{"label", "Other"}, {"value", 4}, {"color", "#909399"}}});
preview->addWidget(meter);
)CPP"),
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
            auto *content = new QWidget(fallback);
            auto *layout  = new QVBoxLayout(content);
            layout->setContentsMargins(0, 0, 0, 0);
            auto *text = new EText(tr("Design"), content);
            text->setColor(Qt::white);
            layout->addWidget(text, 0, Qt::AlignCenter);
            fallback->setFallbackWidget(content);
            row->addWidget(fallback);
            cases.append({tr("BasicUsage"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QVBoxLayout>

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
auto *content = new QWidget(fallback);
auto *layout  = new QVBoxLayout(content);
layout->setContentsMargins(0, 0, 0, 0);
auto *text = new EText(QStringLiteral("设计"), content);
text->setColor(Qt::white);
layout->addWidget(text, 0, Qt::AlignCenter);
fallback->setFallbackWidget(content);
row->addWidget(fallback);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QVBoxLayout>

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
auto *content = new QWidget(fallback);
auto *layout  = new QVBoxLayout(content);
layout->setContentsMargins(0, 0, 0, 0);
auto *text = new EText(QStringLiteral("Design"), content);
text->setColor(Qt::white);
layout->addWidget(text, 0, Qt::AlignCenter);
fallback->setFallbackWidget(content);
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
                    text->setContentsMargins(0, 0, 0, text->sizeHint().height() % 2);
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
                            "text->setContentsMargins(0, 0, 0, text->sizeHint().height() % 2);\n"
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
            preview->contentLayout()->setAlignment(badge, Qt::AlignLeft);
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
preview->addWidget(badge);
preview->contentLayout()->setAlignment(badge, Qt::AlignLeft);)CPP")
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
preview->addWidget(badge);
preview->contentLayout()->setAlignment(badge, Qt::AlignLeft);)CPP"),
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
            preview->setSpacing(12);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *vertical = new ECheckBox(text("VerticalLabels"), preview);
            preview->addWidget(vertical);
            struct ResponsiveDetails : EDescriptions
            {
                using EDescriptions::EDescriptions;

                void resizeEvent(QResizeEvent *event) override
                {
                    const int count = width() < 560 ? 2 : 3;
                    if (columns() != count)
                        setColumns(count);
                    EDescriptions::resizeEvent(event);
                }
            };
            auto *details = new ResponsiveDetails(preview);
            details->setExtra(text("Verified"));
            details->setTitle(text("ProjectDetails2"));
            details->setModel({QVariantMap{{"label", text("Name2")}, {"value", text("EUIComponentLibrary")}, {"span", 2}},
                               QVariantMap{{"label", text("Version")}, {"value", "3.0"}},
                               QVariantMap{{"label", text("Maintainer")}, {"value", text("ProductTeam")}, {"rowspan", 2}},
                               QVariantMap{{"label", text("Platform")}, {"value", "Desktop"}, {"span", 2}},
                               QVariantMap{{"label", text("ApiDescription")}, {"value", text("ThemesKeyboardAndCustomContent")}, {"span", 2}}});
            preview->addWidget(details);
            QObject::connect(vertical, &ECheckBox::toggled, details, [details](bool checked) { details->setDirection(checked ? "vertical" : "horizontal"); });
            cases.append(
                {tr("ColumnAndRowSpansVerticalLabelsAndExtra"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *vertical = new ECheckBox(text("VerticalLabels"), preview);
preview->addWidget(vertical);
struct ResponsiveDetails : EDescriptions
{
    using EDescriptions::EDescriptions;

    void resizeEvent(QResizeEvent *event) override
    {
        const int count = width() < 560 ? 2 : 3;
        if (columns() != count)
            setColumns(count);
        EDescriptions::resizeEvent(event);
    }
};
auto *details = new ResponsiveDetails(preview);
details->setExtra(text("Verified"));
details->setTitle(text("ProjectDetails2"));
details->setModel({QVariantMap{{"label", text("Name2")}, {"value", text("EUIComponentLibrary")}, {"span", 2}},
                   QVariantMap{{"label", text("Version")}, {"value", "3.0"}},
                   QVariantMap{{"label", text("Maintainer")}, {"value", text("ProductTeam")}, {"rowspan", 2}},
                   QVariantMap{{"label", text("Platform")}, {"value", "Desktop"}, {"span", 2}},
                   QVariantMap{{"label", text("ApiDescription")}, {"value", text("ThemesKeyboardAndCustomContent")}, {"span", 2}}});
preview->addWidget(details);
QObject::connect(vertical, &ECheckBox::toggled, details, [details](bool checked) { details->setDirection(checked ? "vertical" : "horizontal"); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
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
            content->setContentsMargins(0, 0, 0, content->sizeHint().height() % 2);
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
content->setContentsMargins(0, 0, 0, content->sizeHint().height() % 2);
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
content->setContentsMargins(0, 0, 0, content->sizeHint().height() % 2);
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
            state->setFixedHeight(220);
            state->setMaximumWidth(480);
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
state->setFixedHeight(220);
state->setMaximumWidth(480);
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
state->setFixedHeight(220);
state->setMaximumWidth(480);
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
            state->setFixedHeight(220);
            state->setMaximumWidth(480);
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
state->setFixedHeight(220);
state->setMaximumWidth(480);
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
state->setFixedHeight(220);
state->setMaximumWidth(480);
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
            state->setFixedHeight(220);
            state->setMaximumWidth(480);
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
state->setFixedHeight(220);
state->setMaximumWidth(480);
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
state->setFixedHeight(220);
state->setMaximumWidth(480);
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
            state->setFixedHeight(220);
            state->setMaximumWidth(480);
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
state->setFixedHeight(220);
state->setMaximumWidth(480);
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
state->setFixedHeight(220);
state->setMaximumWidth(480);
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
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *order = new EOrderList(preview);
            order->setFixedHeight(220);
            order->setMaximumWidth(460);
            order->setModel({text("Design"), text("DemoDevelop"), text("Review"), text("DemoRelease")});
            order->setValues({text("DemoDevelop")});
            preview->addWidget(order);
            cases.append(
                {tr("PrimeOrderListCase1"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *order = new EOrderList(preview);
order->setFixedHeight(220);
order->setMaximumWidth(460);
order->setModel({text("Design"), text("DemoDevelop"), text("Review"), text("DemoRelease")});
order->setValues({text("DemoDevelop")});
preview->addWidget(order);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *order = new EOrderList(preview);
            order->setFixedHeight(220);
            order->setMaximumWidth(460);
            order->setModel({text("Design"), text("DemoDevelop"), text("Review"), text("DemoRelease")});
            order->setValues({text("DemoDevelop"), text("Review")});
            preview->addWidget(order);
            cases.append(
                {tr("PrimeOrderListCase2"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *order = new EOrderList(preview);
order->setFixedHeight(220);
order->setMaximumWidth(460);
order->setModel({text("Design"), text("DemoDevelop"), text("Review"), text("DemoRelease")});
order->setValues({text("DemoDevelop"), text("Review")});
preview->addWidget(order);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *order = new EOrderList(preview);
            order->setFixedHeight(220);
            order->setMaximumWidth(460);
            order->setModel({text("Design"), text("DemoDevelop"), text("Review"), text("DemoRelease")});
            order->setFilterable(true);
            preview->addWidget(order);
            cases.append(
                {tr("PrimeOrderListCase3"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *order = new EOrderList(preview);
order->setFixedHeight(220);
order->setMaximumWidth(460);
order->setModel({text("Design"), text("DemoDevelop"), text("Review"), text("DemoRelease")});
order->setFilterable(true);
preview->addWidget(order);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *order = new EOrderList(preview);
            order->setFixedHeight(220);
            order->setMaximumWidth(460);
            order->setModel({text("Design"), text("DemoDevelop"), text("Review"), text("DemoRelease")});
            order->setValues({text("Design"), text("DemoRelease")});
            preview->addWidget(order);
            cases.append(
                {tr("PrimeOrderListCase4"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *order = new EOrderList(preview);
order->setFixedHeight(220);
order->setMaximumWidth(460);
order->setModel({text("Design"), text("DemoDevelop"), text("Review"), text("DemoRelease")});
order->setValues({text("Design"), text("DemoRelease")});
preview->addWidget(order);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *order = new EOrderList(preview);
            order->setFixedHeight(220);
            order->setMaximumWidth(460);
            order->setModel({text("Design"), text("DemoDevelop"), text("Review"), text("DemoRelease")});
            order->setValues({text("Design")});
            order->setEnabled(false);
            preview->addWidget(order);
            cases.append(
                {tr("PrimeOrderListCase5"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *order = new EOrderList(preview);
order->setFixedHeight(220);
order->setMaximumWidth(460);
order->setModel({text("Design"), text("DemoDevelop"), text("Review"), text("DemoRelease")});
order->setValues({text("Design")});
order->setEnabled(false);
preview->addWidget(order);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "ETerminal")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *terminal = new ETerminal(preview);
            terminal->setFixedHeight(240);
            terminal->setMaximumWidth(600);
            terminal->setWelcome(text("DemoTerminalWelcome"));
            preview->addWidget(terminal);
            cases.append(
                {tr("PrimeTerminalCase1"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *terminal = new ETerminal(preview);
terminal->setFixedHeight(240);
terminal->setMaximumWidth(600);
terminal->setWelcome(text("DemoTerminalWelcome"));
preview->addWidget(terminal);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *terminal = new ETerminal(preview);
            terminal->setFixedHeight(240);
            terminal->setMaximumWidth(600);
            preview->addWidget(terminal);
            terminal->setWelcome("Try status");
            terminal->setCommandHandler(
                [](const QString &command) -> QVariant
                { return command == "status" ? QString("Ready") : QString("Unknown: ") + command; });
            cases.append(
                {tr("PrimeTerminalCase2"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *terminal = new ETerminal(preview);
terminal->setFixedHeight(240);
terminal->setMaximumWidth(600);
preview->addWidget(terminal);
terminal->setWelcome("Try status");
terminal->setCommandHandler(
    [](const QString &command) -> QVariant
    { return command == "status" ? QString("Ready") : QString("Unknown: ") + command; });
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *terminal = new ETerminal(preview);
            terminal->setFixedHeight(240);
            terminal->setMaximumWidth(600);
            preview->addWidget(terminal);
            terminal->setWelcome("Try any command");
            terminal->setAsyncCommandHandler(
                [terminal](const QString &command, std::function<void(const QString &, bool)> finish)
                { QTimer::singleShot(500, terminal, [finish, command] { finish("Done: " + command, false); }); });
            cases.append(
                {tr("PrimeTerminalCase3"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *terminal = new ETerminal(preview);
terminal->setFixedHeight(240);
terminal->setMaximumWidth(600);
preview->addWidget(terminal);
terminal->setWelcome("Try any command");
terminal->setAsyncCommandHandler(
    [terminal](const QString &command, std::function<void(const QString &, bool)> finish)
    { QTimer::singleShot(500, terminal, [finish, command] { finish("Done: " + command, false); }); });
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *terminal = new ETerminal(preview);
            terminal->setFixedHeight(240);
            terminal->setMaximumWidth(600);
            preview->addWidget(terminal);
            terminal->setAsyncCommandHandler(
                [terminal](const QString &command, std::function<void(const QString &, bool)> finish)
                { QTimer::singleShot(500, terminal, [finish, command] { finish("Failed: " + command, true); }); });
            cases.append(
                {tr("PrimeTerminalCase4"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *terminal = new ETerminal(preview);
terminal->setFixedHeight(240);
terminal->setMaximumWidth(600);
preview->addWidget(terminal);
terminal->setAsyncCommandHandler(
    [terminal](const QString &command, std::function<void(const QString &, bool)> finish)
    { QTimer::singleShot(500, terminal, [finish, command] { finish("Failed: " + command, true); }); });
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *terminal = new ETerminal(preview);
            terminal->setFixedHeight(240);
            terminal->setMaximumWidth(600);
            preview->addWidget(terminal);
            terminal->setPrompt("eui >");
            terminal->setHistoryLimit(20);
            cases.append(
                {tr("PrimeTerminalCase5"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *terminal = new ETerminal(preview);
terminal->setFixedHeight(240);
terminal->setMaximumWidth(600);
preview->addWidget(terminal);
terminal->setPrompt("eui >");
terminal->setHistoryLimit(20);
)CPP"),
                 preview});
        }
        return cases;
    }
    if (name == "EDeferred")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *scroll = new QScrollArea(preview);
            scroll->setObjectName("deferredViewport");
            scroll->setFixedSize(340, 180);
            scroll->setFrameShape(QFrame::NoFrame);
            scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll->viewport()->setAutoFillBackground(false);
            QScroller::grabGesture(scroll->viewport(), QScroller::LeftMouseButtonGesture);
            auto *body = new QWidget;
            body->setFixedSize(340, 500);
            auto *surface = new ERectangle(body);
            surface->setFixedSize(320, 100);
            surface->setRadius(0);
            surface->setBorderWidth(0);
            const auto refresh = [surface] { surface->setColor(EControlStyle::tokens().surfaceHover); };
            QObject::connect(ETheme::instance(), &ETheme::changed, surface, refresh);
            refresh();
            auto *hint = new EText(text("DemoScrollDown"), surface);
            hint->adjustSize();
            hint->move((surface->width() - hint->width()) / 2, (surface->height() - hint->height()) / 2);
            auto *deferred = new EDeferred(body);
            deferred->setGeometry(0, 240, 300, 100);
            deferred->setPlaceholderHeight(100);
            deferred->setFactory([text]
            {
                auto *label = new EText(text("DemoLoadedInViewport"));
                label->setMargin(20);
                return label;
            });
            scroll->setWidget(body);
            body->setAutoFillBackground(false);
            preview->addWidget(scroll);
            cases.append(
                {tr("PrimeDeferredCase1"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScroller>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *scroll = new QScrollArea(preview);
scroll->setObjectName("deferredViewport");
scroll->setFixedSize(340, 180);
scroll->setFrameShape(QFrame::NoFrame);
scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
scroll->viewport()->setAutoFillBackground(false);
QScroller::grabGesture(scroll->viewport(), QScroller::LeftMouseButtonGesture);
auto *body = new QWidget;
body->setFixedSize(340, 500);
auto *surface = new ERectangle(body);
surface->setFixedSize(320, 100);
surface->setRadius(0);
surface->setBorderWidth(0);
const auto refresh = [surface] { surface->setColor(EControlStyle::tokens().surfaceHover); };
QObject::connect(ETheme::instance(), &ETheme::changed, surface, refresh);
refresh();
auto *hint = new EText(text("DemoScrollDown"), surface);
hint->adjustSize();
hint->move((surface->width() - hint->width()) / 2, (surface->height() - hint->height()) / 2);
auto *deferred = new EDeferred(body);
deferred->setGeometry(0, 240, 300, 100);
deferred->setPlaceholderHeight(100);
deferred->setFactory([text]
{
    auto *label = new EText(text("DemoLoadedInViewport"));
    label->setMargin(20);
    return label;
});
scroll->setWidget(body);
body->setAutoFillBackground(false);
preview->addWidget(scroll);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *scroll = new QScrollArea(preview);
            scroll->setObjectName("deferredViewport");
            scroll->setFixedSize(340, 180);
            scroll->setFrameShape(QFrame::NoFrame);
            scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll->viewport()->setAutoFillBackground(false);
            QScroller::grabGesture(scroll->viewport(), QScroller::LeftMouseButtonGesture);
            auto *body = new QWidget;
            body->setFixedSize(340, 500);
            auto *surface = new ERectangle(body);
            surface->setFixedSize(320, 100);
            surface->setRadius(0);
            surface->setBorderWidth(0);
            const auto refresh = [surface] { surface->setColor(EControlStyle::tokens().surfaceHover); };
            QObject::connect(ETheme::instance(), &ETheme::changed, surface, refresh);
            refresh();
            auto *hint = new EText(text("DemoScrollDown"), surface);
            hint->adjustSize();
            hint->move((surface->width() - hint->width()) / 2, (surface->height() - hint->height()) / 2);
            auto *deferred = new EDeferred(body);
            deferred->setGeometry(0, 240, 300, 100);
            deferred->setPlaceholderHeight(100);
            deferred->setOnce(false);
            deferred->setFactory([text]
            {
                auto *label = new EText(text("DemoLoadedInViewport"));
                label->setMargin(20);
                return label;
            });
            scroll->setWidget(body);
            body->setAutoFillBackground(false);
            preview->addWidget(scroll);
            cases.append(
                {tr("PrimeDeferredCase2"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScroller>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *scroll = new QScrollArea(preview);
scroll->setObjectName("deferredViewport");
scroll->setFixedSize(340, 180);
scroll->setFrameShape(QFrame::NoFrame);
scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
scroll->viewport()->setAutoFillBackground(false);
QScroller::grabGesture(scroll->viewport(), QScroller::LeftMouseButtonGesture);
auto *body = new QWidget;
body->setFixedSize(340, 500);
auto *surface = new ERectangle(body);
surface->setFixedSize(320, 100);
surface->setRadius(0);
surface->setBorderWidth(0);
const auto refresh = [surface] { surface->setColor(EControlStyle::tokens().surfaceHover); };
QObject::connect(ETheme::instance(), &ETheme::changed, surface, refresh);
refresh();
auto *hint = new EText(text("DemoScrollDown"), surface);
hint->adjustSize();
hint->move((surface->width() - hint->width()) / 2, (surface->height() - hint->height()) / 2);
auto *deferred = new EDeferred(body);
deferred->setGeometry(0, 240, 300, 100);
deferred->setPlaceholderHeight(100);
deferred->setOnce(false);
deferred->setFactory([text]
{
    auto *label = new EText(text("DemoLoadedInViewport"));
    label->setMargin(20);
    return label;
});
scroll->setWidget(body);
body->setAutoFillBackground(false);
preview->addWidget(scroll);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *scroll = new QScrollArea(preview);
            scroll->setObjectName("deferredViewport");
            scroll->setFixedSize(340, 180);
            scroll->setFrameShape(QFrame::NoFrame);
            scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll->viewport()->setAutoFillBackground(false);
            QScroller::grabGesture(scroll->viewport(), QScroller::LeftMouseButtonGesture);
            auto *body = new QWidget;
            body->setFixedSize(340, 500);
            auto *surface = new ERectangle(body);
            surface->setFixedSize(320, 100);
            surface->setRadius(0);
            surface->setBorderWidth(0);
            const auto refresh = [surface] { surface->setColor(EControlStyle::tokens().surfaceHover); };
            QObject::connect(ETheme::instance(), &ETheme::changed, surface, refresh);
            refresh();
            auto *hint = new EText(text("DemoScrollDown"), surface);
            hint->adjustSize();
            hint->move((surface->width() - hint->width()) / 2, (surface->height() - hint->height()) / 2);
            auto *deferred = new EDeferred(body);
            deferred->setGeometry(0, 240, 300, 100);
            deferred->setPlaceholderHeight(100);
            deferred->setOnce(true);
            deferred->setFactory([text]
            {
                auto *label = new EText(text("DemoLoadedInViewport"));
                label->setMargin(20);
                return label;
            });
            scroll->setWidget(body);
            body->setAutoFillBackground(false);
            preview->addWidget(scroll);
            cases.append(
                {tr("PrimeDeferredCase3"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScroller>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *scroll = new QScrollArea(preview);
scroll->setObjectName("deferredViewport");
scroll->setFixedSize(340, 180);
scroll->setFrameShape(QFrame::NoFrame);
scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
scroll->viewport()->setAutoFillBackground(false);
QScroller::grabGesture(scroll->viewport(), QScroller::LeftMouseButtonGesture);
auto *body = new QWidget;
body->setFixedSize(340, 500);
auto *surface = new ERectangle(body);
surface->setFixedSize(320, 100);
surface->setRadius(0);
surface->setBorderWidth(0);
const auto refresh = [surface] { surface->setColor(EControlStyle::tokens().surfaceHover); };
QObject::connect(ETheme::instance(), &ETheme::changed, surface, refresh);
refresh();
auto *hint = new EText(text("DemoScrollDown"), surface);
hint->adjustSize();
hint->move((surface->width() - hint->width()) / 2, (surface->height() - hint->height()) / 2);
auto *deferred = new EDeferred(body);
deferred->setGeometry(0, 240, 300, 100);
deferred->setPlaceholderHeight(100);
deferred->setOnce(true);
deferred->setFactory([text]
{
    auto *label = new EText(text("DemoLoadedInViewport"));
    label->setMargin(20);
    return label;
});
scroll->setWidget(body);
body->setAutoFillBackground(false);
preview->addWidget(scroll);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *scroll = new QScrollArea(preview);
            scroll->setObjectName("deferredViewport");
            scroll->setFixedSize(340, 180);
            scroll->setFrameShape(QFrame::NoFrame);
            scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll->viewport()->setAutoFillBackground(false);
            QScroller::grabGesture(scroll->viewport(), QScroller::LeftMouseButtonGesture);
            auto *body = new QWidget;
            body->setFixedSize(340, 500);
            auto *surface = new ERectangle(body);
            surface->setFixedSize(320, 100);
            surface->setRadius(0);
            surface->setBorderWidth(0);
            const auto refresh = [surface] { surface->setColor(EControlStyle::tokens().surfaceHover); };
            QObject::connect(ETheme::instance(), &ETheme::changed, surface, refresh);
            refresh();
            auto *hint = new EText(text("DemoScrollDown"), surface);
            hint->adjustSize();
            hint->move((surface->width() - hint->width()) / 2, (surface->height() - hint->height()) / 2);
            auto *deferred = new EDeferred(body);
            deferred->setGeometry(0, 240, 300, 100);
            deferred->setPlaceholderHeight(100);
            deferred->setViewport(scroll->viewport());
            deferred->setAsynchronous(true);
            deferred->setFactory([text]
            {
                auto *label = new EText(text("DemoLoadedInViewport"));
                label->setMargin(20);
                return label;
            });
            scroll->setWidget(body);
            body->setAutoFillBackground(false);
            preview->addWidget(scroll);
            cases.append(
                {tr("PrimeDeferredCase4"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScroller>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *scroll = new QScrollArea(preview);
scroll->setObjectName("deferredViewport");
scroll->setFixedSize(340, 180);
scroll->setFrameShape(QFrame::NoFrame);
scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
scroll->viewport()->setAutoFillBackground(false);
QScroller::grabGesture(scroll->viewport(), QScroller::LeftMouseButtonGesture);
auto *body = new QWidget;
body->setFixedSize(340, 500);
auto *surface = new ERectangle(body);
surface->setFixedSize(320, 100);
surface->setRadius(0);
surface->setBorderWidth(0);
const auto refresh = [surface] { surface->setColor(EControlStyle::tokens().surfaceHover); };
QObject::connect(ETheme::instance(), &ETheme::changed, surface, refresh);
refresh();
auto *hint = new EText(text("DemoScrollDown"), surface);
hint->adjustSize();
hint->move((surface->width() - hint->width()) / 2, (surface->height() - hint->height()) / 2);
auto *deferred = new EDeferred(body);
deferred->setGeometry(0, 240, 300, 100);
deferred->setPlaceholderHeight(100);
deferred->setViewport(scroll->viewport());
deferred->setAsynchronous(true);
deferred->setFactory([text]
{
    auto *label = new EText(text("DemoLoadedInViewport"));
    label->setMargin(20);
    return label;
});
scroll->setWidget(body);
body->setAutoFillBackground(false);
preview->addWidget(scroll);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *scroll = new QScrollArea(preview);
            scroll->setObjectName("deferredViewport");
            scroll->setFixedSize(340, 180);
            scroll->setFrameShape(QFrame::NoFrame);
            scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scroll->viewport()->setAutoFillBackground(false);
            QScroller::grabGesture(scroll->viewport(), QScroller::LeftMouseButtonGesture);
            auto *body = new QWidget;
            body->setFixedSize(340, 500);
            auto *surface = new ERectangle(body);
            surface->setFixedSize(320, 100);
            surface->setRadius(0);
            surface->setBorderWidth(0);
            const auto refresh = [surface] { surface->setColor(EControlStyle::tokens().surfaceHover); };
            QObject::connect(ETheme::instance(), &ETheme::changed, surface, refresh);
            refresh();
            auto *hint = new EText(text("DemoScrollDown"), surface);
            hint->adjustSize();
            hint->move((surface->width() - hint->width()) / 2, (surface->height() - hint->height()) / 2);
            auto *deferred = new EDeferred(body);
            deferred->setGeometry(0, 240, 300, 100);
            deferred->setPlaceholderHeight(100);
            deferred->setMargin(80);
            deferred->setFactory([text]
            {
                auto *label = new EText(text("DemoLoadedInViewport"));
                label->setMargin(20);
                return label;
            });
            scroll->setWidget(body);
            body->setAutoFillBackground(false);
            preview->addWidget(scroll);
            cases.append(
                {tr("PrimeDeferredCase5"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QScroller>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *scroll = new QScrollArea(preview);
scroll->setObjectName("deferredViewport");
scroll->setFixedSize(340, 180);
scroll->setFrameShape(QFrame::NoFrame);
scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
scroll->viewport()->setAutoFillBackground(false);
QScroller::grabGesture(scroll->viewport(), QScroller::LeftMouseButtonGesture);
auto *body = new QWidget;
body->setFixedSize(340, 500);
auto *surface = new ERectangle(body);
surface->setFixedSize(320, 100);
surface->setRadius(0);
surface->setBorderWidth(0);
const auto refresh = [surface] { surface->setColor(EControlStyle::tokens().surfaceHover); };
QObject::connect(ETheme::instance(), &ETheme::changed, surface, refresh);
refresh();
auto *hint = new EText(text("DemoScrollDown"), surface);
hint->adjustSize();
hint->move((surface->width() - hint->width()) / 2, (surface->height() - hint->height()) / 2);
auto *deferred = new EDeferred(body);
deferred->setGeometry(0, 240, 300, 100);
deferred->setPlaceholderHeight(100);
deferred->setMargin(80);
deferred->setFactory([text]
{
    auto *label = new EText(text("DemoLoadedInViewport"));
    label->setMargin(20);
    return label;
});
scroll->setWidget(body);
body->setAutoFillBackground(false);
preview->addWidget(scroll);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EInfiniteScroll")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *scroll = new EInfiniteScroll(preview);
            scroll->setFixedHeight(200);
            scroll->setMaximumWidth(480);
            scroll->setDelay(200);
            scroll->setDistance(24);
            scroll->setModel({text("Record1"), text("Record2"), text("Record3"), text("Record4")});
            QObject::connect(scroll, &EInfiniteScroll::loadMore, scroll, [scroll, text]
            {
                auto rows = scroll->model();
                for (int index = 0; index < 4; ++index)
                    rows.append(text("Record") + QString::number(rows.size() + 1));
                scroll->setModel(rows);
                scroll->finishLoad(rows.size() >= 20);
            });
            preview->addWidget(scroll);
            cases.append(
                {tr("ThrottledLoadingAndExplicitCompletion"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *scroll = new EInfiniteScroll(preview);
scroll->setFixedHeight(200);
scroll->setMaximumWidth(480);
scroll->setDelay(200);
scroll->setDistance(24);
scroll->setModel({text("Record1"), text("Record2"), text("Record3"), text("Record4")});
QObject::connect(scroll, &EInfiniteScroll::loadMore, scroll, [scroll, text]
{
    auto rows = scroll->model();
    for (int index = 0; index < 4; ++index)
        rows.append(text("Record") + QString::number(rows.size() + 1));
    scroll->setModel(rows);
    scroll->finishLoad(rows.size() >= 20);
});
preview->addWidget(scroll);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *scroll = new EInfiniteScroll(preview);
            scroll->setFixedHeight(260);
            scroll->setModel({1, 2, 3, 4, 5, 6, 7, 8});
            QObject::connect(scroll, &EInfiniteScroll::loadMore, scroll, [scroll]
            {
                QTimer::singleShot(500, scroll, [scroll]
                {
                    auto rows = scroll->model();
                    for (int index = 0; index < 8; ++index)
                        rows.append(rows.size() + 1);
                    scroll->setModel(rows);
                    scroll->finishLoad(rows.size() >= 40);
                });
            });
            preview->addWidget(scroll);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>

using namespace EUI;

auto *preview = new EContainer(parent);
auto *scroll = new EInfiniteScroll(preview);
scroll->setFixedHeight(260);
scroll->setModel({1, 2, 3, 4, 5, 6, 7, 8});
QObject::connect(scroll, &EInfiniteScroll::loadMore, scroll, [scroll]
{
    QTimer::singleShot(500, scroll, [scroll]
    {
        auto rows = scroll->model();
        for (int index = 0; index < 8; ++index)
            rows.append(rows.size() + 1);
        scroll->setModel(rows);
        scroll->finishLoad(rows.size() >= 40);
    });
});
preview->addWidget(scroll);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *scroll = new EInfiniteScroll(preview);
            scroll->setFixedHeight(200);
            scroll->setMaximumWidth(480);
            QVariantList rows;
            for (int index = 1; index <= 6; ++index)
                rows.append(text("ProjectNumber").arg(index));
            scroll->setModel(rows);
            scroll->setDistance(32);
            scroll->setImmediate(false);
            QObject::connect(scroll, &EInfiniteScroll::loadMore, scroll, [scroll, text]
            {
                scroll->appendItems({text("NewProject2") + QString::number(scroll->model().size() + 1)});
                scroll->finishLoad(scroll->model().size() >= 12);
            });
            preview->addWidget(scroll);
            cases.append(
                {tr("LoadOnScroll"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *scroll = new EInfiniteScroll(preview);
scroll->setFixedHeight(200);
scroll->setMaximumWidth(480);
QVariantList rows;
for (int index = 1; index <= 6; ++index)
    rows.append(text("ProjectNumber").arg(index));
scroll->setModel(rows);
scroll->setDistance(32);
scroll->setImmediate(false);
QObject::connect(scroll, &EInfiniteScroll::loadMore, scroll, [scroll, text]
{
    scroll->appendItems({text("NewProject2") + QString::number(scroll->model().size() + 1)});
    scroll->finishLoad(scroll->model().size() >= 12);
});
preview->addWidget(scroll);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *scroll = new EInfiniteScroll(preview);
            scroll->setFixedHeight(200);
            scroll->setMaximumWidth(480);
            QVariantList rows;
            for (int index = 1; index <= 3; ++index)
                rows.append(text("ProjectNumber").arg(index));
            scroll->setModel(rows);
            scroll->setFinished(true);
            preview->addWidget(scroll);
            cases.append(
                {tr("FinishedList"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *scroll = new EInfiniteScroll(preview);
scroll->setFixedHeight(200);
scroll->setMaximumWidth(480);
QVariantList rows;
for (int index = 1; index <= 3; ++index)
    rows.append(text("ProjectNumber").arg(index));
scroll->setModel(rows);
scroll->setFinished(true);
preview->addWidget(scroll);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *scroll = new EInfiniteScroll(preview);
            scroll->setFixedHeight(180);
            scroll->setMaximumWidth(480);
            QVariantList rows;
            for (int index = 1; index <= 4; ++index)
                rows.append(text("ProjectNumber").arg(index));
            scroll->setModel(rows);
            scroll->setDelay(500);
            scroll->setDistance(64);
            scroll->setLoading(true);
            preview->addWidget(scroll);
            cases.append(
                {tr("LoadingList"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *scroll = new EInfiniteScroll(preview);
scroll->setFixedHeight(180);
scroll->setMaximumWidth(480);
QVariantList rows;
for (int index = 1; index <= 4; ++index)
    rows.append(text("ProjectNumber").arg(index));
scroll->setModel(rows);
scroll->setDelay(500);
scroll->setDistance(64);
scroll->setLoading(true);
preview->addWidget(scroll);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EChart")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            auto *chartType = new ESegmented(preview);
            chartType->setOptions(chinese ? QStringList{QStringLiteral("折线"), QStringLiteral("柱形"), QStringLiteral("面积")}
                                          : QStringList{"Line", "Bar", "Area"});
            preview->addWidget(chartType);
            auto *chart = new EChart(preview);
            chart->setFixedHeight(260);
            chart->setModel({12, 28, 18, 42, 32, 54, 38});
            preview->addWidget(chart);
            QObject::connect(chartType, &ESegmented::changed, chart, [chartType, chart] { chart->setType(chartType->currentIndex()); });
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
auto *chartType = new ESegmented(preview);
chartType->setOptions(chinese ? QStringList{QStringLiteral("折线"), QStringLiteral("柱形"), QStringLiteral("面积")}
                              : QStringList{"Line", "Bar", "Area"});
preview->addWidget(chartType);
auto *chart = new EChart(preview);
chart->setFixedHeight(260);
chart->setModel({12, 28, 18, 42, 32, 54, 38});
preview->addWidget(chart);
QObject::connect(chartType, &ESegmented::changed, chart, [chartType, chart] { chart->setType(chartType->currentIndex()); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
            preview->setSpacing(16);
            auto *chart = new EChart(preview);
            chart->setFixedHeight(220);
            chart->setMaximumWidth(640);
            chart->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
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
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *chart = new EChart(preview);
chart->setFixedHeight(220);
chart->setMaximumWidth(640);
chart->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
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
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EQRCode")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            auto *input = new EInput(preview);
            input->setMaximumWidth(420);
            input->setText("https://example.com");
            preview->addWidget(input);
            auto *qr = new EQRCode(preview);
            qr->setFixedSize(180, 180);
            qr->setText(input->text());
            preview->addWidget(qr);
            QObject::connect(input, &EInput::textChanged, qr, &EQRCode::setText);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
auto *input = new EInput(preview);
input->setMaximumWidth(420);
input->setText("https://example.com");
preview->addWidget(input);
auto *qr = new EQRCode(preview);
qr->setFixedSize(180, 180);
qr->setText(input->text());
preview->addWidget(qr);
QObject::connect(input, &EInput::textChanged, qr, &EQRCode::setText);
)CPP"),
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
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *qr = new EQRCode(preview);
            qr->setFixedSize(180, 180);
            qr->setQuietZone(6);
            qr->setColor(QColor("#173958"));
            qr->setBackgroundColor(QColor("#e7f0ff"));
            qr->setText(text("EuiDesignSystem"));
            preview->addWidget(qr);
            cases.append(
                {tr("QRColorsAndQuietZone"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *qr = new EQRCode(preview);
qr->setFixedSize(180, 180);
qr->setQuietZone(6);
qr->setColor(QColor("#173958"));
qr->setBackgroundColor(QColor("#e7f0ff"));
qr->setText(text("EuiDesignSystem"));
preview->addWidget(qr);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *row = new ESpace(preview);
            row->setSize(16);
            for (int correction = 0; correction < 4; ++correction)
            {
                auto *qr = new EQRCode(row);
                qr->setFixedSize(140, 140);
                qr->setErrorCorrection(correction);
                qr->setText("EUI / Qt Quick");
                row->addWidget(qr);
            }
            preview->addWidget(row);
            cases.append(
                {tr("ErrorCorrection"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *row = new ESpace(preview);
row->setSize(16);
for (int correction = 0; correction < 4; ++correction)
{
    auto *qr = new EQRCode(row);
    qr->setFixedSize(140, 140);
    qr->setErrorCorrection(correction);
    qr->setText("EUI / Qt Quick");
    row->addWidget(qr);
}
preview->addWidget(row);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *input = new EInput(preview);
            input->setMaximumWidth(480);
            input->setText("EUI");
            preview->addWidget(input);
            auto *qr = new EQRCode(preview);
            qr->setFixedSize(180, 180);
            qr->setText(input->text());
            preview->addWidget(qr);
            QObject::connect(input, &EInput::textChanged, qr, [qr](const QString &text) { qr->setText(text); });
            cases.append(
                {tr("LiveQRContent"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *input = new EInput(preview);
input->setMaximumWidth(480);
input->setText("EUI");
preview->addWidget(input);
auto *qr = new EQRCode(preview);
qr->setFixedSize(180, 180);
qr->setText(input->text());
preview->addWidget(qr);
QObject::connect(input, &EInput::textChanged, qr, [qr](const QString &text) { qr->setText(text); });
)CPP"),
                 preview});
        }
        return cases;
    }
    if (name == "ECodeView")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setMinimumHeight(240);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *code = new ECodeView(preview);
            code->setFixedHeight(160);
            code->setMaximumWidth(420);
            code->setCode("import EUI 1.0\n\nEButton {\n    text: \"Hello\"\n}\n");
            preview->addWidget(code);
            cases.append(
                {tr("CodeViewBasicExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->setMinimumHeight(240);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *code = new ECodeView(preview);
code->setFixedHeight(160);
code->setMaximumWidth(420);
code->setCode("import EUI 1.0\n\nEButton {\n    text: \"Hello\"\n}\n");
preview->addWidget(code);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setMinimumHeight(240);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *code = new ECodeView(preview);
            code->setFixedHeight(160);
            code->setMaximumWidth(420);
            code->setShowLineNumbers(false);
            code->setCode("EInput {\n    clearable: true\n}\n");
            preview->addWidget(code);
            cases.append(
                {tr("CodeViewNumbersExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->setMinimumHeight(240);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *code = new ECodeView(preview);
code->setFixedHeight(160);
code->setMaximumWidth(420);
code->setShowLineNumbers(false);
code->setCode("EInput {\n    clearable: true\n}\n");
preview->addWidget(code);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setMinimumHeight(240);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *code = new ECodeView(preview);
            code->setFixedHeight(160);
            code->setMaximumWidth(420);
            code->setShowCopy(false);
            code->setCode("EFilePicker {\n    mode: \"save\"\n}\n");
            preview->addWidget(code);
            cases.append(
                {tr("CodeViewCopyExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->setMinimumHeight(240);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *code = new ECodeView(preview);
code->setFixedHeight(160);
code->setMaximumWidth(420);
code->setShowCopy(false);
code->setCode("EFilePicker {\n    mode: \"save\"\n}\n");
preview->addWidget(code);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setMinimumHeight(240);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *code = new ECodeView(preview);
            code->setFixedHeight(160);
            code->setMaximumWidth(420);
            code->setLanguage("javascript");
            code->setCode("function sum(a, b) {\n    return a + b\n}\n");
            preview->addWidget(code);
            cases.append(
                {tr("CodeViewJsExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->setMinimumHeight(240);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *code = new ECodeView(preview);
code->setFixedHeight(160);
code->setMaximumWidth(420);
code->setLanguage("javascript");
code->setCode("function sum(a, b) {\n    return a + b\n}\n");
preview->addWidget(code);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            preview->setMinimumHeight(240);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *code = new ECodeView(preview);
            code->setFixedHeight(160);
            code->setMaximumWidth(420);
            code->setLanguage("text");
            code->setCode(text("DesktopPlainCodeSample"));
            preview->addWidget(code);
            cases.append(
                {tr("CodeViewPlainExample"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
preview->setMinimumHeight(240);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *code = new ECodeView(preview);
code->setFixedHeight(160);
code->setMaximumWidth(420);
code->setLanguage("text");
code->setCode(text("DesktopPlainCodeSample"));
preview->addWidget(code);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "ETaskBoard")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *board = new ETaskBoard(preview);
            board->setFixedHeight(310);
            board->setMaximumWidth(860);
            board->setTasks({QVariantMap{{"key", 1}, {"title", text("TaskDesignComponents")}, {"status", "todo"}},
                             QVariantMap{{"key", 2}, {"title", text("TaskImplementInteractions")}, {"status", "doing"}},
                             QVariantMap{{"key", 3}, {"title", text("TaskWriteTests")}, {"status", "todo"}},
                             QVariantMap{{"key", 4}, {"title", text("TaskDocumentApi")}, {"status", "done"}}});
            preview->addWidget(board);
            cases.append(
                {tr("PrimeTaskBoardCase1"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *board = new ETaskBoard(preview);
board->setFixedHeight(310);
board->setMaximumWidth(860);
board->setTasks({QVariantMap{{"key", 1}, {"title", text("TaskDesignComponents")}, {"status", "todo"}},
                 QVariantMap{{"key", 2}, {"title", text("TaskImplementInteractions")}, {"status", "doing"}},
                 QVariantMap{{"key", 3}, {"title", text("TaskWriteTests")}, {"status", "todo"}},
                 QVariantMap{{"key", 4}, {"title", text("TaskDocumentApi")}, {"status", "done"}}});
preview->addWidget(board);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *board = new ETaskBoard(preview);
            board->setFixedHeight(310);
            board->setMaximumWidth(860);
            board->setFilterable(true);
            board->setTasks({QVariantMap{{"key", 1}, {"title", text("TaskDesignComponents")}, {"status", "todo"}},
                             QVariantMap{{"key", 2}, {"title", text("TaskImplementInteractions")}, {"status", "doing"}},
                             QVariantMap{{"key", 3}, {"title", text("TaskWriteTests")}, {"status", "todo"}},
                             QVariantMap{{"key", 4}, {"title", text("TaskDocumentApi")}, {"status", "done"}}});
            preview->addWidget(board);
            cases.append(
                {tr("PrimeTaskBoardCase2"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *board = new ETaskBoard(preview);
board->setFixedHeight(310);
board->setMaximumWidth(860);
board->setFilterable(true);
board->setTasks({QVariantMap{{"key", 1}, {"title", text("TaskDesignComponents")}, {"status", "todo"}},
                 QVariantMap{{"key", 2}, {"title", text("TaskImplementInteractions")}, {"status", "doing"}},
                 QVariantMap{{"key", 3}, {"title", text("TaskWriteTests")}, {"status", "todo"}},
                 QVariantMap{{"key", 4}, {"title", text("TaskDocumentApi")}, {"status", "done"}}});
preview->addWidget(board);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *board = new ETaskBoard(preview);
            board->setFixedHeight(310);
            board->setMaximumWidth(860);
            board->setColumns({QVariantMap{{"key", "todo"}, {"title", text("TaskTodo")}},
                               QVariantMap{{"key", "doing"}, {"title", text("TaskDoing")}, {"limit", 1}},
                               QVariantMap{{"key", "done"}, {"title", text("TaskDone")}}});
            board->setTasks({QVariantMap{{"key", 1}, {"title", text("TaskDesignComponents")}, {"status", "todo"}},
                             QVariantMap{{"key", 2}, {"title", text("TaskImplementInteractions")}, {"status", "doing"}},
                             QVariantMap{{"key", 3}, {"title", text("TaskWriteTests")}, {"status", "todo"}},
                             QVariantMap{{"key", 4}, {"title", text("TaskDocumentApi")}, {"status", "done"}}});
            preview->addWidget(board);
            cases.append(
                {tr("PrimeTaskBoardCase4"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *board = new ETaskBoard(preview);
board->setFixedHeight(310);
board->setMaximumWidth(860);
board->setColumns({QVariantMap{{"key", "todo"}, {"title", text("TaskTodo")}},
                   QVariantMap{{"key", "doing"}, {"title", text("TaskDoing")}, {"limit", 1}},
                   QVariantMap{{"key", "done"}, {"title", text("TaskDone")}}});
board->setTasks({QVariantMap{{"key", 1}, {"title", text("TaskDesignComponents")}, {"status", "todo"}},
                 QVariantMap{{"key", 2}, {"title", text("TaskImplementInteractions")}, {"status", "doing"}},
                 QVariantMap{{"key", 3}, {"title", text("TaskWriteTests")}, {"status", "todo"}},
                 QVariantMap{{"key", 4}, {"title", text("TaskDocumentApi")}, {"status", "done"}}});
preview->addWidget(board);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *board = new ETaskBoard(preview);
            board->setFixedHeight(310);
            board->setMaximumWidth(860);
            board->setCardFactory([](const QVariantMap &task, QWidget *parent)
            {
                auto *card = new EText("#" + task.value("key").toString() + "  " + task.value("title").toString(), parent);
                card->setWordWrap(true);
                return card;
            });
            board->setTasks({QVariantMap{{"key", 1}, {"title", text("TaskDesignComponents")}, {"status", "todo"}},
                             QVariantMap{{"key", 2}, {"title", text("TaskImplementInteractions")}, {"status", "doing"}},
                             QVariantMap{{"key", 3}, {"title", text("TaskWriteTests")}, {"status", "todo"}},
                             QVariantMap{{"key", 4}, {"title", text("TaskDocumentApi")}, {"status", "done"}}});
            preview->addWidget(board);
            cases.append(
                {tr("PrimeTaskBoardCase5"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *board = new ETaskBoard(preview);
board->setFixedHeight(310);
board->setMaximumWidth(860);
board->setCardFactory([](const QVariantMap &task, QWidget *parent)
{
    auto *card = new EText("#" + task.value("key").toString() + "  " + task.value("title").toString(), parent);
    card->setWordWrap(true);
    return card;
});
board->setTasks({QVariantMap{{"key", 1}, {"title", text("TaskDesignComponents")}, {"status", "todo"}},
                 QVariantMap{{"key", 2}, {"title", text("TaskImplementInteractions")}, {"status", "doing"}},
                 QVariantMap{{"key", 3}, {"title", text("TaskWriteTests")}, {"status", "todo"}},
                 QVariantMap{{"key", 4}, {"title", text("TaskDocumentApi")}, {"status", "done"}}});
preview->addWidget(board);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *board = new ETaskBoard(preview);
            board->setFixedHeight(310);
            board->setMaximumWidth(860);
            board->setReadOnly(true);
            board->setTasks({QVariantMap{{"key", 1}, {"title", text("TaskDesignComponents")}, {"status", "todo"}},
                             QVariantMap{{"key", 2}, {"title", text("TaskImplementInteractions")}, {"status", "doing"}},
                             QVariantMap{{"key", 3}, {"title", text("TaskWriteTests")}, {"status", "todo"}},
                             QVariantMap{{"key", 4}, {"title", text("TaskDocumentApi")}, {"status", "done"}}});
            preview->addWidget(board);
            cases.append(
                {tr("PrimeTaskBoardCase3"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *board = new ETaskBoard(preview);
board->setFixedHeight(310);
board->setMaximumWidth(860);
board->setReadOnly(true);
board->setTasks({QVariantMap{{"key", 1}, {"title", text("TaskDesignComponents")}, {"status", "todo"}},
                 QVariantMap{{"key", 2}, {"title", text("TaskImplementInteractions")}, {"status", "doing"}},
                 QVariantMap{{"key", 3}, {"title", text("TaskWriteTests")}, {"status", "todo"}},
                 QVariantMap{{"key", 4}, {"title", text("TaskDocumentApi")}, {"status", "done"}}});
preview->addWidget(board);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
            hint->setWordWrap(true);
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
                     "guard.\"),preview);hint->setWordWrap(true);preview->addWidget(hint);")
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
                    card->contentLayout()->setContentsMargins(0, 0, 0, 0);
                    card->setSpacing(4);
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
                     "QVariantMap &task,QWidget *parent){auto *card=new EContainer(parent);"
                     "card->contentLayout()->setContentsMargins(0,0,0,0);card->setSpacing(4);card->addWidget(new "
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
            timeline->setMaximumWidth(600);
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
timeline->setMaximumWidth(600);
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
timeline->setMaximumWidth(600);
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
            timeline->setMaximumWidth(480);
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
timeline->setMaximumWidth(480);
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
timeline->setMaximumWidth(480);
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
            timeline->setMaximumWidth(480);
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
timeline->setMaximumWidth(480);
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
timeline->setMaximumWidth(480);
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
            timeline->setMaximumWidth(480);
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
timeline->setMaximumWidth(480);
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
timeline->setMaximumWidth(480);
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
            collapse->setMaximumWidth(600);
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
collapse->setMaximumWidth(600);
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
collapse->setMaximumWidth(600);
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
    const auto addImagePreviews = [parent, chinese, &tr](QList<ExampleCase> &cases)
    {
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
    };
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
        addImagePreviews(cases);
        return cases;
    }
    if (name == "EImageViewer")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList(QStringList{":/example/images/gallery/lake.jpg",
                                           ":/example/images/gallery/neon-red.jpg",
                                           ":/example/images/gallery/neon-purple.jpg",
                                           ":/example/images/gallery/tree.jpg",
                                           ":/example/images/gallery/ocean.jpg"});
            auto *button = new EButton(text("OpenPreview"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(viewer->initialIndex()); });
            cases.append(
                {tr("StandaloneImageViewer"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *viewer = new EImageViewer(preview);
viewer->setUrlList(QStringList{":/example/images/gallery/lake.jpg",
                               ":/example/images/gallery/neon-red.jpg",
                               ":/example/images/gallery/neon-purple.jpg",
                               ":/example/images/gallery/tree.jpg",
                               ":/example/images/gallery/ocean.jpg"});
auto *button = new EButton(text("OpenPreview"), preview);
preview->addWidget(button);
QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(viewer->initialIndex()); });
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
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList({":/example/images/gallery/lake.jpg"});
            auto *button = new EButton(text("ViewImages"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(viewer->initialIndex()); });
            cases.append(
                {tr("SingleImageViewer"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *viewer = new EImageViewer(preview);
viewer->setUrlList({":/example/images/gallery/lake.jpg"});
auto *button = new EButton(text("ViewImages"), preview);
preview->addWidget(button);
QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(viewer->initialIndex()); });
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
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList(QStringList{":/example/images/gallery/lake.jpg",
                                           ":/example/images/gallery/neon-red.jpg",
                                           ":/example/images/gallery/neon-purple.jpg",
                                           ":/example/images/gallery/tree.jpg",
                                           ":/example/images/gallery/ocean.jpg"});
            viewer->setInitialIndex(1);
            viewer->setInfinite(false);
            auto *button = new EButton(text("StartFromTheSecondImage"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(viewer->initialIndex()); });
            cases.append(
                {tr("GalleryStartIndex"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *viewer = new EImageViewer(preview);
viewer->setUrlList(QStringList{":/example/images/gallery/lake.jpg",
                               ":/example/images/gallery/neon-red.jpg",
                               ":/example/images/gallery/neon-purple.jpg",
                               ":/example/images/gallery/tree.jpg",
                               ":/example/images/gallery/ocean.jpg"});
viewer->setInitialIndex(1);
viewer->setInfinite(false);
auto *button = new EButton(text("StartFromTheSecondImage"), preview);
preview->addWidget(button);
QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(viewer->initialIndex()); });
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
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList({":/example/images/gallery/lake.jpg"});
            viewer->setMinScale(.5);
            viewer->setMaxScale(2);
            viewer->setShowProgress(false);
            viewer->setHideOnClickModal(true);
            auto *button = new EButton(text("ViewPreview"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(viewer->initialIndex()); });
            cases.append(
                {tr("ViewerOptions"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *viewer = new EImageViewer(preview);
viewer->setUrlList({":/example/images/gallery/lake.jpg"});
viewer->setMinScale(.5);
viewer->setMaxScale(2);
viewer->setShowProgress(false);
viewer->setHideOnClickModal(true);
auto *button = new EButton(text("ViewPreview"), preview);
preview->addWidget(button);
QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(viewer->initialIndex()); });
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
            auto *viewer = new EImageViewer(preview);
            viewer->setUrlList({":/example/images/gallery/lake.jpg"});
            viewer->setZoomRate(1.5);
            viewer->setCloseOnPressEscape(true);
            auto *button = new EButton(text("ViewImages"), preview);
            preview->addWidget(button);
            QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(viewer->initialIndex()); });
            cases.append(
                {tr("ViewerZoomSteps"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *viewer = new EImageViewer(preview);
viewer->setUrlList({":/example/images/gallery/lake.jpg"});
viewer->setZoomRate(1.5);
viewer->setCloseOnPressEscape(true);
auto *button = new EButton(text("ViewImages"), preview);
preview->addWidget(button);
QObject::connect(button, &EButton::clicked, viewer, [viewer] { viewer->openPreview(viewer->initialIndex()); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        addImagePreviews(cases);
        return cases;
    }
    if (name == "ECompare")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            auto *compare = new ECompare(preview);
            compare->setFixedHeight(220);
            compare->setMaximumWidth(540);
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
                     "ECompare(preview);compare->setFixedHeight(220);compare->setMaximumWidth(540);compare->setBeforeSource(\":/example/images/"
                     "gallery/neon-red.jpg\");compare->setAfterSource(\":/example/images/gallery/"
                     "neon-purple.jpg\");preview->addWidget(compare);\n")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 220, [](EContainer *content)
            {
                content->contentLayout()->setAlignment(Qt::AlignTop);
                auto *compare = new ECompare(content);
                compare->setFixedHeight(220);
                compare->setMaximumWidth(540);
                compare->setBeforeSource(":/example/images/gallery/neon-red.jpg");
                compare->setAfterSource(":/example/images/gallery/neon-purple.jpg");
                content->addWidget(compare);
                compare->setHover(true);
            });
            cases.append(
                {tr("PrimeCompareCase2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *compare=new "
                     "ECompare(preview);compare->setFixedHeight(220);compare->setMaximumWidth(540);compare->setBeforeSource(\":/example/images/"
                     "gallery/neon-red.jpg\");compare->setAfterSource(\":/example/images/gallery/"
                     "neon-purple.jpg\");preview->addWidget(compare);\ncompare->setHover(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 220, [](EContainer *content)
            {
                content->contentLayout()->setAlignment(Qt::AlignTop);
                auto *compare = new ECompare(content);
                compare->setFixedHeight(220);
                compare->setMaximumWidth(540);
                compare->setBeforeSource(":/example/images/gallery/neon-red.jpg");
                compare->setAfterSource(":/example/images/gallery/neon-purple.jpg");
                content->addWidget(compare);
                compare->setVertical(true);
            });
            cases.append(
                {tr("PrimeCompareCase3"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *compare=new "
                     "ECompare(preview);compare->setFixedHeight(220);compare->setMaximumWidth(540);compare->setBeforeSource(\":/example/images/"
                     "gallery/neon-red.jpg\");compare->setAfterSource(\":/example/images/gallery/"
                     "neon-purple.jpg\");preview->addWidget(compare);\ncompare->setVertical(true);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 220, [](EContainer *content)
            {
                content->contentLayout()->setAlignment(Qt::AlignTop);
                auto *compare = new ECompare(content);
                compare->setFixedHeight(220);
                compare->setMaximumWidth(540);
                compare->setBeforeSource(":/example/images/gallery/neon-red.jpg");
                compare->setAfterSource(":/example/images/gallery/neon-purple.jpg");
                content->addWidget(compare);
                auto *handle = new EText(QString::fromUtf8("◆"), compare);
                handle->setAlignment(Qt::AlignCenter);
                handle->setColor(QColor("#409eff"));
                compare->setHandleWidget(handle);
            });
            cases.append(
                {tr("PrimeCompareCase4"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QFile>\n#include <QTimer>\n#include <QJsonArray>\n#include "
                     "<QJsonDocument>\n#include <QStyledItemDelegate>\n\nusing namespace EUI;\nconst bool chinese = "
                     "true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->contentLayout()->setAlignment(Qt::AlignTop);\nauto *compare=new "
                     "ECompare(preview);compare->setFixedHeight(220);compare->setMaximumWidth(540);compare->setBeforeSource(\":/example/images/"
                     "gallery/neon-red.jpg\");compare->setAfterSource(\":/example/images/gallery/"
                     "neon-purple.jpg\");preview->addWidget(compare);\nauto *handle=new "
                     "EText(QString::fromUtf8(\"◆\"),compare);handle->setAlignment(Qt::AlignCenter);handle->setColor("
                     "QColor(\"#409eff\"));compare->setHandleWidget(handle);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 220, [](EContainer *content)
            {
                auto *compare = new ECompare(content);
                compare->setFixedHeight(220);
                compare->setMaximumWidth(540);
                compare->setBeforeSource(":/example/images/gallery/neon-red.jpg");
                compare->setAfterSource(":/example/images/gallery/neon-purple.jpg");
                compare->setAccessibleDescription("Arrow keys, Home, End");
                compare->setValue(0);
                content->addWidget(compare);
            });
            cases.append(
                {tr("PrimeCompareCase5"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
auto *compare = new ECompare(preview);
compare->setFixedHeight(220);
compare->setMaximumWidth(540);
compare->setBeforeSource(":/example/images/gallery/neon-red.jpg");
compare->setAfterSource(":/example/images/gallery/neon-purple.jpg");
compare->setAccessibleDescription("Arrow keys, Home, End");
compare->setValue(0);
preview->addWidget(compare);
)CPP"),
                 preview});
        }
        return cases;
    }
    if (name == "ECarousel")
    {
        QList<ExampleCase> cases;
        class SlideCaption : public EText
        {
        public:
            using EText::EText;

        protected:
            void paintEvent(QPaintEvent *event) override
            {
                QPainter painter(this);
                painter.setPen(QColor(0, 0, 0, 128));
                for (const auto &offset : {QPoint(-1, 0), QPoint(1, 0), QPoint(0, -1), QPoint(0, 1)})
                    EControlStyle::drawText(
                        painter, contentsRect().translated(offset), Qt::AlignLeft | Qt::AlignTop, text());
                painter.end();
                EText::paintEvent(event);
            }
        };
        const auto slideFactoryCode = QString::fromUtf8(R"CPP(class SlideCaption : public EText
{
public:
    using EText::EText;

protected:
    void paintEvent(QPaintEvent *event) override
    {
        QPainter painter(this);
        painter.setPen(QColor(0, 0, 0, 128));
        for (const auto &offset : {QPoint(-1, 0), QPoint(1, 0), QPoint(0, -1), QPoint(0, 1)})
            EControlStyle::drawText(
                painter, contentsRect().translated(offset), Qt::AlignLeft | Qt::AlignTop, text());
        painter.end();
        EText::paintEvent(event);
    }
};
carousel->setSlideFactory(
    [](const QVariant &data, int, QWidget *owner)
    {
        const auto row = data.toMap();
        auto *slide    = new QWidget(owner);
        auto *layout   = new QVBoxLayout(slide);
        layout->setContentsMargins(0, 0, 0, 0);
        auto *clip = new EClip(slide);
        clip->setRadius(8);
        clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
        auto *photo = new EImage(clip);
        photo->setFillMode(EImage::PreserveAspectCrop);
        photo->setSource(row.value("source").toString());
        auto *caption = new SlideCaption(row.value("title").toString(), photo);
        caption->setContentsMargins(1, 1, 1, 1);
        auto font = caption->font();
        font.setPixelSize(24);
        caption->setFont(font);
        caption->setColor(Qt::white);
        auto *overlay = new QVBoxLayout(photo);
        overlay->setContentsMargins(11, 11, 11, 11);
        overlay->addWidget(caption, 0, Qt::AlignBottom | Qt::AlignLeft);
        clip->addWidget(photo);
        layout->addWidget(clip);
        return slide;
    });
)CPP");
        const auto makeSlide = [](const QVariant &data, int, QWidget *owner)
        {
            const auto row = data.toMap();
            auto *slide    = new QWidget(owner);
            auto *layout   = new QVBoxLayout(slide);
            layout->setContentsMargins(0, 0, 0, 0);
            auto *clip = new EClip(slide);
            clip->setRadius(8);
            clip->contentLayout()->setContentsMargins(0, 0, 0, 0);
            auto *photo = new EImage(clip);
            photo->setFillMode(EImage::PreserveAspectCrop);
            photo->setSource(row.value("source").toString());
            auto *caption = new SlideCaption(row.value("title").toString(), photo);
            caption->setContentsMargins(1, 1, 1, 1);
            auto font = caption->font();
            font.setPixelSize(24);
            caption->setFont(font);
            caption->setColor(Qt::white);
            auto *overlay = new QVBoxLayout(photo);
            overlay->setContentsMargins(11, 11, 11, 11);
            overlay->addWidget(caption, 0, Qt::AlignBottom | Qt::AlignLeft);
            clip->addWidget(photo);
            layout->addWidget(clip);
            return slide;
        };
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(12);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *carousel = new ECarousel(preview);
            carousel->setFixedHeight(220);
            carousel->setMaximumWidth(600);
            carousel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            carousel->setType("card");
            carousel->setArrow("hover");
            carousel->setTrigger("hover");
            carousel->setPauseOnHover(true);
            carousel->setSlideFactory(makeSlide);
            const auto slide = [preview](const QString &name, const QString &key, const QString &image)
            {
                return QVariantMap{{"name", name},
                                   {"title", EConfigProvider::textFor(preview, key)},
                                   {"source", "qrc:/example/images/gallery/" + image + ".jpg"}};
            };
            carousel->setModel({slide("design", "DesignSystem", "lake"),
                                slide("build", "ComponentEngineering", "neon-red"),
                                slide("ship", "ProductDelivery", "neon-purple")});
            preview->addWidget(carousel);
            auto *jump = new EButton(EConfigProvider::textFor(preview, "OpenComponentEngineering"), preview);
            jump->setObjectName("galleryNextSlide");
            preview->contentLayout()->addWidget(jump, 0, Qt::AlignLeft);
            QObject::connect(jump, &EButton::clicked, carousel, [carousel] { carousel->setActiveItem("build"); });
            cases.append(
                {tr("CardCarouselHoverPauseAndNamedSlides"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QPainter>
#include <QVBoxLayout>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *carousel = new ECarousel(preview);
carousel->setFixedHeight(220);
carousel->setMaximumWidth(600);
carousel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
carousel->setType("card");
carousel->setArrow("hover");
carousel->setTrigger("hover");
carousel->setPauseOnHover(true);
)CPP") + slideFactoryCode + QString::fromUtf8(R"CPP(const auto slide = [preview](const QString &name, const QString &key, const QString &image)
{
    return QVariantMap{{"name", name},
                       {"title", EConfigProvider::textFor(preview, key)},
                       {"source", "qrc:/example/images/gallery/" + image + ".jpg"}};
};
carousel->setModel({slide("design", "DesignSystem", "lake"),
                    slide("build", "ComponentEngineering", "neon-red"),
                    slide("ship", "ProductDelivery", "neon-purple")});
preview->addWidget(carousel);
auto *jump = new EButton(EConfigProvider::textFor(preview, "OpenComponentEngineering"), preview);
jump->setObjectName("galleryNextSlide");
preview->contentLayout()->addWidget(jump, 0, Qt::AlignLeft);
QObject::connect(jump, &EButton::clicked, carousel, [carousel] { carousel->setActiveItem("build"); });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 220, [](EContainer *content)
            {
                content->setSpacing(16);
                content->contentLayout()->setAlignment(Qt::AlignTop);
                auto *carousel = new ECarousel(content);
                carousel->setFixedHeight(220);
                carousel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
                carousel->setModel({":/example/images/gallery/lake.jpg",
                                    ":/example/images/gallery/neon-red.jpg",
                                    ":/example/images/gallery/neon-purple.jpg"});
                content->addWidget(carousel);
            });
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setSpacing(16);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *carousel = new ECarousel(preview);
carousel->setFixedHeight(220);
carousel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
carousel->setModel({":/example/images/gallery/lake.jpg",
                    ":/example/images/gallery/neon-red.jpg",
                    ":/example/images/gallery/neon-purple.jpg"});
preview->addWidget(carousel);
)CPP"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 220, [chinese, makeSlide](EContainer *content)
            {
                content->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                content->setSpacing(16);
                content->contentLayout()->setAlignment(Qt::AlignTop);
                auto *carousel = new ECarousel(content);
                carousel->setFixedHeight(220);
                carousel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
                carousel->setMaximumWidth(480);
                carousel->setAutoplay(false);
                carousel->setType("card");
                carousel->setIndicatorPosition("outside");
                carousel->setSlideFactory(makeSlide);
                const auto slide = [content](const QString &name, const QString &key, const QString &image)
                {
                    return QVariantMap{{"name", name},
                                       {"title", EConfigProvider::textFor(content, key)},
                                       {"source", "qrc:/example/images/gallery/" + image + ".jpg"}};
                };
                carousel->setModel({slide("design", "Design", "lake"),
                                    slide("build", "Engineering", "neon-red"),
                                    slide("ship", "Publish", "neon-purple")});
                content->addWidget(carousel);
            });
            cases.append(
                {tr("CardCarousel"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QPainter>
#include <QVBoxLayout>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->setSpacing(16);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *carousel = new ECarousel(preview);
carousel->setFixedHeight(220);
carousel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
carousel->setMaximumWidth(480);
carousel->setAutoplay(false);
carousel->setType("card");
carousel->setIndicatorPosition("outside");
)CPP") + slideFactoryCode + QString::fromUtf8(R"CPP(const auto slide = [preview](const QString &name, const QString &key, const QString &image)
{
    return QVariantMap{{"name", name},
                       {"title", EConfigProvider::textFor(preview, key)},
                       {"source", "qrc:/example/images/gallery/" + image + ".jpg"}};
};
carousel->setModel({slide("design", "Design", "lake"),
                    slide("build", "Engineering", "neon-red"),
                    slide("ship", "Publish", "neon-purple")});
preview->addWidget(carousel);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 220, [chinese, makeSlide](EContainer *content)
            {
                content->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                content->setSpacing(16);
                content->contentLayout()->setAlignment(Qt::AlignTop);
                auto *carousel = new ECarousel(content);
                carousel->setFixedHeight(220);
                carousel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
                carousel->setMaximumWidth(480);
                carousel->setAutoplay(false);
                carousel->setInitialIndex(1);
                carousel->setDirection("vertical");
                carousel->setLoop(false);
                carousel->setSlideFactory(makeSlide);
                const auto slide = [content](const QString &name, const QString &key, const QString &image)
                {
                    return QVariantMap{{"name", name},
                                       {"title", EConfigProvider::textFor(content, key)},
                                       {"source", "qrc:/example/images/gallery/" + image + ".jpg"}};
                };
                carousel->setModel({slide("design", "FirstSlide", "lake"),
                                    slide("build", "SecondSlide", "neon-red"),
                                    slide("ship", "ThirdSlide", "neon-purple")});
                content->addWidget(carousel);
            });
            cases.append(
                {tr("VerticalCarousel"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QPainter>
#include <QVBoxLayout>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->setSpacing(16);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *carousel = new ECarousel(preview);
carousel->setFixedHeight(220);
carousel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
carousel->setMaximumWidth(480);
carousel->setAutoplay(false);
carousel->setInitialIndex(1);
carousel->setDirection("vertical");
carousel->setLoop(false);
)CPP") + slideFactoryCode + QString::fromUtf8(R"CPP(const auto slide = [preview](const QString &name, const QString &key, const QString &image)
{
    return QVariantMap{{"name", name},
                       {"title", EConfigProvider::textFor(preview, key)},
                       {"source", "qrc:/example/images/gallery/" + image + ".jpg"}};
};
carousel->setModel({slide("design", "FirstSlide", "lake"),
                    slide("build", "SecondSlide", "neon-red"),
                    slide("ship", "ThirdSlide", "neon-purple")});
preview->addWidget(carousel);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 268, [chinese, makeSlide](EContainer *content)
            {
                content->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                content->setSpacing(16);
                content->contentLayout()->setAlignment(Qt::AlignTop);
                auto *carousel = new ECarousel(content);
                carousel->setFixedHeight(220);
                carousel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
                carousel->setMaximumWidth(480);
                carousel->setAutoplay(false);
                carousel->setSlideFactory(makeSlide);
                const auto slide = [content](const QString &name, const QString &key, const QString &image)
                {
                    return QVariantMap{{"name", name},
                                       {"title", EConfigProvider::textFor(content, key)},
                                       {"source", "qrc:/example/images/gallery/" + image + ".jpg"}};
                };
                carousel->setModel({slide("design", "Design", "lake"),
                                    slide("build", "Engineering", "neon-red"),
                                    slide("ship", "Publish", "neon-purple")});
                content->addWidget(carousel);
                auto *row = new ESpace(content);
                row->setSize(16);
                row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
                auto *previous = new EButton(EConfigProvider::textFor(content, "PreviousItem"), row);
                auto *next = new EButton(EConfigProvider::textFor(content, "NextItem"), row);
                auto *status = new EText(row);
                status->setObjectName("gallerySlideNumber");
                const auto prefix = EConfigProvider::textFor(content, "CurrentItem");
                const auto update = [status, prefix](int index) { status->setText(prefix + QString::number(index + 1)); };
                row->addWidget(previous);
                row->addWidget(next);
                row->addWidget(status);
                content->addWidget(row);
                QObject::connect(carousel, &ECarousel::changed, status, update);
                QObject::connect(previous, &EButton::clicked, carousel, &ECarousel::previous);
                QObject::connect(next, &EButton::clicked, carousel, &ECarousel::next);
                update(carousel->index());
            });
            cases.append(
                {tr("CarouselNavigation"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QPainter>
#include <QVBoxLayout>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
preview->setSpacing(16);
preview->contentLayout()->setAlignment(Qt::AlignTop);
auto *carousel = new ECarousel(preview);
carousel->setFixedHeight(220);
carousel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
carousel->setMaximumWidth(480);
carousel->setAutoplay(false);
)CPP") + slideFactoryCode + QString::fromUtf8(R"CPP(const auto slide = [preview](const QString &name, const QString &key, const QString &image)
{
    return QVariantMap{{"name", name},
                       {"title", EConfigProvider::textFor(preview, key)},
                       {"source", "qrc:/example/images/gallery/" + image + ".jpg"}};
};
carousel->setModel({slide("design", "Design", "lake"),
                    slide("build", "Engineering", "neon-red"),
                    slide("ship", "Publish", "neon-purple")});
preview->addWidget(carousel);
auto *row = new ESpace(preview);
row->setSize(16);
row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *previous = new EButton(EConfigProvider::textFor(preview, "PreviousItem"), row);
auto *next = new EButton(EConfigProvider::textFor(preview, "NextItem"), row);
auto *status = new EText(row);
status->setObjectName("gallerySlideNumber");
const auto prefix = EConfigProvider::textFor(preview, "CurrentItem");
const auto update = [status, prefix](int index) { status->setText(prefix + QString::number(index + 1)); };
row->addWidget(previous);
row->addWidget(next);
row->addWidget(status);
preview->addWidget(row);
QObject::connect(carousel, &ECarousel::changed, status, update);
QObject::connect(previous, &EButton::clicked, carousel, &ECarousel::previous);
QObject::connect(next, &EButton::clicked, carousel, &ECarousel::next);
update(carousel->index());
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EMediaPlayer")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            auto *source = new EInput(preview);
            source->setClearable(true);
            source->setPlaceholderText(chinese ? QStringLiteral("file:///C:/media/video.mp4 或媒体网址")
                                               : QStringLiteral("file:///C:/media/video.mp4 or a media URL"));
            preview->addWidget(source);
            auto *player = new EMediaPlayer(preview);
            player->setFixedHeight(260);
            preview->addWidget(player);
            QObject::connect(source,
                             &EInput::textChanged,
                             player,
                             [player](const QString &text)
                             { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
            auto *row = new ESpace(preview);
            row->setSpacing(12);
            row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            auto *play = new EButton(chinese ? QStringLiteral("播放 / 暂停") : QStringLiteral("Play / pause"), row);
            auto *stop = new EButton(chinese ? QStringLiteral("停止") : QStringLiteral("Stop"), row);
            auto *mute = new ESwitch(row);
            mute->setText(chinese ? QStringLiteral("静音") : QStringLiteral("Mute"));
            row->addWidget(play);
            row->addWidget(stop);
            row->addWidget(mute);
            preview->addWidget(row);
            play->setEnabled(false);
            QObject::connect(source, &EInput::textChanged, play, [play](const QString &url) { play->setEnabled(!url.isEmpty()); });
            QObject::connect(play,
                             &EButton::clicked,
                             player,
                             [player] { player->playbackState() == 1 ? player->pause() : player->play(); });
            QObject::connect(stop, &EButton::clicked, player, &EMediaPlayer::stop);
            QObject::connect(mute, &ESwitch::toggled, player, &EMediaPlayer::setMuted);
            auto *seek = new ESlider(preview);
            seek->setObjectName("mediaProgress");
            seek->setMaximumWidth(480);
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
            auto *error = new EText(preview);
            error->setWordWrap(true);
            error->setType("danger");
            error->setMinimumHeight(error->fontMetrics().height());
            preview->addWidget(error);
            QObject::connect(player, &EMediaPlayer::errorStringChanged, error, &EText::setText);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
auto *source = new EInput(preview);
source->setClearable(true);
source->setPlaceholderText(chinese ? QStringLiteral("file:///C:/media/video.mp4 或媒体网址")
                                   : QStringLiteral("file:///C:/media/video.mp4 or a media URL"));
preview->addWidget(source);
auto *player = new EMediaPlayer(preview);
player->setFixedHeight(260);
preview->addWidget(player);
QObject::connect(source,
                 &EInput::textChanged,
                 player,
                 [player](const QString &text)
                 { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
auto *row = new ESpace(preview);
row->setSpacing(12);
row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *play = new EButton(chinese ? QStringLiteral("播放 / 暂停") : QStringLiteral("Play / pause"), row);
auto *stop = new EButton(chinese ? QStringLiteral("停止") : QStringLiteral("Stop"), row);
auto *mute = new ESwitch(row);
mute->setText(chinese ? QStringLiteral("静音") : QStringLiteral("Mute"));
row->addWidget(play);
row->addWidget(stop);
row->addWidget(mute);
preview->addWidget(row);
play->setEnabled(false);
QObject::connect(source, &EInput::textChanged, play, [play](const QString &url) { play->setEnabled(!url.isEmpty()); });
QObject::connect(play,
                 &EButton::clicked,
                 player,
                 [player] { player->playbackState() == 1 ? player->pause() : player->play(); });
QObject::connect(stop, &EButton::clicked, player, &EMediaPlayer::stop);
QObject::connect(mute, &ESwitch::toggled, player, &EMediaPlayer::setMuted);
auto *seek = new ESlider(preview);
seek->setObjectName("mediaProgress");
seek->setMaximumWidth(480);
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
auto *error = new EText(preview);
error->setWordWrap(true);
error->setType("danger");
error->setMinimumHeight(error->fontMetrics().height());
preview->addWidget(error);
QObject::connect(player, &EMediaPlayer::errorStringChanged, error, &EText::setText);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 316, [chinese](EContainer *content)
            {
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->contentLayout()->setAlignment(Qt::AlignTop);
                content->setSpacing(16);
                auto *source = new EInput(content);
                source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件地址或媒体 URL")
                                                   : QStringLiteral("Enter a local file path or media URL"));
                source->setMaximumWidth(480);
                content->addWidget(source);
                auto *player = new EMediaPlayer(content);
                player->setFixedHeight(220);
                player->setMaximumWidth(640);
                player->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
                content->addWidget(player);
                QObject::connect(source,
                                 &EInput::textChanged,
                                 player,
                                 [player](const QString &text)
                                 { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
                auto *row   = new ESpace(content);
                row->setSpacing(16);
                auto *play  = new EButton(chinese ? QStringLiteral("播放") : QString("Play"), row);
                auto *pause = new EButton(chinese ? QStringLiteral("暂停") : QString("Pause"), row);
                auto *stop  = new EButton(chinese ? QStringLiteral("停止") : QString("Stop"), row);
                row->addWidget(play);
                row->addWidget(pause);
                row->addWidget(stop);
                content->addWidget(row);
                play->setEnabled(false);
                QObject::connect(source, &EInput::textChanged, play, [play](const QString &url) { play->setEnabled(!url.isEmpty()); });
                QObject::connect(play, &EButton::clicked, player, &EMediaPlayer::play);
                QObject::connect(pause, &EButton::clicked, player, &EMediaPlayer::pause);
                QObject::connect(stop, &EButton::clicked, player, &EMediaPlayer::stop);
                auto *autoplay = new ECheckBox(
                    chinese ? QStringLiteral("切换媒体后自动播放") : QString("Autoplay when the source changes"), row);
                row->addWidget(autoplay);
                QObject::connect(autoplay, &ECheckBox::toggled, player, &EMediaPlayer::setAutoPlay);
            });
            cases.append(
                {tr("PlaybackControls"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *source = new EInput(preview);
source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件地址或媒体 URL")
                                   : QStringLiteral("Enter a local file path or media URL"));
source->setMaximumWidth(480);
preview->addWidget(source);
auto *player = new EMediaPlayer(preview);
player->setFixedHeight(220);
player->setMaximumWidth(640);
player->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
preview->addWidget(player);
QObject::connect(source,
                 &EInput::textChanged,
                 player,
                 [player](const QString &text)
                 { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
auto *row   = new ESpace(preview);
row->setSpacing(16);
auto *play  = new EButton(chinese ? QStringLiteral("播放") : QString("Play"), row);
auto *pause = new EButton(chinese ? QStringLiteral("暂停") : QString("Pause"), row);
auto *stop  = new EButton(chinese ? QStringLiteral("停止") : QString("Stop"), row);
row->addWidget(play);
row->addWidget(pause);
row->addWidget(stop);
preview->addWidget(row);
play->setEnabled(false);
QObject::connect(source, &EInput::textChanged, play, [play](const QString &url) { play->setEnabled(!url.isEmpty()); });
QObject::connect(play, &EButton::clicked, player, &EMediaPlayer::play);
QObject::connect(pause, &EButton::clicked, player, &EMediaPlayer::pause);
QObject::connect(stop, &EButton::clicked, player, &EMediaPlayer::stop);
auto *autoplay = new ECheckBox(
    chinese ? QStringLiteral("切换媒体后自动播放") : QString("Autoplay when the source changes"), row);
row->addWidget(autoplay);
QObject::connect(autoplay, &ECheckBox::toggled, player, &EMediaPlayer::setAutoPlay);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 342, [chinese](EContainer *content)
            {
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->contentLayout()->setAlignment(Qt::AlignTop);
                content->setSpacing(16);
                auto *source = new EInput(content);
                source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件地址或媒体 URL")
                                                   : QStringLiteral("Enter a local file path or media URL"));
                source->setMaximumWidth(480);
                content->addWidget(source);
                auto *player = new EMediaPlayer(content);
                player->setFixedHeight(220);
                player->setMaximumWidth(640);
                player->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
                content->addWidget(player);
                QObject::connect(source,
                                 &EInput::textChanged,
                                 player,
                                 [player](const QString &text)
                                 { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
                auto *volume = new ESlider(content);
                volume->setMaximumWidth(480);
                volume->setNumberRange(0, 1);
                volume->setNumberStep(.05);
                volume->setNumberValue(.5);
                player->setVolume(.5);
                content->addWidget(volume);
                QObject::connect(volume, &ESlider::moved, player, &EMediaPlayer::setVolume);
                auto *mute = new ESwitch(content);
                mute->setText(chinese ? QStringLiteral("静音") : QStringLiteral("Mute"));
                content->addWidget(mute);
                QObject::connect(mute, &ESwitch::toggled, player, &EMediaPlayer::setMuted);
            });
            cases.append(
                {tr("VolumeAndMute"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *source = new EInput(preview);
source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件地址或媒体 URL")
                                   : QStringLiteral("Enter a local file path or media URL"));
source->setMaximumWidth(480);
preview->addWidget(source);
auto *player = new EMediaPlayer(preview);
player->setFixedHeight(220);
player->setMaximumWidth(640);
player->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
preview->addWidget(player);
QObject::connect(source,
                 &EInput::textChanged,
                 player,
                 [player](const QString &text)
                 { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
auto *volume = new ESlider(preview);
volume->setMaximumWidth(480);
volume->setNumberRange(0, 1);
volume->setNumberStep(.05);
volume->setNumberValue(.5);
player->setVolume(.5);
preview->addWidget(volume);
QObject::connect(volume, &ESlider::moved, player, &EMediaPlayer::setVolume);
auto *mute = new ESwitch(preview);
mute->setText(chinese ? QStringLiteral("静音") : QStringLiteral("Mute"));
preview->addWidget(mute);
QObject::connect(mute, &ESwitch::toggled, player, &EMediaPlayer::setMuted);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = deferredPreview(parent, 306, [chinese](EContainer *content)
            {
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->contentLayout()->setAlignment(Qt::AlignTop);
                content->setSpacing(16);
                auto *source = new EInput(content);
                source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件地址或媒体 URL")
                                                   : QStringLiteral("Enter a local file path or media URL"));
                source->setMaximumWidth(480);
                content->addWidget(source);
                auto *player = new EMediaPlayer(content);
                player->setFixedHeight(220);
                player->setMaximumWidth(640);
                player->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
                content->addWidget(player);
                QObject::connect(source,
                                 &EInput::textChanged,
                                 player,
                                 [player](const QString &text)
                                 { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
                player->setControlsVisible(false);
                auto *seek = new ESlider(content);
                seek->setObjectName("mediaProgress");
                seek->setMaximumWidth(480);
                seek->setEnabled(false);
                content->addWidget(seek);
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
            });
            cases.append(
                {tr("CustomSeeking"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *source = new EInput(preview);
source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件地址或媒体 URL")
                                   : QStringLiteral("Enter a local file path or media URL"));
source->setMaximumWidth(480);
preview->addWidget(source);
auto *player = new EMediaPlayer(preview);
player->setFixedHeight(220);
player->setMaximumWidth(640);
player->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
preview->addWidget(player);
QObject::connect(source,
                 &EInput::textChanged,
                 player,
                 [player](const QString &text)
                 { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
player->setControlsVisible(false);
auto *seek = new ESlider(preview);
seek->setObjectName("mediaProgress");
seek->setMaximumWidth(480);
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
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            const int height = 32 + 220 + 2 * 16 + qCeil(QFontMetricsF(parent->font()).height());
            auto *preview = deferredPreview(parent, height, [chinese](EContainer *content)
            {
                content->contentLayout()->setContentsMargins(0, 0, 0, 0);
                content->contentLayout()->setAlignment(Qt::AlignTop);
                content->setSpacing(16);
                auto *source = new EInput(content);
                source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件地址或媒体 URL")
                                                   : QStringLiteral("Enter a local file path or media URL"));
                source->setMaximumWidth(480);
                content->addWidget(source);
                auto *player = new EMediaPlayer(content);
                player->setFixedHeight(220);
                player->setMaximumWidth(640);
                player->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
                content->addWidget(player);
                QObject::connect(source,
                                 &EInput::textChanged,
                                 player,
                                 [player](const QString &text)
                                 { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
                source->setClearable(true);
                auto *status = new EText(content);
                status->setObjectName("mediaStatus");
                status->setWordWrap(true);
                content->addWidget(status);
                const auto updateStatus = [chinese, player, status]
                {
                    if (!player->errorString().isEmpty())
                        status->setText(player->errorString());
                    else if (player->source().isEmpty())
                        status->setText(chinese ? QStringLiteral("等待媒体地址") : QStringLiteral("Waiting for a media URL"));
                    else if (player->duration() || player->playbackState())
                        status->setText(chinese ? QStringLiteral("媒体已就绪") : QStringLiteral("Media ready"));
                    else
                        status->setText(chinese ? QStringLiteral("加载中…") : QStringLiteral("Loading…"));
                };
                QObject::connect(player, &EMediaPlayer::sourceChanged, status, updateStatus);
                QObject::connect(player, &EMediaPlayer::durationChanged, status, updateStatus);
                QObject::connect(player, &EMediaPlayer::errorStringChanged, status, updateStatus);
                QObject::connect(player, &EMediaPlayer::playbackStateChanged, status, updateStatus);
                updateStatus();
                auto *missing = new EButton(chinese ? QStringLiteral("加载不存在的文件") : QStringLiteral("Load a missing file"), source);
                source->setAppendWidget(missing);
                QObject::connect(missing,
                                 &EButton::clicked,
                                 source,
                                 [source, player]
                                 {
                                     source->setText("file:///eui-missing-media/example.mp4");
                                     player->play();
                                 });
            });
            cases.append(
                {tr("MediaErrors"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *source = new EInput(preview);
source->setPlaceholderText(chinese ? QStringLiteral("输入本地文件地址或媒体 URL")
                                   : QStringLiteral("Enter a local file path or media URL"));
source->setMaximumWidth(480);
preview->addWidget(source);
auto *player = new EMediaPlayer(preview);
player->setFixedHeight(220);
player->setMaximumWidth(640);
player->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
preview->addWidget(player);
QObject::connect(source,
                 &EInput::textChanged,
                 player,
                 [player](const QString &text)
                 { player->setSource(text.isEmpty() ? QUrl() : QUrl::fromUserInput(text)); });
source->setClearable(true);
auto *status = new EText(preview);
status->setObjectName("mediaStatus");
status->setWordWrap(true);
preview->addWidget(status);
const auto updateStatus = [chinese, player, status]
{
    if (!player->errorString().isEmpty())
        status->setText(player->errorString());
    else if (player->source().isEmpty())
        status->setText(chinese ? QStringLiteral("等待媒体地址") : QStringLiteral("Waiting for a media URL"));
    else if (player->duration() || player->playbackState())
        status->setText(chinese ? QStringLiteral("媒体已就绪") : QStringLiteral("Media ready"));
    else
        status->setText(chinese ? QStringLiteral("加载中…") : QStringLiteral("Loading…"));
};
QObject::connect(player, &EMediaPlayer::sourceChanged, status, updateStatus);
QObject::connect(player, &EMediaPlayer::durationChanged, status, updateStatus);
QObject::connect(player, &EMediaPlayer::errorStringChanged, status, updateStatus);
QObject::connect(player, &EMediaPlayer::playbackStateChanged, status, updateStatus);
updateStatus();
auto *missing = new EButton(chinese ? QStringLiteral("加载不存在的文件") : QStringLiteral("Load a missing file"), source);
source->setAppendWidget(missing);
QObject::connect(missing,
                 &EButton::clicked,
                 source,
                 [source, player]
                 {
                     source->setText("file:///eui-missing-media/example.mp4");
                     player->play();
                 });
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "EECharts")
    {
        const QPair<QString, bool> types[] = {
            {"line", true}, {"bar", true}, {"doughnut", true}, {"scatter", true}, {"area", true},
            {"stackedLine", true}, {"stepLine", true}, {"horizontalBar", true}, {"stackedBar", true},
            {"negativeBar", false}, {"mixed", false}, {"pie", true}, {"rose", true}, {"nestedPie", true},
            {"bubble", false}, {"effectScatter", false}, {"radar", false}, {"gauge", false},
            {"progressGauge", false}, {"funnel", false}, {"heatmap", false}, {"calendar", false},
            {"candlestick", false}, {"boxplot", false}, {"graph", false}, {"tree", false},
            {"radialTree", false}, {"treemap", false}, {"sunburst", false}, {"sankey", false},
            {"parallel", false}, {"themeRiver", false}, {"polarBar", false}, {"pictorialBar", false},
            {"lines", false}, {"dataset", false},
        };
        const auto options = chartOptions(chinese);
        QList<ExampleCase> cases;
        QVariantList choices;
        for (const auto &type : types)
        {
            const auto key = "ApacheChart" + type.first.left(1).toUpper() + type.first.mid(1);
            const auto label = galleryText(key, chinese);
            choices.append(QVariantMap{{"value", type.first}, {"label", label}, {"live", type.second}});
            const auto option = options.value(type.first).toObject();
            auto *loader = new EDeferred(parent);
            loader->setOnce(false);
            loader->setFixedHeight(360);
            loader->setPlaceholderHeight(360);
            loader->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
            loader->setFactory([option, chinese]
            {
                auto *chart = new EECharts;
                chart->setFixedHeight(360);
                chart->setLanguage(chinese ? "zh" : "en");
                chart->setOption(option);
                return chart;
            });
            cases.append({label, chartSource(option, chinese), loader});
        }
        auto *preview = new EContainer(parent);
        auto *controls = new QWidget(preview);
        auto *row = new QHBoxLayout(controls);
        row->setContentsMargins(0, 0, 0, 0);
        row->setAlignment(Qt::AlignLeft);
        row->setSpacing(20);
        auto *field = new EContainer(controls);
        field->setFixedWidth(280);
        field->setSpacing(8);
        field->contentLayout()->setContentsMargins(0, 0, 0, 0);
        auto *label = new EText(chinese ? QStringLiteral("图表类型") : QString("Chart type"), field);
        label->setProperty("galleryRegular", true);
        field->addWidget(label);
        auto *select = new ESelect(field);
        select->setObjectName("galleryChartType");
        select->setTextRole("label");
        select->setValueRole("value");
        select->setOptions(choices);
        select->selectValue("line");
        field->addWidget(select);
        row->addWidget(field);
        auto *live = new ESwitch(controls);
        live->setObjectName("galleryChartLive");
        live->setText(chinese ? QStringLiteral("实时数据") : QString("Live data"));
        row->addWidget(live, 0, Qt::AlignVCenter);
        auto *reset = new EButton(chinese ? QStringLiteral("重置图表") : QString("Reset chart"), controls);
        reset->setObjectName("galleryChartReset");
        row->addWidget(reset, 0, Qt::AlignVCenter);
        preview->addWidget(controls);
        auto *chart = new EECharts(preview);
        chart->setObjectName("galleryApacheChart");
        chart->setFixedHeight(400);
        chart->setLanguage(chinese ? "zh" : "en");
        preview->addWidget(chart);
        auto *status = new EText(tr("Waiting"), preview);
        status->setObjectName("galleryChartResult");
        status->setProperty("galleryRegular", true);
        preview->addWidget(status);
        auto *error = new EText(preview);
        error->setType("danger");
        error->setWordWrap(true);
        preview->addWidget(error);
        const auto showError = [chart, error]
        {
            error->setText(chart->errorString());
            error->setVisible(!error->text().isEmpty());
        };
        QObject::connect(chart, &EECharts::changed, error, showError);
        showError();
        const auto selected = [select, options]
        { return options.value(select->value().toString()).toObject(); };
        const auto restore = [select, live, chart, selected]
        {
            live->setChecked(false);
            live->setEnabled(select->options().value(select->currentIndex()).toMap().value("live").toBool());
            chart->setOption(selected());
        };
        QObject::connect(reset, &EButton::clicked, chart, restore);
        QObject::connect(select, &ESelect::valueChanged, chart, restore);
        restore();
        auto *timer = new QTimer(chart);
        timer->setInterval(1500);
        const auto syncUpdates = [chart, live, timer]
        {
            if (chart->isReady() && live->isEnabled() && live->isChecked())
                timer->start();
            else
                timer->stop();
        };
        QObject::connect(live, &ESwitch::toggled, timer, syncUpdates);
        QObject::connect(chart, &EECharts::readyChanged, timer, syncUpdates);
        QObject::connect(timer, &QTimer::timeout, chart, [chart] { updateChartData(chart); });
        QObject::connect(chart, &EECharts::dataZoomed, status, [status, chinese]
        { status->setText(chinese ? QStringLiteral("缩放范围已更新") : QString("Zoom range updated")); });
        QObject::connect(chart, &EECharts::legendSelected, status, [status, chinese](const QVariantMap &point)
        {
            const auto pattern = chinese ? QStringLiteral("图例：%1") : QString("Legend: %1");
            status->setText(pattern.arg(point.value("name").toString()));
        });
        QObject::connect(chart, &EECharts::clicked, status, [status, chinese](const QVariantMap &point)
        {
            const auto pattern = chinese ? QStringLiteral("已选择 %1：%2") : QString("Selected %1: %2");
            const auto value = point.value("value");
            status->setText(pattern.arg(point.value("name").toString(),
                                        value.userType() == QMetaType::QVariantList ? value.toStringList().join(',')
                                                                                    : value.toString()));
        });
        ExampleCase explorer{tr("EChartsExplorer"), chartSource(selected(), chinese), preview};
        explorer.bindSource = [select, selected, chinese](ECodeView *code)
        {
            const auto refresh = [code, selected, chinese] { code->setCode(chartSource(selected(), chinese)); };
            QObject::connect(select, &ESelect::valueChanged, code, refresh);
            refresh();
        };
        cases.prepend(explorer);
        return cases;
    }
    if (name == "ETour")
    {
        QList<ExampleCase> cases;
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
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *target = new EButton(text("StartTour"), preview);
            preview->addWidget(target);
            auto *tour = new ETour(preview);
            tour->setGap({{"offset", 8}, {"radius", 12}});
            tour->setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(target)},
                                        {"title", text("CreateProject")},
                                        {"description", text("StartYourWorkHere")}},
                            QVariantMap{{"title", text("Ready2")}, {"description", text("ContinueExploringTheComponents")}}});
            QObject::connect(target, &EButton::clicked, tour, &ETour::start);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *target = new EButton(text("StartTour"), preview);
preview->addWidget(target);
auto *tour = new ETour(preview);
tour->setGap({{"offset", 8}, {"radius", 12}});
tour->setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(target)},
                            {"title", text("CreateProject")},
                            {"description", text("StartYourWorkHere")}},
                QVariantMap{{"title", text("Ready2")}, {"description", text("ContinueExploringTheComponents")}}});
QObject::connect(target, &EButton::clicked, tour, &ETour::start);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *target = new EButton(text("ShowHint"), preview);
            preview->addWidget(target);
            auto *tour = new ETour(preview);
            tour->setMask(false);
            tour->setType("primary");
            tour->setPlacement("right");
            tour->setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(target)},
                                        {"title", text("ActionHint")},
                                        {"description", text("ALightweightTourPreservesThePageContext")}}});
            QObject::connect(target, &EButton::clicked, tour, &ETour::start);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *target = new EButton(text("ShowHint"), preview);
preview->addWidget(target);
auto *tour = new ETour(preview);
tour->setMask(false);
tour->setType("primary");
tour->setPlacement("right");
tour->setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(target)},
                            {"title", text("ActionHint")},
                            {"description", text("ALightweightTourPreservesThePageContext")}}});
QObject::connect(target, &EButton::clicked, tour, &ETour::start);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *target = new EButton(text("StartTour"), preview);
            preview->addWidget(target);
            auto *tour = new ETour(preview);
            tour->setShowClose(true);
            tour->setShowArrow(false);
            tour->setMaskColor(QColor("#B30B1423"));
            tour->setCloseOnPressEscape(true);
            tour->setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(target)},
                                        {"title", text("Workspace2")},
                                        {"description", text("PressEscapeToEndTheTour")}}});
            QObject::connect(target, &EButton::clicked, tour, &ETour::start);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *target = new EButton(text("StartTour"), preview);
preview->addWidget(target);
auto *tour = new ETour(preview);
tour->setShowClose(true);
tour->setShowArrow(false);
tour->setMaskColor(QColor("#B30B1423"));
tour->setCloseOnPressEscape(true);
tour->setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(target)},
                            {"title", text("Workspace2")},
                            {"description", text("PressEscapeToEndTheTour")}}});
QObject::connect(target, &EButton::clicked, tour, &ETour::start);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
