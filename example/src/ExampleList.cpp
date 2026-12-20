#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> listExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "ETransfer")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *select = new ETransfer(preview);
            select->setProps({{"key", "id"}, {"label", "name"}, {"disabled", "locked"}});
            select->setTargetOrder("push");
            select->setData({QVariantMap{{"id", "desktop"}, {"name", text("Desktop")}},
                             QVariantMap{{"id", "web"}, {"name", text("Web")}},
                             QVariantMap{{"id", "mobile"}, {"name", text("Mobile")}, {"locked", true}},
                             QVariantMap{{"id", "embedded"}, {"name", text("Embedded")}}});
            select->setFilterMethod([](const QString &query, const QVariantMap &node)
                                    { return node.value("name").toString().contains(query, Qt::CaseInsensitive); });
            auto *footer = new EText(text("SelectEntriesThenMoveWithTheArrow"), select);
            footer->setContentsMargins(8, 8, 8, 8);
            footer->setSize(ESize::Small);
            footer->setWordWrap(true);
            select->setFooterWidget(false, footer);
            preview->addWidget(select);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *select = new ETransfer(preview);
select->setProps({{"key", "id"}, {"label", "name"}, {"disabled", "locked"}});
select->setTargetOrder("push");
select->setData({QVariantMap{{"id", "desktop"}, {"name", text("Desktop")}},
                 QVariantMap{{"id", "web"}, {"name", text("Web")}},
                 QVariantMap{{"id", "mobile"}, {"name", text("Mobile")}, {"locked", true}},
                 QVariantMap{{"id", "embedded"}, {"name", text("Embedded")}}});
select->setFilterMethod([](const QString &query, const QVariantMap &node)
                        { return node.value("name").toString().contains(query, Qt::CaseInsensitive); });
