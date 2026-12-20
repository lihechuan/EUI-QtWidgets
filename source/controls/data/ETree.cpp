#include <QPainter>
#include <QKeyEvent>
#include <exception>
#include <QMouseEvent>
#include <QDragMoveEvent>
#include <QDragEnterEvent>
#include <QDragLeaveEvent>
#include <QStyledItemDelegate>
#include <QTreeWidgetItemIterator>

#include "EData.h"
#include "../../EIcons.h"
#include "EItemViewEmpty_p.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../form/EPickerFormats.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
QRect treeButton(const ETree *tree, const QRect &cell, bool check)
{
    const int indent = tree->rootIsDecorated() ? tree->indentation() : 0;
    const int start  = cell.x() - indent + (check ? 26 : 0);
    return QStyle::visualRect(tree->layoutDirection(), cell, QRect(start, cell.y(), 24, cell.height()));
}

class TreeDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

void TreeDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    const auto *tree    = static_cast<const ETree *>(parent());
    const auto tokens   = EControlStyle::tokens();
    const auto primary  = EControlStyle::seed(1);
    const auto state    = index.data(Qt::CheckStateRole);
    const bool enabled  = option.state & QStyle::State_Enabled;
    const bool selected = option.state & QStyle::State_Selected;
    const QRect cell    = option.rect;
    const int indent    = tree->rootIsDecorated() ? tree->indentation() : 0;
    const int offset    = (state.isValid() ? 56 : 28) - indent;
    const auto label    = QStyle::visualRect(option.direction, cell, cell.adjusted(offset, 0, -12, 0));
    painter->save();
    if (!enabled)
        painter->fillRect(cell, tokens.surfaceDisabled);
    else if (selected)
        painter->fillRect(cell, option.palette.highlight());
    else if (option.state & QStyle::State_MouseOver)
        painter->fillRect(cell, tokens.surfaceHover);
    if (state.isValid())
    {
        const auto box  = treeButton(tree, cell, true);
        const auto mark = QStyle::alignedRect(option.direction, Qt::AlignCenter, QSize(14, 14), box);
        const bool on   = state.toInt() != Qt::Unchecked;
        const auto edge = !enabled ? tokens.borderDisabled : on ? primary : tokens.border;
        painter->setRenderHint(QPainter::Antialiasing);
        EControlStyle::drawSurface(*painter, mark, 3, !enabled || on ? edge : tokens.surface, edge);
        if (on)
            EControlStyle::drawIcon(*painter,
                                    mark,
                                    int(state.toInt() == Qt::Checked ? EIcons::IconType::CHECK : EIcons::IconType::MINUS),
                                    enabled ? QColor(Qt::white) : tokens.textDisabled,
                                    14);
    }
    painter->setFont(option.font);
    painter->setPen(!enabled ? tokens.textDisabled : selected ? primary : tokens.textRegular);
    const auto text = option.fontMetrics.elidedText(index.data().toString(), Qt::ElideRight, label.width());
    const auto side = option.direction == Qt::RightToLeft ? Qt::AlignRight : Qt::AlignLeft;
    EControlStyle::drawText(*painter, label, side | Qt::AlignVCenter, text);
    painter->restore();
}
}

