#include <QFile>
#include <QMenu>
#include <cmath>
#include <memory>
#include <QPainter>
#include <QPrinter>
#include <QKeyEvent>
#include <QSaveFile>
#include <QSettings>
#include <algorithm>
#include <stdexcept>
#include <QClipboard>
#include <QDropEvent>
#include <QHelpEvent>
#include <QPdfWriter>
#include <QScrollBar>
#include <QDataStream>
#include <QHeaderView>
#include <QMouseEvent>
#include <QApplication>
#include <QPrinterInfo>
#include <QJsonDocument>
#include <QTextDocument>
#include <QRegularExpression>
#include <QStyledItemDelegate>

#include "EData.h"
#include "../../EIcons.h"
#include "EItemViewEmpty_p.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../feedback/EFeedback.h"
#include "../form/EFormControls.h"
#include "../form/EPickerFormats.h"
#include "../../style/EControlStyle.h"
#include "../form/EChoiceItemDelegate.h"

namespace EUI
{
namespace
{
bool isTableFile(const QUrl &url)
{
    return url.isValid() && url.isLocalFile() && !url.hasQuery() && !url.hasFragment();
}
bool supportsTableFormat(const QString &type)
{
    static const QStringList formats{"csv", "tsv", "txt", "json", "matrix", "html", "xml"};
    return formats.contains(type);
}
QVariant valueAt(const QVariant &source, const QString &path)
{
    QVariant result = source;
    for (const auto &part : path.split('.'))
    {
        if (result.userType() == QMetaType::QVariantList || result.userType() == QMetaType::QStringList)
        {
            bool valid      = false;
            const int index = part.toInt(&valid);
            if (!valid)
                return {};
            result = result.toList().value(index);
        }
        else
            result = result.toMap().value(part);
    }
    return result;
}
bool setValueAt(QVariantMap &source, const QString &path, const QVariant &value)
{
    const auto parts = path.split('.');
    if (parts.isEmpty())
        return false;
    QList<QVariantMap> parents;
    auto current = source;
    for (int index = 0; index < parts.size(); ++index)
    {
        if (parts[index].isEmpty() || QStringList{"__proto__", "constructor", "prototype"}.contains(parts[index]))
            return false;
        if (index + 1 < parts.size())
        {
            const auto existing = current.value(parts[index]);
            if (existing.isValid() && !existing.isNull() && existing.userType() != QMetaType::QVariantMap)
                return false;
            parents.append(current);
            current = existing.toMap();
        }
    }
    current[parts.last()] = value;
    for (int index = parts.size() - 2; index >= 0; --index)
    {
        auto parent          = parents[index];
        parent[parts[index]] = current;
        current              = parent;
    }
    source = current;
    return true;
}
QString identity(const QVariant &value)
{
    QByteArray bytes;
    QDataStream stream(&bytes, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_15);
    stream << value;
    return QString::fromLatin1(bytes.toBase64());
}
bool isNumber(const QVariant &value)
{
    const int type = value.userType();
    return type == QMetaType::Int || type == QMetaType::UInt || type == QMetaType::LongLong ||
           type == QMetaType::ULongLong || type == QMetaType::Float || type == QMetaType::Double;
}
bool same(const QVariant &left, const QVariant &right)
{
    return (left.userType() == right.userType() || isNumber(left) && isNumber(right)) && left == right;
}
bool contains(const QVariantList &values, const QVariant &value)
{
    for (const auto &candidate : values)
        if (same(candidate, value))
            return true;
    return false;
}
bool validRowKeys(const QVariantList &entries, const QVariantList &existing)
{
    QHash<double, QVariantList> numbers;
    QHash<QString, QVariantList> keys;
    const auto bucket = [&](const QVariant &key) -> QVariantList &
    {
        // JSON and native rows can use different numeric types. Keep exact values for large integer IDs.
        return isNumber(key) ? numbers[key.toDouble()] : keys[identity(key)];
    };
    for (const auto &raw : existing)
    {
        const auto key = raw.toMap().value("key");
        bucket(key).append(key);
    }
    for (const auto &raw : entries)
    {
        const auto key = raw.toMap().value("key");
        auto &matches  = bucket(key);
        if (!key.isValid() || contains(matches, key))
            return false;
        matches.append(key);
    }
    return true;
}
int compare(const QVariant &left, const QVariant &right)
{
    const bool lm =
        !left.isValid() || left.isNull() || left.userType() == QMetaType::Double && std::isnan(left.toDouble());
    const bool rm =
        !right.isValid() || right.isNull() || right.userType() == QMetaType::Double && std::isnan(right.toDouble());
    if (lm || rm)
        return lm == rm ? 0 : lm ? 1 : -1;
    const bool ln = isNumber(left), rn = isNumber(right);
    if (ln && rn)
        return left.toDouble() < right.toDouble() ? -1 : left.toDouble() > right.toDouble() ? 1 : 0;
    if (ln || rn)
        return ln ? -1 : 1;
    return QString::localeAwareCompare(left.toString(), right.toString());
}
QString field(const QVariantMap &column)
{
    return column.value("prop", column.value("property")).toString();
}
QVariantList flatRows(const QVariantList &rows, const QString &children, const QString &rowKey)
{
    struct Frame
    {
        QVariantList rows;
        QVariantList path;
        int parent;
        int index;
        bool disabled;
    };
    QList<Frame> stack{{rows, {}, -1, 0, false}};
    QVariantList result;
    int childIndex = rows.size();
    while (!stack.isEmpty())
    {
        auto &frame = stack.last();
        if (frame.index >= frame.rows.size())
        {
            stack.removeLast();
            continue;
        }
        const int index = frame.index++;
        const auto raw  = frame.rows[index];
        if (raw.userType() != QMetaType::QVariantMap)
            continue;
        const auto row      = raw.toMap();
        const auto path     = frame.path + QVariantList{index};
        const int source    = frame.parent < 0 ? index : childIndex++;
        const auto key      = rowKey.isEmpty() ? QVariant(source) : valueAt(row, rowKey);
        const int position  = result.size();
        const bool disabled = frame.disabled || row.value("disabled").toBool();
        result.append(QVariantMap{{"row", row},
                                  {"key", key},
                                  {"index", source},
                                  {"path", path},
                                  {"level", frame.path.size()},
                                  {"parent", frame.parent},
                                  {"treeIndex", position},
                                  {"disabled", disabled}});
        const auto child = EPickerFormats::list(row.value(children));
        if (!child.isEmpty())
            stack.append({child, path, position, 0, disabled});
    }
    return result;
}
class TableItem : public QTableWidgetItem
{
public:
    QVariant data(int role) const override
    {
        return role == Qt::EditRole ? QTableWidgetItem::data(Qt::UserRole + 3) : QTableWidgetItem::data(role);
    }
};
bool tableColumnBorder(const QString &mode, const QVariantMap &column)
{
    const auto fixed = column.value("fixed");
    return mode == "full" || mode == "inner" || (fixed.userType() == QMetaType::Bool && fixed.toBool()) ||
           fixed.toString() == "left" || fixed.toString() == "right";
}
QRect tableCheckRect(const QRect &box)
{
    return QRect(box.x() + qMax(0, box.width() / 2 - 16), box.y() + box.height() / 2 - 7, 14, 14);
}
void drawTableCheck(QPainter &painter, const QRect &box, Qt::CheckState state, bool enabled)
{
    const auto tokens = EControlStyle::tokens();
    const auto check  = tableCheckRect(box);
    const bool on     = state != Qt::Unchecked;
    const auto accent = EControlStyle::seed(1);
    EControlStyle::drawSurface(painter,
                               check,
                               3,
                               on ? accent : enabled ? tokens.surface : tokens.surfaceDisabled,
                               !enabled ? tokens.borderDisabled : on ? accent : tokens.border);
    if (on)
        EControlStyle::drawIcon(painter,
                                check,
                                int(state == Qt::Checked ? EIcons::IconType::CHECK : EIcons::IconType::MINUS),
                                enabled ? Qt::white : tokens.textDisabled,
                                14);
}
void drawTableText(QPainter &painter, const QRect &box, int align, const QString &text)
{
    if (box.width() <= 0 || text.isEmpty())
        return;
    EControlStyle::drawText(painter, box, align | Qt::AlignVCenter, painter.fontMetrics().elidedText(text, Qt::ElideRight, box.width()));
}
class TableHeader : public QHeaderView
{
public:
    int rowHeight = 44;
    int depth     = 1;
    QVariantList columns;
    QVariantList groups;
    explicit TableHeader(QWidget *parent) : QHeaderView(Qt::Horizontal, parent)
    {
        setSectionsClickable(true);
        viewport()->setAutoFillBackground(false);
    }
    QSize sizeHint() const override
    {
        auto hint = QHeaderView::sizeHint();
        hint.setHeight(rowHeight * depth);
        return hint;
    }

protected:
    void paintSection(QPainter *painter, const QRect &rect, int section) const override
    {
        if (section < 0 || section >= columns.size())
            return;
        const auto column = columns[section].toMap();
        const int level   = column.value("_level").toInt();
        const QRect box(
            rect.x(), rect.y() + level * rowHeight, rect.width(), qMax(rowHeight, rect.height() - level * rowHeight));
        painter->save();
        const auto mode     = property("euiBorderMode").toString();
        const auto tokens   = EControlStyle::tokens();
        const auto accent   = EControlStyle::seed(1);
        const auto order    = column.value("_sortOrder").toString();
        const bool sortable = column.value("sortable").toBool();
        const bool filter   = !EPickerFormats::list(column.value("filters")).isEmpty();
        painter->fillRect(rect, tokens.surfaceHover);
        if (tableColumnBorder(mode, column))
            painter->fillRect(box.right(), box.y(), 1, box.height(), tokens.border);
        painter->fillRect(box.x(), box.bottom(), box.width(), 1, tokens.border);
        if (column.value("type") == "selection")
            drawTableCheck(*painter, box, Qt::CheckState(property("selectionState").toInt()), isEnabled());
        else
        {
            auto labelFont = font();
            labelFont.setBold(true);
            painter->setFont(labelFont);
            painter->setPen(!isEnabled() ? tokens.textDisabled : order.isEmpty() ? tokens.textRegular : accent);
            const auto align = column.value("headerAlign", column.value("align")).toString();
            const int right  = 16 + (sortable ? 18 : 0) + (filter ? 26 : 0);
            drawTableText(*painter,
                          box.adjusted(16, 0, -right, 0)
                              .translated(property("euiColumnTextOffsets").toList().value(section).toInt(), 0),
                          align == "right" ? Qt::AlignRight : align == "center" ? Qt::AlignHCenter : Qt::AlignLeft,
                          column.value("label", field(column)).toString());
            if (sortable)
            {
                const QRect up(box.right() - (filter ? 47 : 21), box.y() + box.height() / 2 - 8, 8, 8);
                EControlStyle::drawIcon(*painter,
                                        up,
                                        int(EIcons::IconType::CHEVRON_UP),
                                        isEnabled() && order == "ascending" ? accent : tokens.textDisabled,
                                        8);
                EControlStyle::drawIcon(*painter,
                                        up.translated(0, 8),
                                        int(EIcons::IconType::CHEVRON_DOWN),
                                        isEnabled() && order == "descending" ? accent : tokens.textDisabled,
                                        8);
            }
            if (filter)
                EControlStyle::drawIcon(*painter,
                                        QRect(box.right() - 22, box.y() + box.height() / 2 - 7, 14, 14),
                                        int(EIcons::IconType::FUNNEL),
                                        tokens.textRegular,
                                        14);
        }
        painter->restore();
    }
    void paintEvent(QPaintEvent *event) override
    {
        QHeaderView::paintEvent(event);
        QPainter painter(viewport());
        if (!count())
        {
            const auto tokens = EControlStyle::tokens();
            const auto area   = viewport()->rect();
            EControlStyle::drawSurface(painter, area, 7, tokens.surfaceHover);
            painter.fillRect(
                0, area.height() / 2, area.width(), area.height() - area.height() / 2, tokens.surfaceHover);
            painter.fillRect(0, area.height() - 1, area.width(), 1, tokens.border);
        }
        for (const auto &raw : groups)
        {
            const auto group = raw.toMap();
            const auto keys  = group.value("keys").toStringList();
            int left = INT_MAX, right = -1;
            for (int index = 0; index < columns.size(); ++index)
                if (!isSectionHidden(index) && keys.contains(columns[index].toMap().value("_key").toString()))
                {
                    left  = qMin(left, sectionViewportPosition(index));
                    right = qMax(right, sectionViewportPosition(index) + sectionSize(index));
                }
            if (right <= left)
                continue;
            const QRect box(left, group.value("level").toInt() * rowHeight, right - left, rowHeight);
            const auto tokens = EControlStyle::tokens();
            painter.fillRect(box, tokens.surfaceHover);
            auto groupFont = font();
            groupFont.setBold(true);
            painter.setFont(groupFont);
            painter.setPen(isEnabled() ? tokens.textPrimary : tokens.textDisabled);
            drawTableText(painter, box.adjusted(16, 0, -16, 0), Qt::AlignLeft,
                          group.value("column").toMap().value("label").toString());
        }
    }
};
class TableDelegate : public EChoiceItemDelegate
{
public:
    explicit TableDelegate(ETable *table) : EChoiceItemDelegate(table), m_table(table) {}
    bool editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option,
                     const QModelIndex &index) override
    {
        if (event->type() != QEvent::MouseButtonPress && event->type() != QEvent::MouseButtonRelease &&
            event->type() != QEvent::MouseButtonDblClick)
            return EChoiceItemDelegate::editorEvent(event, model, option, index);
        if (index.data(Qt::UserRole + 2).toMap().value("type") != "selection")
            return EChoiceItemDelegate::editorEvent(event, model, option, index);
        auto *mouse = static_cast<QMouseEvent *>(event);
        if (mouse->button() != Qt::LeftButton || !(option.state & QStyle::State_Enabled) ||
            !(index.flags() & Qt::ItemIsUserCheckable) ||
            !tableCheckRect(option.rect).adjusted(-5, -6, 12, 6).contains(mouse->pos()))
            return false;
        return event->type() != QEvent::MouseButtonRelease ||
               model->setData(index, index.data(Qt::CheckStateRole) == Qt::Checked ? Qt::Unchecked : Qt::Checked,
                              Qt::CheckStateRole);
    }
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override
    {
        const auto column = index.data(Qt::UserRole + 2).toMap();
        if (!m_table || column.isEmpty())
        {
            EChoiceItemDelegate::paint(painter, option, index);
            return;
        }
        QStyleOptionViewItem item(option);
        initStyleOption(&item, index);
        const auto tokens  = EControlStyle::tokens();
        const auto &box    = item.rect;
        const bool enabled = item.state & QStyle::State_Enabled;
        const auto mode    = m_table->horizontalHeader()->property("euiBorderMode").toString();
        const auto type    = column.value("type").toString();
        auto fill          = tokens.surface;
        if (type == "group" || (enabled && item.state & QStyle::State_Selected) ||
            (enabled && m_table->selectionBehavior() == QAbstractItemView::SelectItems &&
             m_table->currentIndex().row() == index.row()))
            fill = EControlStyle::mix(tokens.surface, EControlStyle::seed(1), ETheme::instance()->dark() ? .2 : .1);
        else if (enabled && item.state & QStyle::State_MouseOver)
            fill = tokens.surfaceHover;
        else if (m_table->alternatingRowColors() && index.row() % 2)
            fill = EControlStyle::mix(tokens.surface, tokens.surfaceHover, qRound(.45 * 255) / 255.);
        painter->save();
        painter->fillRect(box, item.backgroundBrush.style() == Qt::NoBrush ? QBrush(fill) : item.backgroundBrush);
        if (tableColumnBorder(mode, column))
            painter->fillRect(box.right(), box.y(), 1, box.height(), tokens.border);
        if (mode != "none" && mode != "outer" && index.row() + 1 < index.model()->rowCount() &&
            !m_table->isRowHidden(index.row() + 1))
        {
            auto line = tokens.border;
            line.setAlphaF(.55);
            const int left  = index.column() == 0 ? 16 : 0;
            const int right = index.column() + 1 == index.model()->columnCount() ? 16 : 0;
            painter->fillRect(box.x() + left, box.bottom(), qMax(0, box.width() - left - right), 1, line);
        }
        if (type == "selection")
            drawTableCheck(*painter, box, item.checkState, enabled && (index.flags() & Qt::ItemIsUserCheckable));
        else if (type == "radio")
        {
            const bool checked = index.data(Qt::UserRole + 4).toBool();
            const auto radio   = tableCheckRect(box);
            EControlStyle::drawSurface(*painter, radio, 7, checked ? EControlStyle::seed(1) : tokens.surface,
                                       checked ? EControlStyle::seed(1) : tokens.border);
            if (checked)
                EControlStyle::drawSurface(*painter, radio.adjusted(5, 5, -5, -5), 2, Qt::white);
        }
        else
        {
            const auto color = index.data(Qt::ForegroundRole).value<QBrush>();
            painter->setFont(item.font);
            painter->setPen(!enabled ? tokens.textDisabled : color.style() == Qt::NoBrush ? tokens.textRegular : color.color());
            const auto tree = index.data(Qt::UserRole + 5).toMap();
            const int extra = tree.isEmpty() ? 0 : tree.value("level").toInt() * 16;
            if (tree.value("hasChildren").toBool())
                EControlStyle::drawIcon(*painter, QRect(box.x() + extra + 16, box.center().y() - 7, 16, 16),
                                        int(tree.value("expanded").toBool() ? EIcons::IconType::CHEVRON_DOWN
                                                                            : EIcons::IconType::CHEVRON_RIGHT),
                                        enabled ? tokens.textRegular : tokens.textDisabled, 14);
            drawTableText(*painter, box.adjusted(16 + extra + (tree.isEmpty() ? 0 : 26), 0, -16, 0),
                          item.displayAlignment, tree.value("label", item.text).toString());
        }
        if (index.column() == 0 && m_table->dragEnabled() && type != "group")
            EControlStyle::drawIcon(*painter, QRect(box.x() + 1, box.center().y() - 5, 12, 12),
                                    int(EIcons::IconType::BARS), tokens.textPrimary, 12);
        if (enabled && m_table->editable() && item.state & QStyle::State_Selected &&
            m_table->selectionBehavior() == QAbstractItemView::SelectItems && index == m_table->currentIndex())
            painter->fillRect(box.right() - 7, box.bottom() - 7, 8, 8, EControlStyle::seed(1));
        painter->restore();
    }
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &, const QModelIndex &index) const override
    {
        if (!m_table || !index.flags().testFlag(Qt::ItemIsEditable))
            return nullptr;
        const auto columns = m_table->visibleColumns();
        if (index.column() >= columns.size())
            return nullptr;
        const auto column = columns[index.column()].toMap();
        const auto render = column.value("editRender").toMap();
        const auto type   = render.value("type").toString();
        if (type == "number")
        {
            auto *edit = new ESpinBox(parent);
            edit->setEditable(true);
            edit->setRange(render.value("min", -1e12).toDouble(), render.value("max", 1e12).toDouble());
            edit->setPrecision(render.value("precision", 2).toInt());
            edit->setNumberStep(render.value("step", 1).toDouble());
            return edit;
        }
        if (type == "select")
        {
            auto *edit = new ESelect(parent);
            edit->setOptions(EPickerFormats::list(render.value("options")));
            return edit;
        }
        if (type == "checkbox" || type == "switch")
            return new ECheckBox(parent);
        if (type == "date")
            return new EDatePicker(parent);
        return new EInput(parent);
    }
    void setEditorData(QWidget *editor, const QModelIndex &index) const override
    {
        const auto value = index.data(Qt::UserRole + 3);
        if (auto *spin = qobject_cast<ESpinBox *>(editor))
            spin->setNumberValue(value);
        else if (auto *select = qobject_cast<ESelect *>(editor))
            select->setValue(value);
        else if (auto *check = qobject_cast<ECheckBox *>(editor))
            check->setChecked(value.toBool());
        else if (auto *date = qobject_cast<EDatePicker *>(editor))
            date->setValue(value);
        else if (auto *input = qobject_cast<EInput *>(editor))
            input->setText(value.toString());
    }
    void setModelData(QWidget *editor, QAbstractItemModel *, const QModelIndex &index) const override
    {
        if (!m_table)
            return;
        QVariant value;
        if (auto *spin = qobject_cast<ESpinBox *>(editor))
            value = spin->numberValue();
        else if (auto *select = qobject_cast<ESelect *>(editor))
            value = select->value();
        else if (auto *check = qobject_cast<ECheckBox *>(editor))
            value = check->isChecked();
        else if (auto *date = qobject_cast<EDatePicker *>(editor))
            value = date->value();
        else if (auto *input = qobject_cast<EInput *>(editor))
            value = input->text();
        const auto key     = index.data(Qt::UserRole + 1);
        const auto columns = m_table->visibleColumns();
        if (index.column() >= columns.size())
            return;
        const auto property          = field(columns[index.column()].toMap());
        const QPointer<ETable> guard = m_table;
        QTimer::singleShot(0,
                           m_table,
                           [guard, key, property, value]
                           {
                               if (guard)
                                   guard->setCellValue(key, property, value);
                           });
    }
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &) const override
    {
        editor->setGeometry(option.rect.adjusted(1, 1, -1, -1));
    }

