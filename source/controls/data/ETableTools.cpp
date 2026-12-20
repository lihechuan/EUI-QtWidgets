#include <QFileInfo>
#include <QFileDialog>

#include "EData.h"
#include "../../EDialog.h"
#include "../../EConfigProvider.h"

namespace EUI
{
namespace
{
EDialog *toolDialog(ETable *table, const QString &key, const QString &name)
{
    auto *dialog = new EDialog(table);
    dialog->setObjectName(name);
    dialog->setTitle(EConfigProvider::textFor(table, key));
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setShowCancelButton(false);
    dialog->setShowConfirmButton(false);
    return dialog;
}

void openFindDialog(ETable *table)
{
    auto *dialog = toolDialog(table, "TableFindReplace", "tableFindDialog");
    auto *body   = new EContainer(dialog);
    auto *find   = new EInput(body);
    auto *value  = new EInput(body);
    auto *exact  = new ECheckBox(body);
    auto *status = new EText(body);
    auto *tools  = new ESpace(body);
    auto *next   = new EButton(EConfigProvider::textFor(table, "TableFindNext"), tools);
    auto *all    = new EButton(EConfigProvider::textFor(table, "TableReplaceAll"), tools);
    find->setObjectName("tableFindInput");
    value->setObjectName("tableReplaceInput");
    find->setPlaceholderText(EConfigProvider::textFor(table, "TableFind"));
    value->setPlaceholderText(EConfigProvider::textFor(table, "TableReplace"));
    exact->setText(EConfigProvider::textFor(table, "TableCaseSensitive"));
    next->setStyleType(EStyle::Primary);
    all->setEnabled(table->editable());
    tools->addWidget(next);
    tools->addWidget(all);
    body->addWidget(find);
    body->addWidget(value);
    body->addWidget(exact);
    body->addWidget(tools);
    body->addWidget(status);
    dialog->setContent(body);
    auto search = [table, find, exact, status, index = -1, previous = QString()](bool reset) mutable
    {
        const auto query = find->text();
        const auto matches = table->findCells(query, {{"caseSensitive", exact->isChecked()}});
        status->setText(QString::number(matches.size()) + EConfigProvider::textFor(table, "TableMatches"));
        if (reset || previous != query)
            index = -1;
        previous = query;
        if (matches.isEmpty())
            return;
        index = (index + 1) % matches.size();
        const auto match = matches[index].toMap();
        table->selectCell(match.value("rowIndex").toInt(), match.value("columnIndex").toInt());
    };
    QObject::connect(next, &EButton::clicked, table, search);
    QObject::connect(find, &EInput::returnPressed, next, &EButton::click);
    QObject::connect(all,
                     &EButton::clicked,
                     table,
                     [table, find, value, exact, search]() mutable
                     {
                         const QPointer<ETable> guard(table);
                         table->replaceCells(find->text(), value->text(), {{"caseSensitive", exact->isChecked()}});
                         if (guard)
                             search(true);
                     });
    dialog->open();
}

void openChartDialog(ETable *table)
{
    auto *dialog = toolDialog(table, "TableChart", "tableChartDialog");
    auto *body   = new EContainer(dialog);
    auto *tools  = new ESpace(body);
    auto *labels = new ESelect(tools);
    auto *values = new ESelect(tools);
    auto *chart  = new EChart(body);
    QVariantList fields;
    for (const auto &raw : table->visibleColumns())
    {
        const auto column = raw.toMap();
        const auto field  = column.value("prop", column.value("property")).toString();
        if (!field.isEmpty())
            fields.append(QVariantMap{{"label", column.value("label", field)}, {"value", field}});
    }
    for (auto *input : {labels, values})
    {
        input->setFixedWidth(180);
        input->setOptions(fields);
        tools->addWidget(input);
    }
    if (!fields.isEmpty())
    {
        labels->setValue(fields.first().toMap().value("value"));
        values->setValue(fields.last().toMap().value("value"));
    }
    chart->setType(EChart::Bar);
    chart->setObjectName("tableChart");
    chart->setFixedHeight(280);
    body->addWidget(tools);
    body->addWidget(chart);
    dialog->setContent(body);
    dialog->resize(620, 420);
    const auto refresh = [table, labels, values, chart]
    { chart->setModel(table->chartData(labels->value().toString(), values->value().toString())); };
    QObject::connect(table, &ETable::rowsChanged, chart, refresh);
    QObject::connect(labels, &ESelect::valueChanged, chart, refresh);
    QObject::connect(values, &ESelect::valueChanged, chart, refresh);
    refresh();
    dialog->open();
}

void openFileDialog(ETable *table, const QString &action)
{
    const bool print  = action == "TablePrint";
    const bool load   = action == "TableImport";
    auto *dialog      = new QFileDialog(table, EConfigProvider::textFor(table, action));
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setAcceptMode(load ? QFileDialog::AcceptOpen : QFileDialog::AcceptSave);
    dialog->setFileMode(load ? QFileDialog::ExistingFile : QFileDialog::AnyFile);
    dialog->setDefaultSuffix(print ? "pdf" : "csv");
    dialog->setNameFilter(print ? "PDF (*.pdf)" : "CSV (*.csv);;TSV (*.tsv);;JSON (*.json);;HTML (*.html);;Excel XML (*.xml)");
    QObject::connect(dialog,
                     &QFileDialog::fileSelected,
                     table,
                     [table, action, load, print](const QString &path)
                     {
                         if (path.isEmpty())
                             return;
                         const auto url = QUrl::fromLocalFile(path);
                         const QVariantMap options{{"type", QFileInfo(path).suffix().toLower()}};
                         const QPointer<ETable> guard(table);
                         const bool ok = print ? table->printData(url)
                                         : load ? table->importData(url, options)
                                                : table->exportData(url, options);
                         if (guard && !ok)
                             emit table->operationFailed(action, path);
                     });
    dialog->open();
}
}

void ETable::createToolbar()
{
    auto *actions = new ESpace(m_toolbar);
    actions->setObjectName("tableToolbar");
    actions->setSize(6);
    actions->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    const auto add = [this, actions](const char *name, const char *key, const std::function<void()> &run)
    {
        auto *button = new ETextButton(EConfigProvider::textFor(this, key), actions);
        button->setObjectName(name);
        button->setProperty("textKey", QString::fromLatin1(key));
        actions->addWidget(button);
        connect(button, &ETextButton::clicked, this, run);
    };
    add("tableToolbarInsert", "TableAddRow", [this] { insertEmptyRow(); });
    add("tableToolbarRemove", "Delete", [this] { removeRows(m_selection.isEmpty() ? QVariantList{m_current} : m_selection); });
    add("tableToolbarValidate", "TableValidate", [this] { validate(); });
    add("tableToolbarConfirm", "Confirm", [this] { commitEdit(); });
    add("tableToolbarCancel", "Cancel", [this] { cancelEdit(); });
    add("tableToolbarUndo", "TableUndo", [this] { undo(); });
    add("tableToolbarRedo", "TableRedo", [this] { redo(); });
    add("tableToolbarFind", "TableFindReplace", [this] { openFindDialog(this); });
    add("tableToolbarImport", "TableImport", [this] { openFileDialog(this, "TableImport"); });
    add("tableToolbarExport", "TableExport", [this] { openFileDialog(this, "TableExport"); });
    add("tableToolbarPrint", "TablePrint", [this] { openFileDialog(this, "TablePrint"); });
    add("tableToolbarChart", "TableChart", [this] { openChartDialog(this); });
    add("tableToolbarReload", "TableReload", [this] { commitProxy("reload"); });
    add("tableToolbarSave", "TableSaveLayout", [this] { saveLayout(); });
    connect(this, &ETable::editStarted, this, &ETable::arrange);
    connect(this, &ETable::editClosed, this, &ETable::arrange);
    connect(this, &ETable::currentChange, this, &ETable::arrange);
    connect(this, &ETable::selectionKeysChanged, this, &ETable::arrange);
}

int ETable::toolbarHeight() const
{
    const int settings = m_showSettings ? 42 : 0;
    if (!m_showToolbar)
        return settings;
    const auto *actions = m_toolbar->findChild<ESpace *>("tableToolbar");
    if (!actions)
        return settings;
    return settings + 12 + actions->heightForWidth(qMax(0, width() - 2 * frameWidth() - 16));
}

void ETable::syncToolbar()
{
    const bool editing = !m_editing.isEmpty() && m_editConfig.value("mode") == "row";
    auto *actions      = m_toolbar->findChild<ESpace *>("tableToolbar");
    if (actions)
        actions->setVisible(m_showToolbar);
    if (m_showToolbar && actions)
    {
        const auto button = [actions](const char *name) { return actions->findChild<ETextButton *>(name); };
        button("tableToolbarInsert")->setVisible(m_editable);
        button("tableToolbarRemove")->setVisible(m_editable);
        button("tableToolbarRemove")->setEnabled(!m_selection.isEmpty() || !currentRowData().isEmpty());
        button("tableToolbarValidate")->setVisible(m_editable);
        button("tableToolbarConfirm")->setVisible(editing);
        button("tableToolbarCancel")->setVisible(editing);
        button("tableToolbarUndo")->setVisible(m_editable || m_rowDraggable);
        button("tableToolbarRedo")->setVisible(m_editable || m_rowDraggable);
        button("tableToolbarUndo")->setEnabled(canUndo());
        button("tableToolbarRedo")->setEnabled(canRedo());
        button("tableToolbarReload")->setVisible(bool(m_query));
        button("tableToolbarSave")->setVisible(!m_layoutKey.isEmpty());
        const int space = qMax(0, width() - 2 * frameWidth() - 16);
        actions->setGeometry(8, 6, space, actions->heightForWidth(space));
    }
    if (!m_showSettings)
        return;
    auto *count    = m_toolbar->findChild<EText *>("tableRowCount");
    auto *settings = m_toolbar->findChild<ETextButton *>("tableColumnSettings");
    const int top  = toolbarHeight() - 42;
    const int end  = width() - 2 * frameWidth() - 8 - settings->sizeHint().width();
    count->setText(EConfigProvider::textFor(this, "RowCount").arg(m_pagination ? total() : m_display.size()));
    count->setGeometry(16, top, qMax(0, end - 24), 42);
    settings->setGeometry(end, top + 9, settings->sizeHint().width(), 24);
}
}