ETree::ETree(QWidget *parent) : QTreeWidget(parent)
{
    setStyleSheet("EUI--ETree {border:0;border-radius:0;}");
    const auto refresh = [this]
    {
        auto colors = palette();
        const auto accent = EControlStyle::seed(1);
        colors.setColor(QPalette::HighlightedText, accent);
        colors.setColor(QPalette::Highlight, EControlStyle::mix(accent, EControlStyle::tokens().surface, .8));
        setPalette(colors);
    };
    connect(ETheme::instance(), &ETheme::changed, this, refresh);
    refresh();
    setHeaderHidden(true);
    setMouseTracking(true);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    EControlStyle::installScrollHandles(this);
    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    setIndentation(18);
    setUniformRowHeights(true);
    setExpandsOnDoubleClick(false);
    setItemDelegate(new TreeDelegate(this));
    setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this, &QTreeWidget::itemChanged, this, [this](QTreeWidgetItem *item, int) { checksEdited(item); });
    connect(this,
            &QTreeWidget::itemClicked,
            this,
            [this](QTreeWidgetItem *item, int)
            {
                if (!item || item->isDisabled() || m_rebuilding)
                    return;
                const auto key = item->data(0, Qt::UserRole);
                if (m_nativeCheck == key.toString())
                {
                    select(key);
                    if (m_clickExpand)
                        toggle(key);
                }
                else
                    clickNode(key);
            });
    connect(this,
            &QTreeWidget::currentItemChanged,
            this,
            [this](QTreeWidgetItem *item, QTreeWidgetItem *)
            {
                if (m_rebuilding || !item || item->isDisabled())
                    return;
                const auto key = item->data(0, Qt::UserRole).toString();
                if (key == m_current)
                    return;
                m_current = key;
                emit currentKeyChanged(key);
                emit currentChanged(item->data(0, Qt::UserRole + 1).toMap(), key);
            });
    connect(this, &QTreeWidget::itemExpanded, this, [this](QTreeWidgetItem *item) { expansionEdited(item, true); });
    connect(this, &QTreeWidget::itemCollapsed, this, [this](QTreeWidgetItem *item) { expansionEdited(item, false); });
    connect(this,
            &QWidget::customContextMenuRequested,
            this,
            [this](const QPoint &position)
            {
                if (auto *item = itemAt(position))
                    emit nodeContextMenu(item->data(0, Qt::UserRole + 1).toMap(), viewport()->mapToGlobal(position));
            });
}
bool ETree::lazy() const
{
    return m_lazy;
}
int ETree::visibleRowCount(int limit) const
{
    int count = 0;
    for (int index = 0; index < topLevelItemCount(); ++index)
    {
        auto *item = topLevelItem(index);
        if (item->isHidden())
            continue;
        while (item && ++count < limit)
            item = itemBelow(item);
        break;
    }
    return count;
}
QSize ETree::sizeHint() const
{
    const qint64 rowsHeight = qint64(visibleRowCount(10)) * m_itemHeight;
    return QSize(260, int(qBound(qint64(120), rowsHeight, qint64(QWIDGETSIZE_MAX))));
}
bool ETree::checkStrictly() const
{
    return m_strict;
}
QString ETree::nodeKey() const
{
    return m_nodeKey;
}
QString ETree::currentKey() const
{
    return m_current;
}
QVariantList ETree::nodes() const
{
    return m_nodes;
}
QVariantMap ETree::currentNode() const
{
    return getNode(m_current);
}
QTreeWidgetItem *ETree::find(const QVariant &key) const
{
    return m_items.value(key.toString(), nullptr);
}
QVariantMap ETree::getNode(const QVariant &key) const
{
    auto *item = find(key);
    return item ? item->data(0, Qt::UserRole + 1).toMap() : QVariantMap();
}
QVariant ETree::nodeOption(const QVariantMap &node, const QString &name, const QString &fallback) const
{
    if (m_options.contains(name))
    {
        try
        {
            return m_options.value(name)(node);
        }
        catch (...)
        {
            return QVariant();
        }
    }
    return node.value(m_props.value(name, fallback).toString());
}
void ETree::setNodes(const QVariantList &nodes)
{
    m_pendingLoads.clear();
    m_loaded.clear();
    m_rootLoaded = false;
    m_nodes      = nodes;
    rebuild();
    emit nodesChanged();
}
void ETree::setProps(const QVariantMap &props)
{
    m_props = props;
    setNodes(m_nodes);
}
void ETree::setNodeKey(const QString &role)
{
    m_nodeKey = role;
    setNodes(m_nodes);
}
void ETree::setNodeOption(const QString &name, std::function<QVariant(const QVariantMap &)> method)
{
    if (method)
        m_options.insert(name, std::move(method));
    else
        m_options.remove(name);
    setNodes(m_nodes);
}
void ETree::setCheckable(bool checkable)
{
    m_checkable = checkable;
    refreshChecks();
}
void ETree::setShowCheckbox(bool visible)
{
    setCheckable(visible);
}
void ETree::setCheckStrictly(bool enabled)
{
    m_strict = enabled;
    refreshChecks();
    emit checkedKeysChanged();
}
void ETree::setLazy(bool enabled)
{
    m_lazy = enabled;
    setNodes(m_nodes);
}
void ETree::setAccordion(bool enabled)
{
    m_accordion = enabled;
}
void ETree::setAutoExpandParent(bool enabled)
{
    m_autoExpand = enabled;
}
void ETree::setCheckOnClickLeaf(bool enabled)
{
    m_leafCheck = enabled;
}
void ETree::setCheckOnClickNode(bool enabled)
{
    m_clickCheck = enabled;
}
void ETree::setExpandOnClickNode(bool enabled)
{
    m_clickExpand = enabled;
}
void ETree::setHighlightCurrent(bool enabled)
{
    m_highlight = enabled;
    rebuild();
}
void ETree::setItemHeight(int height)
{
    m_itemHeight = qMax(1, height);
    rebuild();
}
void ETree::setDefaultExpandAll(bool enabled)
{
    m_expandAll = enabled;
    rebuild();
}
void ETree::setDraggable(bool enabled)
{
    m_draggable = enabled;
    setDragEnabled(enabled);
    setAcceptDrops(enabled);
    setDropIndicatorShown(enabled);
    setDragDropMode(enabled ? QAbstractItemView::InternalMove : QAbstractItemView::NoDragDrop);
    rebuild();
}
void ETree::setNodeDelegate(QAbstractItemDelegate *delegate)
{
    if (delegate)
        setItemDelegate(delegate);
}
void ETree::setAllowDrag(std::function<bool(const QVariantMap &)> method)
{
    m_allowDrag = std::move(method);
}
void ETree::setAllowDrop(std::function<bool(const QVariantMap &, const QVariantMap &, const QString &)> method)
{
    m_allowDrop = std::move(method);
}
void ETree::setFilterNodeMethod(std::function<bool(const QString &, const QVariantMap &)> method)
{
    m_filterMethod = std::move(method);
    refreshFilter();
}
void ETree::setLoad(
    std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString &)>)> method)
{
    m_pendingLoads.clear();
    m_load = std::move(method);
    rebuild();
}
void ETree::rebuild()
{
    m_rebuilding = true;
    const QSignalBlocker blocker(this);
    clear();
    m_items.clear();
    struct Frame
    {
        QVariantList nodes;
        QVariantList path;
        QTreeWidgetItem *parent;
        int index;
        bool disabled;
    };
    QList<Frame> stack{{m_nodes, {}, nullptr, 0, false}};
    while (!stack.isEmpty())
    {
        auto &frame = stack.last();
        if (frame.index >= frame.nodes.size())
        {
            stack.removeLast();
            continue;
        }
        const int index = frame.index++;
        const auto raw  = frame.nodes.at(index);
        if (raw.userType() != QMetaType::QVariantMap)
            continue;
        const auto node = raw.toMap();
        const auto path = frame.path + QVariantList{index};
        QStringList indices;
        for (const auto &part : path)
            indices.append(part.toString());
        const auto key      = node.value(m_nodeKey, node.value("key", node.value("value", indices.join('-'))));
        const auto children = EPickerFormats::list(nodeOption(node, "children", "children"));
        const bool disabled = frame.disabled || nodeOption(node, "disabled", "disabled").toBool();
        const bool branch   = !children.isEmpty() || m_lazy && !m_loaded.contains(key.toString()) &&
                                                       !nodeOption(node, "isLeaf", "isLeaf").toBool();
        const auto label = nodeOption(node, "label", "label");
        auto *item       = frame.parent ? new QTreeWidgetItem(frame.parent) : new QTreeWidgetItem(this);
        item->setText(0,
                      (label.isValid() ? label.toString() : node.value("text", key).toString()) +
                          (m_pendingLoads.contains(key.toString()) ? QStringLiteral(" …") : QString()));
        item->setData(0, Qt::UserRole, key);
        item->setData(0, Qt::UserRole + 1, node);
        item->setData(0, Qt::UserRole + 2, path);
        item->setData(0, Qt::UserRole + 3, branch);
        item->setDisabled(disabled);
        item->setSizeHint(0, QSize(0, m_itemHeight));
        if (!m_draggable)
            item->setFlags(item->flags() & ~(Qt::ItemIsDragEnabled | Qt::ItemIsDropEnabled));
        item->setChildIndicatorPolicy(branch ? QTreeWidgetItem::ShowIndicator : QTreeWidgetItem::DontShowIndicator);
        m_items.insert(key.toString(), item);
        if (!children.isEmpty())
            stack.append({children, path, item, 0, disabled});
    }
    refreshChecks();
    syncExpanded();
    if (auto *item = find(m_current))
    {
        setCurrentItem(item);
        item->setSelected(m_highlight);
    }
    m_rebuilding = false;
    refreshFilter();
    viewport()->update();
}
void ETree::refreshChecks()
{
    const bool rebuilding = m_rebuilding;
    m_rebuilding          = true;
    const QSignalBlocker blocker(this);
    QSet<QString> selected;
    for (const auto &key : m_checked)
        selected.insert(key.toString());
    QList<QTreeWidgetItem *> all;
    QTreeWidgetItemIterator it(this);
    while (*it)
    {
        auto *item = *it;
        all.append(item);
        const QString key = item->data(0, Qt::UserRole).toString();
        if (!m_strict && !item->isDisabled() && item->parent() &&
            selected.contains(item->parent()->data(0, Qt::UserRole).toString()))
            selected.insert(key);
        item->setFlags(m_checkable ? item->flags() | Qt::ItemIsUserCheckable
                                   : item->flags() & ~Qt::ItemIsUserCheckable);
        item->setData(0, Qt::UserRole + 4, selected.contains(key) ? Qt::Checked : Qt::Unchecked);
        ++it;
    }
    if (!m_strict)
        for (int index = all.size() - 1; index >= 0; --index)
        {
            auto *item = all[index];
            if (!item->childCount())
                continue;
            bool full = true, some = false;
            for (int child = 0; child < item->childCount(); ++child)
            {
                full = full && item->child(child)->data(0, Qt::UserRole + 4).toInt() == Qt::Checked;
                some = some || item->child(child)->data(0, Qt::UserRole + 4).toInt() != Qt::Unchecked;
            }
            item->setData(0, Qt::UserRole + 4, full ? Qt::Checked : some ? Qt::PartiallyChecked : Qt::Unchecked);
        }
    for (auto *item : all)
    {
        if (m_checkable)
            item->setCheckState(0, Qt::CheckState(item->data(0, Qt::UserRole + 4).toInt()));
        else
            item->setData(0, Qt::CheckStateRole, QVariant());
    }
    m_rebuilding = rebuilding;
}
QVariantList ETree::getCheckedKeys(bool leafOnly) const
{
    QVariantList result;
    QTreeWidgetItemIterator it(const_cast<ETree *>(this));
    while (*it)
    {
        if ((*it)->data(0, Qt::UserRole + 4).toInt() == Qt::Checked &&
            (!leafOnly || !(*it)->data(0, Qt::UserRole + 3).toBool()))
            result.append((*it)->data(0, Qt::UserRole));
        ++it;
    }
    return result;
}
QVariantList ETree::checkedKeys() const
{
    return getCheckedKeys();
}
QVariantList ETree::halfCheckedKeys() const
{
    QVariantList result;
    QTreeWidgetItemIterator it(const_cast<ETree *>(this));
    while (*it)
    {
        if ((*it)->data(0, Qt::UserRole + 4).toInt() == Qt::PartiallyChecked)
            result.append((*it)->data(0, Qt::UserRole));
        ++it;
    }
    return result;
}
QVariantList ETree::getCheckedNodes(bool leafOnly, bool includeHalfChecked) const
{
    auto keys = getCheckedKeys(leafOnly);
    if (includeHalfChecked)
        keys.append(halfCheckedKeys());
    QVariantList result;
    for (const auto &key : keys)
        result.append(getNode(key));
    return result;
}
QVariantList ETree::getHalfCheckedNodes() const
{
    QVariantList result;
    for (const auto &key : halfCheckedKeys())
        result.append(getNode(key));
    return result;
}
bool ETree::isChecked(const QVariant &key) const
{
    auto *item = find(key);
    return item && item->data(0, Qt::UserRole + 4).toInt() == Qt::Checked;
}
bool ETree::isHalfChecked(const QVariant &key) const
{
    auto *item = find(key);
    return item && item->data(0, Qt::UserRole + 4).toInt() == Qt::PartiallyChecked;
}
void ETree::setCheckedKeys(const QVariantList &keys)
{
    setCheckedKeys(keys, false);
}
bool ETree::setCheckedKeys(const QVariantList &keys, bool leafOnly)
{
    if (!isEnabled())
        return false;
    m_checked.clear();
    for (const auto &key : keys)
        if (auto *item = find(key))
            if (!item->isDisabled())
                m_checked.append(item->data(0, Qt::UserRole));
    refreshChecks();
    if (leafOnly)
    {
        m_checked = getCheckedKeys(true);
        refreshChecks();
    }
    emit checkedKeysChanged();
    return true;
}
bool ETree::setCheckedNodes(const QVariantList &nodes)
{
    QVariantList keys;
    for (const auto &node : nodes)
        keys.append(node.toMap().value(m_nodeKey, node.toMap().value("key", node.toMap().value("value"))));
    return setCheckedKeys(keys, false);
}
bool ETree::setChecked(const QVariant &key, bool checked, bool deep)
{
    auto *item = find(key);
    if (!isEnabled() || !item || item->isDisabled())
        return false;
    QHash<QTreeWidgetItem *, int> previous;
    QTreeWidgetItemIterator it(this);
    while (*it)
    {
        previous[*it] = (*it)->data(0, Qt::UserRole + 4).toInt();
        ++it;
    }
    m_checked = getCheckedKeys();
    for (auto *parent = item->parent(); parent && !m_strict; parent = parent->parent())
    {
        const auto parentKey = parent->data(0, Qt::UserRole).toString();
        for (int index = m_checked.size() - 1; index >= 0; --index)
            if (m_checked[index].toString() == parentKey)
                m_checked.removeAt(index);
    }
    QList<QTreeWidgetItem *> pending{item};
    while (!pending.isEmpty())
    {
        auto *current = pending.takeLast();
        if (current->isDisabled())
            continue;
        const auto currentKey = current->data(0, Qt::UserRole);
        for (int index = m_checked.size() - 1; index >= 0; --index)
            if (m_checked[index].toString() == currentKey.toString())
                m_checked.removeAt(index);
        if (checked)
            m_checked.append(currentKey);
        if (!m_strict || deep)
            for (int index = 0; index < current->childCount(); ++index)
                pending.append(current->child(index));
    }
    refreshChecks();
    const auto raw = item->data(0, Qt::UserRole + 1).toMap();
    for (auto found = previous.cbegin(); found != previous.cend(); ++found)
        if (found.value() != found.key()->data(0, Qt::UserRole + 4).toInt())
            emit checkChanged(found.key()->data(0, Qt::UserRole + 1).toMap(),
                              found.key()->data(0, Qt::UserRole + 4).toInt() == Qt::Checked,
                              found.key()->data(0, Qt::UserRole + 4).toInt() == Qt::PartiallyChecked);
    emit checkedKeysChanged();
    emit this->checked(raw,
                       {{"checkedKeys", checkedKeys()},
                        {"checkedNodes", getCheckedNodes()},
                        {"halfCheckedKeys", halfCheckedKeys()},
                        {"halfCheckedNodes", getHalfCheckedNodes()}});
    return true;
}
void ETree::checksEdited(QTreeWidgetItem *item)
{
    if (m_rebuilding || !item || !m_checkable || item->isDisabled())
        return;
    const auto key     = item->data(0, Qt::UserRole);
    const bool checked = item->checkState(0) == Qt::Checked;
    refreshChecks();
    setChecked(key, checked);
    m_nativeCheck = key.toString();
    QTimer::singleShot(0, this, [this] { m_nativeCheck.clear(); });
}
bool ETree::select(const QVariant &key)
{
    auto *item = find(key);
    if (!isEnabled() || !item || item->isDisabled())
        return false;
    const QString next = item->data(0, Qt::UserRole).toString();
    const bool changed = m_current != next;
    m_current          = next;
    {
        const QSignalBlocker blocker(this);
        setCurrentItem(item);
        item->setSelected(m_highlight);
    }
    emit nodeSelected(item->data(0, Qt::UserRole + 1).toMap(), next);
    if (changed)
    {
        emit currentKeyChanged(next);
        emit currentChanged(item->data(0, Qt::UserRole + 1).toMap(), next);
    }
    return true;
}
bool ETree::setCurrentKey(const QString &key, bool expandParents)
{
    if (key.isNull() || key.isEmpty())
    {
        m_current.clear();
        const QSignalBlocker blocker(this);
        setCurrentItem(nullptr);
        clearSelection();
        emit currentKeyChanged(QString());
        return true;
    }
    if (!select(key))
        return false;
    if (expandParents)
    {
        auto *item = find(key);
        for (auto *parent = item->parent(); parent; parent = parent->parent())
            parent->setExpanded(true);
    }
    return true;
}
bool ETree::setCurrentNode(const QVariantMap &node, bool expandParents)
{
    return setCurrentKey(node.value(m_nodeKey, node.value("key", node.value("value"))).toString(), expandParents);
}
bool ETree::clickNode(const QVariant &key)
{
    if (!select(key))
        return false;
    auto *item = find(key);
    if (m_clickExpand)
        toggle(key);
    if (m_checkable && (m_clickCheck || m_leafCheck && !item->data(0, Qt::UserRole + 3).toBool()))
        setChecked(key, !isChecked(key));
    return true;
}
QVariantList ETree::expandedKeys() const
{
    QVariantList result;
    QTreeWidgetItemIterator it(const_cast<ETree *>(this));
    while (*it)
    {
        if ((*it)->isExpanded())
            result.append((*it)->data(0, Qt::UserRole));
        ++it;
    }
    return result;
}
bool ETree::isExpanded(const QVariant &key) const
{
    auto *item = find(key);
    return item && item->isExpanded();
}
void ETree::syncExpanded()
{
    const QSignalBlocker blocker(this);
    QSet<QString> keys;
    for (const auto &key : m_expanded)
        keys.insert(key.toString());
    for (auto *item : m_items)
        if (item->data(0, Qt::UserRole + 3).toBool())
            item->setExpanded(m_expandAll || keys.contains(item->data(0, Qt::UserRole).toString()));
    if (m_autoExpand)
        for (const auto &key : m_expanded)
            if (auto *item = find(key))
                for (auto *parent = item->parent(); parent; parent = parent->parent())
                    parent->setExpanded(true);
    updateGeometry();
}
void ETree::setExpandedKeys(const QVariantList &keys)
{
    m_expandAll = false;
    m_expanded  = keys;
    syncExpanded();
    if (m_lazy)
        for (const auto &key : keys)
            loadNode(key);
    emit expandedKeysChanged();
}
bool ETree::toggle(const QVariant &key)
{
    return setExpanded(key, !isExpanded(key));
}
bool ETree::setExpanded(const QVariant &key, bool expanded)
{
    auto *item = find(key);
    if (!isEnabled() || !item || item->isDisabled() || !item->data(0, Qt::UserRole + 3).toBool() ||
        item->isExpanded() == expanded)
        return false;
    item->setExpanded(expanded);
    return true;
}
void ETree::expansionEdited(QTreeWidgetItem *item, bool expanded)
{
    if (m_rebuilding)
        return;
    const auto key = item->data(0, Qt::UserRole);
    if (!isEnabled() || item->isDisabled())
    {
        const QSignalBlocker blocker(this);
        item->setExpanded(!expanded);
        return;
    }
    if (expanded && m_accordion)
    {
        auto *parent    = item->parent();
        const int count = parent ? parent->childCount() : topLevelItemCount();
        for (int index = 0; index < count; ++index)
        {
            auto *sibling = parent ? parent->child(index) : topLevelItem(index);
            if (sibling != item)
                sibling->setExpanded(false);
        }
    }
    m_expandAll = false;
    m_expanded  = expandedKeys();
    updateGeometry();
    if (expanded && m_autoExpand)
        for (auto *parent = item->parent(); parent; parent = parent->parent())
            parent->setExpanded(true);
    emit expandedKeysChanged();
    emit nodeExpanded(key.toString(), expanded);
    if (expanded && m_lazy)
        loadNode(key);
}
void ETree::filter(const QString &value)
{
    m_filter = value;
    refreshFilter();
}
void ETree::refreshFilter()
{
    const QSignalBlocker blocker(this);
    updateGeometry();
    if (m_filter.isEmpty())
    {
        for (auto *item : m_items)
            item->setHidden(false);
        syncExpanded();
        return;
    }
    for (auto *item : m_items)
    {
        item->setHidden(true);
        item->setExpanded(false);
    }
    for (auto *item : m_items)
    {
        bool match = false;
        try
        {
            match = m_filterMethod ? m_filterMethod(m_filter, item->data(0, Qt::UserRole + 1).toMap())
                                   : item->text(0).contains(m_filter, Qt::CaseInsensitive);
        }
        catch (...)
        {
            match = false;
        }
        if (match)
        {
            item->setHidden(false);
            for (auto *parent = item->parent(); parent; parent = parent->parent())
            {
                parent->setHidden(false);
                parent->setExpanded(true);
            }
        }
    }
}
bool ETree::changeModel(const QVariant &key, const QString &operation, const QVariant &data)
{
    if (m_options.contains("children"))
        return false;
    auto *item = find(key);
    if (!item)
        return false;
    const auto path     = item->data(0, Qt::UserRole + 2).toList();
    const QString field = m_props.value("children", "children").toString();
    QList<QVariantList> arrays;
    auto list = m_nodes;
    for (const auto &part : path)
    {
        const int index = part.toInt();
        if (index < 0 || index >= list.size())
            return false;
        arrays.append(list);
        list = EPickerFormats::list(list[index].toMap().value(field));
    }
    const int position = path.last().toInt();
    auto changed       = arrays.last();
    if (operation == "remove")
        changed.removeAt(position);
    else if (operation == "before" || operation == "after")
        changed.insert(position + (operation == "after"), data);
    else
    {
        auto node           = changed[position].toMap();
        const auto children = EPickerFormats::list(node.value(field));
        node[field]         = operation == "children" ? data : QVariant(children + QVariantList{data});
        changed[position]   = node;
    }
    for (int depth = arrays.size() - 2; depth >= 0; --depth)
    {
        auto parent                 = arrays[depth];
        auto node                   = parent[path[depth].toInt()].toMap();
        node[field]                 = changed;
        parent[path[depth].toInt()] = node;
        changed                     = parent;
    }
    m_nodes = changed;
    return true;
}
bool ETree::append(const QVariantMap &node, const QVariant &parentKey)
{
    if (!isEnabled() || node.isEmpty())
        return false;
    if (!parentKey.isValid() || parentKey.isNull())
    {
        auto nodes = m_nodes;
        nodes.append(node);
        setNodes(nodes);
        return true;
    }
    if (!changeModel(parentKey, "append", node))
        return false;
    setNodes(m_nodes);
    return true;
}
bool ETree::remove(const QVariant &key)
{
    if (!isEnabled() || !changeModel(key, "remove", {}))
        return false;
    setNodes(m_nodes);
    return true;
}
bool ETree::insertAfter(const QVariantMap &node, const QVariant &reference)
{
    if (!isEnabled() || node.isEmpty() || !changeModel(reference, "after", node))
        return false;
    setNodes(m_nodes);
    return true;
}
bool ETree::insertBefore(const QVariantMap &node, const QVariant &reference)
{
    if (!isEnabled() || node.isEmpty() || !changeModel(reference, "before", node))
        return false;
    setNodes(m_nodes);
    return true;
}
bool ETree::updateKeyChildren(const QVariant &key, const QVariantList &children)
{
    if (!isEnabled() || !changeModel(key, "children", children))
        return false;
    QList<QTreeWidgetItem *> branch{find(key)};
    while (!branch.isEmpty())
    {
        auto *item    = branch.takeLast();
        const auto id = item->data(0, Qt::UserRole).toString();
        m_pendingLoads.remove(id);
        m_loaded.remove(id);
        for (int index = 0; index < item->childCount(); ++index)
            branch.append(item->child(index));
    }
    if (m_lazy)
        m_loaded.insert(key.toString());
    rebuild();
    emit nodesChanged();
    return true;
}
bool ETree::canDrop(const QVariant &key, const QVariant &target, const QString &position) const
{
    auto *source      = find(key);
    auto *destination = find(target);
    if (!isEnabled() || !m_draggable || !source || !destination || source == destination || source->isDisabled() ||
        destination->isDisabled() || !QStringList{"before", "after", "inner"}.contains(position))
        return false;
    for (auto *parent = destination->parent(); parent; parent = parent->parent())
        if (parent == source)
            return false;
    try
    {
        return (!m_allowDrag || m_allowDrag(getNode(key))) &&
               (!m_allowDrop || m_allowDrop(getNode(key), getNode(target), position));
    }
    catch (...)
    {
        return false;
    }
}
bool ETree::moveNode(const QVariant &key, const QVariant &target, const QString &position)
{
    if (!canDrop(key, target, position))
        return false;
    const auto original    = m_nodes;
    const auto node        = getNode(key);
    const auto destination = getNode(target);
    if (!changeModel(key, "remove", {}))
        return false;
    rebuild();
    if (!changeModel(target, position == "inner" ? "append" : position, node))
    {
        m_nodes = original;
        rebuild();
        return false;
    }
    setNodes(m_nodes);
    emit nodeDropped(node, destination, position);
    return true;
}
bool ETree::isLoading(const QVariant &key) const
{
    return m_pendingLoads.contains(key.toString());
}
bool ETree::loadNode(const QVariant &key)
{
    const bool root       = !key.isValid();
    auto *item            = root ? nullptr : find(key);
    const QString loadKey = key.toString();
    if (!isEnabled() || !m_lazy || !m_load || m_pendingLoads.contains(loadKey) || (root && m_rootLoaded))
        return false;
    if (!root && (!item || item->isDisabled() || item->childCount() || m_loaded.contains(loadKey) ||
                  !item->data(0, Qt::UserRole + 3).toBool() || m_options.contains("children")))
        return false;

    const auto node    = item ? item->data(0, Qt::UserRole + 1).toMap() : QVariantMap();
    const auto method  = m_load;
    const auto request = ++m_loadSerial;
    const QPointer<ETree> guard(this);
    m_pendingLoads.insert(loadKey, request);
    if (item)
        item->setText(0, item->text(0) + QStringLiteral(" …"));
    if (!guard || m_pendingLoads.value(loadKey) != request)
        return false;
    const auto done = [guard, request, loadKey, root, node](const QVariantList &children, const QString &error)
    {
        if (!guard)
            return;
        QMetaObject::invokeMethod(
            guard,
            [guard, request, loadKey, root, node, children, error]
            {
                if (!guard || guard->m_pendingLoads.value(loadKey) != request)
                    return;
                guard->m_pendingLoads.remove(loadKey);
                if (!error.isEmpty())
                {
                    guard->rebuild();
                    emit guard->loadFailed(node, error);
                    return;
                }
                if (root)
                {
                    guard->m_pendingLoads.clear();
                    guard->m_loaded.clear();
                    guard->m_rootLoaded = true;
                    guard->m_nodes      = children;
                }
                else
                {
                    if (!guard->changeModel(loadKey, "children", children))
                        return;
                    guard->m_loaded.insert(loadKey);
                }
                guard->rebuild();
                if (!root && !guard->m_strict && guard->isChecked(loadKey))
                    guard->setChecked(loadKey, true);
                if (guard)
                    emit guard->nodesChanged();
            },
            Qt::QueuedConnection);
    };
    try
    {
        method(node, done);
    }
    catch (const std::exception &error)
    {
        done({}, QString::fromUtf8(error.what()));
    }
    catch (...)
    {
        done({}, tr("Loading failed"));
    }
    return true;
}
QString ETree::dropPosition(const QPoint &position) const
{
    auto *item = itemAt(position);
    if (!item)
        return {};
    const auto box = visualItemRect(item);
    return position.y() < box.top() + box.height() / 4      ? "before"
           : position.y() > box.bottom() - box.height() / 4 ? "after"
                                                            : "inner";
}
void ETree::startDrag(Qt::DropActions actions)
{
    auto *item = currentItem();
    if (!item || item->isDisabled())
        return;
    m_dragKey       = item->data(0, Qt::UserRole).toString();
    const auto node = getNode(m_dragKey);
    try
    {
        if (m_allowDrag && !m_allowDrag(node))
            return;
    }
    catch (...)
    {
        return;
    }
    emit nodeDragStarted(node);
    QTreeWidget::startDrag(actions);
    m_dragKey.clear();
    m_dragTarget.clear();
}
void ETree::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->source() != this || !m_draggable)
    {
        event->ignore();
        return;
    }
    QTreeWidget::dragEnterEvent(event);
}
void ETree::dragMoveEvent(QDragMoveEvent *event)
{
    auto *target      = itemAt(event->pos());
    const QString key = target ? target->data(0, Qt::UserRole).toString() : QString();
    if (key != m_dragTarget)
    {
        if (!m_dragTarget.isEmpty())
            emit nodeDragLeft(getNode(m_dragKey), getNode(m_dragTarget));
        m_dragTarget = key;
        if (target)
            emit nodeDragEntered(getNode(m_dragKey), getNode(key));
    }
    if (!target || !canDrop(m_dragKey, key, dropPosition(event->pos())))
    {
        event->ignore();
        return;
    }
    QTreeWidget::dragMoveEvent(event);
    emit nodeDragOver(getNode(m_dragKey), getNode(key));
}
void ETree::dragLeaveEvent(QDragLeaveEvent *event)
{
    if (!m_dragTarget.isEmpty())
        emit nodeDragLeft(getNode(m_dragKey), getNode(m_dragTarget));
    m_dragTarget.clear();
    QTreeWidget::dragLeaveEvent(event);
}
void ETree::dropEvent(QDropEvent *event)
{
    auto *target           = itemAt(event->pos());
    const auto node        = getNode(m_dragKey);
    const auto destination = target ? target->data(0, Qt::UserRole + 1).toMap() : QVariantMap();
    const auto position    = dropPosition(event->pos());
    if (event->source() == this && target && moveNode(m_dragKey, target->data(0, Qt::UserRole), position))
    {
        event->acceptProposedAction();
        emit nodeDragEnded(node, destination, position);
    }
    else
        event->ignore();
}
void ETree::keyPressEvent(QKeyEvent *event)
{
    if ((event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) && currentItem())
    {
        clickNode(currentItem()->data(0, Qt::UserRole));
        event->accept();
        return;
    }
    QTreeWidget::keyPressEvent(event);
}
void ETree::drawBranches(QPainter *painter, const QRect &rect, const QModelIndex &index) const
{
    const auto colors = EControlStyle::tokens();
    if (!isEnabled() || !(index.flags() & Qt::ItemIsEnabled))
        painter->fillRect(rect, colors.surfaceDisabled);
    if (!index.data(Qt::UserRole + 3).toBool())
        return;
    const QRectF button = treeButton(this, visualRect(index), false);
    painter->save();
    painter->translate(button.center());
    if (QTreeWidget::isExpanded(index))
        painter->rotate(90);
    else if (isRightToLeft())
        painter->scale(-1, 1);
    EControlStyle::drawIcon(
        *painter, QRectF(-6, -6, 12, 12), int(EIcons::IconType::CHEVRON_RIGHT), colors.textSecondary, 12);
    painter->restore();
}
bool ETree::viewportEvent(QEvent *event)
{
    const auto type = event->type();
    if (type != QEvent::MouseButtonPress && type != QEvent::MouseButtonDblClick && type != QEvent::MouseButtonRelease)
        return QTreeWidget::viewportEvent(event);
    auto *mouse = static_cast<QMouseEvent *>(event);
    if (mouse->button() != Qt::LeftButton)
        return QTreeWidget::viewportEvent(event);

    const auto point = mouse->pos();
    const auto index = indexAt(point);
    const auto cell  = visualRect(index);
    if (type == QEvent::MouseButtonRelease)
    {
        if (!m_pressedIndex.isValid())
            return QTreeWidget::viewportEvent(event);
        const bool clicked = index == m_pressedIndex && treeButton(this, cell, m_pressedCheck).contains(point);
        m_pressedIndex = QModelIndex();
        if (clicked)
        {
            const auto key = index.data(Qt::UserRole);
            if (!m_pressedCheck)
                toggle(key);
            else if (m_checkable)
                setChecked(key, !isChecked(key));
        }
        return true;
    }

    m_pressedIndex = QModelIndex();
    m_pressedCheck = m_checkable && treeButton(this, cell, true).contains(point);
    const bool branch = index.data(Qt::UserRole + 3).toBool() && treeButton(this, cell, false).contains(point);
    if (!index.isValid() || (!m_pressedCheck && !branch))
        return QTreeWidget::viewportEvent(event);
    m_pressedIndex = index;
    return true;
}
void ETree::paintEvent(QPaintEvent *event)
{
    QTreeWidget::paintEvent(event);
    const bool empty = visibleRowCount(1) == 0;
    updateItemViewEmpty(m_emptyView, viewport(), empty, empty ? emptyText() : QString());
}
QString ETree::emptyText() const
{
    return property("euiEmptyText").isValid() ? property("euiEmptyText").toString()
                                              : EConfigProvider::textFor(this, "NoData");
}
void ETree::setEmptyText(const QString &text)
{
    setProperty("euiEmptyText", text);
    viewport()->update();
}
}
