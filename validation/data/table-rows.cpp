#include <QApplication>

#include "ETable.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    EUI::ETable table;
    table.setRowKey("id");
    table.setColumns({"id"});
    const QVariantMap first{{"id", 1}};
    const QVariantMap second{{"id", 2}};
    const QVariantMap third{{"id", 3}};
    const QVariantList rows{first, second, third};
    table.setRows(rows);
    if (!table.removeRows({1, 1, 99}) || table.rows() != QVariantList{second, third})
    {
        qCritical("Duplicate keys must not remove the next row");
        return 1;
    }
    if (!table.undo() || table.rows() != rows || table.undo())
        return 2;
    if (table.removeRows({99, 99}) || table.rows() != rows)
        return 3;

    const QVariantMap parent{{"id", 4}, {"children", QVariantList{first, second}}};
    const QVariantList tree{parent, third};
    table.setRows(tree);
    const QVariantMap remaining{{"id", 4}, {"children", QVariantList{second}}};
    if (!table.removeRows({1, 1.0}) || table.rows() != QVariantList{remaining, third})
        return 4;
    if (!table.undo() || table.rows() != tree)
        return 5;
    if (!table.removeRows({4, 1, 4, 2}) || table.rows() != QVariantList{third})
        return 6;
    if (!table.undo() || table.rows() != tree || !table.redo() || table.rows() != QVariantList{third})
        return 7;
    if (!table.removeRows({3, 3}) || !table.rows().isEmpty())
        return 8;

    table.setRows(tree);
    const QVariantMap append{{"type", "json"}, {"mode", "append"}};
    int failures = 0;
    QObject::connect(&table,
                     &EUI::ETable::operationFailed,
                     [&](const QString &action, const QString &message)
                     {
                         if (action == "import" && !message.isEmpty())
                             ++failures;
                     });
    if (table.importText(R"([{"id":5},{"id":1}])", append) || table.rows() != tree || failures != 1)
        return 9;
    if (table.insertRows({first}) || table.insertRows({QVariantMap{{"id", 5}}, QVariantMap{{"id", 5.0}}}) ||
        table.rows() != tree || table.canUndo())
        return 10;
    if (!table.importText(R"([{"id":"1"}])", append) || table.rows().size() != 3 || failures != 1)
        return 11;
    if (!table.undo() || table.rows() != tree || !table.insertRows({QVariantMap{{"id", 5}}}, 2))
        return 12;
    if (!table.importText(R"([{"id":1}])", {{"type", "json"}}) || table.rows() != QVariantList{first})
        return 13;
    if (table.insertRows({QVariantMap{}}) || table.insertRows({QVariantMap{{"id", 0}}, QVariantMap{{"id", -0.0}}}))
        return 14;
    const qint64 large = qint64(1) << 53;
    if (!table.insertRows({QVariantMap{{"id", large}}, QVariantMap{{"id", large + 1}}}) ||
        table.insertRows({QVariantMap{{"id", large + 1}}}) || table.rows().size() != 3)
        return 15;
    table.setRowKey({});
    return table.insertRows({first, first}) && table.rows().size() == 5 ? 0 : 16;
}
