#include <QTimer>
#include <QStyledItemDelegate>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> treeChoiceExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "ETreeSelect")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(12);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *select = new ETreeSelect(preview);
            select->setObjectName("webFormTreeSelect");
            select->setMaximumWidth(360);
            select->setMultiple(true);
            select->setFilterable(true);
            select->setNodeDelegate(new QStyledItemDelegate(select));
            select->setShowCheckbox(true);
            select->setCacheData({QVariantMap{{"value", "archived"}, {"label", text("ArchivedItem")}}});
            const QVariantList teams{QVariantMap{{"value", "desktop"}, {"label", text("Desktop")}},
                                     QVariantMap{{"value", "web"}, {"label", text("Web")}},
                                     QVariantMap{{"value", "mobile"}, {"label", text("Mobile")}, {"disabled", true}}};
            select->setNodes({QVariantMap{{"value", "engineering"}, {"label", text("Engineering2")}, {"children", teams}}});
            select->setValue(QVariantList{"archived"});
            preview->addWidget(select);
            auto *strict = new ESwitch(preview);
            strict->setObjectName("galleryIndependentSelection");
            strict->setText(text("SelectNodesIndependently"));
            preview->addWidget(strict);
            QObject::connect(strict, &ESwitch::toggled, select, &ETreeSelect::setCheckStrictly);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QStyledItemDelegate>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *select = new ETreeSelect(preview);
select->setObjectName("webFormTreeSelect");
select->setMaximumWidth(360);
select->setMultiple(true);
select->setFilterable(true);
select->setNodeDelegate(new QStyledItemDelegate(select));
select->setShowCheckbox(true);
select->setCacheData({QVariantMap{{"value", "archived"}, {"label", text("ArchivedItem")}}});
const QVariantList teams{QVariantMap{{"value", "desktop"}, {"label", text("Desktop")}},
                         QVariantMap{{"value", "web"}, {"label", text("Web")}},
                         QVariantMap{{"value", "mobile"}, {"label", text("Mobile")}, {"disabled", true}}};
