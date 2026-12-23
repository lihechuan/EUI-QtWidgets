#include <QLabel>
#include <QSpinBox>
#include <QKeyEvent>
#include <QScroller>
#include <QTableView>
#include <QGridLayout>
#include <QHeaderView>
#include <QListWidget>
#include <QScrollArea>
#include <QWheelEvent>
#include <QFontComboBox>
#include <QFontDatabase>
#include <QSignalBlocker>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>

#include "EFormControls.h"
#include "EFieldSelectors.h"
#include "../effects/EEffects.h"

namespace EUI
{
ECascaderPanel::ECascaderPanel(QWidget *parent) : QWidget(parent)
{
    m_cascader = new ECascader(this);
    m_cascader->hide();
    m_cascader->setPopupContent(nullptr);
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    auto *scroll = new QScrollArea(this);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidget(m_cascader->m_columns);
    m_cascader->m_columns->show();
    layout->addWidget(scroll);
    setMinimumHeight(250);
    connect(m_cascader, &ECascader::valueChanged, this, &ECascaderPanel::valueChanged);
    connect(m_cascader, &ECascader::nodesChanged, m_cascader, &ECascader::rebuildColumns);
    m_cascader->rebuildColumns();
}
ECascader *ECascaderPanel::controller() const
{
    return m_cascader;
}
QVariant ECascaderPanel::value() const
{
    return m_cascader->value();
}
void ECascaderPanel::clearSelection()
{
    m_cascader->clearSelection();
}
void ECascaderPanel::setValue(const QVariant &value)
{
    m_cascader->setValue(value);
}
void ECascaderPanel::setOptions(const QVariantList &options)
{
    m_cascader->setOptions(options);
}
void ECascaderPanel::setMultiple(bool multiple)
{
    m_cascader->setMultiple(multiple);
    m_cascader->rebuildColumns();
}
bool ECascaderPanel::selectLevel(int level, int index)
{
    return m_cascader->selectLevel(level, index);
}
int ECascaderPanel::checkedState(const QVariantList &path) const
{
    return m_cascader->checkedState(path);
}
bool ECascaderPanel::commitPath(const QVariantList &path)
{
    return m_cascader->commitPath(path);
}
bool ECascaderPanel::checkPath(const QVariantList &path, bool checked)
{
    return m_cascader->checkPath(path, checked);
}

EFontPicker::EFontPicker(QWidget *parent) : QWidget(parent)
{
    auto *box = new QGridLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    m_family = new QFontComboBox(this);
    m_family->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    m_family->setMinimumWidth(100);
    m_size = new QSpinBox(this);
    m_size->setRange(1, 512);
    m_size->setSuffix(" pt");
    m_weight = new QComboBox(this);
    m_weight->addItem(EConfigProvider::textFor(this, "FontLight"), int(QFont::Light));
    m_weight->addItem(EConfigProvider::textFor(this, "FontNormal"), int(QFont::Normal));
    m_weight->addItem(EConfigProvider::textFor(this, "FontDemiBold"), int(QFont::DemiBold));
    m_weight->addItem(EConfigProvider::textFor(this, "FontBold"), int(QFont::Bold));
    m_weight->addItem(EConfigProvider::textFor(this, "FontBlack"), int(QFont::Black));
    m_italic = new ESwitch(this);
    m_italic->setToolTip(EConfigProvider::textFor(this, "FontItalic"));
    m_sample = new QLabel("Aa Bb 0123", this);
    m_sample->setTextFormat(Qt::PlainText);
    m_sample->setAlignment(Qt::AlignCenter);
    m_sample->setMinimumHeight(48);
    m_sample->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Expanding);
    box->addWidget(m_family, 0, 0);
    box->addWidget(m_size, 0, 1);
    box->addWidget(m_weight, 0, 2);
    box->addWidget(m_italic, 0, 3);
    box->addWidget(m_sample, 1, 0, 1, 4);
    box->setColumnStretch(0, 1);
    connect(m_family, &QFontComboBox::currentFontChanged, this, &EFontPicker::refresh);
    connect(m_size, qOverload<int>(&QSpinBox::valueChanged), this, &EFontPicker::refresh);
    connect(m_weight, qOverload<int>(&QComboBox::currentIndexChanged), this, &EFontPicker::refresh);
    connect(m_italic, &QCheckBox::toggled, this, &EFontPicker::refresh);
    setValue(font());
}
QLabel *EFontPicker::preview() const
{
    return m_sample;
}
QFont EFontPicker::value() const
{
    return m_sample->font();
}
void EFontPicker::setSample(const QString &text)
{
    m_sample->setText(text);
}
void EFontPicker::setValue(const QFont &font)
{
    {
        const QSignalBlocker family(m_family), size(m_size), weight(m_weight), italic(m_italic);
        m_family->setCurrentFont(font);
        m_size->setValue(font.pointSize() > 0 ? font.pointSize() : 12);
        int index = m_weight->findData(int(font.weight()));
        if (index < 0)
        {
            m_weight->addItem(QString::number(int(font.weight())), int(font.weight()));
            index = m_weight->count() - 1;
        }
        m_weight->setCurrentIndex(index);
        m_italic->setChecked(font.italic());
    }
    refresh();
}
bool EFontPicker::choose(const QString &family, int points, int weight, bool italic)
{
    if (family.trimmed().isEmpty() || m_family->findText(family) < 0 || points < m_size->minimum() ||
        points > m_size->maximum() || weight < int(QFont::Thin) || weight > int(QFont::Black))
        return false;
    setValue(QFont(family, points, weight, italic));
    return true;
}
void EFontPicker::refresh()
{
    const auto chosen = QFont(
        m_family->currentFont().family(), m_size->value(), m_weight->currentData().toInt(), m_italic->isChecked());
    if (m_sample->font() == chosen)
        return;
    m_sample->setFont(chosen);
    emit valueChanged(chosen);
}

