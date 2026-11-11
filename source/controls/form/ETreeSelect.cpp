#include <QEvent>
#include <memory>
#include <QThread>
#include <QKeyEvent>
#include <QTreeWidget>
#include <QSignalBlocker>
#include <QTreeWidgetItemIterator>

#include "EFormControls.h"
#include "EPickerFormats.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "EChoiceItemDelegate.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
ETreeSelect::ETreeSelect(QWidget *parent) : ESelect(parent), m_tree(new QTreeWidget(this))
{
    setPlaceholderText(EConfigProvider::textFor(this, "SelectATreeNode"));
    m_tree->setHeaderHidden(true);
    m_tree->setItemDelegate(new EChoiceItemDelegate(m_tree));
    m_tree->setMinimumSize(240, 220);
    m_tree->setMaximumHeight(260);
    m_tree->setUniformRowHeights(true);
    m_tree->setIndentation(18);
    m_tree->setFrameShape(QFrame::NoFrame);
    m_tree->installEventFilter(this);
    setPopupContent(m_tree);
    connect(this, &ESelect::queryChanged, this, &ETreeSelect::filterTree);
    connect(this, &ESelect::valueChanged, this, &ETreeSelect::refreshChecks);
    connect(this, &ESelect::cleared, this, [this] { m_pendingChecks.clear(); });
    connect(m_tree,
            &QTreeWidget::itemClicked,
            this,
            [this](QTreeWidgetItem *item, int)
            {
                if (!item || m_rebuilding || item->isDisabled())
                    return;
                const auto key = item->data(0, Qt::UserRole);
                checkNode(key, checkedState(key) != 2);
                refreshChecks();
            });
    connect(m_tree,
            &QTreeWidget::itemExpanded,
            this,
            [this](QTreeWidgetItem *item)
            {
                if (m_rebuilding)
                    return;
                const auto key = item->data(0, Qt::UserRole);
                if (!hasKey(expandedKeys(), key))
                    toggleExpanded(key);
                else if (m_lazy)
                    loadNode(key);
            });
    connect(m_tree,
            &QTreeWidget::itemCollapsed,
            this,
            [this](QTreeWidgetItem *item)
            {
                if (!m_rebuilding && hasKey(expandedKeys(), item->data(0, Qt::UserRole)))
                    toggleExpanded(item->data(0, Qt::UserRole));
            });
    connect(ETheme::instance(), &ETheme::changed, this, &ETreeSelect::filterTree);
}
bool ETreeSelect::lazy() const
{
    return m_lazy;
}
QVariantList ETreeSelect::nodes() const
{
    return m_nodes;
}
QVariantList ETreeSelect::treeOptions() const
{
    return m_flat;
}
bool ETreeSelect::hasKey(const QVariantList &keys, const QVariant &key) const
{
    for (const auto &candidate : keys)
        if (valuesEqual(candidate, key))
            return true;
    return false;
}
QVariantList ETreeSelect::expandedKeys() const
{
    if (!m_expandAll)
        return m_expanded;
    QVariantList result;
    for (const auto &entry : m_flat)
    {
        const auto node = entry.toMap();
        if (node.value("branch").toBool() && node.value("loaded").toBool())
            result.append(node.value("value"));
    }
    return result;
}
QVariantList ETreeSelect::flatten(const QVariantList &nodes) const
{
    struct Frame
    {
        QVariantList nodes;
        QVariantList path;
        bool disabled;
        int index;
        int parent;
    };
    QList<Frame> stack{{nodes, {}, false, 0, -1}};
    QVariantList result;
    while (!stack.isEmpty())
    {
        auto &frame = stack.last();
        if (frame.index >= frame.nodes.size())
        {
            stack.removeLast();
            continue;
        }
        const auto raw = frame.nodes.at(frame.index++);
        if (raw.userType() != QMetaType::QVariantMap)
            continue;
        const auto node     = raw.toMap();
        const auto children = EPickerFormats::list(node.value(m_childrenRole));
        const bool loaded   = node.value(m_childrenRole).userType() == QMetaType::QVariantList ||
                            node.value(m_childrenRole).userType() == QMetaType::QStringList;
        const bool disabled = frame.disabled || node.value("disabled").toBool();
        const bool branch   = !children.isEmpty() || m_lazy && !node.value("leaf").toBool() && !loaded;
        const auto key      = node.value(m_nodeKey, node.value(m_labelRole));
        const auto path     = frame.path + QVariantList{key};
        const int position  = result.size();
        result.append(QVariantMap{{"value", key},
                                  {"label", node.value(m_labelRole).toString()},
                                  {"node", node},
                                  {"ancestors", frame.path},
                                  {"path", path},
                                  {"parent", frame.parent},
                                  {"level", frame.path.size()},
                                  {"branch", branch},
                                  {"loaded", loaded},
                                  {"disabled", disabled}});
        if (!children.isEmpty())
            stack.append({children, path, disabled, 0, position});
    }
    return result;
}
QVariantMap ETreeSelect::option(const QVariant &key) const
{
    for (const auto &entry : m_flat)
        if (valuesEqual(entry.toMap().value("value"), key))
            return entry.toMap();
    return {};
}
void ETreeSelect::setNodes(const QVariantList &nodes)
{
    ++m_generation;
    m_loading.clear();
    m_pendingChecks.clear();
    m_nodes = nodes;
    refreshOptions();
}
void ETreeSelect::refreshOptions()
{
    m_flat = flatten(m_nodes);
    QVariantList options;
    for (const auto &entry : m_flat + flatten(m_cache))
    {
        const auto node = entry.toMap();
        bool duplicate  = false;
        for (const auto &existing : options)
            duplicate = duplicate || valuesEqual(existing.toMap().value("value"), node.value("value"));
        if (!duplicate)
            options.append(QVariantMap{
                {"label", node.value("label")}, {"value", node.value("value")}, {"disabled", node.value("disabled")}});
    }
    setOptions(options);
    rebuildTree();
    emit nodesChanged();
}
void ETreeSelect::setLazy(bool lazy)
{
    if (m_lazy != lazy)
    {
        m_lazy = lazy;
        setNodes(m_nodes);
    }
}
void ETreeSelect::setLeavesOnly(bool enabled)
{
    m_leavesOnly = enabled;
    rebuildTree();
}
void ETreeSelect::setShowCheckbox(bool visible)
{
    m_showCheckbox = visible;
    refreshChecks();
}
void ETreeSelect::setCheckStrictly(bool enabled)
{
    m_checkStrictly = enabled;
    refreshChecks();
}
void ETreeSelect::setDefaultExpandAll(bool enabled)
{
    m_expandAll = enabled;
    rebuildTree();
}
void ETreeSelect::setNodeKey(const QString &role)
{
    m_nodeKey = role;
    setNodes(m_nodes);
}
void ETreeSelect::setLabelRole(const QString &role)
{
    m_labelRole = role;
    setNodes(m_nodes);
}
void ETreeSelect::setChildrenRole(const QString &role)
{
    m_childrenRole = role;
    setNodes(m_nodes);
}
void ETreeSelect::setCacheData(const QVariantList &nodes)
{
    m_cache = nodes;
    refreshOptions();
}
void ETreeSelect::setExpandedKeys(const QVariantList &keys)
{
    m_expandAll = false;
    m_expanded  = keys;
    rebuildTree();
}
void ETreeSelect::setNodeDelegate(QAbstractItemDelegate *delegate)
{
    if (delegate)
        m_tree->setItemDelegate(delegate);
}
void ETreeSelect::setFilterNodeMethod(std::function<bool(const QString &, const QVariantMap &)> filter)
{
    m_nodeFilter = std::move(filter);
    filterTree();
}
void ETreeSelect::setLoad(
    std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString &)>)> load)
{
    ++m_generation;
    m_load = std::move(load);
    m_loading.clear();
    m_pendingChecks.clear();
    rebuildTree();
}
void ETreeSelect::rebuildTree()
{
    if (m_rebuilding)
        return;
    m_rebuilding       = true;
    const auto current = m_tree->currentItem() ? m_tree->currentItem()->data(0, Qt::UserRole) : QVariant();
    m_tree->clear();
    m_items.clear();
    const auto expanded = expandedKeys();
    for (const auto &entry : m_flat)
    {
        const auto node  = entry.toMap();
        const int parent = node.value("parent").toInt();
        auto *item       = new QTreeWidgetItem;
        item->setData(0, Qt::UserRole, node.value("value"));
        item->setData(0, Qt::UserRole + 1, node.value("node"));
        item->setText(0,
                      node.value("label").toString() +
                          (hasKey(m_loading, node.value("path")) ? QStringLiteral(" …") : QString()));
        item->setDisabled(node.value("disabled").toBool());
        if (parent >= 0 && !m_leavesOnly)
            m_items.at(parent)->addChild(item);
        else
            m_tree->addTopLevelItem(item);
        if (node.value("branch").toBool())
            item->setChildIndicatorPolicy(QTreeWidgetItem::ShowIndicator);
        item->setExpanded(hasKey(expanded, node.value("value")));
        if (valuesEqual(current, node.value("value")))
            m_tree->setCurrentItem(item);
        m_items.append(item);
    }
    m_rebuilding = false;
    refreshChecks();
    filterTree();
}
void ETreeSelect::refreshChecks()
{
    const bool wasRebuilding = m_rebuilding;
    m_rebuilding             = true;
    for (int index = 0; index < m_items.size(); ++index)
    {
        auto *item = m_items.at(index);
        auto flags = item->flags();
        if (m_showCheckbox)
            flags |= Qt::ItemIsUserCheckable;
        else
            flags &= ~Qt::ItemIsUserCheckable;
        item->setFlags(flags);
        if (m_showCheckbox)
            item->setCheckState(0, Qt::CheckState(checkedState(item->data(0, Qt::UserRole))));
        else
            item->setData(0, Qt::CheckStateRole, QVariant());
        item->setSelected(isSelected(item->data(0, Qt::UserRole)));
    }
    m_rebuilding = wasRebuilding;
}
void ETreeSelect::filterTree()
{
    const auto tokens = EControlStyle::tokens();
    m_tree->setStyleSheet(QString("QTreeWidget {background:transparent;color:%1;border:0;}QTreeWidget::item "
                                  "{min-height:30px;}QTreeWidget::item:selected "
                                  "{background:%2;color:%1;}QTreeWidget::item:disabled {color:%3;}")
                              .arg(tokens.textRegular.name(), tokens.surfaceHover.name(), tokens.textDisabled.name()));
    const bool wasRebuilding = m_rebuilding;
    m_rebuilding             = true;
    for (int index = m_items.size() - 1; index >= 0; --index)
    {
        auto *item      = m_items.at(index);
        const auto node = m_flat.at(index).toMap();
        bool match      = query().isEmpty();
        try
        {
            if (!match)
                match = m_nodeFilter ? m_nodeFilter(query(), node.value("node").toMap())
                                     : node.value("label").toString().contains(query(), Qt::CaseInsensitive);
        }
        catch (...)
        {
            match = false;
        }
        for (int child = 0; child < item->childCount(); ++child)
            match = match || !item->child(child)->isHidden();
        item->setHidden(!match || m_leavesOnly && node.value("branch").toBool());
        if (!query().isEmpty() && match)
            item->setExpanded(true);
        else if (query().isEmpty())
            item->setExpanded(hasKey(expandedKeys(), node.value("value")));
    }
    m_rebuilding = wasRebuilding;
}
int ETreeSelect::checkedState(const QVariant &key) const
{
    if (!multiple() || m_checkStrictly)
        return isSelected(key) ? 2 : 0;
    int count = 0, selected = 0;
    for (const auto &entry : m_flat)
    {
        const auto node = entry.toMap();
        if (!node.value("disabled").toBool() && !node.value("branch").toBool() &&
            (valuesEqual(node.value("value"), key) || hasKey(node.value("ancestors").toList(), key)))
        {
            ++count;
            if (isSelected(node.value("value")))
                ++selected;
        }
    }
    return selected == 0 ? 0 : selected == count ? 2 : 1;
}
bool ETreeSelect::toggleExpanded(const QVariant &key)
{
    const auto node = option(key);
    if (!isEnabled() || node.isEmpty() || node.value("disabled").toBool() || !node.value("branch").toBool())
        return false;
    m_expanded          = expandedKeys();
    m_expandAll         = false;
    const bool expanded = !hasKey(m_expanded, key);
    if (expanded)
        m_expanded.append(key);
    else
        for (int index = m_expanded.size() - 1; index >= 0; --index)
            if (valuesEqual(m_expanded.at(index), key))
                m_expanded.removeAt(index);
    emit nodeExpanded(key, expanded);
    if (expanded && m_lazy && !node.value("loaded").toBool())
        return loadNode(key);
    {
        const QSignalBlocker blocker(m_tree);
        for (auto *item : m_items)
            if (valuesEqual(item->data(0, Qt::UserRole), key))
                item->setExpanded(expanded);
    }
    return true;
}
bool ETreeSelect::selectValue(const QVariant &key)
{
    return checkNode(key, checkedState(key) != 2);
}
bool ETreeSelect::checkNode(const QVariant &key, bool checked)
{
    const auto node = option(key);
    if (!isEnabled() || node.isEmpty() || node.value("disabled").toBool())
        return false;
    for (int index = m_pendingChecks.size() - 1; index >= 0; --index)
    {
        const auto pending = m_pendingChecks.at(index);
        if (valuesEqual(pending, key) || !checked && hasKey(option(pending).value("ancestors").toList(), key))
            m_pendingChecks.removeAt(index);
    }
    if (checked && multiple() && !m_checkStrictly && m_lazy)
    {
        for (const auto &entry : m_flat)
        {
            const auto child = entry.toMap();
            if (!child.value("disabled").toBool() && child.value("branch").toBool() &&
                !child.value("loaded").toBool() &&
                (valuesEqual(child.value("value"), key) || hasKey(child.value("ancestors").toList(), key)))
            {
                m_pendingChecks.append(key);
                return hasKey(m_loading, child.value("path")) || loadNode(child.value("value"));
            }
        }
    }
    if (!multiple())
    {
        if (node.value("branch").toBool() && !m_checkStrictly)
            return toggleExpanded(key);
        setValue(key);
        close();
    }
    else
    {
        auto values = selectedValues();
        QVariantList keys;
        if (m_checkStrictly || !node.value("branch").toBool())
            keys.append(key);
        else
            for (const auto &entry : m_flat)
            {
                const auto child = entry.toMap();
                if (!child.value("branch").toBool() && !child.value("disabled").toBool() &&
                    hasKey(child.value("ancestors").toList(), key))
                    keys.append(child.value("value"));
            }
        for (int index = values.size() - 1; index >= 0; --index)
            if (hasKey(keys, values.at(index)))
                values.removeAt(index);
        if (checked)
            for (const auto &candidate : keys)
                if (!hasKey(values, candidate))
                    values.append(candidate);
        if (multipleLimit() > 0 && values.size() > multipleLimit())
            return false;
        setValue(values);
    }
    emit changed(value());
    return true;
}
bool ETreeSelect::replaceChildren(const QVariantList &path, const QVariantList &children)
{
    QList<QVariantList> levels;
    QList<int> positions;
    auto nodes = m_nodes;
    for (const auto &key : path)
    {
        int position = -1;
        for (int index = 0; index < nodes.size(); ++index)
        {
            const auto raw = nodes.at(index).toMap();
            if (valuesEqual(raw.value(m_nodeKey, raw.value(m_labelRole)), key))
            {
                position = index;
                break;
            }
        }
        if (position < 0)
            return false;
        levels.append(nodes);
        positions.append(position);
        nodes = EPickerFormats::list(nodes.at(position).toMap().value(m_childrenRole));
    }
    auto result = children;
    for (int index = levels.size() - 1; index >= 0; --index)
    {
        auto level           = levels.at(index);
        auto node            = level.at(positions.at(index)).toMap();
        node[m_childrenRole] = result;
        if (index == levels.size() - 1 && children.isEmpty())
            node["leaf"] = true;
        level[positions.at(index)] = node;
        result                     = level;
    }
    m_nodes = result;
    return true;
}
bool ETreeSelect::loadNode(const QVariant &key)
{
    return loadOption(option(key));
}
bool ETreeSelect::loadTreePath(const QVariantList &path)
{
    for (const auto &entry : m_flat)
        if (valuesEqual(entry.toMap().value("path"), path))
            return loadOption(entry.toMap());
    return false;
}
bool ETreeSelect::loadOption(const QVariantMap &node)
{
    const auto key  = node.value("value");
    const auto path = node.value("path");
    if (!isEnabled() || !m_lazy || !m_load || node.isEmpty() || node.value("disabled").toBool() ||
        node.value("loaded").toBool() || hasKey(m_loading, path))
        return false;
    m_loading.append(path);
    for (auto *item : m_items)
        if (valuesEqual(item->data(0, Qt::UserRole), key))
            item->setText(0, node.value("label").toString() + QStringLiteral(" …"));
    const auto generation = m_generation;
    const auto method     = m_load;
    const QPointer<ETreeSelect> guard(this);
    const auto completed = std::make_shared<bool>(false);
    const auto done = [guard, generation, path, node, completed](const QVariantList &children, const QString &error)
    {
        if (!guard)
            return;
        const auto deliver = [guard, generation, path, node, completed, children, error]
        {
            if (!guard || *completed || guard->m_generation != generation)
                return;
            *completed = true;
            for (int index = guard->m_loading.size() - 1; index >= 0; --index)
                if (guard->valuesEqual(guard->m_loading.at(index), path))
                    guard->m_loading.removeAt(index);
            if (!error.isEmpty())
            {
                guard->m_pendingChecks.clear();
                guard->rebuildTree();
                emit guard->loadFailed(error);
                return;
            }
            if (!guard->replaceChildren(node.value("path").toList(), children))
                return;
            guard->refreshOptions();
            if (!guard)
                return;
            const auto pending = guard->m_pendingChecks;
            for (const auto &request : pending)
            {
                if (!guard)
                    return;
                guard->checkNode(request, true);
            }
        };
        QMetaObject::invokeMethod(guard, deliver, Qt::QueuedConnection);
    };
    try
    {
        method(node.value("node").toMap(), done);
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
void ETreeSelect::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Down || event->key() == Qt::Key_Up || event->key() == Qt::Key_Space ||
        event->key() == Qt::Key_Return)
    {
        open();
        m_tree->setFocus();
        if (!m_tree->currentItem() && m_tree->topLevelItemCount())
            m_tree->setCurrentItem(m_tree->topLevelItem(0));
        event->accept();
        return;
    }
    ESelect::keyPressEvent(event);
}
bool ETreeSelect::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_tree && event->type() == QEvent::KeyPress)
    {
        const auto key = static_cast<QKeyEvent *>(event)->key();
        if (key == Qt::Key_Escape)
        {
            close();
            setFocus();
            return true;
        }
        if ((key == Qt::Key_Return || key == Qt::Key_Enter || key == Qt::Key_Space) && m_tree->currentItem())
        {
            selectValue(m_tree->currentItem()->data(0, Qt::UserRole));
            return true;
        }
    }
    return ESelect::eventFilter(object, event);
}
}