select->setNodes({QVariantMap{{"value", "engineering"}, {"label", text("Engineering2")}, {"children", teams}}});
select->setValue(QVariantList{"archived"});
preview->addWidget(select);
auto *strict = new ESwitch(preview);
strict->setObjectName("galleryIndependentSelection");
strict->setText(text("SelectNodesIndependently"));
preview->addWidget(strict);
QObject::connect(strict, &ESwitch::toggled, select, &ETreeSelect::setCheckStrictly);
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
            const auto city = [chinese](const char *value, const char *en, const char *zh)
            {
                return QVariantMap{{"value", value}, {"label", QString::fromUtf8(chinese ? zh : en)}};
            };
            auto east  = city("east", "East China", "华东");
            auto south = city("south", "South China", "华南");
            east["children"]  = QVariantList{city("hangzhou", "Hangzhou", "杭州"), city("shanghai", "Shanghai", "上海")};
            south["children"] = QVariantList{city("guangzhou", "Guangzhou", "广州"), city("shenzhen", "Shenzhen", "深圳")};
            auto *select = new ETreeSelect(preview);
            select->setMaximumWidth(200);
            select->setNodes({east, south});
            select->setLeavesOnly(true);
            select->setClearable(true);
            preview->addWidget(select);
            cases.append(
                {tr("TreeNodeSelection"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto city = [chinese](const char *value, const char *en, const char *zh)
{
    return QVariantMap{{"value", value}, {"label", QString::fromUtf8(chinese ? zh : en)}};
};
auto east  = city("east", "East China", "华东");
auto south = city("south", "South China", "华南");
east["children"]  = QVariantList{city("hangzhou", "Hangzhou", "杭州"), city("shanghai", "Shanghai", "上海")};
south["children"] = QVariantList{city("guangzhou", "Guangzhou", "广州"), city("shenzhen", "Shenzhen", "深圳")};
auto *select = new ETreeSelect(preview);
select->setMaximumWidth(200);
select->setNodes({east, south});
select->setLeavesOnly(true);
select->setClearable(true);
preview->addWidget(select);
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
            const auto node = [](const char *key, const QString &label)
            {
                return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
            };
            auto design = node("design", text("Design"));
            auto dev    = node("dev", text("Engineering"));
            design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
            dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
            auto *select = new ETreeSelect(preview);
            select->setMaximumWidth(480);
            select->setNodes({design, dev});
            select->setNodeKey("id");
            select->setLeavesOnly(true);
            select->setDefaultExpandAll(true);
            preview->addWidget(select);
            cases.append(
                {tr("LeafSelection"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
const auto node = [](const char *key, const QString &label)
{
    return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
};
auto design = node("design", text("Design"));
auto dev    = node("dev", text("Engineering"));
design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
auto *select = new ETreeSelect(preview);
select->setMaximumWidth(480);
select->setNodes({design, dev});
select->setNodeKey("id");
select->setLeavesOnly(true);
select->setDefaultExpandAll(true);
preview->addWidget(select);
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
            const auto node = [](const char *key, const QString &label)
            {
                return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
            };
            auto design = node("design", text("Design"));
            auto dev    = node("dev", text("Engineering"));
            design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
            dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
            auto *select = new ETreeSelect(preview);
            select->setMaximumWidth(480);
            select->setNodes({design, dev});
            select->setNodeKey("id");
            select->setShowCheckbox(true);
            select->setCheckStrictly(true);
            select->setDefaultExpandAll(true);
            preview->addWidget(select);
            cases.append(
                {tr("IndependentSelection"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
const auto node = [](const char *key, const QString &label)
{
    return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
};
auto design = node("design", text("Design"));
auto dev    = node("dev", text("Engineering"));
design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
auto *select = new ETreeSelect(preview);
select->setMaximumWidth(480);
select->setNodes({design, dev});
select->setNodeKey("id");
select->setShowCheckbox(true);
select->setCheckStrictly(true);
select->setDefaultExpandAll(true);
preview->addWidget(select);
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
            const auto node = [](const char *key, const QString &label)
            {
                return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
            };
            auto design = node("design", text("Design"));
            auto dev    = node("dev", text("Engineering"));
            design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
            dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
            auto *select = new ETreeSelect(preview);
            select->setMaximumWidth(480);
            select->setNodes({design, dev});
            select->setNodeKey("id");
            select->setExpandedKeys({"design"});
            select->setEnabled(false);
            preview->addWidget(select);
            cases.append(
                {tr("ExpandedDisabledTree"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
const auto node = [](const char *key, const QString &label)
{
    return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
};
auto design = node("design", text("Design"));
auto dev    = node("dev", text("Engineering"));
design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
auto *select = new ETreeSelect(preview);
select->setMaximumWidth(480);
select->setNodes({design, dev});
select->setNodeKey("id");
select->setExpandedKeys({"design"});
select->setEnabled(false);
preview->addWidget(select);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *lazy = new ETreeSelect(preview);
            lazy->setLazy(true);
            lazy->setMultiple(true);
            lazy->setShowCheckbox(true);
            lazy->setNodes({QVariantMap{
                {"value", "remote"},
                {"label", chinese ? QStringLiteral("展开以异步加载") : QString("Expand to load children")}}});
            lazy->setLoad(
                [lazy](const QVariantMap &, auto resolve)
                {
                    QTimer::singleShot(
                        300,
                        lazy,
                        [resolve] {
                            resolve({QVariantMap{{"value", "loaded"}, {"label", "Qt Widgets"}, {"leaf", true}}},
                                    QString());
                        });
                });
            lazy->setMaximumWidth(480);
            preview->addWidget(lazy);
            cases.append(
                {chinese ? QStringLiteral("按需加载子节点") : QString("Lazy child loading"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *lazy = new ETreeSelect(preview);
lazy->setLazy(true);
lazy->setMultiple(true);
lazy->setShowCheckbox(true);
lazy->setNodes({QVariantMap{
    {"value", "remote"},
    {"label", chinese ? QStringLiteral("展开以异步加载") : QString("Expand to load children")}}});
lazy->setLoad(
    [lazy](const QVariantMap &, auto resolve)
    {
        QTimer::singleShot(
            300,
            lazy,
            [resolve] {
                resolve({QVariantMap{{"value", "loaded"}, {"label", "Qt Widgets"}, {"leaf", true}}},
                        QString());
            });
    });
lazy->setMaximumWidth(480);
preview->addWidget(lazy);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    if (name == "ECascader")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(12);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *select = new ECascader(preview);
            select->setObjectName("webFormCascader");
            select->setMaximumWidth(440);
            select->setMultiple(true);
            select->setFilterable(true);
            select->setNodeDelegate(new QStyledItemDelegate(select));
            select->setCollapseTags(true);
            select->setMaxCollapseTags(2);
            select->setEmitPath(true);
            const QVariantList cities{QVariantMap{{"value", "hz"}, {"label", text("Hangzhou")}},
                                      QVariantMap{{"value", "nb"}, {"label", text("Ningbo")}}};
            const QVariantList regions{QVariantMap{{"value", "zj"}, {"label", text("Zhejiang")}, {"children", cities}},
                                       QVariantMap{{"value", "sh"}, {"label", text("Shanghai")}}};
            select->setOptions({QVariantMap{{"value", "cn"}, {"label", text("China")}, {"children", regions}}});
            preview->addWidget(select);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QStyledItemDelegate>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *select = new ECascader(preview);
select->setObjectName("webFormCascader");
select->setMaximumWidth(440);
select->setMultiple(true);
select->setFilterable(true);
select->setNodeDelegate(new QStyledItemDelegate(select));
select->setCollapseTags(true);
select->setMaxCollapseTags(2);
select->setEmitPath(true);
const QVariantList cities{QVariantMap{{"value", "hz"}, {"label", text("Hangzhou")}},
                          QVariantMap{{"value", "nb"}, {"label", text("Ningbo")}}};
const QVariantList regions{QVariantMap{{"value", "zj"}, {"label", text("Zhejiang")}, {"children", cities}},
                           QVariantMap{{"value", "sh"}, {"label", text("Shanghai")}}};
select->setOptions({QVariantMap{{"value", "cn"}, {"label", text("China")}, {"children", regions}}});
preview->addWidget(select);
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
            const auto city = [chinese](const char *value, const char *en, const char *zh)
            {
                return QVariantMap{{"value", value}, {"label", QString::fromUtf8(chinese ? zh : en)}};
            };
            auto east  = city("east", "East China", "华东");
            auto south = city("south", "South China", "华南");
            east["children"]  = QVariantList{city("hangzhou", "Hangzhou", "杭州"), city("shanghai", "Shanghai", "上海")};
            south["children"] = QVariantList{city("guangzhou", "Guangzhou", "广州"), city("shenzhen", "Shenzhen", "深圳")};
            auto *select = new ECascader(preview);
            select->setMaximumWidth(280);
            select->setOptions({east, south});
            select->setValue(QVariantList{"east", "shanghai"});
            preview->addWidget(select);
            cases.append(
                {tr("CascadingCitySelection"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto city = [chinese](const char *value, const char *en, const char *zh)
{
    return QVariantMap{{"value", value}, {"label", QString::fromUtf8(chinese ? zh : en)}};
};
auto east  = city("east", "East China", "华东");
auto south = city("south", "South China", "华南");
east["children"]  = QVariantList{city("hangzhou", "Hangzhou", "杭州"), city("shanghai", "Shanghai", "上海")};
south["children"] = QVariantList{city("guangzhou", "Guangzhou", "广州"), city("shenzhen", "Shenzhen", "深圳")};
auto *select = new ECascader(preview);
select->setMaximumWidth(280);
select->setOptions({east, south});
select->setValue(QVariantList{"east", "shanghai"});
preview->addWidget(select);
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
            const auto node = [](const char *key, const QString &label)
            {
                return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
            };
            auto design = node("design", text("Design"));
            auto dev    = node("dev", text("Engineering"));
            design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
            dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
            auto *select = new ECascader(preview);
            select->setMaximumWidth(480);
            select->setOptions({design, dev});
            select->setEmitPath(false);
            select->setClearable(true);
            preview->addWidget(select);
            cases.append(
                {tr("LeafValues"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
const auto node = [](const char *key, const QString &label)
{
    return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
};
auto design = node("design", text("Design"));
auto dev    = node("dev", text("Engineering"));
design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
auto *select = new ECascader(preview);
select->setMaximumWidth(480);
select->setOptions({design, dev});
select->setEmitPath(false);
select->setClearable(true);
preview->addWidget(select);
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
            const auto node = [](const char *key, const QString &label)
            {
                return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
            };
            auto design = node("design", text("Design"));
            auto dev    = node("dev", text("Engineering"));
            design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
            dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
            auto *select = new ECascader(preview);
            select->setMaximumWidth(480);
            select->setOptions({design, dev});
            select->setMultiple(true);
            select->setCollapseTags(true);
            select->setMaxCollapseTags(1);
            preview->addWidget(select);
            cases.append(
                {tr("MultiplePaths"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
const auto node = [](const char *key, const QString &label)
{
    return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
};
auto design = node("design", text("Design"));
auto dev    = node("dev", text("Engineering"));
design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
auto *select = new ECascader(preview);
select->setMaximumWidth(480);
select->setOptions({design, dev});
select->setMultiple(true);
select->setCollapseTags(true);
select->setMaxCollapseTags(1);
preview->addWidget(select);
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
            const auto node = [](const char *key, const QString &label)
            {
                return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
            };
            auto design = node("design", text("Design"));
            auto dev    = node("dev", text("Engineering"));
            design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
            dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
            auto *select = new ECascader(preview);
            select->setMaximumWidth(480);
            select->setOptions({design, dev});
            select->setFilterable(true);
            select->setSeparator(QStringLiteral(" → "));
            select->setCheckStrictly(true);
            preview->addWidget(select);
            cases.append(
                {tr("FilteringAndStrictSelection"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
const auto node = [](const char *key, const QString &label)
{
    return QVariantMap{{"id", key}, {"value", key}, {"label", label}};
};
auto design = node("design", text("Design"));
auto dev    = node("dev", text("Engineering"));
design["children"] = QVariantList{node("icon", text("Icon")), node("theme", text("Theme"))};
dev["children"]    = QVariantList{node("qml", "QML"), node("cpp", "C++")};
auto *select = new ECascader(preview);
select->setMaximumWidth(480);
select->setOptions({design, dev});
select->setFilterable(true);
select->setSeparator(QStringLiteral(" → "));
select->setCheckStrictly(true);
preview->addWidget(select);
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
            auto *lazy = new ECascader(preview);
            lazy->setLazy(true);
            lazy->setOptions(
                {QVariantMap{{"value", "cn"}, {"label", chinese ? QStringLiteral("中国") : QString("China")}}});
            lazy->setLazyLoad(
                [lazy, text](const QVariantMap &, auto resolve)
                {
                    QTimer::singleShot(
                        300,
                        lazy,
                        [resolve, text] {
                            resolve({QVariantMap{{"value", "hz"}, {"label", text("Hangzhou")}, {"leaf", true}}}, QString());
                        });
                });
            lazy->setMaximumWidth(480);
            preview->addWidget(lazy);
            cases.append(
                {chinese ? QStringLiteral("按需加载子节点") : QString("Lazy child loading"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *lazy = new ECascader(preview);
lazy->setLazy(true);
lazy->setOptions(
    {QVariantMap{{"value", "cn"}, {"label", chinese ? QStringLiteral("中国") : QString("China")}}});
lazy->setLazyLoad(
    [lazy, text](const QVariantMap &, auto resolve)
    {
        QTimer::singleShot(
            300,
            lazy,
            [resolve, text] {
                resolve({QVariantMap{{"value", "hz"}, {"label", text("Hangzhou")}, {"leaf", true}}}, QString());
            });
    });
lazy->setMaximumWidth(480);
preview->addWidget(lazy);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    return {};
}