private:
    QPointer<ETable> m_table;
};
}
ETable::ETable(QWidget *parent)
    : QTableWidget(parent), m_toolbar(new QWidget(this)), m_pager(new EPagination(this)),
      m_frozenLeft(new QTableView(this)), m_frozenRight(new QTableView(this))
{
    setStyleSheet("EUI--ETable {border:1px solid transparent;border-radius:8px;background:transparent;}");
    setShowGrid(false);
    setAlternatingRowColors(false);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    EControlStyle::installScrollHandles(this);
    setSelectionBehavior(QAbstractItemView::SelectRows);
    setSelectionMode(QAbstractItemView::ExtendedSelection);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setMouseTracking(true);
    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    setHorizontalHeader(new TableHeader(this));
    horizontalHeader()->setFixedHeight(m_headerHeight);
    horizontalHeader()->setStretchLastSection(true);
    verticalHeader()->hide();
    setItemDelegate(new TableDelegate(this));
    setFocusPolicy(Qt::ClickFocus);
    installEventFilter(this);
    setContextMenuPolicy(Qt::CustomContextMenu);
    connect(verticalScrollBar(), &QScrollBar::valueChanged, this, &ETable::scheduleMaterialize);
    connect(horizontalScrollBar(), &QScrollBar::valueChanged, this, [this]
    {
        scheduleMaterialize();
        if (m_footerRows)
            update();
    });
    m_pager->hide();
    m_toolbar->hide();
    m_pager->setObjectName("tablePagination");
    m_pager->setPageLayout("total, prev, pager, next");
    connect(m_pager, &EPagination::sizeChange, this, &ETable::setPageSize);
    for (auto *view : {m_frozenLeft, m_frozenRight})
    {
        view->setShowGrid(false);
        view->setModel(model());
        view->setSelectionModel(selectionModel());
        view->setItemDelegate(itemDelegate());
        view->setFocusPolicy(Qt::NoFocus);
        view->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
        view->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
        view->verticalHeader()->hide();
        view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        view->setFrameShape(QFrame::NoFrame);
        view->setMouseTracking(true);
        view->viewport()->installEventFilter(this);
        view->hide();
        view->setHorizontalHeader(new TableHeader(view));
        connect(view->horizontalHeader(), &QHeaderView::sectionClicked, horizontalHeader(), &QHeaderView::sectionClicked);
        connect(view->verticalScrollBar(), &QScrollBar::valueChanged, this, [this, view](int value)
        {
            if (!view->isHidden() && !m_arranging && !m_rebuilding)
                verticalScrollBar()->setValue(value);
        });
        connect(verticalScrollBar(), &QScrollBar::valueChanged, view->verticalScrollBar(), &QScrollBar::setValue);
        connect(view,
                &QTableView::clicked,
                this,
                [this](const QModelIndex &index) { emit QTableWidget::cellClicked(index.row(), index.column()); });
    }
    connect(m_pager, &EPagination::currentChange, this, [this](int page) { setPage(page); });
    connect(this,
            &QTableWidget::cellClicked,
            this,
            [this](int row, int column)
            {
                if (m_rebuilding || row < 0 || row >= m_display.size() || column < 0 ||
                    column >= m_visibleColumns.size())
                    return;
                const auto entry      = m_display[row].toMap();
                const auto definition = m_visibleColumns[column].toMap();
                if (entry.value("group").toBool())
                {
                    toggleGroup(entry.value("key").toString());
                    return;
                }
                const auto type = definition.value("type").toString();
                if (type == "radio")
                    setRadioRow(entry.value("key"));
                else if (column == m_expandColumn && !entry.value("detail").toBool() &&
                         (type == "expand" || entry.value("hasChildren").toBool()))
                    toggleRowExpansion(entry.value("key"), !m_expandAll && !contains(m_expanded, entry.value("key")));
                if (m_range)
                    selectCell(row,
                               column,
                               QApplication::keyboardModifiers() & Qt::ShiftModifier,
                               QApplication::keyboardModifiers() & Qt::ControlModifier);
                setCurrentRow(entry.value("key"));
                emit rowClicked(entry.value("row").toMap(), entry.value("index").toInt());
                emit cellClicked(entry.value("row").toMap(), definition, entry.value("index").toInt());
                if (m_editConfig.value("trigger").toString() == "click")
                    editCell(entry.value("key"), field(definition));
            });
    connect(this,
            &QTableWidget::cellDoubleClicked,
            this,
            [this](int row, int column)
            {
                const auto entry = m_display.value(row).toMap();
                if (entry.value("group").toBool() || !entry.contains("row"))
                    return;
                const auto definition = m_visibleColumns.value(column).toMap();
                emit rowDoubleClicked(entry.value("row").toMap(), entry.value("index").toInt());
                emit cellDoubleClicked(entry.value("row").toMap(), definition, entry.value("index").toInt());
                if (m_editConfig.value("trigger", "dblclick").toString() == "dblclick")
                    editCell(entry.value("key"), field(definition));
            });
    connect(this,
            &QTableWidget::cellChanged,
            this,
            [this](int row, int column)
            {
                if (m_rebuilding || row < 0 || row >= m_display.size() || column < 0 ||
                    column >= m_visibleColumns.size())
                    return;
                auto *cell = item(row, column);
                if (!cell)
                    return;
                const auto definition = m_visibleColumns[column].toMap();
                const auto key        = cell->data(Qt::UserRole + 1);
                if (definition.value("type").toString() == "selection")
                {
                    toggleRowSelection(key, cell->checkState() == Qt::Checked);
                    return;
                }
                const auto property = field(definition);
                const auto value    = cell->data(Qt::DisplayRole);
                QTimer::singleShot(0, this, [this, key, property, value] { setCellValue(key, property, value); });
            });
    connect(this,
            &QTableWidget::itemSelectionChanged,
            this,
            [this]
            {
                if (m_rebuilding || m_range)
                    return;
                bool selectionColumn = false;
                for (const auto &column : m_visibleColumns)
                    selectionColumn = selectionColumn || column.toMap().value("type").toString() == "selection";
                if (selectionColumn)
                    return;
                QVariantList keys;
                for (const auto &index : selectionModel()->selectedRows())
                    if (index.row() < m_display.size())
                    {
                        const auto candidate = m_display[index.row()].toMap();
                        if (selectable(candidate))
                            keys.append(candidate.value("key"));
                    }
                setSelectionKeys(keys);
            });
    connect(horizontalHeader(),
            &QHeaderView::sectionClicked,
            this,
            [this](int section)
            {
                if (section < 0 || section >= m_visibleColumns.size())
                    return;
                const auto column = m_visibleColumns[section].toMap();
                emit headerClicked(column);
                const auto values = EPickerFormats::list(column.value("filters"));
                const int x       = horizontalHeader()->mapFromGlobal(QCursor::pos()).x();
                if (!values.isEmpty() && x >= horizontalHeader()->sectionViewportPosition(section) +
                                                  horizontalHeader()->sectionSize(section) - 24)
                {
                    auto *menu = new QMenu(this);
                    menu->setAttribute(Qt::WA_DeleteOnClose);
                    const auto key      = columnKey(column);
                    const auto selected = EPickerFormats::list(m_filters.value(key));
                    for (const auto &raw : values)
                    {
                        const auto option = raw.toMap();
                        const auto value  = option.isEmpty() ? raw : option.value("value");
                        auto *action      = menu->addAction(
                            option.isEmpty() ? value.toString()
                                             : option.value("text", option.value("label", value)).toString());
                        action->setCheckable(true);
                        action->setChecked(contains(selected, value));
                        connect(action,
                                &QAction::toggled,
                                this,
                                [this, key, value](bool checked)
                                {
                                    auto next = EPickerFormats::list(m_filters.value(key));
                                    for (int index = next.size() - 1; index >= 0; --index)
                                        if (same(next[index], value))
                                            next.removeAt(index);
                                    if (checked)
                                        next.append(value);
                                    setFilter(key, next);
                                });
                    }
                    auto *clear = menu->addAction(locale().language() == QLocale::Chinese ? QStringLiteral("清除筛选")
                                                                                          : QString("Clear filter"));
                    connect(clear, &QAction::triggered, this, [this, key] { setFilter(key, {}); });
                    menu->popup(horizontalHeader()->mapToGlobal(
                        QPoint(horizontalHeader()->sectionViewportPosition(section), horizontalHeader()->height())));
                    return;
                }
                if (column.value("type").toString() == "selection")
                {
                    toggleAllSelection();
                    return;
                }
                if (column.value("sortable").toBool() || column.value("sortable").toString() == "custom")
                {
                    const auto prop = field(column);
                    QString order   = "ascending";
                    for (const auto &sort : m_sorts)
                        if (sort.toMap().value("prop") == prop)
                            order = sort.toMap().value("order").toString() == "ascending" ? "descending" : "";
                    this->sort(prop, order);
                }
            });
    connect(horizontalHeader(),
            &QHeaderView::sectionResized,
            this,
            [this](int index, int oldSize, int newSize)
            {
                if (m_rebuilding || index >= m_visibleColumns.size())
                    return;
                const auto column                  = m_visibleColumns[index].toMap();
                m_widths[columnKey(column, index)] = newSize;
                syncFrozenColumns();
                if (m_footerRows)
                    update();
                emit headerDragend(newSize, oldSize, column);
            });
    connect(horizontalHeader(),
            &QHeaderView::sectionMoved,
            this,
            [this](int logical, int from, int to)
            {
                if (!m_rebuilding && m_columnDraggable)
                {
                    {
                        const QSignalBlocker blocker(horizontalHeader());
                        horizontalHeader()->moveSection(to, from);
                    }
                    moveColumn(logical, to);
                }
            });
    connect(this,
            &QWidget::customContextMenuRequested,
            this,
            [this](const QPoint &position)
            {
                const auto index = indexAt(position);
                if (!index.isValid() || index.row() >= m_display.size())
                    return;
                const auto entry  = m_display[index.row()].toMap();
                const auto row    = entry.value("row").toMap();
                const auto column = m_visibleColumns.value(index.column()).toMap();
                emit rowContextMenu(row, entry.value("index").toInt());
                emit cellContextMenu(row, column, entry.value("index").toInt());
                auto *menu = new QMenu(this);
                menu->setAttribute(Qt::WA_DeleteOnClose);
                const auto key = entry.value("key");
                for (const auto &command : QStringList{"copy", "paste", "edit", "remove", "undo", "redo"})
                {
                    auto *action = menu->addAction(command);
                    action->setEnabled(command == "copy"     ? !m_area.isEmpty()
                                       : command == "paste"  ? m_editable && !m_area.isEmpty()
                                       : command == "edit"   ? canEdit(entry, column)
                                       : command == "remove" ? m_editable && !row.isEmpty()
                                       : command == "undo"   ? canUndo()
                                                             : canRedo());
                    connect(action,
                            &QAction::triggered,
                            this,
                            [this, command, row, column, key]
                            {
                                if (!isEnabled() ||
                                    (command == "remove" || command == "paste" || command == "edit") && !m_editable)
                                    return;
                                const QPointer<ETable> guard(this);
                                if (command == "copy")
                                    copyCellArea();
                                else if (command == "paste")
                                    pasteCellArea();
                                else if (command == "edit")
                                    editCell(key, field(column));
                                else if (command == "remove")
                                    removeRows({key});
                                else if (command == "undo")
                                    undo();
                                else
                                    redo();
                                if (guard)
                                    emit menuCommand(command, {{"row", row}, {"column", column}});
                            });
                }
                menu->popup(viewport()->mapToGlobal(position));
            });
    horizontalHeader()->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(horizontalHeader(),
            &QWidget::customContextMenuRequested,
            this,
            [this](const QPoint &position)
            {
                const int section = horizontalHeader()->logicalIndexAt(position);
                if (section >= 0 && section < m_visibleColumns.size())
                    emit headerContextMenu(m_visibleColumns[section].toMap());
            });
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this]
            {
                horizontalHeader()->viewport()->update();
                viewport()->update();
            });
}
int ETable::page() const
{
    return m_page;
}
int ETable::pageSize() const
{
    return m_pageSize;
}
QSize ETable::sizeHint() const
{
    const int footers   = m_showFooter || m_showSummary ? qMax(0, rowCount() - int(m_display.size())) : 0;
    const qint64 body   = qMax<qint64>(120, qint64(qMin(6, rowCount() - footers)) * m_rowHeight);
    const int header    = horizontalHeader()->isHidden() ? 0 : horizontalHeader()->sizeHint().height();
    const int toolbar   = toolbarHeight();
    const qint64 height = toolbar + qint64(header) + body + qint64(footers) * m_rowHeight + (m_pagination ? 44 : 0) + 2;
    return QSize(560, int(qMin<qint64>(QWIDGETSIZE_MAX, height)));
}
int ETable::total() const
{
    return m_query ? m_total : int(m_processed.size());
}
int ETable::pageCount() const
{
    return qMax(1, total() / m_pageSize + (total() % m_pageSize != 0));
}
bool ETable::loading() const
{
    return m_loading;
}
bool ETable::editable() const
{
    return m_editable;
}
bool ETable::validating() const
{
    return m_validating;
}
bool ETable::canUndo() const
{
    return !m_undo.isEmpty();
}
bool ETable::canRedo() const
{
    return !m_redo.isEmpty();
}
QVariantList ETable::rows() const
{
    return m_rows;
}
QVariantList ETable::sorts() const
{
    return m_sorts;
}
QVariantMap ETable::filters() const
{
    return m_filters;
}
QVariantList ETable::displayRows() const
{
    return m_display;
}
QVariantList ETable::processedRows() const
{
    return m_processed;
}
QVariantList ETable::columnDefinitions() const
{
    return m_columns;
}
QVariantList ETable::visibleColumns() const
{
    return m_visibleColumns;
}
QVariantList ETable::validationErrors() const
{
    return m_errors;
}
QVariant ETable::currentRowKey() const
{
    return m_current;
}
QVariantMap ETable::currentRowData() const
{
    return entry(m_current).value("row").toMap();
}
QVariantList ETable::selectionKeys() const
{
    return m_selection;
}
EPagination *ETable::paginationWidget() const
{
    return m_pager;
}
QString ETable::columnKey(const QVariantMap &column, int index) const
{
    return column
        .value("_key",
               column.value(
                   "columnKey",
                   column.value("key", column.value("prop", column.value("property", column.value("type", index))))))
        .toString();
}
QVariant ETable::keyForRow(const QVariantMap &row, int index) const
{
    return m_rowKey.isEmpty() ? QVariant(index) : valueAt(row, m_rowKey);
}
QVariantMap ETable::entry(const QVariant &key) const
{
    for (const auto &raw : m_allRows)
        if (same(raw.toMap().value("key"), key))
            return raw.toMap();
    return {};
}
QVariantMap ETable::definition(const QString &key) const
{
    for (const auto &raw : m_leaves)
    {
        const auto column = raw.toMap();
        if (columnKey(column) == key || field(column) == key)
            return column;
    }
    return {};
}
bool ETable::selectable(const QVariantMap &entry) const
{
    if (entry.isEmpty() || entry.value("group").toBool() || entry.value("disabled").toBool())
        return false;
    try
    {
        return !m_selectable || m_selectable(entry.value("row").toMap(), entry.value("index").toInt());
    }
    catch (...)
    {
        return false;
    }
}
bool ETable::canEdit(const QVariantMap &entry, const QVariantMap &column) const
{
    return isEnabled() && m_editable && !entry.isEmpty() && !entry.value("disabled").toBool() &&
           !field(column).isEmpty() && column.value("editable", true).toBool();
}
void ETable::setColumns(const QStringList &keys, const QStringList &labels)
{
    QVariantList columns;
    for (int index = 0; index < keys.size(); ++index)
        columns.append(QVariantMap{{"prop", keys[index]},
                                   {"label", labels.size() == keys.size() ? labels[index] : keys[index]},
                                   {"sortable", true},
                                   {"editable", true}});
    setColumnDefinitions(columns);
}
void ETable::setColumnDefinitions(const QVariantList &columns)
{
    m_columns = columns;
    rebuildColumns();
    rebuild();
}
void ETable::rebuildColumns()
{
    m_leaves.clear();
    m_headerGroups.clear();
    std::function<QStringList(const QVariantList &, int, const QVariant &, bool, const QString &)> visit;
    visit = [&](const QVariantList &source, int level, const QVariant &fixed, bool hidden, const QString &path)
    {
        QStringList keys;
        for (int index = 0; index < source.size(); ++index)
        {
            auto column = source[index].toMap();
            if (column.isEmpty())
                continue;
            column["fixed"]     = column.value("fixed", fixed);
            column["visible"]   = !hidden && column.value("visible", true).toBool();
            const auto children = EPickerFormats::list(column.value("children"));
            if (!children.isEmpty())
            {
                const auto descendants = visit(children,
                                               level + 1,
                                               column.value("fixed"),
                                               !column.value("visible").toBool(),
                                               path + "/" + QString::number(index));
                keys.append(descendants);
                m_headerGroups.append(QVariantMap{{"column", column}, {"level", level}, {"keys", descendants}});
            }
            else
            {
                const auto key       = columnKey(column, m_leaves.size());
                column["_key"]       = key;
                column["_level"]     = level;
                column["_groupPath"] = path;
                m_leaves.append(column);
                keys.append(key);
            }
        }
        return keys;
    };
    visit(m_columns, 0, false, false, QString());
    m_visibleColumns.clear();
    for (const auto &raw : m_leaves)
    {
        const auto column = raw.toMap();
        if (column.value("visible", true).toBool() && !m_hiddenColumns.contains(columnKey(column)))
            m_visibleColumns.append(column);
    }
    std::stable_sort(m_visibleColumns.begin(),
                     m_visibleColumns.end(),
                     [this](const QVariant &left, const QVariant &right)
                     {
                         const auto rank = [](const QVariantMap &column)
                         {
                             const auto fixed = column.value("fixed");
                             return fixed.toString() == "right" ? 2
                                    : fixed.userType() == QMetaType::Bool && fixed.toBool() ||
                                            fixed.toString() == "left"
                                        ? 0
                                        : 1;
                         };
                         const auto l = left.toMap(), r = right.toMap();
                         const int lr = rank(l), rr = rank(r);
                         if (lr != rr)
                             return lr < rr;
                         const int li = m_columnOrder.indexOf(columnKey(l)), ri = m_columnOrder.indexOf(columnKey(r));
                         return (li < 0 ? m_columnOrder.size() + m_leaves.indexOf(left) : li) <
                                (ri < 0 ? m_columnOrder.size() + m_leaves.indexOf(right) : ri);
                     });
    m_treeColumn = m_expandColumn = -1;
    for (int index = 0; index < m_visibleColumns.size(); ++index)
    {
        const auto type = m_visibleColumns.at(index).toMap().value("type").toString();
        if (type == "expand")
            m_expandColumn = index;
        else if (m_treeColumn < 0 && type != "selection" && type != "index" && type != "radio")
            m_treeColumn = index;
    }
    if (m_expandColumn < 0)
        m_expandColumn = m_treeColumn;
}
void ETable::setRows(const QVariantList &rows)
{
    ++m_queryRevision;
    ++m_revision;
    ++m_validationRevision;
    m_loadedKeys.clear();
    m_pendingLoads.clear();
    m_rows = rows;
    m_undo.clear();
    m_redo.clear();
    m_source = rows;
    setLoading(false);
    m_validating = false;
    for (const auto &item : m_validationItems)
        if (item)
            item->deleteLater();
    m_validationItems.clear();
    emit validatingChanged(false);
    rebuild();
    emit rowsChanged();
}
void ETable::rebuild()
{
    m_allRows                  = flatRows(m_rows, m_treeProps.value("children", "children").toString(), m_rowKey);
    const QString childrenRole = m_treeProps.value("children", "children").toString();
    for (int index = 0; index < m_allRows.size(); ++index)
    {
        auto entry        = m_allRows[index].toMap();
        const auto row    = entry.value("row").toMap();
        const bool branch = !EPickerFormats::list(row.value(childrenRole)).isEmpty() ||
                            m_lazy && !m_loadedKeys.contains(identity(entry.value("key"))) &&
                                row.value(m_treeProps.value("hasChildren", "hasChildren").toString()).toBool();
        entry["hasChildren"] = branch;
        m_allRows[index]     = entry;
    }
    QList<bool> matches;
    matches.reserve(m_allRows.size());
    for (const auto &raw : m_allRows)
    {
        const auto entry = raw.toMap();
        bool match       = true;
        if (!m_query || !m_proxyConfig.value("remoteFilter", true).toBool())
            for (auto filter = m_filters.cbegin(); filter != m_filters.cend(); ++filter)
            {
                const auto values = EPickerFormats::list(filter.value());
                if (values.isEmpty())
                    continue;
                const auto column = definition(filter.key());
                const auto prop   = field(column).isEmpty() ? filter.key() : field(column);
                bool found        = false;
                try
                {
                    for (const auto &value : values)
                        found = found || (m_filterMethods.contains(filter.key())
                                              ? m_filterMethods.value(filter.key())(value, entry.value("row").toMap())
                                              : same(valueAt(entry.value("row"), prop), value));
                }
                catch (...)
                {
                    found = false;
                }
                match = match && found;
            }
        matches.append(match);
    }
    const bool filtering = !m_filters.isEmpty() && (!m_query || !m_proxyConfig.value("remoteFilter", true).toBool());
    if (filtering)
    {
        for (int index = 0; index < m_allRows.size(); ++index)
        {
            const int parent = m_allRows[index].toMap().value("parent").toInt();
            if (parent >= 0 && matches[parent])
                matches[index] = true;
        }
        for (int index = m_allRows.size() - 1; index >= 0; --index)
        {
            const int parent = m_allRows[index].toMap().value("parent").toInt();
            if (matches[index] && parent >= 0)
                matches[parent] = true;
        }
    }
    QHash<int, QVariantList> siblings;
    for (int index = 0; index < m_allRows.size(); ++index)
        if (matches[index])
            siblings[m_allRows[index].toMap().value("parent").toInt()].append(m_allRows[index]);
    if (!m_query || !m_proxyConfig.value("remoteSort", true).toBool())
        for (auto sibling = siblings.begin(); sibling != siblings.end(); ++sibling)
            std::stable_sort(sibling.value().begin(),
                             sibling.value().end(),
                             [this](const QVariant &left, const QVariant &right)
                             {
                                 for (const auto &raw : m_sorts)
                                 {
                                     const auto sort   = raw.toMap();
                                     const auto prop   = sort.value("prop").toString();
                                     const auto column = definition(prop);
                                     if (column.value("sortable").toString() == "custom")
                                         continue;
                                     int order = 0;
                                     try
                                     {
                                         order = m_sortMethods.contains(prop)
                                                     ? m_sortMethods.value(prop)(left.toMap().value("row").toMap(),
                                                                                 right.toMap().value("row").toMap())
                                                     : compare(valueAt(left.toMap().value("row"),
                                                                       column.value("sortBy", prop).toString()),
                                                               valueAt(right.toMap().value("row"),
                                                                       column.value("sortBy", prop).toString()));
                                     }
                                     catch (...)
                                     {
                                         order = 0;
                                     }
                                     if (order)
                                         return sort.value("order").toString() == "descending" ? order > 0 : order < 0;
                                 }
                                 return left.toMap().value("index").toInt() < right.toMap().value("index").toInt();
                             });
    QVariantList visible;
    auto stack = siblings.value(-1);
    std::reverse(stack.begin(), stack.end());
    while (!stack.isEmpty())
    {
        const auto raw       = stack.takeLast();
        const auto candidate = raw.toMap();
        visible.append(raw);
        if (filtering || m_expandAll || contains(m_expanded, candidate.value("key")))
        {
            const int index     = candidate.value("treeIndex").toInt();
            const auto children = siblings.value(index);
            for (int child = children.size() - 1; child >= 0; --child)
                stack.append(children[child]);
        }
    }
    m_processed.clear();
    std::function<void(const QVariantList &, int, const QString &)> group;
    group = [&](const QVariantList &rows, int level, const QString &parent)
    {
        if (level >= m_groupFields.size())
        {
            m_processed.append(rows);
            return;
        }
        struct Bucket
        {
            QVariant value;
            QVariantList rows;
        };
        QList<Bucket> buckets;
        const auto prop = m_groupFields[level];
        for (const auto &raw : rows)
        {
            const auto value = valueAt(raw.toMap().value("row"), prop);
            int position     = -1;
            for (int index = 0; index < buckets.size(); ++index)
                if (same(buckets[index].value, value))
                {
                    position = index;
                    break;
                }
            if (position < 0)
            {
                position = buckets.size();
                buckets.append({value, {}});
            }
            buckets[position].rows.append(raw);
        }
        for (const auto &bucket : buckets)
        {
            const auto key = parent + "/" + identity(bucket.value);
            QVariantMap values;
            QVariantList records;
            for (const auto &raw : m_leaves)
            {
                const auto column = raw.toMap();
                const auto method = column.value("aggregate").toString();
                if (method.isEmpty())
                    continue;
                if (records.isEmpty())
                    for (const auto &entry : bucket.rows)
                        records.append(entry.toMap().value("row"));
                const auto property = field(column);
                setValueAt(values, property, aggregate(property, method, records));
            }
            m_processed.append(QVariantMap{
                {"group", true},
                {"row", values},
                {"index", -1},
                {"key", key},
                {"level", level},
                {"field", prop},
                {"value", bucket.value},
                {"count", bucket.rows.size()},
                {"label", QString("%1: %2 (%3)").arg(prop, bucket.value.toString()).arg(bucket.rows.size())}});
            if (!m_collapsedGroups.contains(key))
                group(bucket.rows, level + 1, key);
        }
    };
    group(visible, 0, "group");
    const int oldPage = m_page;
    m_page            = qBound(1, m_page, pageCount());
    m_display         = m_pagination && !m_query ? m_processed.mid((m_page - 1) * m_pageSize, m_pageSize) : m_processed;
    if (!m_reserve)
    {
        QVariantList keys;
        for (const auto &key : m_selection)
            if (!entry(key).isEmpty())
                keys.append(key);
        m_selection = keys;
    }
    render();
    if (oldPage != m_page)
        emit pageChanged(m_page);
}
void ETable::render()
{
    if (m_rebuilding)
        return;
    m_rebuilding = true;
    const QSignalBlocker blocker(this);
    QTableWidget::setSortingEnabled(false);
    const int top = verticalScrollBar()->value(), left = horizontalScrollBar()->value();
    if (m_footerRows)
    {
        setRowCount(qMax(0, rowCount() - m_footerRows));
        m_footerRows = 0;
    }
    clearContents();
    m_materialized.clear();
    m_largeMode = qint64(m_display.size()) * m_visibleColumns.size() > 20000 && !m_expandFactory &&
                  m_groupFields.isEmpty() && m_merges.isEmpty() && !m_spanMethod && m_cellFactories.isEmpty();
    clearSpans();
    setColumnCount(m_visibleColumns.size());
    for (int index = m_display.size() - 1; index >= 0; --index)
        if (m_display[index].toMap().value("detail").toBool())
            m_display.removeAt(index);
    if (m_expandFactory)
    {
        QVariantList rows;
        for (const auto &raw : m_display)
        {
            rows.append(raw);
            const auto candidate = raw.toMap();
            if (!candidate.value("group").toBool() && (m_expandAll || contains(m_expanded, candidate.value("key"))))
            {
                auto detail      = candidate;
                detail["detail"] = true;
                rows.append(detail);
            }
        }
        m_display = rows;
    }
    setRowCount(m_display.size());
    for (int index = 0; index < m_visibleColumns.size(); ++index)
    {
        auto column = m_visibleColumns[index].toMap();
        column.remove("_sortOrder");
        for (const auto &sort : m_sorts)
            if (sort.toMap().value("prop").toString() == field(column))
                column["_sortOrder"] = sort.toMap().value("order");
        m_visibleColumns[index] = column;
    }
    QStringList labels;
    int depth = 1;
    for (int column = 0; column < m_visibleColumns.size(); ++column)
    {
        const auto definition = m_visibleColumns[column].toMap();
        labels.append(definition.value("label", field(definition)).toString());
        depth = qMax(depth, definition.value("_level").toInt() + 1);
        const int width =
            m_widths.value(columnKey(definition), definition.value("width", definition.value("minWidth", 120))).toInt();
        setColumnWidth(column, qMax(24, width));
    }
    setHorizontalHeaderLabels(labels);
    for (auto *header : {static_cast<TableHeader *>(horizontalHeader()),
                         static_cast<TableHeader *>(m_frozenLeft->horizontalHeader()),
                         static_cast<TableHeader *>(m_frozenRight->horizontalHeader())})
    {
        header->columns   = m_visibleColumns;
        header->groups    = m_headerGroups;
        header->rowHeight = m_headerHeight;
        header->depth     = depth;
        header->setFixedHeight(depth * m_headerHeight);
        header->viewport()->update();
    }
    for (int row = 0; row < m_display.size(); ++row)
    {
        const auto candidate = m_display[row].toMap();
        const auto record    = candidate.value("row").toMap();
        setRowHeight(row, m_rowHeight);
        if (candidate.value("group").toBool())
        {
            for (int column = 0; column < columnCount(); ++column)
            {
                auto definition = m_visibleColumns[column].toMap();
                definition["type"] = "group";
                auto *cell = new TableItem;
                cell->setData(Qt::UserRole + 2, definition);
                cell->setText(column == 0 ? candidate.value("label").toString()
                                          : valueAt(record, field(definition)).toString());
                cell->setFlags(Qt::ItemIsEnabled);
                setItem(row, column, cell);
            }
            continue;
        }
        if (candidate.value("detail").toBool())
        {
            if (columnCount())
            {
                auto *cell = new TableItem;
                cell->setFlags(Qt::ItemIsEnabled);
                setItem(row, 0, cell);
                if (columnCount() > 1)
                    setSpan(row, 0, 1, columnCount());
                try
                {
                    if (auto *widget = m_expandFactory(record, viewport()))
                    {
                        setCellWidget(row, 0, widget);
                        setRowHeight(row, qMax(m_rowHeight, widget->sizeHint().expandedTo(widget->minimumSize()).height()));
                    }
                }
                catch (...)
                {
                }
            }
            continue;
        }
        if (!m_largeMode)
            for (int column = 0; column < m_visibleColumns.size(); ++column)
                populateCell(row, column);
    }
    for (const auto &raw : m_merges)
    {
        const auto merge = raw.toMap();
        const int row    = merge.value("row", merge.value("rowIndex")).toInt(),
                  column = merge.value("column", merge.value("col")).toInt(), rows = merge.value("rowspan", 1).toInt(),
                  columns = merge.value("colspan", 1).toInt();
        if (row >= 0 && column >= 0 && rows > 0 && columns > 0 && row + qint64(rows) <= m_display.size() &&
            column + qint64(columns) <= columnCount() && (rows > 1 || columns > 1))
            setSpan(row, column, rows, columns);
    }
    if (m_spanMethod)
        for (int row = 0; row < m_display.size(); ++row)
            for (int column = 0; column < m_visibleColumns.size(); ++column)
            {
                try
                {
                    const auto span = m_spanMethod(
                        m_display[row].toMap().value("row").toMap(), m_visibleColumns[column].toMap(), row, column);
                    if (span.height() > 0 && span.width() > 0 && row + span.height() <= m_display.size() &&
                        column + span.width() <= columnCount() && (span.height() > 1 || span.width() > 1))
                        setSpan(row, column, span.height(), span.width());
                }
                catch (...)
                {
                }
            }
    renderFooter();
    syncSelection();
    updateHeaderSelection();
    m_rebuilding = false;
    arrange();
    update();
    verticalScrollBar()->setValue(top);
    horizontalScrollBar()->setValue(left);
    if (m_largeMode)
        materialize();
    updateGeometry();
}
void ETable::populateCell(int row, int column)
{
    const auto candidate  = m_display[row].toMap();
    const auto record     = candidate.value("row").toMap();
    const auto definition = m_visibleColumns[column].toMap();
    const auto property   = field(definition);
    const auto type       = definition.value("type").toString();
    const auto value      = valueAt(record, property);
    const auto key        = columnKey(definition, column);
    auto *cell            = new TableItem;
    cell->setData(Qt::UserRole, candidate.value("index"));
    cell->setData(Qt::UserRole + 1, candidate.value("key"));
    cell->setData(Qt::UserRole + 2, definition);
    cell->setData(Qt::UserRole + 3, value);
    QString text = value.isValid() && !value.isNull() ? value.toString() : QString();
    try
    {
        if (m_formatters.contains(key))
            text = m_formatters.value(key)(value, record, candidate.value("index").toInt());
        else if (m_formatters.contains(property))
            text = m_formatters.value(property)(value, record, candidate.value("index").toInt());
    }
    catch (...)
    {
    }
    if (type == "index")
        text = QString::number(candidate.value("index").toInt() + definition.value("index", 1).toInt());
    else if (type == "selection")
        text.clear();
    else if (type == "radio")
    {
        cell->setData(Qt::UserRole + 4, same(candidate.value("key"), m_radio));
        text.clear();
    }
    else if (type == "expand")
        text.clear();
    const bool branch = candidate.value("hasChildren").toBool();
    const bool expandable = branch || (type == "expand" && m_expandFactory);
    if (column == m_expandColumn && (expandable || candidate.value("level").toInt() > 0))
    {
        const bool expanded = m_expandAll || contains(m_expanded, candidate.value("key"));
        cell->setData(Qt::UserRole + 5, QVariantMap{{"level", candidate.value("level")}, {"label", text},
                                                    {"hasChildren", expandable}, {"expanded", expanded}});
        if (expandable)
        {
            const auto arrow = expanded ? QStringLiteral("▾") : QStringLiteral("▸");
            text = type == "expand" ? arrow : arrow + ' ' + text;
        }
    }
    cell->setText(text);
    auto flags = cell->flags();
    if (!canEdit(candidate, definition))
        flags &= ~Qt::ItemIsEditable;
    if (candidate.value("disabled").toBool())
        flags &= ~(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    cell->setFlags(flags);
    if (type == "selection")
    {
        cell->setFlags(selectable(candidate) ? flags | Qt::ItemIsUserCheckable : flags & ~Qt::ItemIsUserCheckable);
        cell->setCheckState(isRowSelected(candidate.value("key")) ? Qt::Checked : Qt::Unchecked);
    }
    const auto align = definition.value("align").toString();
    cell->setTextAlignment(int(Qt::AlignVCenter | (align == "right"    ? Qt::AlignRight
                                                   : align == "center" ? Qt::AlignHCenter
                                                                       : Qt::AlignLeft)));
    QVariantMap style;
    try
    {
        if (m_rowStyle)
            style = m_rowStyle(record, candidate.value("index").toInt());
        if (m_cellStyle)
        {
            const auto local = m_cellStyle(record, definition, row, column);
            for (auto part = local.cbegin(); part != local.cend(); ++part)
                style[part.key()] = part.value();
        }
    }
    catch (...)
    {
    }
    if (style.contains("color"))
        cell->setForeground(QColor(style.value("color").toString()));
    if (style.contains("background"))
        cell->setBackground(QColor(style.value("background").toString()));
    for (const auto &error : m_errors)
        if (same(error.toMap().value("key"), candidate.value("key")) && error.toMap().value("prop") == property)
        {
            cell->setForeground(EControlStyle::seed(int(EStyle::Danger)));
            cell->setToolTip(error.toMap().value("message").toString());
        }
    setItem(row, column, cell);
    const auto factory = m_cellFactories.value(key, m_cellFactories.value(property));
    if (factory)
        try
        {
            const auto fixed = definition.value("fixed");
            auto *view = fixed.toString() == "right" ? m_frozenRight
                       : fixed.toString() == "left" || (fixed.userType() == QMetaType::Bool && fixed.toBool())
                           ? m_frozenLeft
                           : static_cast<QTableView *>(this);
            if (auto *widget = factory(record, definition, view->viewport()))
                view->setIndexWidget(model()->index(row, column), widget);
        }
        catch (...)
        {
        }
}
void ETable::renderFooter()
{
    QVariantList records;
    for (const auto &raw : m_display)
    {
        const auto entry = raw.toMap();
        if (!entry.value("group").toBool() && !entry.value("detail").toBool())
            records.append(entry.value("row"));
    }
    auto rows = m_footer;
    try
    {
        if (rows.isEmpty() && m_footerMethod)
            rows = m_footerMethod(m_visibleColumns, records);
        if (rows.isEmpty() && m_showSummary)
        {
            QVariantList values;
            if (m_summaryMethod)
                values = m_summaryMethod(m_visibleColumns, records);
            else
                for (int column = 0; column < m_visibleColumns.size(); ++column)
                    values.append(column == 0 ? QVariant(m_sumText.isEmpty() ? EConfigProvider::textFor(this, "Total")
                                                                             : m_sumText)
                                              : aggregate(field(m_visibleColumns[column].toMap()), "sum", records));
            rows.append(QVariant(values));
        }
    }
    catch (...)
    {
        rows.clear();
    }
    if (!m_showFooter && !m_showSummary)
        return;
    const int start = rowCount();
    m_footerRows = rows.size();
    setRowCount(start + m_footerRows);
    for (int row = 0; row < rows.size(); ++row)
    {
        const auto values = EPickerFormats::list(rows[row]);
        const auto record = rows[row].toMap();
        hideRow(start + row);
        for (int column = 0; column < m_visibleColumns.size(); ++column)
        {
            auto *cell = new TableItem;
            cell->setText(
                (values.isEmpty() ? valueAt(record, field(m_visibleColumns[column].toMap())) : values.value(column))
                    .toString());
            cell->setFlags(Qt::ItemIsEnabled);
            const auto definition = m_visibleColumns[column].toMap();
            const auto align = definition.value("footerAlign", definition.value("align")).toString();
            cell->setTextAlignment(int(Qt::AlignVCenter | (align == "right"    ? Qt::AlignRight
                                                           : align == "center" ? Qt::AlignHCenter
                                                                               : Qt::AlignLeft)));
            setItem(start + row, column, cell);
        }
    }
    for (const auto &raw : m_footerMerges)
    {
        const auto merge = raw.toMap();
        const int row = merge.value("row").toInt(), column = merge.value("column", merge.value("col")).toInt(),
                  rs = merge.value("rowspan", 1).toInt(), cs = merge.value("colspan", 1).toInt();
        if (row >= 0 && column >= 0 && rs > 0 && cs > 0 && row + qint64(rs) <= rows.size() &&
            column + qint64(cs) <= columnCount() && (rs > 1 || cs > 1))
            setSpan(start + row, column, rs, cs);
    }
}
void ETable::paintFooter(QPainter &painter) const
{
    const auto colors = EControlStyle::tokens();
    const auto body   = viewport()->geometry();
    const QRect area(body.x(), body.bottom() + 1, body.width(), m_footerRows * m_rowHeight);
    painter.setClipRect(area);
    painter.fillRect(area, colors.surfaceHover);
    painter.setPen(isEnabled() ? colors.textPrimary : colors.textDisabled);
    const int start = rowCount() - m_footerRows;
    QRegion merged;
    for (int row = start; row < rowCount(); ++row)
        for (int column = 0; column < columnCount(); ++column)
        {
            const auto *cell = item(row, column);
            if (!cell || merged.contains(QPoint(column, row)))
                continue;
            const int rows = rowSpan(row, column), columns = columnSpan(row, column);
            if (rows > 1 || columns > 1)
                merged += QRect(column, row, columns, rows);
            int width = 0;
            for (int offset = 0; offset < columns; ++offset)
                width += columnWidth(column + offset);
            const auto *view = !m_frozenLeft->isColumnHidden(column) ? m_frozenLeft
                             : !m_frozenRight->isColumnHidden(column) ? m_frozenRight
                                                                      : static_cast<const QTableView *>(this);
            const int x = view->viewport()->mapTo(this, QPoint(view->columnViewportPosition(column), 0)).x();
            QRect box(x, area.y() + (row - start) * m_rowHeight, width, rows * m_rowHeight);
            if (view == this)
                box = box.intersected(area.adjusted(m_frozenLeft->isHidden() ? 0 : m_frozenLeft->width(), 0,
                                                    m_frozenRight->isHidden() ? 0 : -m_frozenRight->width(), 0));
            drawTableText(painter, box.adjusted(16, 0, -16, 0), cell->textAlignment(), cell->text());
        }
}
void ETable::arrange()
{
    if (!m_pager || m_arranging)
        return;
    m_arranging             = true;
    syncToolbar();
    const int toolbarHeight = this->toolbarHeight();
    const int headerHeight  = horizontalHeader()->isHidden() ? 0 : horizontalHeader()->height();
    const int pagerHeight   = m_pagination ? 44 : 0;
    const int frame         = frameWidth();
    m_toolbar->setVisible(toolbarHeight > 0);
    m_toolbar->setGeometry(frame, frame, width() - 2 * frame, toolbarHeight);
    if (m_pagination)
    {
        const QSignalBlocker blocker(m_pager);
        const auto compact = QStringLiteral("total, prev, pager, next");
        const auto wide    = QStringLiteral("total, sizes, prev, pager, next, jumper");
        const bool narrow  = width() < 640;
        if (m_pager->pageLayout() == (narrow ? wide : compact))
        {
            m_pager->setPagerCount(narrow ? 5 : 7);
            m_pager->setPageLayout(narrow ? compact : wide);
        }
        m_pager->setTotal(total());
        m_pager->setPageSize(m_pageSize);
        m_pager->setPage(m_page);
        m_pager->setGeometry(frame + 8, height() - frame - pagerHeight + 6, qMax(0, width() - 2 * frame - 16), 32);
    }
    m_pager->setVisible(m_pagination);
    setViewportMargins(verticalHeader()->isHidden() ? 0 : verticalHeader()->width(), toolbarHeight + headerHeight,
                       0, pagerHeight + m_footerRows * m_rowHeight);
    horizontalHeader()->setGeometry(viewport()->x(), frame + toolbarHeight, viewport()->width(), headerHeight);
    m_toolbar->raise();
    m_pager->raise();
    syncFrozenColumns();
    m_arranging = false;
}
void ETable::syncFrozenColumns()
{
    const int headerHeight = horizontalHeader()->isHidden() ? 0 : horizontalHeader()->height();
    for (auto *view : {m_frozenLeft, m_frozenRight})
    {
        const bool right = view == m_frozenRight;
        int width        = 0;
        for (int column = 0; column < m_visibleColumns.size(); ++column)
        {
            const auto fixed = m_visibleColumns[column].toMap().value("fixed");
            const bool visible =
                right ? fixed.toString() == "right"
                      : fixed.toString() == "left" || fixed.userType() == QMetaType::Bool && fixed.toBool();
            view->setColumnHidden(column, !visible);
            if (visible)
            {
                view->setColumnWidth(column, columnWidth(column));
                width += columnWidth(column);
            }
        }
        if (!width)
        {
            view->hide();
            continue;
        }
        view->horizontalHeader()->setVisible(!horizontalHeader()->isHidden());
        view->verticalHeader()->setDefaultSectionSize(m_rowHeight);
        if (m_expandFactory)
            for (int row = 0; row < m_display.size(); ++row)
                view->setRowHeight(row, rowHeight(row));
        for (int row = m_display.size(); row < rowCount(); ++row)
            view->hideRow(row);
        view->show();
        view->setGeometry(right ? viewport()->geometry().right() - width + 1 : viewport()->x(),
                          viewport()->y() - headerHeight,
                          width,
                          viewport()->height() + headerHeight);
        view->verticalScrollBar()->setValue(verticalScrollBar()->value());
        view->raise();
    }
    if (!m_frozenLeft->isHidden() || !m_frozenRight->isHidden())
        for (auto *handle : findChildren<QScrollBar *>(QString(), Qt::FindDirectChildrenOnly))
            handle->raise();
}
void ETable::syncSelection()
{
    const bool rebuilding = m_rebuilding;
    m_rebuilding          = true;
    const QSignalBlocker blocker(this);
    QTableWidget::clearSelection();
    for (int row = 0; row < m_display.size(); ++row)
    {
        const auto entry = m_display[row].toMap();
        if (entry.value("group").toBool() || entry.value("detail").toBool())
            continue;
        const bool selected = isRowSelected(entry.value("key"));
        for (int column = 0; column < columnCount(); ++column)
            if (auto *cell = item(row, column))
            {
                if (m_visibleColumns[column].toMap().value("type").toString() == "selection")
                    cell->setCheckState(selected ? Qt::Checked : Qt::Unchecked);
                cell->setSelected(selected);
            }
    }
    updateHeaderSelection();
    m_rebuilding = rebuilding;
}
void ETable::updateHeaderSelection()
{
    int selected = 0, count = 0;
    for (const auto &raw : m_display)
    {
        const auto candidate = raw.toMap();
        if (!candidate.value("detail").toBool() && selectable(candidate))
        {
            ++count;
            if (isRowSelected(candidate.value("key")))
                ++selected;
        }
    }
    const auto state = selected == 0 ? Qt::Unchecked : selected == count ? Qt::Checked : Qt::PartiallyChecked;
    for (auto *header : {horizontalHeader(), m_frozenLeft->horizontalHeader(), m_frozenRight->horizontalHeader()})
    {
        header->setProperty("selectionState", int(state));
        header->viewport()->update();
    }
}
QVariantList ETable::selectedRows() const
{
    QVariantList result;
    for (const auto &key : m_selection)
    {
        auto selected = entry(key);
        if (selected.isEmpty())
            for (const auto &cached : m_selectionCache)
                if (same(cached.toMap().value("key"), key))
                {
                    selected = cached.toMap();
                    break;
                }
        if (!selected.isEmpty())
            result.append(selected.value("row"));
    }
    return result;
}
bool ETable::isRowSelected(const QVariant &key) const
{
    return contains(m_selection, key);
}
void ETable::setSelectionKeys(const QVariantList &keys)
{
    QVariantList requested;
    for (const auto &key : keys)
        if (!contains(requested, key) && (!entry(key).isEmpty() || m_reserve))
            requested.append(key);
    m_selection = requested;
    for (const auto &key : requested)
    {
        const auto selected = entry(key);
        if (!selected.isEmpty())
        {
            for (int index = m_selectionCache.size() - 1; index >= 0; --index)
                if (same(m_selectionCache[index].toMap().value("key"), key))
                    m_selectionCache.removeAt(index);
            m_selectionCache.append(selected);
        }
    }
    if (!m_reserve)
        m_selectionCache.clear();
    syncSelection();
    emit selectionKeysChanged();
    emit selectionChange(selectedRows());
}
void ETable::clearRowSelection()
{
    setSelectionKeys({});
}
bool ETable::toggleRowSelection(const QVariant &key)
{
    return toggleRowSelection(key, !isRowSelected(key));
}
bool ETable::toggleRowSelection(const QVariant &key, bool selected, bool ignoreSelectable)
{
    const auto candidate = entry(key);
    if (!isEnabled() || candidate.isEmpty() || !ignoreSelectable && !selectable(candidate))
        return false;
    auto keys         = m_selection;
    const auto change = [&](const QVariant &key, bool selected)
    {
        for (int index = keys.size() - 1; index >= 0; --index)
            if (same(keys[index], key))
                keys.removeAt(index);
        if (selected)
            keys.append(key);
    };
    change(key, selected);
    if (m_treeProps.value("checkStrictly", true) == false)
    {
        const auto path = candidate.value("path").toList();
        for (const auto &raw : m_allRows)
        {
            const auto child     = raw.toMap();
            const auto childPath = child.value("path").toList();
            if (childPath.size() > path.size() && childPath.mid(0, path.size()) == path && selectable(child))
                change(child.value("key"), selected);
        }
        int parent = candidate.value("parent").toInt();
        while (parent >= 0)
        {
            const auto entry = m_allRows[parent].toMap();
            bool full = true, any = false;
            for (const auto &raw : m_allRows)
            {
                const auto sibling = raw.toMap();
                if (sibling.value("parent").toInt() == parent && selectable(sibling))
                {
                    any  = true;
                    full = full && contains(keys, sibling.value("key"));
                }
            }
            change(entry.value("key"), full && any && selectable(entry));
            parent = entry.value("parent").toInt();
        }
    }
    setSelectionKeys(keys);
    return true;
}
bool ETable::toggleAllSelection()
{
    if (!isEnabled())
        return false;
    bool all = true;
    for (const auto &raw : m_display)
        if (selectable(raw.toMap()) && !raw.toMap().value("detail").toBool())
            all = all && isRowSelected(raw.toMap().value("key"));
    auto keys = m_selection;
    for (const auto &raw : m_display)
    {
        const auto candidate = raw.toMap();
        if (!selectable(candidate) || candidate.value("detail").toBool())
            continue;
        for (int index = keys.size() - 1; index >= 0; --index)
            if (same(keys[index], candidate.value("key")))
                keys.removeAt(index);
        if (!all)
            keys.append(candidate.value("key"));
    }
    setSelectionKeys(keys);
    emit selectAll(selectedRows());
    return true;
}
bool ETable::setCurrentRow(const QVariant &key)
{
    if (!isEnabled())
        return false;
    const auto candidate = entry(key);
    if (key.isValid() && (!selectable(candidate)))
        return false;
    const auto old = currentRowData();
    if (same(m_current, key))
        return true;
    m_current = key;
    emit currentChange(candidate.value("row").toMap(), old);
    return true;
}
bool ETable::setRadioRow(const QVariant &key)
{
    const auto candidate = entry(key);
    if (!isEnabled() || !selectable(candidate))
        return false;
    m_radio = key;
    render();
    emit radioChange(candidate.value("row").toMap());
    return true;
}
bool ETable::sort(const QString &property, const QString &order)
{
    if (!isEnabled() || definition(property).isEmpty() || !QStringList{"ascending", "descending", ""}.contains(order))
        return false;
    auto sorts = m_multiSort ? m_sorts : QVariantList();
    for (int index = sorts.size() - 1; index >= 0; --index)
        if (sorts[index].toMap().value("prop") == property)
            sorts.removeAt(index);
    if (!order.isEmpty())
        sorts.append(QVariantMap{{"prop", property}, {"order", order}});
    setSorts(sorts);
    emit sortChanged(property, order);
    return true;
}
bool ETable::setSorts(const QVariantList &sorts)
{
    if (!isEnabled())
        return false;
    QVariantList valid;
    for (const auto &raw : sorts)
    {
        const auto sort = raw.toMap();
        if (definition(sort.value("prop").toString()).isEmpty() ||
            !QStringList{"ascending", "descending"}.contains(sort.value("order").toString()))
            return false;
        valid.append(sort);
    }
    m_sorts = valid;
    rebuild();
    emit sortChange(m_sorts);
    if (m_query && m_proxyConfig.value("remoteSort", true).toBool())
        commitProxy();
    return true;
}
void ETable::clearSort()
{
    m_sorts.clear();
    rebuild();
    emit sortChange(m_sorts);
    if (m_query && m_proxyConfig.value("remoteSort", true).toBool())
        commitProxy();
}
void ETable::setFilter(const QString &key, const QVariantList &values)
{
    if (!isEnabled())
        return;
    if (values.isEmpty())
        m_filters.remove(key);
    else
        m_filters[key] = values;
    m_page = 1;
    rebuild();
    emit filterChange(m_filters);
    if (m_query && m_proxyConfig.value("remoteFilter", true).toBool())
        commitProxy();
}
void ETable::clearFilter()
{
    m_filters.clear();
    m_page = 1;
    rebuild();
    emit filterChange(m_filters);
    if (m_query && m_proxyConfig.value("remoteFilter", true).toBool())
        commitProxy();
}
bool ETable::setPage(int page)
{
    if (!isEnabled() || page < 1 || page > pageCount() || page == m_page)
        return false;
    m_page = page;
    rebuild();
    emit pageChanged(page);
    if (m_query)
        commitProxy();
    return true;
}
bool ETable::toggleGroup(const QString &key)
{
    if (!isEnabled())
        return false;
    if (m_collapsedGroups.contains(key))
        m_collapsedGroups.remove(key);
    else
        m_collapsedGroups.insert(key);
    rebuild();
    return true;
}
bool ETable::toggleRowExpansion(const QVariant &key, bool expanded)
{
    const auto candidate = entry(key);
    if (!isEnabled() || candidate.isEmpty() || candidate.value("disabled").toBool() ||
        !candidate.value("hasChildren").toBool() && !m_expandFactory)
        return false;
    if (m_expandAll)
    {
        m_expanded.clear();
        for (const auto &raw : m_allRows)
            if (raw.toMap().value("hasChildren").toBool() || m_expandFactory)
                m_expanded.append(raw.toMap().value("key"));
        m_expandAll = false;
    }
    for (int index = m_expanded.size() - 1; index >= 0; --index)
        if (same(m_expanded[index], key))
            m_expanded.removeAt(index);
    if (expanded)
        m_expanded.append(key);
    rebuild();
    const auto revision = m_revision;
    const QPointer<ETable> guard(this);
    emit expandChange(candidate.value("row").toMap(), expanded);
    if (guard && expanded && m_lazy && revision == m_revision && contains(m_expanded, key))
        loadRow(candidate);
    return true;
}
bool ETable::loadRow(const QVariantMap &candidate)
{
    const auto key   = candidate.value("key");
    const auto id    = identity(key);
    const auto row   = candidate.value("row").toMap();
    const auto field = m_treeProps.value("children", "children").toString();
    if (!m_load || !m_lazy || !candidate.value("hasChildren").toBool() || m_pendingLoads.contains(id) ||
        m_loadedKeys.contains(id) || !EPickerFormats::list(row.value(field)).isEmpty())
        return false;

    const auto request = ++m_loadSerial;
    m_pendingLoads.insert(id, request);
    const QPointer<ETable> guard(this);
    const auto method  = m_load;
    const auto resolve = [guard, key, id, request](const QVariantList &children, const QString &error)
    {
        if (!guard)
            return;
        QMetaObject::invokeMethod(
            guard,
            [guard, key, id, request, children, error]
            {
                if (!guard || guard->m_pendingLoads.value(id) != request)
                    return;
                guard->m_pendingLoads.remove(id);
                if (!error.isEmpty())
                {
                    emit guard->operationFailed("load", error);
                    return;
                }
                guard->updateKeyChildren(key, children);
            },
            Qt::QueuedConnection);
    };
    try
    {
        method(row, resolve);
    }
    catch (const std::exception &error)
    {
        resolve({}, QString::fromUtf8(error.what()));
    }
    catch (...)
    {
        resolve({}, tr("Loading failed"));
    }
    return true;
}
bool ETable::changeRow(QVariantList &rows,
                       const QVariantList &path,
                       const QString &property,
                       const QVariant &value) const
{
    if (path.isEmpty())
        return false;
    const auto children = m_treeProps.value("children", "children").toString();
    QList<QVariantList> levels;
    auto list = rows;
    for (const auto &part : path)
    {
        const int index = part.toInt();
        if (index < 0 || index >= list.size())
            return false;
        levels.append(list);
        list = EPickerFormats::list(list[index].toMap().value(children));
    }
    auto changed = levels.last();
    auto record  = changed[path.last().toInt()].toMap();
    if (!setValueAt(record, property, value))
        return false;
    changed[path.last().toInt()] = record;
    for (int depth = levels.size() - 2; depth >= 0; --depth)
    {
        auto level                 = levels[depth];
        auto parent                = level[path[depth].toInt()].toMap();
        parent[children]           = changed;
        level[path[depth].toInt()] = parent;
        changed                    = level;
    }
    rows = changed;
    return true;
}
bool ETable::updateKeyChildren(const QVariant &key, const QVariantList &children)
{
    const auto candidate = entry(key);
    if (candidate.isEmpty())
        return false;
    auto rows = m_rows;
    if (!changeRow(
            rows, candidate.value("path").toList(), m_treeProps.value("children", "children").toString(), children))
        return false;
    const auto id = identity(candidate.value("key"));
    m_pendingLoads.remove(id);
    m_loadedKeys.insert(id);
    const int level = candidate.value("level").toInt();
    for (int i = candidate.value("treeIndex").toInt() + 1; i < m_allRows.size(); ++i)
    {
        const auto child = m_allRows.at(i).toMap();
        if (child.value("level").toInt() <= level)
            break;
        const auto childId = identity(child.value("key"));
        m_pendingLoads.remove(childId);
        m_loadedKeys.remove(childId);
    }
    apply(rows, "load", false);
    return true;
}
void ETable::record(const QString &action)
{
    if (m_historyLimit <= 0)
        return;
    m_undo.append({{"rows", m_rows}, {"action", action}});
    while (m_undo.size() > m_historyLimit)
        m_undo.removeFirst();
    m_redo.clear();
}
void ETable::apply(const QVariantList &rows, const QString &action, bool history)
{
    if (history)
        record(action);
    ++m_revision;
    ++m_validationRevision;
    if (action != "load")
    {
        m_pendingLoads.clear();
        m_loadedKeys.clear();
    }
    m_rows = rows;
    rebuild();
    emit rowsChanged();
    emit dataChange(rows, action);
}
void ETable::resetSource()
{
    m_source = m_rows;
    m_undo.clear();
    m_redo.clear();
}
void ETable::revertData()
{
    if (isEnabled())
        apply(m_source, "revert");
}
bool ETable::undo()
{
    if (!isEnabled() || m_validating || m_undo.isEmpty())
        return false;
    const auto state = m_undo.takeLast();
    m_redo.append({{"rows", m_rows}, {"action", state.value("action")}});
    cancelEdit();
    apply(state.value("rows").toList(), "undo", false);
    return true;
}
bool ETable::redo()
{
    if (!isEnabled() || m_validating || m_redo.isEmpty())
        return false;
    const auto state = m_redo.takeLast();
    m_undo.append({{"rows", m_rows}, {"action", state.value("action")}});
    cancelEdit();
    apply(state.value("rows").toList(), "redo", false);
    return true;
}
QVariantMap ETable::getRecordset() const
{
    const auto baseline = flatRows(m_source, m_treeProps.value("children", "children").toString(), m_rowKey);
    QVariantList inserted, removed, updated;
    for (const auto &raw : m_allRows)
    {
        const auto candidate = raw.toMap();
        QVariantMap previous;
        for (const auto &source : baseline)
            if (same(source.toMap().value("key"), candidate.value("key")))
            {
                previous = source.toMap();
                break;
            }
        if (previous.isEmpty())
            inserted.append(candidate.value("row"));
        else if (previous.value("row") != candidate.value("row"))
            updated.append(candidate.value("row"));
    }
    for (const auto &raw : baseline)
        if (entry(raw.toMap().value("key")).isEmpty())
            removed.append(raw.toMap().value("row"));
    return {{"insertRecords", inserted}, {"removeRecords", removed}, {"updateRecords", updated}};
}
bool ETable::insertRows(const QVariantList &rows, int position)
{
    if (!isEnabled() || m_validating || position < 0 || position > m_rows.size() || rows.isEmpty())
        return false;
    for (const auto &row : rows)
        if (row.userType() != QMetaType::QVariantMap)
            return false;
    if (!m_rowKey.isEmpty() &&
        !validRowKeys(flatRows(rows, m_treeProps.value("children", "children").toString(), m_rowKey), m_allRows))
        return false;
    auto next = m_rows;
    for (int index = 0; index < rows.size(); ++index)
        next.insert(position + index, rows[index]);
    apply(next, "insert");
    return true;
}
bool ETable::removeRows(const QVariantList &keys)
{
    if (!isEnabled() || m_validating || keys.isEmpty())
        return false;
    QList<QVariantList> paths;
    for (const auto &key : keys)
    {
        const auto candidate = entry(key);
        if (!candidate.isEmpty())
            paths.append(candidate.value("path").toList());
    }
    if (paths.isEmpty())
        return false;
    std::sort(paths.begin(),
              paths.end(),
              [](const QVariantList &left, const QVariantList &right)
              {
                  for (int index = 0; index < qMin(left.size(), right.size()); ++index)
                      if (left[index] != right[index])
                          return left[index].toInt() > right[index].toInt();
                  return left.size() > right.size();
              });
    paths.erase(std::unique(paths.begin(), paths.end()), paths.end());
    auto next        = m_rows;
    const auto field = m_treeProps.value("children", "children").toString();
    for (const auto &path : paths)
    {
        bool parentSelected = false;
        for (const auto &other : paths)
            if (other.size() < path.size() && path.mid(0, other.size()) == other)
                parentSelected = true;
        if (parentSelected)
            continue;
        if (path.size() == 1)
        {
            next.removeAt(path[0].toInt());
            continue;
        }
        auto parent = next;
        for (int index = 0; index < path.size() - 1; ++index)
            parent = EPickerFormats::list(parent.value(path[index].toInt()).toMap().value(field));
        parent.removeAt(path.last().toInt());
        if (!changeRow(next, path.mid(0, path.size() - 1), field, parent))
            return false;
    }
    apply(next, "remove");
    return true;
}
bool ETable::removeSelectedRows()
{
    return removeRows(m_selection);
}
bool ETable::moveRow(int from, int to)
{
    if (!isEnabled() || m_validating || !m_sorts.isEmpty() || !m_groupFields.isEmpty() || from < 0 || to < 0 ||
        from >= m_rows.size() || to >= m_rows.size() || from == to)
        return false;
    for (const auto &raw : m_allRows)
        if (raw.toMap().value("level").toInt())
            return false;
    auto next = m_rows;
    next.move(from, to);
    apply(next, "moveRow");
    emit rowReordered(from, to);
    return true;
}
bool ETable::moveColumn(int from, int to)
{
    if (!isEnabled() || from < 0 || to < 0 || from >= m_visibleColumns.size() || to >= m_visibleColumns.size() ||
        from == to)
        return false;
    const auto source = m_visibleColumns[from].toMap(), target = m_visibleColumns[to].toMap();
    if (source.value("fixed") != target.value("fixed") || source.value("_groupPath") != target.value("_groupPath"))
        return false;
    m_columnOrder.clear();
    for (const auto &raw : m_visibleColumns)
        m_columnOrder.append(columnKey(raw.toMap()));
    m_columnOrder.move(from, to);
    rebuildColumns();
    rebuild();
    emit columnReordered(from, to);
    return true;
}
bool ETable::setColumnVisible(const QString &key, bool visible)
{
    if (!isEnabled() || definition(key).isEmpty())
        return false;
    const auto canonical = columnKey(definition(key));
    m_hiddenColumns.removeAll(canonical);
    if (!visible)
        m_hiddenColumns.append(canonical);
    rebuildColumns();
    rebuild();
    emit columnVisibilityChanged(canonical, visible);
    return true;
}
bool ETable::resizeColumn(const QString &key, int width)
{
    const auto column = definition(key);
    if (!isEnabled() || column.isEmpty() || width < 24)
        return false;
    m_widths[columnKey(column)] = width;
    render();
    return true;
}
QVariantMap ETable::saveLayout() const
{
    const QVariantMap layout{{"widths", m_widths}, {"hiddenColumns", m_hiddenColumns}, {"columnOrder", m_columnOrder}};
    if (!m_layoutKey.isEmpty())
    {
        QSettings settings("EUI", "WidgetsTableLayouts");
        settings.setValue(m_layoutKey, layout);
        settings.sync();
    }
    return layout;
}
bool ETable::restoreLayout(const QVariantMap &layout)
{
    if (!isEnabled())
        return false;
    QVariantMap state = layout;
    if (state.isEmpty() && !m_layoutKey.isEmpty())
    {
        QSettings settings("EUI", "WidgetsTableLayouts");
        state = settings.value(m_layoutKey).toMap();
    }
    const auto widths = state.value("widths").toMap();
    for (auto it = widths.cbegin(); it != widths.cend(); ++it)
        if (it.value().toInt() < 24)
            return false;
    m_widths        = widths;
    m_hiddenColumns = state.value("hiddenColumns").toStringList();
    m_columnOrder   = state.value("columnOrder").toStringList();
    rebuildColumns();
    rebuild();
    return true;
}
QVariant ETable::converted(const QVariantMap &column, const QVariant &value) const
{
    const auto key = columnKey(column), property = field(column);
    if (m_parsers.contains(key))
        return m_parsers.value(key)(value);
    if (m_parsers.contains(property))
        return m_parsers.value(property)(value);
    const auto type = column.value("editRender").toMap().value("type").toString();
    if (type == "number")
    {
        if (!value.isValid() || value.isNull() || value.userType() == QMetaType::QString && value.toString().isEmpty())
            return {};
        bool valid          = false;
        const double number = value.toDouble(&valid);
        if (!valid || !std::isfinite(number))
            throw std::runtime_error("Invalid number");
        return number;
    }
    if (type == "checkbox" || type == "switch")
        return value.userType() == QMetaType::Bool ? value.toBool()
                                                   : value.toString() == "true" || value.toString() == "1";
    return value;
}
void ETable::clearValidate()
{
    m_errors.clear();
    render();
}
void ETable::runValidation(const QVariantList &changes, std::function<void(bool)> callback)
{
    if (m_validating)
    {
        if (callback)
            callback(false);
        return;
    }
    m_validating        = true;
    const auto revision = ++m_validationRevision;
    m_errors.clear();
    emit validatingChanged(true);
    validateNext(0, revision, changes, std::move(callback));
}
void ETable::validateNext(int index, quint64 revision, const QVariantList &changes, std::function<void(bool)> callback)
{
    if (revision != m_validationRevision)
    {
        if (callback)
            callback(false);
        return;
    }
    if (index >= changes.size())
    {
        m_validating = false;
        for (const auto &item : m_validationItems)
            if (item)
                item->deleteLater();
        m_validationItems.clear();
        emit validatingChanged(false);
        const bool valid = m_errors.isEmpty();
        render();
        emit validationFinished(valid, m_errors);
        if (callback)
            callback(valid);
        return;
    }
    const auto change   = changes[index].toMap();
    const auto column   = change.value("column").toMap();
    const auto property = field(column);
    const auto key      = change.value("key");
    auto rules          = EPickerFormats::list(m_editRules.value(property, column.value("rules")));
    if (rules.isEmpty() && m_editRules.value(property, column.value("rules")).userType() == QMetaType::QVariantMap)
        rules.append(m_editRules.value(property, column.value("rules")));
    auto *item = new EFormItem(this);
    item->hide();
    auto *control = new QWidget(item);
    control->setProperty("value", change.value("value"));
    item->setValueProperty("value");
    item->setField(property, property, control);
    item->setValidateEvent(false);
    item->setValidateOnChange(false);
    QList<EFormRule> checks;
    for (const auto &rule : rules)
        checks.append({rule.toMap(), {}, {}});
    const auto method = m_validators.value(columnKey(column), m_validators.value(property));
    if (method)
    {
        const auto row = change.value("row", entry(key).value("row")).toMap();
        checks.append({{},
                       {},
                       [method, row](const QVariant &value, std::function<void(const QVariant &)> done)
                       {
                           method(value,
                                  row,
                                  [done](const QString &message)
                                  { done(message.isEmpty() ? QVariant(true) : QVariant(message)); });
                       }});
    }
    item->setValidationRules(checks);
    m_validationItems.append(item);
    const QPointer<ETable> guard(this);
    item->validateAsync(
        [guard, index, revision, changes, callback, change, property](bool valid, const QString &message, bool canceled)
        {
            if (!guard)
            {
                if (callback)
                    callback(false);
                return;
            }
            if (revision != guard->m_validationRevision)
            {
                if (callback)
                    callback(false);
                return;
            }
            if (!valid && !canceled)
                guard->m_errors.append(
                    QVariantMap{{"key", change.value("key")}, {"prop", property}, {"message", message}});
            if (canceled)
            {
                guard->m_validating = false;
                emit guard->validatingChanged(false);
                if (callback)
                    callback(false);
                return;
            }
            QTimer::singleShot(0,
                               guard,
                               [guard, index, revision, changes, callback]
                               {
                                   if (guard)
                                       guard->validateNext(index + 1, revision, changes, callback);
                               });
        });
}
bool ETable::validate(std::function<void(bool)> callback)
{
    if (m_validating)
        return false;
    QVariantList changes;
    for (const auto &raw : m_allRows)
        for (const auto &definition : m_leaves)
        {
            const auto column   = definition.toMap();
            const auto property = field(column);
            if (m_editRules.contains(property) || column.contains("rules") || m_validators.contains(property) ||
                m_validators.contains(columnKey(column)))
                changes.append(QVariantMap{{"key", raw.toMap().value("key")},
                                           {"column", column},
                                           {"value", valueAt(raw.toMap().value("row"), property)}});
        }
    runValidation(changes, std::move(callback));
    return true;
}
bool ETable::setCellValue(const QVariant &row, const QString &property, const QVariant &value, bool validateValue)
{
    return setCells({QVariantMap{{"key", row}, {"prop", property}, {"value", value}}}, {}, "edit", validateValue);
}
bool ETable::setCells(const QVariantList &changes,
                      std::function<void(bool)> callback,
                      const QString &action,
                      bool validateValues)
{
    if (!isEnabled() || m_validating || changes.isEmpty())
        return false;
    QVariantList prepared;
    try
    {
        for (const auto &raw : changes)
        {
            auto change       = raw.toMap();
            const auto row    = entry(change.value("key", change.value("row")));
            const auto column = definition(change.value("prop").toString());
            if (!canEdit(row, column))
                throw std::runtime_error("The cell is not editable");
            const auto value = converted(column, change.value("value"));
            prepared.append(QVariantMap{{"key", row.value("key")}, {"column", column}, {"value", value}});
        }
    }
    catch (const std::exception &error)
    {
        emit operationFailed(action, QString::fromUtf8(error.what()));
        if (callback)
            callback(false);
        return false;
    }
    catch (...)
    {
        emit operationFailed(action, tr("Invalid value"));
        if (callback)
            callback(false);
        return false;
    }
    const auto revision = m_revision;
    const QPointer<ETable> guard(this);
    const auto done = [guard, revision, prepared, callback, action](bool valid)
    {
        if (!guard || !valid || guard->m_revision != revision)
        {
            if (callback)
                callback(false);
            return;
        }
        auto next = guard->m_rows;
        for (const auto &raw : prepared)
        {
            const auto change = raw.toMap();
            const auto row    = guard->entry(change.value("key"));
            if (!guard->changeRow(
                    next, row.value("path").toList(), field(change.value("column").toMap()), change.value("value")))
            {
                emit guard->operationFailed(action, QStringLiteral("Invalid field path"));
                if (callback)
                    callback(false);
                return;
            }
        }
        guard->apply(next, action);
        for (const auto &raw : prepared)
        {
            if (!guard)
                return;
            const auto change = raw.toMap();
            const auto row    = guard->entry(change.value("key"));
            emit guard->edited(
                row.value("index").toInt(), field(change.value("column").toMap()), change.value("value"));
            emit guard->cellValueChanged(
                row.value("row").toMap(), change.value("column").toMap(), change.value("value"));
        }
        if (guard && !guard->m_editing.isEmpty())
        {
            const auto edit = guard->m_editing;
            guard->m_editing.clear();
            emit guard->editClosed(guard->entry(edit.value("key")).value("row").toMap(),
                                   guard->definition(edit.value("prop").toString()),
                                   true);
        }
        if (callback)
            callback(true);
    };
    if (validateValues)
        runValidation(prepared, done);
    else
        done(true);
    return true;
}
bool ETable::editCell(const QVariant &row, const QString &property, const QVariant &initialValue)
{
    const auto candidate = entry(row), column = definition(property);
    if (!canEdit(candidate, column) || m_validating)
        return false;
    int display = -1, position = -1;
    for (int index = 0; index < m_display.size(); ++index)
        if (!m_display[index].toMap().value("detail").toBool() && same(m_display[index].toMap().value("key"), row))
        {
            display = index;
            break;
        }
    for (int index = 0; index < m_visibleColumns.size(); ++index)
        if (field(m_visibleColumns[index].toMap()) == property)
        {
            position = index;
            break;
        }
    if (display < 0 || position < 0)
        return false;
    m_editing = {{"key", row}, {"prop", property}};
    setCurrentCell(display, position);
    if (m_editConfig.value("mode").toString() == "row")
    {
        for (int index = 0; index < columnCount(); ++index)
            if (auto *cell = item(display, index))
                if (canEdit(candidate, m_visibleColumns[index].toMap()))
                    openPersistentEditor(cell);
    }
    else
        editItem(item(display, position));
    if (initialValue.isValid())
        setCellValue(row, property, initialValue);
    emit editStarted(candidate.value("row").toMap(), column);
    return true;
}
void ETable::cancelEdit()
{
    if (m_editing.isEmpty())
        return;
    const auto editing = m_editing;
    m_editing.clear();
    for (int row = 0; row < rowCount(); ++row)
        for (int column = 0; column < columnCount(); ++column)
            if (auto *cell = item(row, column))
                closePersistentEditor(cell);
    setFocus();
    render();
    emit editClosed(
        entry(editing.value("key")).value("row").toMap(), definition(editing.value("prop").toString()), false);
}
bool ETable::commitEdit()
{
    if (m_editing.isEmpty() || m_validating)
        return false;
    setFocus();
    for (int row = 0; row < rowCount(); ++row)
        for (int column = 0; column < columnCount(); ++column)
            if (auto *cell = item(row, column))
                closePersistentEditor(cell);
    return true;
}
bool ETable::commitProxy(const QString &action, const QVariantMap &parameters)
{
    if (!isEnabled())
        return false;
    if (action != "query" && action != "reload")
    {
        if (!m_proxyActions.contains(action) || m_loading)
            return false;
        const auto method   = m_proxyActions.value(action);
        const auto revision = m_revision;
        const QPointer<ETable> guard(this);
        return validate(
            [guard, method, revision, action](bool valid)
            {
                if (!guard || !valid)
                    return;
                guard->setLoading(true);
                const auto completed = std::make_shared<bool>(false);
                const auto done      = [guard, revision, action, completed](bool success, const QString &error)
                {
                    if (!guard)
                        return;
                    QMetaObject::invokeMethod(
                        guard,
                        [guard, revision, action, completed, success, error]
                        {
                            if (!guard || *completed)
                                return;
                            *completed = true;
                            guard->setLoading(false);
                            if (!error.isEmpty())
                                emit guard->operationFailed(action, error);
                            if (success && guard->m_revision == revision)
                                guard->resetSource();
                        },
                        Qt::QueuedConnection);
                };
                try
                {
                    method({{"records", guard->getRecordset()},
                            {"selectedRows", guard->selectedRows()},
                            {"form", guard->m_queryForm}},
                           done);
                }
                catch (const std::exception &error)
                {
                    done(false, QString::fromUtf8(error.what()));
                }
                catch (...)
                {
                    done(false, QStringLiteral("Proxy action failed"));
                }
            });
    }
    if (!m_query)
        return false;
    if (action == "reload")
        m_page = 1;
    const auto generation = ++m_queryRevision;
    setLoading(true);
    const QPointer<ETable> guard(this);
    const auto completed = std::make_shared<bool>(false);
    QVariantMap context{
        {"page", m_page}, {"pageSize", m_pageSize}, {"sorts", m_sorts}, {"filters", m_filters}, {"form", m_queryForm}};
    for (auto it = parameters.cbegin(); it != parameters.cend(); ++it)
        context[it.key()] = it.value();
    const auto done = [guard, generation, completed](const QVariant &result, const QString &error)
    {
        if (!guard)
            return;
        QMetaObject::invokeMethod(
            guard,
            [guard, generation, completed, result, error]
            {
                if (!guard || *completed || guard->m_queryRevision != generation)
                    return;
                *completed = true;
                guard->setLoading(false);
                auto failure = error;
                QVariantList rows;
                if (failure.isEmpty())
                {
                    if (result.userType() == QMetaType::QVariantList)
                        rows = result.toList();
                    else
                    {
                        const auto map    = result.toMap();
                        const auto source = map.value("rows", map.value("data"));
                        if (source.userType() != QMetaType::QVariantList)
                            failure = QStringLiteral("The data proxy must return an array or {rows,total}");
                        else
                            rows = source.toList();
                    }
                }
                if (!failure.isEmpty())
                {
                    emit guard->operationFailed("query", failure);
                    return;
                }
                guard->m_total = qMax(0,
                                      result.userType() == QMetaType::QVariantList
                                          ? int(rows.size())
                                          : result.toMap().value("total", rows.size()).toInt());
                guard->apply(rows, "query", false);
                guard->m_source = rows;
                guard->m_undo.clear();
                guard->m_redo.clear();
                emit guard->queryCompleted(result);
            },
            Qt::QueuedConnection);
    };
    try
    {
        m_query(context, done);
    }
    catch (const std::exception &error)
    {
        done({}, QString::fromUtf8(error.what()));
    }
    catch (...)
    {
        done({}, QStringLiteral("Query failed"));
    }
    return true;
}
void ETable::setRowKey(const QString &key)
{
    if (m_rowKey != key)
    {
        m_pendingLoads.clear();
        m_loadedKeys.clear();
    }
    m_rowKey = key;
    rebuild();
}
void ETable::setEditable(bool editable)
{
    m_editable = editable;
    setEditTriggers(editable ? QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed
                             : QAbstractItemView::NoEditTriggers);
    render();
}
void ETable::setLoading(bool loading)
{
    if (m_loading == loading)
        return;
    m_loading = loading;
    viewport()->update();
    emit loadingChanged(loading);
}
void ETable::setPagination(bool enabled)
{
    m_pagination = enabled;
    rebuild();
}
void ETable::setPageSize(int size)
{
    if (size < 1 || size == m_pageSize)
        return;
    m_pageSize = size;
    m_page     = qBound(1, m_page, pageCount());
    rebuild();
    if (m_query)
        commitProxy();
}
void ETable::setTotal(int total)
{
    m_total = qMax(0, total);
    rebuild();
}
void ETable::setMultiSort(bool enabled)
{
    m_multiSort = enabled;
}
void ETable::setKeepSource(bool enabled)
{
    m_keepSource = enabled;
    if (enabled)
        resetSource();
}
void ETable::setHistoryLimit(int count)
{
    m_historyLimit = qMax(0, count);
    while (m_undo.size() > m_historyLimit)
        m_undo.removeFirst();
    while (m_redo.size() > m_historyLimit)
        m_redo.removeFirst();
}
void ETable::setRowHeight(int height)
{
    m_rowHeight = qMax(1, height);
    render();
}
void ETable::setHeaderHeight(int height)
{
    m_headerHeight = qMax(1, height);
    render();
}
void ETable::setShowHeader(bool visible)
{
    horizontalHeader()->setVisible(visible);
    arrange();
    updateGeometry();
}
void ETable::setShowSummary(bool visible)
{
    m_showSummary = visible;
    render();
}
void ETable::setShowFooter(bool visible)
{
    m_showFooter = visible;
    render();
}
void ETable::setFooterData(const QVariantList &rows)
{
    m_footer = rows;
    render();
}
void ETable::setSummaryText(const QString &text)
{
    m_sumText = text;
    render();
}
void ETable::setGroupFields(const QStringList &fields)
{
    m_groupFields = fields;
    rebuild();
}
void ETable::setTreeProps(const QVariantMap &props)
{
    if (m_treeProps != props)
    {
        m_pendingLoads.clear();
        m_loadedKeys.clear();
    }
    m_treeProps = props;
    rebuild();
}
void ETable::setLazy(bool enabled)
{
    if (m_lazy != enabled)
    {
        m_pendingLoads.clear();
        m_loadedKeys.clear();
    }
    m_lazy = enabled;
    rebuild();
}
void ETable::setDefaultExpandAll(bool enabled)
{
    m_expandAll = enabled;
    rebuild();
}
void ETable::setExpandRowKeys(const QVariantList &keys)
{
    m_expanded  = keys;
    m_expandAll = false;
    rebuild();
}
void ETable::setSelectionReserve(bool enabled)
{
    m_reserve = enabled;
    if (!enabled)
        m_selectionCache.clear();
}
void ETable::setRangeSelection(bool enabled)
{
    m_range = enabled;
    setSelectionBehavior(enabled ? QAbstractItemView::SelectItems : QAbstractItemView::SelectRows);
    setSelectionMode(enabled ? QAbstractItemView::ExtendedSelection : QAbstractItemView::ExtendedSelection);
}
void ETable::setKeyboardNavigation(bool enabled)
{
    m_keyboard = enabled;
    setFocusPolicy(enabled ? Qt::StrongFocus : Qt::ClickFocus);
}
void ETable::setTypingEdit(bool enabled)
{
    m_typing = enabled;
}
void ETable::setRowDraggable(bool enabled)
{
    m_rowDraggable = enabled;
    arrange();
    setDragEnabled(enabled);
    setAcceptDrops(enabled);
    setDragDropMode(enabled ? QAbstractItemView::InternalMove : QAbstractItemView::NoDragDrop);
}
void ETable::setColumnDraggable(bool enabled)
{
    m_columnDraggable = enabled;
    horizontalHeader()->setSectionsMovable(enabled);
}
void ETable::setMergeCells(const QVariantList &merges)
{
    m_merges = merges;
    render();
}
void ETable::setMergeFooterCells(const QVariantList &merges)
{
    m_footerMerges = merges;
    render();
}
void ETable::setEditRules(const QVariantMap &rules)
{
    m_editRules = rules;
}
void ETable::setEditConfig(const QVariantMap &config)
{
    m_editConfig = config;
}
void ETable::setProxyConfig(const QVariantMap &config)
{
    m_proxyConfig = config;
}
void ETable::setQueryForm(const QVariantMap &form)
{
    m_queryForm = form;
}
void ETable::insertEmptyRow()
{
    QVariantMap row;
    if (!m_rowKey.isEmpty())
    {
        qint64 key = m_allRows.size() + 1;
        while (!entry(key).isEmpty())
            ++key;
        if (!setValueAt(row, m_rowKey, key))
            return;
    }
    insertRows({row});
}
void ETable::setShowToolbar(bool visible)
{
    if (visible && !m_toolbar->findChild<ESpace *>("tableToolbar"))
        createToolbar();
    m_showToolbar = visible;
    arrange();
    updateGeometry();
}
void ETable::setShowColumnSettings(bool visible)
{
    if (visible == m_showSettings)
        return;
    auto *settings = m_toolbar->findChild<ETextButton *>("tableColumnSettings");
    auto *count    = m_toolbar->findChild<EText *>("tableRowCount");
    if (!settings)
    {
        count = new EText(m_toolbar);
        count->setObjectName("tableRowCount");
        count->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        settings = new ETextButton(columnSettingsText(), m_toolbar);
        settings->setObjectName("tableColumnSettings");
        settings->setSize(ESize::Small);
        settings->setIconSource(int(EIcons::IconType::SLIDERS));
        connect(settings,
                &EButton::clicked,
                this,
                [this, settings]
                {
                    auto *menu = new QMenu(settings);
                    menu->setAttribute(Qt::WA_DeleteOnClose);
                    for (const auto &raw : m_leaves)
                    {
                        const auto column = raw.toMap();
                        auto *action      = menu->addAction(column.value("label", field(column)).toString());
                        action->setCheckable(true);
                        action->setChecked(!m_hiddenColumns.contains(columnKey(column)));
                        connect(action,
                                &QAction::toggled,
                                this,
                                [this, column](bool checked) { setColumnVisible(columnKey(column), checked); });
                    }
                    menu->popup(settings->mapToGlobal(QPoint(0, settings->height())));
                });
    }
    m_showSettings = visible;
    settings->setVisible(visible);
    count->setVisible(visible);
    arrange();
    updateGeometry();
}
void ETable::setBorderMode(const QString &mode)
{
    setShowGrid(false);
    setFrameShape(mode == "none" ? QFrame::NoFrame : QFrame::StyledPanel);
    viewport()->update();
    for (auto *header : {horizontalHeader(), m_frozenLeft->horizontalHeader(), m_frozenRight->horizontalHeader()})
    {
        header->setProperty("euiBorderMode", mode);
        header->parentWidget()->update();
        header->viewport()->update();
    }
}
void ETable::setStripe(bool enabled)
{
    setAlternatingRowColors(enabled);
    m_frozenLeft->viewport()->update();
    m_frozenRight->viewport()->update();
}
void ETable::setLayoutKey(const QString &key)
{
    m_layoutKey = key;
    arrange();
    if (!key.isEmpty())
        restoreLayout({});
}
void ETable::setColumnDelegate(const QString &key, QAbstractItemDelegate *delegate)
{
    if (!delegate)
        return;
    for (int index = 0; index < m_visibleColumns.size(); ++index)
        if (columnKey(m_visibleColumns[index].toMap()) == key || field(m_visibleColumns[index].toMap()) == key)
            setItemDelegateForColumn(index, delegate);
}
void ETable::setSortMethod(const QString &key, std::function<int(const QVariantMap &, const QVariantMap &)> method)
{
    if (method)
        m_sortMethods[key] = std::move(method);
    else
        m_sortMethods.remove(key);
    rebuild();
}
void ETable::setFilterMethod(const QString &key, std::function<bool(const QVariant &, const QVariantMap &)> method)
{
    if (method)
        m_filterMethods[key] = std::move(method);
    else
        m_filterMethods.remove(key);
    rebuild();
}
void ETable::setFormatter(const QString &key, std::function<QString(const QVariant &, const QVariantMap &, int)> method)
{
    if (method)
        m_formatters[key] = std::move(method);
    else
        m_formatters.remove(key);
    render();
}
void ETable::setParser(const QString &key, std::function<QVariant(const QVariant &)> method)
{
    if (method)
        m_parsers[key] = std::move(method);
    else
        m_parsers.remove(key);
}
void ETable::setCellFactory(const QString &key,
                            std::function<QWidget *(const QVariantMap &, const QVariantMap &, QWidget *)> factory)
{
    if (factory)
        m_cellFactories[key] = std::move(factory);
    else
        m_cellFactories.remove(key);
    render();
}
void ETable::setExpandFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory)
{
    m_expandFactory = std::move(factory);
    rebuild();
}
void ETable::setRowSelectable(std::function<bool(const QVariantMap &, int)> method)
{
    m_selectable = std::move(method);
    render();
}
void ETable::setSpanMethod(std::function<QSize(const QVariantMap &, const QVariantMap &, int, int)> method)
{
    m_spanMethod = std::move(method);
    render();
}
void ETable::setFooterMethod(std::function<QVariantList(const QVariantList &, const QVariantList &)> method)
{
    m_footerMethod = std::move(method);
    render();
}
void ETable::setSummaryMethod(std::function<QVariantList(const QVariantList &, const QVariantList &)> method)
{
    m_summaryMethod = std::move(method);
    render();
}
void ETable::setCellStyle(std::function<QVariantMap(const QVariantMap &, const QVariantMap &, int, int)> method)
{
    m_cellStyle = std::move(method);
    render();
}
void ETable::setRowStyle(std::function<QVariantMap(const QVariantMap &, int)> method)
{
    m_rowStyle = std::move(method);
    render();
}
void ETable::setLoad(
    std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString &)>)> method)
{
    m_load = std::move(method);
    m_pendingLoads.clear();
    ++m_revision;
}
void ETable::setQuery(
    std::function<void(const QVariantMap &, std::function<void(const QVariant &, const QString &)>)> method)
{
    m_query = std::move(method);
    ++m_queryRevision;
    setLoading(false);
    rebuild();
}
void ETable::setProxyAction(const QString &action,
                            std::function<void(const QVariantMap &, std::function<void(bool, const QString &)>)> method)
{
    if (method)
        m_proxyActions[action] = std::move(method);
    else
        m_proxyActions.remove(action);
}
void ETable::setCellValidator(
    const QString &key,
    std::function<void(const QVariant &, const QVariantMap &, std::function<void(const QString &)>)> method)
{
    if (method)
        m_validators[key] = std::move(method);
    else
        m_validators.remove(key);
}
bool ETable::selectCell(int row, int column, bool extend, bool append)
{
    if (!isEnabled() || row < 0 || column < 0 || row >= m_display.size() || column >= m_visibleColumns.size() ||
        m_display[row].toMap().value("group").toBool() || m_display[row].toMap().value("detail").toBool())
        return false;
    const int startRow    = extend ? m_area.value("startRow", row).toInt() : row,
              startColumn = extend ? m_area.value("startColumn", column).toInt() : column;
    m_area = {{"startRow", startRow}, {"startColumn", startColumn}, {"endRow", row}, {"endColumn", column}};
    const QSignalBlocker blocker(this);
    if (!append)
        QTableWidget::clearSelection();
    setRangeSelected(
        QTableWidgetSelectionRange(
            qMin(startRow, row), qMin(startColumn, column), qMax(startRow, row), qMax(startColumn, column)),
        true);
    setCurrentCell(row, column, QItemSelectionModel::NoUpdate);
    scrollToItem(item(row, column));
    emit cellAreaChangedByUser(m_area);
    return true;
}
QVariantMap ETable::cellArea() const
{
    return m_area;
}
bool ETable::navigateCell(int rows, int columns, bool extend)
{
    if (!m_keyboard || !isEnabled() || m_display.isEmpty() || m_visibleColumns.isEmpty())
        return false;
    int row    = qBound(0, currentRow() + rows, int(m_display.size()) - 1),
        column = qBound(0, currentColumn() + columns, int(m_visibleColumns.size()) - 1);
    while (row >= 0 && row < m_display.size() &&
           (m_display[row].toMap().value("group").toBool() || m_display[row].toMap().value("detail").toBool()))
        row += rows < 0 ? -1 : 1;
    return selectCell(row, column, extend);
}
void ETable::updateGeometries()
{
    if (m_arranging)
        return;
    QTableWidget::updateGeometries();
    arrange();
    scheduleMaterialize();
}
void ETable::resizeEvent(QResizeEvent *event)
{
    QTableWidget::resizeEvent(event);
    arrange();
    scheduleMaterialize();
}
void ETable::paintEvent(QPaintEvent *event)
{
    materialize();
    QTableWidget::paintEvent(event);
    const bool empty = !m_loading && m_display.isEmpty() && (rowCount() == 0 || m_showFooter || m_showSummary);
    updateItemViewEmpty(m_emptyView, viewport(), empty, empty ? emptyText() : QString());
    if (m_loading)
    {
        QPainter painter(viewport());
        auto fill = ETheme::instance()->surface();
        fill.setAlpha(220);
        painter.fillRect(viewport()->rect(), fill);
        painter.setPen(ETheme::instance()->text());
        painter.drawText(viewport()->rect(), Qt::AlignCenter, EConfigProvider::textFor(this, "Loading3"));
    }
}
void ETable::mouseMoveEvent(QMouseEvent *event)
{
    QTableWidget::mouseMoveEvent(event);
    const auto index = indexAt(event->pos());
    if (index.row() == m_hoverRow && index.column() == m_hoverColumn)
        return;
    if (m_hoverRow >= 0 && m_hoverRow < m_display.size() && m_hoverColumn >= 0 &&
        m_hoverColumn < m_visibleColumns.size())
        emit cellMouseLeft(
            m_display[m_hoverRow].toMap().value("row").toMap(), m_visibleColumns[m_hoverColumn].toMap(), m_hoverRow);
    if (m_cellTooltip)
        m_cellTooltip->hide();
    m_hoverRow    = index.row();
    m_hoverColumn = index.column();
    if (m_hoverRow >= 0 && m_hoverRow < m_display.size() && m_hoverColumn >= 0 &&
        m_hoverColumn < m_visibleColumns.size())
    {
        emit cellMouseEntered(
            m_display[m_hoverRow].toMap().value("row").toMap(), m_visibleColumns[m_hoverColumn].toMap(), m_hoverRow);
        showCellTooltip(event->pos());
    }
}
void ETable::leaveEvent(QEvent *event)
{
    hideCellTooltip();
    if (m_hoverRow >= 0 && m_hoverRow < m_display.size() && m_hoverColumn >= 0 &&
        m_hoverColumn < m_visibleColumns.size())
        emit cellMouseLeft(
            m_display[m_hoverRow].toMap().value("row").toMap(), m_visibleColumns[m_hoverColumn].toMap(), m_hoverRow);
    m_hoverRow = m_hoverColumn = -1;
    QTableWidget::leaveEvent(event);
}
void ETable::startDrag(Qt::DropActions actions)
{
    m_dragRow = currentRow();
    QTableWidget::startDrag(actions);
    m_dragRow = -1;
}
void ETable::dropEvent(QDropEvent *event)
{
    const auto target = indexAt(event->pos());
    if (event->source() == this && m_rowDraggable && target.isValid() && m_dragRow >= 0 &&
        m_dragRow < m_display.size() && target.row() < m_display.size() &&
        moveRow(m_display[m_dragRow].toMap().value("index").toInt(),
                m_display[target.row()].toMap().value("index").toInt()))
        event->acceptProposedAction();
    else
        event->ignore();
}
void ETable::keyPressEvent(QKeyEvent *event)
{
    const bool command = event->modifiers() & (Qt::ControlModifier | Qt::MetaModifier),
               shift   = event->modifiers() & Qt::ShiftModifier;
    if (isEnabled() && m_keyboard && m_editing.isEmpty())
    {
        bool handled = true;
        if (command && event->key() == Qt::Key_C)
            copyCellArea();
        else if (command && event->key() == Qt::Key_X)
            copyCellArea(true);
        else if (command && event->key() == Qt::Key_V)
            pasteCellArea();
        else if (command && event->key() == Qt::Key_Z)
        {
            if (shift)
                redo();
            else
                undo();
        }
        else if (command && event->key() == Qt::Key_Y)
            redo();
        else if (command && event->key() == Qt::Key_A && m_range && !m_display.isEmpty())
        {
            selectCell(0, 0);
            selectCell(int(m_display.size()) - 1, int(m_visibleColumns.size()) - 1, true);
        }
        else if (event->key() == Qt::Key_Tab || event->key() == Qt::Key_Backtab)
            navigateCell(0, shift || event->key() == Qt::Key_Backtab ? -1 : 1);
        else if (event->key() == Qt::Key_Home && !m_display.isEmpty())
            selectCell(command ? 0 : m_area.value("endRow", 0).toInt(), 0, shift);
        else if (event->key() == Qt::Key_End && !m_display.isEmpty())
            selectCell(command ? int(m_display.size()) - 1 : m_area.value("endRow", 0).toInt(),
                       int(m_visibleColumns.size()) - 1,
                       shift);
        else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter || event->key() == Qt::Key_F2)
        {
            const int row = m_area.value("endRow", -1).toInt(), column = m_area.value("endColumn", -1).toInt();
            if (row >= 0 && row < m_display.size() && column >= 0 && column < m_visibleColumns.size())
                editCell(m_display[row].toMap().value("key"), field(m_visibleColumns[column].toMap()));
        }
        else if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace)
            clearCellArea();
        else if (event->key() == Qt::Key_Left)
            navigateCell(0, -1, shift);
        else if (event->key() == Qt::Key_Right)
            navigateCell(0, 1, shift);
        else if (event->key() == Qt::Key_Up)
            navigateCell(-1, 0, shift);
        else if (event->key() == Qt::Key_Down)
            navigateCell(1, 0, shift);
        else if (event->key() == Qt::Key_Escape)
        {
            m_area.clear();
            QTableWidget::clearSelection();
            cancelEdit();
        }
        else
            handled = false;
        if (handled)
        {
            event->accept();
            return;
        }
        if (m_typing && !command && !event->text().isEmpty() && currentRow() >= 0 && currentRow() < m_display.size() &&
            currentColumn() >= 0 && currentColumn() < m_visibleColumns.size())
        {
            editCell(m_display[currentRow()].toMap().value("key"),
                     field(m_visibleColumns[currentColumn()].toMap()),
                     event->text());
            event->accept();
            return;
        }
    }
    if (event->key() == Qt::Key_Escape && !m_editing.isEmpty())
    {
        cancelEdit();
        event->accept();
        return;
    }
    QTableWidget::keyPressEvent(event);
}
namespace
{
QList<QStringList> parseDelimited(QString text, QChar separator)
{
    if (text.startsWith(QChar(0xfeff)))
        text.remove(0, 1);
    QList<QStringList> rows;
    QStringList row;
    QString value;
    bool quoted = false, closed = false;
    for (int index = 0; index < text.size(); ++index)
    {
        const auto character = text[index];
        if (quoted)
        {
            if (character == '"' && index + 1 < text.size() && text[index + 1] == '"')
            {
                value += '"';
                ++index;
            }
            else if (character == '"')
            {
                quoted = false;
                closed = true;
            }
            else
                value += character;
        }
        else if (character == '"' && value.isEmpty() && !closed)
            quoted = true;
        else if (character == separator || character == '\n' || character == '\r')
        {
            row.append(value);
            value.clear();
            closed = false;
            if (character != separator)
            {
                rows.append(row);
                row.clear();
                if (character == '\r' && index + 1 < text.size() && text[index + 1] == '\n')
                    ++index;
            }
        }
        else
        {
            if (closed)
                throw std::runtime_error("Unexpected text after a quoted field");
            value += character;
        }
    }
    if (quoted)
        throw std::runtime_error("Unterminated quoted field");
    if (!value.isEmpty() || !row.isEmpty() || closed)
    {
        row.append(value);
        rows.append(row);
    }
    return rows;
}
QString quoteValue(const QVariant &value, QChar separator, bool safe)
{
    QString text      = value.isValid() && !value.isNull() ? value.toString() : QString();
    bool numeric      = false;
    const auto number = text.toDouble(&numeric);
    numeric           = numeric && std::isfinite(number);
    if (safe && !text.isEmpty() && QString("=+@-").contains(text[0]) && !numeric)
        text.prepend('\'');
    if (text.contains(separator) || text.contains('"') || text.contains('\r') || text.contains('\n'))
    {
        text.replace("\"", "\"\"");
        text = '"' + text + '"';
    }
    return text;
}
QVariantMap normalizedArea(const QVariantMap &source, int rows, int columns)
{
    if (source.isEmpty() || rows <= 0 || columns <= 0)
        return {};
    const int sr = source.value("startRow").toInt(), er = source.value("endRow").toInt(),
              sc = source.value("startColumn").toInt(), ec = source.value("endColumn").toInt();
    return {{"top", qBound(0, qMin(sr, er), rows - 1)},
            {"bottom", qBound(0, qMax(sr, er), rows - 1)},
            {"left", qBound(0, qMin(sc, ec), columns - 1)},
            {"right", qBound(0, qMax(sc, ec), columns - 1)}};
}
}
bool ETable::clearCellArea()
{
    const auto area = normalizedArea(m_area, m_display.size(), m_visibleColumns.size());
    if (area.isEmpty())
        return false;
    QVariantList changes;
    for (int row = area.value("top").toInt(); row <= area.value("bottom").toInt(); ++row)
        for (int column = area.value("left").toInt(); column <= area.value("right").toInt(); ++column)
        {
            const auto candidate = m_display[row].toMap(), definition = m_visibleColumns[column].toMap();
            if (canEdit(candidate, definition))
                changes.append(
                    QVariantMap{{"key", candidate.value("key")}, {"prop", field(definition)}, {"value", QString()}});
        }
    return !changes.isEmpty() && setCells(changes, {}, "clear");
}
QString ETable::copyCellArea(bool cut)
{
    const auto area = normalizedArea(m_area, m_display.size(), m_visibleColumns.size());
    if (area.isEmpty())
        return {};
    QStringList lines;
    QVariantList changes;
    for (int row = area.value("top").toInt(); row <= area.value("bottom").toInt(); ++row)
    {
        QStringList values;
        for (int column = area.value("left").toInt(); column <= area.value("right").toInt(); ++column)
        {
            const auto candidate = m_display[row].toMap(), definition = m_visibleColumns[column].toMap();
            values.append(quoteValue(valueAt(candidate.value("row"), field(definition)), '\t', false));
            if (cut && canEdit(candidate, definition))
                changes.append(
                    QVariantMap{{"key", candidate.value("key")}, {"prop", field(definition)}, {"value", QString()}});
        }
        lines.append(values.join('\t'));
    }
    const auto text = lines.join('\n');
    QApplication::clipboard()->setText(text);
    if (cut && !changes.isEmpty())
        setCells(changes, {}, "cut");
    return text;
}
bool ETable::pasteCellArea()
{
    return pasteCellArea(QApplication::clipboard()->text());
}
bool ETable::pasteCellArea(const QString &text)
{
    const auto area = normalizedArea(m_area, m_display.size(), m_visibleColumns.size());
    if (area.isEmpty())
        return false;
    try
    {
        const auto matrix = parseDelimited(text, '\t');
        QVariantList changes;
        for (int row = 0; row < matrix.size(); ++row)
            for (int column = 0; column < matrix[row].size(); ++column)
            {
                const int targetRow    = area.value("top").toInt() + row,
                          targetColumn = area.value("left").toInt() + column;
                if (targetRow >= m_display.size() || targetColumn >= m_visibleColumns.size())
                    return false;
                changes.append(QVariantMap{{"key", m_display[targetRow].toMap().value("key")},
                                           {"prop", field(m_visibleColumns[targetColumn].toMap())},
                                           {"value", matrix[row][column]}});
            }
        return setCells(changes, {}, "paste");
    }
    catch (const std::exception &error)
    {
        emit operationFailed("paste", QString::fromUtf8(error.what()));
        return false;
    }
}
bool ETable::fillCellArea(const QVariantMap &source)
{
    if (source.isEmpty())
        return false;
    const auto target = normalizedArea(m_area, m_display.size(), m_visibleColumns.size());
    if (target.isEmpty())
        return false;
    const int top    = qMin(source.value("startRow").toInt(), source.value("endRow").toInt()),
              bottom = qMax(source.value("startRow").toInt(), source.value("endRow").toInt()),
              left   = qMin(source.value("startColumn").toInt(), source.value("endColumn").toInt()),
              right  = qMax(source.value("startColumn").toInt(), source.value("endColumn").toInt());
    if (top < 0 || left < 0 || bottom >= m_display.size() || right >= m_visibleColumns.size())
        return false;
    QVariantList changes;
    for (int row = target.value("top").toInt(); row <= target.value("bottom").toInt(); ++row)
        for (int column = target.value("left").toInt(); column <= target.value("right").toInt(); ++column)
        {
            if (row >= top && row <= bottom && column >= left && column <= right)
                continue;
            const int sr = top + ((row - top) % (bottom - top + 1) + bottom - top + 1) % (bottom - top + 1),
                      sc = left + ((column - left) % (right - left + 1) + right - left + 1) % (right - left + 1);
            changes.append(QVariantMap{
                {"key", m_display[row].toMap().value("key")},
                {"prop", field(m_visibleColumns[column].toMap())},
                {"value", valueAt(m_display[sr].toMap().value("row"), field(m_visibleColumns[sc].toMap()))}});
        }
    return setCells(changes, {}, "fill");
}
QVariantList ETable::findCells(const QString &query, const QVariantMap &options) const
{
    if (query.isEmpty())
        return {};
    const bool sensitive = options.value("caseSensitive").toBool();
    const bool regex     = options.value("regex").toBool();
    QRegularExpression expression(
        query, sensitive ? QRegularExpression::NoPatternOption : QRegularExpression::CaseInsensitiveOption);
    if (regex && !expression.isValid())
        return {};
    QVariantList found;
    for (int row = 0; row < m_display.size(); ++row)
        for (int column = 0; column < m_visibleColumns.size(); ++column)
        {
            const auto candidate = m_display[row].toMap(), definition = m_visibleColumns[column].toMap();
            if (candidate.value("group").toBool() || candidate.value("detail").toBool() || field(definition).isEmpty())
                continue;
            const auto value = valueAt(candidate.value("row"), field(definition));
            const auto text  = value.toString();
            const bool matches =
                regex ? expression.match(text).hasMatch()
                : options.value("wholeCell").toBool()
                    ? QString::compare(text, query, sensitive ? Qt::CaseSensitive : Qt::CaseInsensitive) == 0
                    : text.contains(query, sensitive ? Qt::CaseSensitive : Qt::CaseInsensitive);
            if (matches)
                found.append(QVariantMap{{"key", candidate.value("key")},
                                         {"row", candidate.value("row")},
                                         {"column", definition},
                                         {"rowIndex", row},
                                         {"columnIndex", column},
                                         {"value", value}});
        }
    return found;
}
bool ETable::replaceCells(const QString &query, const QString &replacement, const QVariantMap &options)
{
    QVariantList changes;
    const auto found = findCells(query, options);
    for (const auto &raw : found)
    {
        const auto match = raw.toMap();
        auto text        = match.value("value").toString();
        if (options.value("wholeCell").toBool())
            text = replacement;
        else if (options.value("regex").toBool())
            text.replace(QRegularExpression(query,
                                            options.value("caseSensitive").toBool()
                                                ? QRegularExpression::NoPatternOption
                                                : QRegularExpression::CaseInsensitiveOption),
                         replacement);
        else
            text.replace(
                query, replacement, options.value("caseSensitive").toBool() ? Qt::CaseSensitive : Qt::CaseInsensitive);
        changes.append(
            QVariantMap{{"key", match.value("key")}, {"prop", field(match.value("column").toMap())}, {"value", text}});
    }
    return setCells(changes, {}, "replace");
}
QVariant ETable::aggregate(const QString &property, const QString &method, const QVariantList &records) const
{
    QVariantList source = records;
    if (source.isEmpty())
        for (const auto &entry : m_allRows)
            source.append(entry.toMap().value("row"));
    if (method == "count")
        return source.size();
    QSet<QString> distinct;
    QList<double> numbers;
    for (const auto &row : source)
    {
        const auto value = valueAt(row, property);
        distinct.insert(identity(value));
        if (!value.isValid() || value.isNull() || value.userType() == QMetaType::QString && value.toString().isEmpty())
            continue;
        bool valid          = false;
        const double number = value.toDouble(&valid);
        if (valid && std::isfinite(number))
            numbers.append(number);
    }
    if (method == "distinct")
        return distinct.size();
    if (numbers.isEmpty())
        return {};
    if (method == "min")
        return *std::min_element(numbers.cbegin(), numbers.cend());
    if (method == "max")
        return *std::max_element(numbers.cbegin(), numbers.cend());
    double total = 0;
    for (double number : numbers)
        total += number;
    return method == "avg" || method == "average" ? total / numbers.size() : total;
}
QVariantMap ETable::pivot(const QStringList &rowFields,
                          const QString &columnField,
                          const QString &valueField,
                          const QString &method) const
{
    struct Bucket
    {
        QVariantMap record;
        QHash<QString, QVariantList> cells;
    };
    QList<Bucket> buckets;
    QStringList identities, columnValues;
    for (const auto &raw : m_allRows)
    {
        const auto row = raw.toMap().value("row").toMap();
        QVariantList keys;
        for (const auto &field : rowFields)
            keys.append(valueAt(row, field));
        const auto key = identity(keys), column = valueAt(row, columnField).toString();
        if (!columnValues.contains(column))
            columnValues.append(column);
        int position = identities.indexOf(key);
        if (position < 0)
        {
            position = buckets.size();
            identities.append(key);
            buckets.append({row, {}});
        }
        buckets[position].cells[column].append(row);
    }
    QVariantList rows, columns;
    for (const auto &field : rowFields)
        columns.append(QVariantMap{{"prop", field}, {"label", field}});
    for (const auto &value : columnValues)
        columns.append(QVariantMap{{"prop", value}, {"label", value}});
    for (const auto &bucket : buckets)
    {
        QVariantMap row;
        for (const auto &field : rowFields)
            setValueAt(row, field, valueAt(bucket.record, field));
        for (auto cell = bucket.cells.cbegin(); cell != bucket.cells.cend(); ++cell)
            row[cell.key()] = aggregate(valueField, method, cell.value());
        rows.append(row);
    }
    return {{"rows", rows}, {"columns", columns}};
}
QVariantList ETable::chartData(const QString &labelField, const QString &valueField, const QVariantList &records) const
{
    QVariantList source = records;
    if (source.isEmpty())
        for (const auto &entry : m_allRows)
            source.append(entry.toMap().value("row"));
    QVariantList result;
    for (const auto &row : source)
        result.append(QVariantMap{{"label", valueAt(row, labelField)}, {"value", valueAt(row, valueField)}});
    return result;
}
QString ETable::exportText(const QVariantMap &options) const
{
    const auto type = options.value("type", "csv").toString();
    if (!supportsTableFormat(type))
        return {};
    QVariantList columns = EPickerFormats::list(options.value("columns", m_visibleColumns));
    QVariantList outputColumns;
    for (const auto &raw : columns)
        if (!field(raw.toMap()).isEmpty() && raw.toMap().value("exportable", true).toBool())
            outputColumns.append(raw);
    if (options.value("includeKey", true).toBool() && !m_rowKey.isEmpty())
    {
        bool found = false;
        for (const auto &column : outputColumns)
            found = found || field(column.toMap()) == m_rowKey;
        if (!found)
            outputColumns.append(QVariantMap{{"prop", m_rowKey}, {"label", m_rowKey}});
    }
    QVariantList rows = EPickerFormats::list(options.value("data"));
    if (!options.contains("data"))
    {
        const auto mode = options.value("mode").toString();
        if (mode == "selected")
            rows = selectedRows();
        else
            for (const auto &raw : mode == "all" ? m_allRows : m_display)
                if (!raw.toMap().value("group").toBool() && !raw.toMap().value("detail").toBool())
                    rows.append(raw.toMap().value("row"));
    }
    QList<QVariantList> matrix;
    QVariantList header;
    for (const auto &column : outputColumns)
        header.append(field(column.toMap()));
    if (options.value("header", true).toBool())
        matrix.append(header);
    for (const auto &row : rows)
    {
        QVariantList values;
        for (const auto &raw : outputColumns)
        {
            const auto column = raw.toMap();
            auto value        = valueAt(row, field(column));
            if (options.value("formatted").toBool())
            {
                const auto formatter = m_formatters.value(columnKey(column), m_formatters.value(field(column)));
                if (formatter)
                    try
                    {
                        value = formatter(value, row.toMap(), 0);
                    }
                    catch (...)
                    {
                    }
            }
            values.append(value);
        }
        matrix.append(values);
    }
    if (type == "json")
    {
        QVariantList records;
        for (const auto &row : rows)
        {
            QVariantMap record;
            for (const auto &column : outputColumns)
                setValueAt(record, field(column.toMap()), valueAt(row, field(column.toMap())));
            records.append(record);
        }
        return QString::fromUtf8(QJsonDocument::fromVariant(records).toJson(QJsonDocument::Indented));
    }
    if (type == "matrix")
    {
        QVariantList result;
        for (const auto &row : matrix)
            result.append(QVariant(row));
        return QString::fromUtf8(QJsonDocument::fromVariant(result).toJson(QJsonDocument::Compact));
    }
    if (type == "html" || type == "xml")
    {
        QString output =
            type == "html"
                ? QStringLiteral("<!DOCTYPE html><html><head><meta "
                                 "charset=\"utf-8\"><style>table{border-collapse:collapse}th,td{border:1px solid "
                                 "#aaa;padding:6px}</style></head><body><table>")
                : QStringLiteral(
                      "<?xml version=\"1.0\" encoding=\"UTF-8\"?><Workbook "
                      "xmlns=\"urn:schemas-microsoft-com:office:spreadsheet\" "
                      "xmlns:ss=\"urn:schemas-microsoft-com:office:spreadsheet\"><Worksheet ss:Name=\"Table\"><Table>");
        for (int row = 0; row < matrix.size(); ++row)
        {
            output += type == "html" ? "<tr>" : "<Row>";
            for (const auto &value : matrix[row])
            {
                const QString text = value.toString().toHtmlEscaped();
                output += type == "html" ? "<td>" + text + "</td>"
                                         : "<Cell><Data ss:Type=\"String\">" + text + "</Data></Cell>";
            }
            output += type == "html" ? "</tr>" : "</Row>";
        }
        return output + (type == "html" ? "</table></body></html>" : "</Table></Worksheet></Workbook>");
    }
    const QChar separator = type == "csv" ? ',' : '\t';
    QStringList lines;
    for (const auto &row : matrix)
    {
        QStringList values;
        for (const auto &value : row)
            values.append(quoteValue(value, separator, options.value("safe", true).toBool()));
        lines.append(values.join(separator));
    }
    return lines.join("\r\n");
}
bool ETable::importText(const QString &text, const QVariantMap &options)
{
    if (!isEnabled() || m_validating)
        return false;
    const auto type = options.value("type", "csv").toString();
    QVariantList records;
    try
    {
        if (!supportsTableFormat(type))
            throw std::runtime_error("Unsupported import format");
        if (type == "json")
        {
            QJsonParseError error;
            const auto document = QJsonDocument::fromJson(text.toUtf8(), &error);
            if (error.error != QJsonParseError::NoError || !document.isArray())
                throw std::runtime_error("Expected an array of row objects");
            records = document.toVariant().toList();
        }
        else
        {
            QList<QStringList> matrix;
            if (type == "matrix")
            {
                QJsonParseError error;
                const auto document = QJsonDocument::fromJson(text.toUtf8(), &error);
                if (error.error != QJsonParseError::NoError || !document.isArray())
                    throw std::runtime_error("Expected a row matrix");
                for (const auto &raw : document.toVariant().toList())
                {
                    if (raw.userType() != QMetaType::QVariantList)
                        throw std::runtime_error("Expected a row matrix");
                    QStringList row;
                    for (const auto &value : raw.toList())
                        row.append(value.toString());
                    matrix.append(row);
                }
            }
            else if (type == "html" || type == "xml")
            {
                const QRegularExpression rows(type == "xml" ? "<Row\\b[^>]*>([\\s\\S]*?)</Row>"
                                                            : "<tr\\b[^>]*>([\\s\\S]*?)</tr>",
                                              QRegularExpression::CaseInsensitiveOption);
                auto matches = rows.globalMatch(text);
                while (matches.hasNext())
                {
                    const auto row = matches.next().captured(1);
                    const QRegularExpression cells(type == "xml" ? "<Data\\b[^>]*>([\\s\\S]*?)</Data>"
                                                                 : "<t[dh]\\b[^>]*>([\\s\\S]*?)</t[dh]>",
                                                   QRegularExpression::CaseInsensitiveOption);
                    auto found = cells.globalMatch(row);
                    QStringList values;
                    while (found.hasNext())
                    {
                        QTextDocument document;
                        document.setHtml(found.next().captured(1));
                        values.append(document.toPlainText());
                    }
                    matrix.append(values);
                }
            }
            else
                matrix = parseDelimited(text, type == "csv" ? ',' : '\t');
            if (matrix.isEmpty())
                throw std::runtime_error("No rows found");
            auto columns = m_leaves;
            if (!m_rowKey.isEmpty() && definition(m_rowKey).isEmpty())
                columns.append(QVariantMap{{"prop", m_rowKey}});
            QStringList headers;
            if (options.value("header", true).toBool())
                headers = matrix.takeFirst();
            else
                for (const auto &raw : columns)
                    if (!field(raw.toMap()).isEmpty())
                        headers.append(field(raw.toMap()));
            QVariantList mapped;
            for (const auto &header : headers)
            {
                QVariantMap match;
                for (const auto &raw : columns)
                    if (field(raw.toMap()) == header || raw.toMap().value("label") == header)
                    {
                        match = raw.toMap();
                        break;
                    }
                if (match.isEmpty())
                    throw std::runtime_error("The import header contains unknown fields");
                mapped.append(match);
            }
            for (const auto &values : matrix)
            {
                if (values.size() != mapped.size())
                    throw std::runtime_error("The import row has an incorrect column count");
                QVariantMap row;
                for (int index = 0; index < values.size(); ++index)
                    if (!setValueAt(row, field(mapped[index].toMap()), converted(mapped[index].toMap(), values[index])))
                        throw std::runtime_error("Invalid field path");
                records.append(row);
            }
        }
        for (const auto &raw : records)
            if (raw.userType() != QMetaType::QVariantMap)
                throw std::runtime_error("Expected row objects");
        if (!m_rowKey.isEmpty())
        {
            const auto entries = flatRows(records, m_treeProps.value("children", "children").toString(), m_rowKey);
            const bool append  = options.value("mode").toString() == "append";
            if (!validRowKeys(entries, append ? m_allRows : QVariantList{}))
                throw std::runtime_error("Missing or duplicate row key");
        }
    }
    catch (const std::exception &error)
    {
        emit operationFailed("import", QString::fromUtf8(error.what()));
        return false;
    }
    catch (...)
    {
        emit operationFailed("import", tr("Import failed"));
        return false;
    }
    const auto revision = m_revision;
    const QPointer<ETable> guard(this);
    QVariantList checks;
    for (const auto &raw : flatRows(records, m_treeProps.value("children", "children").toString(), m_rowKey))
        for (const auto &definition : m_leaves)
        {
            const auto column = definition.toMap();
            const auto prop   = field(column);
            if (m_editRules.contains(prop) || column.contains("rules") || m_validators.contains(prop))
                checks.append(QVariantMap{{"key", raw.toMap().value("key")},
                                          {"column", column},
                                          {"value", valueAt(raw.toMap().value("row"), prop)},
                                          {"row", raw.toMap().value("row")}});
        }
    runValidation(checks,
                  [guard, revision, records, options](bool valid)
                  {
                      if (!guard || !valid || guard->m_revision != revision)
                          return;
                      if (options.value("mode").toString() == "append")
                          guard->insertRows(records, guard->m_rows.size());
                      else
                          guard->apply(records, "import");
                  });
    return true;
}
bool ETable::exportData(const QUrl &url, const QVariantMap &options) const
{
    if (!isTableFile(url) || !supportsTableFormat(options.value("type", "csv").toString()))
        return false;
    QSaveFile file(url.toLocalFile());
    if (!file.open(QIODevice::WriteOnly))
        return false;
    const auto bytes = exportText(options).toUtf8();
    if (file.write(bytes) != bytes.size())
        return false;
    return file.commit();
}
bool ETable::importData(const QUrl &url, const QVariantMap &options)
{
    if (!isTableFile(url))
        return false;
    QFile file(url.toLocalFile());
    if (!file.open(QIODevice::ReadOnly))
        return false;
    return importText(QString::fromUtf8(file.readAll()), options);
}
bool ETable::printData(const QUrl &url, const QVariantMap &options) const
{
    auto settings    = options;
    settings["type"] = "html";
    QTextDocument document;
    document.setHtml(exportText(settings));
    if (isTableFile(url))
    {
        QSaveFile output(url.toLocalFile());
        if (!output.open(QIODevice::WriteOnly))
            return false;
        {
            QPdfWriter writer(&output);
            document.print(&writer);
        }
        return output.commit();
    }
    if (!url.isEmpty())
        return false;
    const auto name = options.value("printerName").toString();
    if (name.isEmpty() || QGuiApplication::platformName() == "offscreen" ||
        !QPrinterInfo::availablePrinterNames().contains(name))
        return false;
    QPrinter printer(QPrinter::HighResolution);
    printer.setPrinterName(name);
    document.print(&printer);
    return printer.printerState() != QPrinter::Error;
}
void ETable::setVirtualColumns(bool enabled)
{
    m_virtualColumns = enabled;
    render();
}
void ETable::scheduleMaterialize()
{
    if (!m_largeMode || m_rebuilding || m_materializing || m_materializePending)
        return;
    m_materializePending = true;
    QTimer::singleShot(0,
                       this,
                       [this]
                       {
                           m_materializePending = false;
                           materialize();
                       });
}
void ETable::materialize()
{
    if (!m_largeMode || m_rebuilding || m_materializing || m_display.isEmpty() || m_visibleColumns.isEmpty())
        return;
    m_materializing = true;
    const QSignalBlocker blocker(this);
    int top    = qMax(0, rowAt(0) - 8);
    int bottom = rowAt(viewport()->height() - 1);
    if (bottom < 0)
        bottom = m_display.size() - 1;
    bottom = qMin(int(m_display.size()) - 1, bottom + 8);
    QSet<quint64> wanted;
    for (int row = top; row <= bottom; ++row)
        for (int column = 0; column < m_visibleColumns.size(); ++column)
        {
            const auto fixed  = m_visibleColumns[column].toMap().value("fixed");
            const bool frozen = fixed.toString() == "left" || fixed.toString() == "right" ||
                                fixed.userType() == QMetaType::Bool && fixed.toBool();
            if (m_virtualColumns && !frozen &&
                (columnViewportPosition(column) + columnWidth(column) < -100 ||
                 columnViewportPosition(column) > viewport()->width() + 100))
                continue;
            const quint64 index = (quint64(quint32(row)) << 32) | quint32(column);
            wanted.insert(index);
            if (!m_materialized.contains(index))
            {
                populateCell(row, column);
                if (auto *cell = item(row, column))
                    cell->setSelected(isRowSelected(m_display[row].toMap().value("key")));
            }
        }
    for (quint64 index : m_materialized)
        if (!wanted.contains(index))
            delete takeItem(int(index >> 32), int(quint32(index)));
    m_materialized  = wanted;
    m_materializing = false;
}

