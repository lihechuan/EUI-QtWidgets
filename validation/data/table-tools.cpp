#include <QTest>
#include <QScrollBar>
#include <QHeaderView>
#include <QApplication>

#include "ETable.h"
#include "ETextButton.h"
#include "EPagination.h"

using namespace EUI;

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    ETable table;
    table.setAttribute(Qt::WA_DontShowOnScreen);
    table.resize(942, 450);
    table.setLocale(QLocale("zh_CN"));
    table.setRowKey("id");
    table.setColumnDefinitions({QVariantMap{{"prop", "id"}, {"label", "ID"}, {"editable", false}},
                                QVariantMap{{"prop", "name"}, {"label", "Name"}, {"editable", true}}});
    QVariantList rows;
    for (int i = 1; i <= 31; ++i)
        rows.append(QVariantMap{{"id", i}, {"name", QString("record %1").arg(i)}});
    table.setPagination(true);
    table.setRows(rows);
    table.setShowColumnSettings(true);
    table.show();
    QTest::qWait(20);
    int failures = 0;
    const auto check = [&](bool ok, const char *message)
    {
        if (!ok)
        {
            qWarning() << message;
            ++failures;
        }
    };
    auto *settings = table.findChild<EButton *>("tableColumnSettings");
    check(settings && settings->isVisible(), "Missing column settings");
    check(!table.findChild<EButton *>("tableToolbarUndo"), "Hidden toolbar was created");
    auto *pager = table.paginationWidget();
    check(pager && pager->pageLayout().contains("sizes"), "Missing page size");
    pager->setPageSize(20);
    check(table.pageSize() == 20 && table.rowCount() == 20, "Page size not synchronized");
    pager->setPage(2);
    check(table.page() == 2 && table.rowCount() == 11, "Page change not synchronized");
    table.setPage(1);
    table.setEditable(true);
    table.setShowToolbar(true);
    QTest::qWait(30);
    auto *add    = table.findChild<ETextButton *>("tableToolbarInsert");
    auto *undo   = table.findChild<ETextButton *>("tableToolbarUndo");
    auto *redo   = table.findChild<ETextButton *>("tableToolbarRedo");
    auto *remove = table.findChild<ETextButton *>("tableToolbarRemove");
    check(add && undo && redo && remove, "Missing table actions");
    if (failures)
        return 1;
    check(add->text() == QStringLiteral("新增行") && !remove->isEnabled() && !undo->isEnabled(), "Initial actions");
    check(table.horizontalHeader()->y() == table.frameWidth() + 86, "Tools and column settings overlap");
    check(table.viewport()->width() == table.width() - 2 * table.frameWidth(), "Scroll bar narrowed the table");
    auto *scroll = table.verticalScrollBar();
    scroll->setValue(scroll->maximum());
    check(table.rowViewportPosition(19) + table.rowHeight(19) == table.viewport()->height(), "Last row clipped");
    scroll->setValue(0);
    add->click();
    check(table.rows().size() == 32 && undo->isEnabled(), "Insertion or undo state");
    undo->click();
    check(table.rows() == rows && redo->isEnabled(), "Undo or redo state");
    redo->click();
    check(table.rows().size() == 32, "Redo");
    table.setSelectionKeys({2, 3});
    check(remove->isEnabled(), "Remove not enabled");
    remove->click();
    check(table.rows().size() == 30, "Remove selected rows");
    table.setLocale(QLocale("en_US"));
    table.resize(480, 540);
    QTest::qWait(20);
    check(!add->text().contains(QStringLiteral("新增")) && add->text() != "TableAddRow", "Locale change");
    check(table.horizontalHeader()->y() > 86, "Narrow toolbar did not wrap");
    check(!pager->pageLayout().contains("jumper"), "Narrow pagination");
    table.setEditable(false);
    check(!add->isVisible() && !undo->isVisible(), "Read-only actions");
    table.setShowToolbar(false);
    check(!add->isVisible() && settings->isVisible(), "Settings must remain independent");
    table.setShowColumnSettings(false);
    check(table.horizontalHeader()->y() == table.frameWidth(), "Hidden toolbar left a gap");
    table.setStripe(true);
    table.setBorderMode("full");
    table.setColumnDefinitions({QVariantMap{{"type", "selection"}, {"width", 48}},
                                QVariantMap{{"prop", "name"}, {"label", "Name"}, {"sortable", true}}});
    table.setSelectionKeys({});
    table.setPage(1);
    QTest::qWait(20);
    const auto header = table.horizontalHeader()->viewport()->grab().toImage();
    const auto body = table.viewport()->grab().toImage();
    check(header.pixelColor(60, 10) == QColor("#f5f7fa"), "Table header background");
    check(body.pixelColor(47, 10) == QColor("#dcdfe6"), "Missing column border");
    check(body.pixelColor(60, 10) != body.pixelColor(60, 10 + table.rowHeight(0)), "Missing alternating row");
    QTest::mouseClick(table.viewport(), Qt::LeftButton, Qt::NoModifier, table.visualRect(table.model()->index(0, 0)).center());
    check(table.selectionKeys().size() == 1 && table.item(0, 0)->checkState() == Qt::Checked, "Centered check box");
    return failures ? 1 : 0;
}