auto *footer = new EText(text("SelectEntriesThenMoveWithTheArrow"), select);
footer->setContentsMargins(8, 8, 8, 8);
footer->setSize(ESize::Small);
footer->setWordWrap(true);
select->setFooterWidget(false, footer);
preview->addWidget(select);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select = new ETransfer(preview);
            select->setMaximumWidth(620);
            select->setData({QVariantMap{{"key", 1}, {"label", "QML"}},
                             QVariantMap{{"key", 2}, {"label", "Qt Quick"}},
                             QVariantMap{{"key", 3}, {"label", "Qt Widgets"}},
                             QVariantMap{{"key", 4}, {"label", "C++"}, {"disabled", true}}});
            select->setValue({2});
            preview->addWidget(select);
            cases.append(
                {tr("TransferSelection"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
auto *select = new ETransfer(preview);
select->setMaximumWidth(620);
select->setData({QVariantMap{{"key", 1}, {"label", "QML"}},
                 QVariantMap{{"key", 2}, {"label", "Qt Quick"}},
                 QVariantMap{{"key", 3}, {"label", "Qt Widgets"}},
                 QVariantMap{{"key", 4}, {"label", "C++"}, {"disabled", true}}});
select->setValue({2});
preview->addWidget(select);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select = new ETransfer(preview);
            select->setMaximumWidth(640);
            select->setProps({{"key", "value"}, {"label", "label"}, {"disabled", "disabled"}});
            select->setData({QVariantMap{{"value", "qml"}, {"label", "QML"}},
                             QVariantMap{{"value", "qt"}, {"label", "Qt"}},
                             QVariantMap{{"value", "cpp"}, {"label", "C++"}, {"disabled", true}}});
            select->setTargetOrder("push");
            select->setValue({"qt"});
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            select->setTitles(EConfigProvider::textFor(preview, "AvailableTechnologies"),
                              EConfigProvider::textFor(preview, "ProjectTechnologies"));
            preview->addWidget(select);
            cases.append(
                {tr("SelectionAndOrder"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *select = new ETransfer(preview);
select->setMaximumWidth(640);
select->setProps({{"key", "value"}, {"label", "label"}, {"disabled", "disabled"}});
select->setData({QVariantMap{{"value", "qml"}, {"label", "QML"}},
                 QVariantMap{{"value", "qt"}, {"label", "Qt"}},
                 QVariantMap{{"value", "cpp"}, {"label", "C++"}, {"disabled", true}}});
select->setTargetOrder("push");
select->setValue({"qt"});
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
select->setTitles(EConfigProvider::textFor(preview, "AvailableTechnologies"),
                  EConfigProvider::textFor(preview, "ProjectTechnologies"));
preview->addWidget(select);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select = new ETransfer(preview);
            select->setMaximumWidth(640);
            select->setProps({{"key", "value"}, {"label", "label"}, {"disabled", "disabled"}});
            select->setData({QVariantMap{{"value", "qml"}, {"label", "QML"}},
                             QVariantMap{{"value", "qt"}, {"label", "Qt"}},
                             QVariantMap{{"value", "cpp"}, {"label", "C++"}, {"disabled", true}}});
            select->setFilterable(true);
            preview->addWidget(select);
            cases.append(
                {tr("FilterableTransfer"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
auto *select = new ETransfer(preview);
select->setMaximumWidth(640);
select->setProps({{"key", "value"}, {"label", "label"}, {"disabled", "disabled"}});
select->setData({QVariantMap{{"value", "qml"}, {"label", "QML"}},
                 QVariantMap{{"value", "qt"}, {"label", "Qt"}},
                 QVariantMap{{"value", "cpp"}, {"label", "C++"}, {"disabled", true}}});
select->setFilterable(true);
preview->addWidget(select);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select = new ETransfer(preview);
            select->setMaximumWidth(640);
            select->setProps({{"key", "value"}, {"label", "label"}, {"disabled", "disabled"}});
            select->setData({QVariantMap{{"value", "qml"}, {"label", "QML"}},
                             QVariantMap{{"value", "qt"}, {"label", "Qt"}},
                             QVariantMap{{"value", "cpp"}, {"label", "C++"}, {"disabled", true}}});
            select->setValue({"qml"});
            select->setEnabled(false);
            preview->addWidget(select);
            cases.append(
                {tr("DisabledTransfer"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
auto *select = new ETransfer(preview);
select->setMaximumWidth(640);
select->setProps({{"key", "value"}, {"label", "label"}, {"disabled", "disabled"}});
select->setData({QVariantMap{{"value", "qml"}, {"label", "QML"}},
                 QVariantMap{{"value", "qt"}, {"label", "Qt"}},
                 QVariantMap{{"value", "cpp"}, {"label", "C++"}, {"disabled", true}}});
select->setValue({"qml"});
select->setEnabled(false);
preview->addWidget(select);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select = new ETransfer(preview);
            select->setMaximumWidth(700);
            select->setData({QVariantMap{{"key", 1}, {"label", "Design"}},
                             QVariantMap{{"key", 2}, {"label", "Develop"}},
                             QVariantMap{{"key", 3}, {"label", "Review"}}});
            select->setReorderable(true);
            select->setValue({2, 3});
            preview->addWidget(select);
            cases.append(
                {tr("PrimeTransferCase1"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
auto *select = new ETransfer(preview);
select->setMaximumWidth(700);
select->setData({QVariantMap{{"key", 1}, {"label", "Design"}},
                 QVariantMap{{"key", 2}, {"label", "Develop"}},
                 QVariantMap{{"key", 3}, {"label", "Review"}}});
select->setReorderable(true);
select->setValue({2, 3});
preview->addWidget(select);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select = new ETransfer(preview);
            select->setMaximumWidth(700);
            select->setData({QVariantMap{{"key", 1}, {"label", "Design"}},
                             QVariantMap{{"key", 2}, {"label", "Develop"}},
                             QVariantMap{{"key", 3}, {"label", "Review"}}});
            select->setReorderable(true);
            select->setDraggable(true);
            select->setValue({3});
            preview->addWidget(select);
            cases.append(
                {tr("PrimeTransferCase2"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
auto *select = new ETransfer(preview);
select->setMaximumWidth(700);
select->setData({QVariantMap{{"key", 1}, {"label", "Design"}},
                 QVariantMap{{"key", 2}, {"label", "Develop"}},
                 QVariantMap{{"key", 3}, {"label", "Review"}}});
select->setReorderable(true);
select->setDraggable(true);
select->setValue({3});
preview->addWidget(select);
)CPP"),
                 preview});
        }
        return cases;
    }
    if (name == "EListbox")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *list = new EListbox(preview);
            list->setFixedHeight(200);
            list->setMaximumWidth(320);
            list->setModelData({QVariantMap{{"label", text("Design")}, {"value", 1}},
                                QVariantMap{{"label", text("DemoDevelop")}, {"value", 2}},
                                QVariantMap{{"label", text("Review")}, {"value", 3}, {"disabled", true}},
                                QVariantMap{{"label", text("DemoRelease")}, {"value", 4}}});
            preview->addWidget(list);
            list->setValue(1);
            cases.append(
                {tr("PrimeListboxCase1"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *list = new EListbox(preview);
list->setFixedHeight(200);
list->setMaximumWidth(320);
list->setModelData({QVariantMap{{"label", text("Design")}, {"value", 1}},
                    QVariantMap{{"label", text("DemoDevelop")}, {"value", 2}},
                    QVariantMap{{"label", text("Review")}, {"value", 3}, {"disabled", true}},
                    QVariantMap{{"label", text("DemoRelease")}, {"value", 4}}});
preview->addWidget(list);
list->setValue(1);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *list = new EListbox(preview);
            list->setFixedHeight(200);
            list->setMaximumWidth(320);
            list->setModelData({QVariantMap{{"label", text("Design")}, {"value", 1}},
                                QVariantMap{{"label", text("DemoDevelop")}, {"value", 2}},
                                QVariantMap{{"label", text("Review")}, {"value", 3}, {"disabled", true}},
                                QVariantMap{{"label", text("DemoRelease")}, {"value", 4}}});
            preview->addWidget(list);
            list->setMultiple(true);
            list->setSelectedValues({1, 2});
            cases.append(
                {tr("PrimeListboxCase2"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *list = new EListbox(preview);
list->setFixedHeight(200);
list->setMaximumWidth(320);
list->setModelData({QVariantMap{{"label", text("Design")}, {"value", 1}},
                    QVariantMap{{"label", text("DemoDevelop")}, {"value", 2}},
                    QVariantMap{{"label", text("Review")}, {"value", 3}, {"disabled", true}},
                    QVariantMap{{"label", text("DemoRelease")}, {"value", 4}}});
preview->addWidget(list);
list->setMultiple(true);
list->setSelectedValues({1, 2});
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *list = new EListbox(preview);
            list->setFixedHeight(200);
            list->setMaximumWidth(320);
            list->setModelData({QVariantMap{{"label", text("Design")}, {"value", 1}},
                                QVariantMap{{"label", text("DemoDevelop")}, {"value", 2}},
                                QVariantMap{{"label", text("Review")}, {"value", 3}, {"disabled", true}},
                                QVariantMap{{"label", text("DemoRelease")}, {"value", 4}}});
            preview->addWidget(list);
            list->setFilterable(true);
            cases.append(
                {tr("PrimeListboxCase3"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *list = new EListbox(preview);
list->setFixedHeight(200);
list->setMaximumWidth(320);
list->setModelData({QVariantMap{{"label", text("Design")}, {"value", 1}},
                    QVariantMap{{"label", text("DemoDevelop")}, {"value", 2}},
                    QVariantMap{{"label", text("Review")}, {"value", 3}, {"disabled", true}},
                    QVariantMap{{"label", text("DemoRelease")}, {"value", 4}}});
preview->addWidget(list);
list->setFilterable(true);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *list = new EListbox(preview);
            list->setFixedHeight(200);
            list->setMaximumWidth(320);
            list->setModelData({QVariantMap{{"label", text("Design")}, {"value", 1}},
                                QVariantMap{{"label", text("DemoDevelop")}, {"value", 2}},
                                QVariantMap{{"label", text("Review")}, {"value", 3}, {"disabled", true}},
                                QVariantMap{{"label", text("DemoRelease")}, {"value", 4}}});
            preview->addWidget(list);
            list->setValue(2);
            list->setAccessibleDescription("Up, Down, Space, Enter");
            list->setReorderable(true);
            cases.append(
                {tr("PrimeListboxCase4"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *list = new EListbox(preview);
list->setFixedHeight(200);
list->setMaximumWidth(320);
list->setModelData({QVariantMap{{"label", text("Design")}, {"value", 1}},
                    QVariantMap{{"label", text("DemoDevelop")}, {"value", 2}},
                    QVariantMap{{"label", text("Review")}, {"value", 3}, {"disabled", true}},
                    QVariantMap{{"label", text("DemoRelease")}, {"value", 4}}});
preview->addWidget(list);
list->setValue(2);
list->setAccessibleDescription("Up, Down, Space, Enter");
list->setReorderable(true);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *list = new EListbox(preview);
            list->setFixedHeight(200);
            list->setMaximumWidth(320);
            list->setModelData({QVariantMap{{"label", text("Design")}, {"value", 1}},
                                QVariantMap{{"label", text("DemoDevelop")}, {"value", 2}},
                                QVariantMap{{"label", text("Review")}, {"value", 3}, {"disabled", true}},
                                QVariantMap{{"label", text("DemoRelease")}, {"value", 4}}});
            preview->addWidget(list);
            list->setItemFactory([](const QVariant &option, bool, QWidget *parent)
            {
                auto *label = new EText(QStringLiteral("★ ") + option.toMap().value("label").toString(), parent);
                label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
                return label;
            });
            cases.append(
                {tr("PrimeListboxCase5"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *list = new EListbox(preview);
list->setFixedHeight(200);
list->setMaximumWidth(320);
list->setModelData({QVariantMap{{"label", text("Design")}, {"value", 1}},
                    QVariantMap{{"label", text("DemoDevelop")}, {"value", 2}},
                    QVariantMap{{"label", text("Review")}, {"value", 3}, {"disabled", true}},
                    QVariantMap{{"label", text("DemoRelease")}, {"value", 4}}});
preview->addWidget(list);
list->setItemFactory([](const QVariant &option, bool, QWidget *parent)
{
    auto *label = new EText(QStringLiteral("★ ") + option.toMap().value("label").toString(), parent);
    label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    return label;
});
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        return cases;
    }
    return {};
}
