#include <QFile>
#include <QFileInfo>
#include <QApplication>
#include <QTemporaryDir>

#include "ETable.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QTemporaryDir directory;
    if (!directory.isValid())
        return 1;

    EUI::ETable table;
    table.setRowKey({});
    table.setColumns({"name"});
    table.setRows({QVariantMap{{"name", "Alice"}}});
    const auto url = QUrl::fromLocalFile(directory.filePath("rows #1.csv"));
    if (!table.exportData(url))
        return 2;
    const auto contents = [&]()
    {
        QFile file(url.toLocalFile());
        return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
    };
    const auto original = contents();
    if (original != "name\r\nAlice")
        return 3;
    for (const auto &suffix : {"?version=2", "#copy"})
    {
        const QUrl invalid(url.toString() + suffix);
        if (table.importData(invalid) || table.exportData(invalid) || table.printData(invalid) ||
            contents() != original)
            return 7;
    }

    const QVariantMap unsupported{{"type", "unknown"}};
    const auto missing   = QUrl::fromLocalFile(directory.filePath("new.txt"));
    const bool overwrote = table.exportData(url, unsupported);
    const bool created   = table.exportData(missing, unsupported);
    if (overwrote || created || contents() != original || QFileInfo::exists(missing.toLocalFile()))
    {
        qCritical("An unsupported export format changed a destination or reported success");
        return 4;
    }

    if (!table.exportData(url, {{"header", false}, {"data", QVariantList()}}) ||
        !QFileInfo::exists(url.toLocalFile()) || !contents().isEmpty())
        return 5;
    return table.exportData(url) && contents() == original ? 0 : 6;
}