EMultiColumnSelect::EMultiColumnSelect(QWidget *parent) : QComboBox(parent)
{
    setEditable(true);
    setInsertPolicy(NoInsert);
    setCompleter(nullptr);
    m_source = new QStandardItemModel(this);
    m_filter = new QSortFilterProxyModel(this);
    m_filter->setFilterKeyColumn(-1);
    m_filter->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_filter->setSourceModel(m_source);
    setModel(m_filter);
    auto *table = new QTableView(this);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->hide();
    table->setShowGrid(false);
    setView(table);
    connect(this, qOverload<int>(&QComboBox::activated), this, &EMultiColumnSelect::selectRow);
    connect(lineEdit(), &QLineEdit::textEdited, this, &EMultiColumnSelect::setQuery);
}
QVariant EMultiColumnSelect::value() const
{
    return m_row.value(m_key);
}
QVariantList EMultiColumnSelect::columns() const
{
    return m_columns;
}
QVariantList EMultiColumnSelect::rows() const
{
    return m_rows;
}
QVariantMap EMultiColumnSelect::currentRow() const
{
    return m_row;
}
void EMultiColumnSelect::setRows(const QVariantList &rows)
{
    m_rows = rows;
    rebuild();
}
void EMultiColumnSelect::setColumns(const QVariantList &columns)
{
    m_columns = columns;
    rebuild();
}
void EMultiColumnSelect::setLabelRole(const QString &role)
{
    m_label = role;
    rebuild();
}
void EMultiColumnSelect::setValueRole(const QString &role)
{
    m_key = role;
    rebuild();
}
void EMultiColumnSelect::setQuery(const QString &query)
{
    const QSignalBlocker block(this);
    m_filter->setFilterFixedString(query);
    setEditText(query);
}
void EMultiColumnSelect::rebuild()
{
    const auto before = value();
    m_source->clear();
    QStringList labels;
    int width = 0;
    int main  = 0;
    for (const auto &entry : m_columns)
    {
        const auto spec = entry.toMap();
        if (spec.value("key").toString() == m_label)
            main = labels.size();
        labels << spec.value("label", spec.value("key")).toString();
    }
    m_source->setHorizontalHeaderLabels(labels);
    for (const auto &entry : m_rows)
    {
        const auto record = entry.toMap();
        if (!record.contains(m_key))
            continue;
        QList<QStandardItem *> cells;
        for (const auto &col : m_columns)
        {
            auto *item = new QStandardItem(record.value(col.toMap().value("key").toString()).toString());
            item->setData(record, Qt::UserRole);
            item->setEnabled(!record.value("disabled").toBool());
            cells.append(item);
        }
        if (!cells.isEmpty())
            m_source->appendRow(cells);
    }
    setModelColumn(main);
    auto *table = qobject_cast<QTableView *>(view());
    for (int col = 0; col < m_columns.size(); ++col)
    {
        const int size = qBound(40, m_columns.at(col).toMap().value("width", 120).toInt(), 1200);
        table->setColumnWidth(col, size);
        width += size;
    }
    table->setMinimumWidth(qMin(width + 24, 1200));
    setValue(before);
}
void EMultiColumnSelect::setValue(const QVariant &value)
{
    setQuery({});
    for (int i = 0; value.isValid() && i < count(); ++i)
    {
        const auto candidate = itemData(i).toMap().value(m_key);
        if (candidate.userType() == value.userType() && candidate == value && selectRow(i))
            return;
    }
    const bool changed = !m_row.isEmpty();
    m_row.clear();
    setCurrentIndex(-1);
    clearEditText();
    if (changed)
        emit valueChanged({});
}
bool EMultiColumnSelect::selectRow(int index)
{
    const auto record = itemData(index).toMap();
    if (!isEnabled() || record.isEmpty() || record.value("disabled").toBool())
        return false;
    const bool changed = record != m_row;
    m_row              = record;
    setCurrentIndex(index);
    setEditText(m_row.value(m_label).toString());
    hidePopup();
    if (changed)
        emit valueChanged(value());
    return true;
}
void EMultiColumnSelect::showPopup()
{
    if (currentText() == m_row.value(m_label).toString())
    {
        const auto text = currentText();
        setQuery({});
        setEditText(text);
    }
    QComboBox::showPopup();
    int row = currentIndex();
    if (row < 0 || itemData(row).toMap().value("disabled").toBool())
    {
        row = 0;
        while (row < count() && itemData(row).toMap().value("disabled").toBool())
            ++row;
    }
    if (row < count())
        view()->setCurrentIndex(model()->index(row, modelColumn()));
}