QString ETable::tooltipEffect() const
{
    return property("euiTableTooltipEffect").isValid()
               ? property("euiTableTooltipEffect").toString()
               : EConfigProvider::optionFor(this, "table", "tooltipEffect", "dark").toString();
}
QVariantMap ETable::tooltipOptions() const
{
    return property("euiTableTooltipOptions").isValid()
               ? property("euiTableTooltipOptions").toMap()
               : EConfigProvider::optionFor(this, "table", "tooltipOptions", QVariantMap()).toMap();
}
bool ETable::showOverflowTooltip() const
{
    return property("euiTableOverflowTooltip").isValid()
               ? property("euiTableOverflowTooltip").toBool()
               : EConfigProvider::optionFor(this, "table", "showOverflowTooltip", false).toBool();
}
void ETable::setTooltipEffect(const QString &effect)
{
    setProperty("euiTableTooltipEffect", effect);
}
void ETable::setTooltipOptions(const QVariantMap &options)
{
    setProperty("euiTableTooltipOptions", options);
}
void ETable::setShowOverflowTooltip(bool show)
{
    setProperty("euiTableOverflowTooltip", show);
}
void ETable::setTooltipFormatter(std::function<QString(const QVariantMap &)> formatter)
{
    setTooltipFormatter(QString(), std::move(formatter));
}
void ETable::setTooltipFormatter(const QString &column, std::function<QString(const QVariantMap &)> formatter)
{
    if (formatter)
        m_tooltipFormatters.insert(column, std::move(formatter));
    else
        m_tooltipFormatters.remove(column);
}
void ETable::hideCellTooltip()
{
    const QPointer<QWidget> tip = m_cellTooltip;
    const bool enterable        = tooltipOptions().value("enterable", true).toBool();
    QTimer::singleShot(qMax(0, tooltipOptions().value("hideAfter", 0).toInt()),
                       this,
                       [tip, enterable]
                       {
                           if (tip && (!enterable || !tip->underMouse()))
                               tip->hide();
                       });
}
bool ETable::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == this && event->type() == QEvent::Paint)
    {
        QPainter painter(this);
        const auto tokens = EControlStyle::tokens();
        const auto mode   = horizontalHeader()->property("euiBorderMode").toString();
        const bool border = frameShape() != QFrame::NoFrame && mode != "none" && mode != "inner";
        EControlStyle::drawSurface(painter, rect(), 8, tokens.surface, border ? tokens.border : QColor());
        if (m_footerRows && !m_rebuilding)
            paintFooter(painter);
        return true;
    }
    if (watched == this && event->type() == QEvent::KeyPress && isEnabled() && m_keyboard && m_editing.isEmpty())
    {
        auto *key = static_cast<QKeyEvent *>(event);
        if (key->key() == Qt::Key_Tab || key->key() == Qt::Key_Backtab)
        {
            keyPressEvent(key);
            return true;
        }
    }

    auto *view = m_frozenLeft && watched == m_frozenLeft->viewport()     ? m_frozenLeft
                 : m_frozenRight && watched == m_frozenRight->viewport() ? m_frozenRight
                                                                         : nullptr;
    if (view)
    {
        if (event->type() == QEvent::ToolTip)
        {
            showCellTooltip(static_cast<QHelpEvent *>(event)->pos(), view);
            return true;
        }
        if (event->type() == QEvent::MouseMove)
        {
            const auto position = static_cast<QMouseEvent *>(event)->pos();
            const auto index    = view->indexAt(position);
            if (!m_tooltipAnchor || m_tooltipAnchor->property("row").toInt() != index.row() ||
                m_tooltipAnchor->property("column").toInt() != index.column())
            {
                if (m_cellTooltip)
                    m_cellTooltip->hide();
                showCellTooltip(position, view);
            }
        }
        if (event->type() == QEvent::Leave)
            hideCellTooltip();
        if (m_cellTooltip && (event->type() == QEvent::Wheel || event->type() == QEvent::MouseButtonPress))
            m_cellTooltip->hide();
    }
    return QTableWidget::eventFilter(watched, event);
}
bool ETable::viewportEvent(QEvent *event)
{
    if (event->type() == QEvent::ToolTip)
    {
        const auto *help = static_cast<QHelpEvent *>(event);
        showCellTooltip(help->pos());
        event->accept();
        return true;
    }
    if (m_cellTooltip &&
        (event->type() == QEvent::Wheel || event->type() == QEvent::MouseButtonPress || event->type() == QEvent::Hide))
        m_cellTooltip->hide();
    return QTableWidget::viewportEvent(event);
}
void ETable::showCellTooltip(const QPoint &position, QTableView *view)
{
    if (!view)
        view = this;
    const auto index = view->indexAt(position);
    auto *cell       = item(index.row(), index.column());
    if (!cell || index.row() < 0 || index.row() >= m_display.size() || index.column() >= m_visibleColumns.size())
        return;
    const auto column = m_visibleColumns[index.column()].toMap();
    auto area         = view->visualRect(index);
    area.moveTopLeft(viewport()->mapFromGlobal(view->viewport()->mapToGlobal(area.topLeft())));
    const auto error = cell->toolTip();
    if (error.isEmpty() &&
        (!column.value("showOverflowTooltip", showOverflowTooltip()).toBool() || cell->text().isEmpty() ||
         fontMetrics().horizontalAdvance(cell->text()) <= qMax(0, area.width() - 16)))
        return;
    const auto row = m_display[index.row()].toMap().value("row").toMap();
    const QVariantMap context{{"row", row}, {"column", column}, {"cellValue", cell->data(Qt::UserRole + 3)}};
    const auto formatter = m_tooltipFormatters.value(
        columnKey(column, index.column()),
        m_tooltipFormatters.value(
            field(column),
            m_tooltipFormatters.value(
                QString(),
                EConfigProvider::optionFor(this, "table", "tooltipFormatter").value<ETableTooltipFormatter>())));
    QString text = error.isEmpty() ? cell->text() : error;
    QPointer<ETable> guard(this);
    try
    {
        if (error.isEmpty() && formatter)
            text = formatter(context);
    }
    catch (...)
    {
        if (guard)
            emit operationFailed("tooltip", "Tooltip formatter failed");
        return;
    }
    if (!guard || text.isEmpty())
        return;
    if (!m_tooltipAnchor)
    {
        m_tooltipAnchor = new QWidget(viewport());
        m_tooltipAnchor->setAttribute(Qt::WA_TransparentForMouseEvents);
        m_tooltipAnchor->setObjectName("tableCellTooltipAnchor");
    }
    m_tooltipAnchor->setGeometry(area.intersected(viewport()->rect()));
    m_tooltipAnchor->setProperty("row", index.row());
    m_tooltipAnchor->setProperty("column", index.column());
    m_tooltipAnchor->show();
    auto *tip = qobject_cast<EToolTip *>(m_cellTooltip.data());
    if (!tip)
    {
        tip = new EToolTip(this);
        tip->setObjectName("tableCellTooltip");
        tip->setTrigger("manual");
        m_cellTooltip = tip;
    }
    if (tip->isVisible() && tip->text() == text)
        return;
    const auto settings = tooltipOptions();
    tip->setText(text);
    tip->setReference(m_tooltipAnchor);
    tip->setEffect(tooltipEffect());
    tip->setEnterable(settings.value("enterable", true).toBool());
    tip->setShowArrow(settings.value("showArrow", true).toBool());
    tip->setPlacement(settings.value("placement", "top").toString());
    tip->setOffset(settings.value("offset", 8).toDouble());
    tip->setShowAfter(qMax(0, settings.value("showAfter", 600).toInt()));
    tip->setHideAfter(0);
    tip->setAutoClose(qMax(0, settings.value("hideAfter", 0).toInt()));
    tip->setFallbackPlacements(settings.value("fallbackPlacements").toStringList());
    tip->show();
}
QString ETable::emptyText() const
{
    return property("euiEmptyText").isValid() ? property("euiEmptyText").toString()
                                              : EConfigProvider::textFor(this, "NoData");
}
void ETable::setEmptyText(const QString &text)
{
    setProperty("euiEmptyText", text);
    viewport()->update();
}
QString ETable::columnSettingsText() const
{
    return property("euiColumnSettingsText").isValid() ? property("euiColumnSettingsText").toString()
                                                       : EConfigProvider::textFor(this, "Columns");
}
void ETable::setColumnSettingsText(const QString &text)
{
    setProperty("euiColumnSettingsText", text);
    if (auto *button = m_toolbar->findChild<EButton *>("tableColumnSettings"))
        button->setText(text);
    arrange();
}
void ETable::changeEvent(QEvent *event)
{
    QTableWidget::changeEvent(event);
    if (event->type() == QEvent::LocaleChange)
    {
        if (auto *button = m_toolbar->findChild<EButton *>("tableColumnSettings"))
            button->setText(columnSettingsText());
        for (auto *action : m_toolbar->findChildren<ETextButton *>())
            if (action->property("textKey").isValid())
                action->setText(EConfigProvider::textFor(this, action->property("textKey").toString()));
        arrange();
        if (m_showSummary && m_sumText.isEmpty() && !m_summaryMethod && !m_footerMethod && m_footer.isEmpty())
            if (auto *cell = item(m_display.size(), 0))
                cell->setText(EConfigProvider::textFor(this, "Total"));
        viewport()->update();
    }
}
}
