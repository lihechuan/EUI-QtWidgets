#include <functional>
#include <QApplication>

#include "ETree.h"
#include "ETable.h"

#define CHECK(condition)                                                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(condition))                                                                                              \
        {                                                                                                              \
            qCritical("Check failed at line %d: " #condition, __LINE__);                                               \
            return 1;                                                                                                  \
        }                                                                                                              \
    } while (false)

using Reply = std::function<void(const QVariantList &, const QString &)>;

static QVariantMap branch(const QString &name)
{
    return {{"id", name}, {"hasChildren", true}, {"label", name}};
}
static QVariantList children(const QString &name)
{
    return {QVariantMap{{"id", name}, {"isLeaf", true}}};
}
int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QList<Reply> requests;
    const auto load = [&](const QVariantMap &, Reply reply) { requests.append(reply); };
    const QVariantList rows{branch("a"), branch("b")};
    const QVariantMap parent{{"id", "parent"}, {"children", QVariantList{branch("a")}}};
    EUI::ETable table;
    table.setRowKey("id");
    table.setColumns({"id"});
    table.setLazy(true);
    table.setLoad(load);
    for (int first : {0, 1})
    {
        requests.clear();
        table.setRows(rows);
        CHECK(table.toggleRowExpansion("a", true));
        CHECK(table.toggleRowExpansion("b", true));
        CHECK(requests.size() == 2);
        requests[first](children(first ? "child-b" : "child-a"), {});
        QCoreApplication::processEvents();
        requests[1 - first](children(first ? "child-a" : "child-b"), {});
        QCoreApplication::processEvents();
        CHECK(table.rows().first().toMap().value("children").toList() == children("child-a"));
        CHECK(table.rows().last().toMap().value("children").toList() == children("child-b"));
        CHECK(table.displayRows().size() == 4);
    }

    requests.clear();
    table.setRows({parent, branch("b")});
    table.toggleRowExpansion("parent", true);
    CHECK(requests.isEmpty());
    table.toggleRowExpansion("a", true);
    table.toggleRowExpansion("b", true);
    CHECK(table.updateKeyChildren("parent", {branch("a")}));
    table.toggleRowExpansion("a", true);
    CHECK(requests.size() == 3);
    requests[0](children("obsolete"), {});
    requests[1](children("other"), {});
    requests[2](children("fresh"), {});
    requests[2](children("duplicate"), {});
    QCoreApplication::processEvents();
    const auto nested = table.rows().first().toMap().value("children").toList();
    CHECK(nested.size() == 1);
    CHECK(nested.first().toMap().value("children").toList() == children("fresh"));
    CHECK(table.rows().last().toMap().value("children").toList() == children("other"));

    requests.clear();
    table.setRows(rows);
    table.toggleRowExpansion("a", true);
    table.setRows(rows);
    table.toggleRowExpansion("a", true);
    CHECK(requests.size() == 2);
    requests[0](children("obsolete"), {});
    requests[1]({}, "offline");
    QCoreApplication::processEvents();
    CHECK(table.rows() == rows);
    table.toggleRowExpansion("a", false);
    table.toggleRowExpansion("a", true);
    CHECK(requests.size() == 3);
    requests[1](children("duplicate"), {});
    requests[2]({}, {});
    QCoreApplication::processEvents();
    table.toggleRowExpansion("a", false);
    table.toggleRowExpansion("a", true);
    CHECK(requests.size() == 3 && table.displayRows().size() == 2);

    requests.clear();
    table.setExpandRowKeys({});
    const QVariantMap name{{"prop", "id"}};
    for (const QString &type : {QStringLiteral("index"), QStringLiteral("selection"), QStringLiteral("radio")})
    {
        table.setRows(rows);
        table.setColumnDefinitions({QVariantMap{{"type", type}}, name});
        CHECK(!table.item(0, 0)->text().contains(QStringLiteral("▸")));
        CHECK(table.item(0, 1)->text().startsWith(QStringLiteral("▸")));
        table.QTableWidget::cellClicked(0, 0);
        CHECK(requests.isEmpty());
        table.QTableWidget::cellClicked(0, 1);
        CHECK(requests.size() == 1);
        requests.takeFirst()(children("child"), {});
        QCoreApplication::processEvents();
        CHECK(table.rowCount() == 3);
        table.QTableWidget::cellClicked(0, 1);
        CHECK(table.rowCount() == 2);
    }
    table.setColumnDefinitions({QVariantMap{{"type", "expand"}}, name});
    table.setDefaultExpandAll(true);
    CHECK(table.item(0, 0)->text() == QStringLiteral("▾"));
    CHECK(table.item(1, 0)->text().isEmpty());
    table.QTableWidget::cellClicked(0, 0);
    CHECK(table.rowCount() == 2 && requests.isEmpty());

    EUI::ETree tree;
    tree.setLazy(true);
    tree.setLoad(load);
    tree.setNodes({parent, branch("b")});
    tree.setExpanded("parent", true);
    CHECK(!tree.loadNode("missing") && requests.isEmpty());
    CHECK(tree.loadNode("a") && tree.loadNode("b"));
    CHECK(tree.updateKeyChildren("parent", {branch("a")}));
    CHECK(!tree.isLoading("a") && tree.isLoading("b"));
    CHECK(tree.loadNode("a") && requests.size() == 3);
    requests[0](children("old"), {});
    requests[1](children("other"), {});
    requests[2](children("fresh"), {});
    QCoreApplication::processEvents();
    CHECK(tree.getNode("old").isEmpty());
    CHECK(!tree.getNode("other").isEmpty() && !tree.getNode("fresh").isEmpty());
    CHECK(!tree.loadNode("fresh"));
    CHECK(tree.updateKeyChildren("a", {}) && !tree.loadNode("a"));

    for (bool strict : {false, true})
    {
        requests.clear();
        tree.setNodes(rows);
        tree.setCheckStrictly(strict);
        tree.setChecked("a", true);
        CHECK(tree.loadNode("a") && requests.size() == 1);
        if (!strict)
            tree.setChecked("a", false);
        requests.first()(children("child"), {});
        QCoreApplication::processEvents();
        CHECK(tree.isChecked("a") == strict && !tree.isChecked("child"));
    }

    requests.clear();
    tree.setNodes(rows);
    tree.setCheckStrictly(false);
    CHECK(tree.loadNode("a") && requests.size() == 1);
    tree.setChecked("a", true);
    int changes = 0;
    QObject::connect(&tree, &EUI::ETree::checkedKeysChanged, [&] { ++changes; });
    requests.first()(children("linked"), {});
    QCoreApplication::processEvents();
    CHECK(tree.isChecked("linked") && changes == 1);

    requests.clear();
    tree.setNodes({});
    CHECK(tree.loadNode() && requests.size() == 1);
    requests.first()({branch("")}, {});
    QCoreApplication::processEvents();
    CHECK(tree.loadNode("") && requests.size() == 2);
    requests.last()(children("inner"), {});
    QCoreApplication::processEvents();
    CHECK(tree.nodes().first().toMap().value("children").toList() == children("inner"));
    return 0;
}