EWheelPicker::EWheelPicker(QWidget *parent) : QWidget(parent)
{
    auto *box = new QHBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
}
QVariantList EWheelPicker::value() const
{
    return m_value;
}
void EWheelPicker::setColumns(const QVariantList &columns)
{
    m_columns = columns;
    m_sources.clear();
    qDeleteAll(m_lists);
    m_lists.clear();
    for (int column = 0; column < m_columns.size(); ++column)
    {
        auto *list = new QListWidget(this);
        list->setMinimumWidth(48);
        list->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Expanding);
        list->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
        list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        list->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        list->setFixedHeight(162);
        list->installEventFilter(this);
        list->viewport()->installEventFilter(this);
        QScroller::grabGesture(list->viewport(), QScroller::TouchGesture);
        auto *scroller = QScroller::scroller(list->viewport());
        scroller->setSnapPositionsY(0, 32);
        connect(scroller,
                &QScroller::stateChanged,
                list,
                [this, list, column](QScroller::State state)
                {
                    if (state != QScroller::Inactive)
                        return;
                    const int index = list->indexAt(list->viewport()->rect().center()).row() - 2;
                    if (!select(column, index))
                        list->scrollToItem(list->currentItem(), QAbstractItemView::PositionAtCenter);
                });
        connect(list,
                &QListWidget::itemClicked,
                this,
                [this, list, column](QListWidgetItem *item) { select(column, list->row(item) - 2); });
        layout()->addWidget(list);
        m_lists.append(list);
    }
    resolve(m_value);
}
void EWheelPicker::setColumnSource(int column, std::function<QVariantList(const QVariantList &)> source)
{
    if (column < 0 || column >= m_lists.size())
        return;
    if (source)
        m_sources.insert(column, std::move(source));
    else
        m_sources.remove(column);
    resolve(m_value);
}
void EWheelPicker::setValue(const QVariantList &requested)
{
    resolve(requested);
}
void EWheelPicker::resolve(const QVariantList &requested)
{
    QVariantList next;
    for (int column = 0; column < m_lists.size(); ++column)
    {
        auto *list = m_lists.at(column);
        const QSignalBlocker block(list);
        const auto options = m_sources.contains(column) ? m_sources.value(column)(next) : m_columns.at(column).toList();
        list->clear();
        int current = -1;
        for (int i = -2; i < options.size() + 2; ++i)
        {
            const auto raw    = options.value(i);
            const auto option = raw.toMap();
            const auto value  = option.value("value", raw);
            auto *item        = new QListWidgetItem(option.value("label", value).toString(), list);
            item->setSizeHint(QSize(40, 32));
            item->setTextAlignment(Qt::AlignCenter);
            item->setData(Qt::UserRole, value);
            if (!raw.isValid() || option.value("disabled").toBool())
                item->setFlags(Qt::NoItemFlags);
            else if (current < 0 ||
                     (requested.value(column).userType() == value.userType() && requested.value(column) == value))
                current = i;
        }
        if (current >= 0)
        {
            list->setCurrentRow(current + 2);
            list->scrollToItem(list->currentItem(), QAbstractItemView::PositionAtCenter);
            next.append(list->currentItem()->data(Qt::UserRole));
        }
        else
            next.append(QVariant());
    }
    if (next == m_value)
        return;
    m_value = next;
    emit valueChanged(m_value);
}
bool EWheelPicker::select(int column, int row)
{
    if (!isEnabled() || column < 0 || column >= m_lists.size() || row < 0)
        return false;
    auto *item = m_lists.at(column)->item(row + 2);
    if (!item || !(item->flags() & Qt::ItemIsEnabled))
        return false;
    auto next    = m_value;
    next[column] = item->data(Qt::UserRole);
    resolve(next);
    return true;
}
bool EWheelPicker::step(int column, int delta)
{
    if (!delta || column < 0 || column >= m_lists.size())
        return false;
    auto *list          = m_lists.at(column);
    const int direction = delta > 0 ? 1 : -1;
    int index           = list->currentRow() - 2;
    do
    {
        index += direction;
        if (index < 0 || index >= list->count() - 4)
            return false;
        if (list->item(index + 2)->flags() & Qt::ItemIsEnabled)
            delta -= direction;
    } while (delta);
    return select(column, index);
}
bool EWheelPicker::eventFilter(QObject *target, QEvent *event)
{
    if (event->type() == QEvent::Wheel || event->type() == QEvent::KeyPress)
    {
        for (int i = 0; i < m_lists.size(); ++i)
        {
            auto *list = m_lists.at(i);
            if (target != list && target != list->viewport())
                continue;
            if (event->type() == QEvent::Wheel)
            {
                const auto delta = static_cast<QWheelEvent *>(event)->angleDelta().y();
                if (delta)
                    step(i, delta > 0 ? -1 : 1);
                return true;
            }
            const int key = static_cast<QKeyEvent *>(event)->key();
            if (key == Qt::Key_Up || key == Qt::Key_Down)
            {
                step(i, key == Qt::Key_Up ? -1 : 1);
                return true;
            }
        }
    }
    return QWidget::eventFilter(target, event);
}
}
