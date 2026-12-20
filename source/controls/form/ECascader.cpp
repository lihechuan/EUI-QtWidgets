#include <QEvent>
#include <QTimer>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QAbstractItemDelegate>

#include "EFormControls.h"
#include "EPickerFormats.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "EChoiceItemDelegate.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
ECascader::ECascader(QWidget *parent) : ETreeSelect(parent), m_columns(new QWidget(this))
{
    m_columns->setObjectName("cascaderColumns");
    auto *layout = new QHBoxLayout(m_columns);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(2);
    setPopupContent(m_columns);
    setClearable(true);
    setEmptyValues({QVariant(), QString(), QVariantList()});
    setValueOnClear(QVariantList());
    setProperty("euiOwnEmptyValues", false);
    setProperty("euiOwnValueOnClear", false);
    setValue(QVariantList());
    setPlaceholderText(EConfigProvider::textFor(this, "SelectACascadingOption"));
    connect(this,
            &ETreeSelect::nodesChanged,
            this,
            [this]
            {
                for (int index = m_loadingPaths.size() - 1; index >= 0; --index)
                    if (pathOption(m_loadingPaths.at(index).toList()).value("loaded").toBool())
                        m_loadingPaths.removeAt(index);
                refreshLabels();
                const auto pending = m_pendingPaths;
                for (const auto &path : pending)
                    checkPath(path.toList(), true);
            });
    connect(this,
            &ETreeSelect::loadFailed,
            this,
            [this]
            {
                m_loadingPaths.clear();
                m_pendingPaths.clear();
                rebuildColumns();
            });
    connect(this, &ESelect::queryChanged, this, &ECascader::rebuildColumns);
    connect(this, &ESelect::valueChanged, this, &ECascader::rebuildColumns);
    connect(this, &ESelect::changed, this, &ECascader::selected);
    connect(this, &ESelect::cleared, this, [this] { m_pendingPaths.clear(); });
    connect(ETheme::instance(), &ETheme::changed, this, &ECascader::rebuildColumns);
    refreshLabels();
}
bool ECascader::emitPath() const
{
    return m_emitPath;
}
QSize ECascader::sizeHint() const
{
    return QSize(280, heightForWidth(280));
}
QVariantList ECascader::expandedPath() const
{
    return m_path;
}
bool ECascader::pathStartsWith(const QVariantList &path, const QVariantList &prefix) const
{
    if (path.size() < prefix.size())
        return false;
    for (int index = 0; index < prefix.size(); ++index)
        if (!valuesEqual(path.at(index), prefix.at(index)))
            return false;
    return true;
}
QVariant ECascader::pathValue(const QVariantList &path) const
{
    return m_emitPath ? QVariant(path) : path.isEmpty() ? QVariant() : path.last();
}
QVariantList ECascader::nodePaths() const
{
    QVariantList result;
    for (const auto &entry : treeOptions())
    {
        auto node = entry.toMap();
        QStringList labels;
        const int parent = node.value("parent").toInt();
        if (parent >= 0)
            labels = result.at(parent).toMap().value("labels").toStringList();
        labels.append(node.value("label").toString());
        node["labels"] = labels;
        result.append(node);
    }
    return result;
}
QVariantMap ECascader::pathOption(const QVariantList &path) const
{
    for (const auto &entry : treeOptions())
        if (valuesEqual(entry.toMap().value("path"), path))
            return entry.toMap();
    return {};
}
QVariantList ECascader::filteredPaths() const
{
    QVariantList result;
    for (const auto &entry : nodePaths())
    {
        const auto node = entry.toMap();
        if (node.value("disabled").toBool() || !m_strict && !multiple() && node.value("branch").toBool())
            continue;
        bool matched = query().isEmpty();
        try
        {
            if (!matched)
                matched =
                    m_pathFilter
                        ? m_pathFilter(node, query())
                        : node.value("labels").toStringList().join(m_separator).contains(query(), Qt::CaseInsensitive);
        }
        catch (...)
        {
            matched = false;
        }
        if (matched)
            result.append(node);
    }
    return result;
}
void ECascader::refreshLabels()
{
    QVariantList options;
    for (const auto &entry : nodePaths())
    {
        const auto node = entry.toMap();
        options.append(QVariantMap{{"label", node.value("labels").toStringList().join(m_separator)},
                                   {"value", pathValue(node.value("path").toList())},
                                   {"disabled", node.value("disabled")}});
    }
    ESelect::setOptions(options);
    rebuildColumns();
}
void ECascader::setOptions(const QVariantList &options)
{
    m_path.clear();
    m_pendingPaths.clear();
    m_loadingPaths.clear();
    setNodes(options);
}
void ECascader::setValueRole(const QString &role)
{
    setNodeKey(role);
}
void ECascader::setEmitPath(bool enabled)
{
    m_emitPath = enabled;
    refreshLabels();
}
void ECascader::setCheckStrictly(bool enabled)
{
    m_strict = enabled;
    ETreeSelect::setCheckStrictly(enabled);
    rebuildColumns();
}
void ECascader::setSeparator(const QString &separator)
{
    m_separator = separator;
    refreshLabels();
}
void ECascader::setExpandTrigger(const QString &trigger)
{
    if (trigger == "click" || trigger == "hover")
        m_expandTrigger = trigger;
}
void ECascader::setNodeDelegate(QAbstractItemDelegate *delegate)
{
    m_nodeDelegate = delegate;
    rebuildColumns();
}
void ECascader::setFilterMethod(std::function<bool(const QVariantMap &, const QString &)> filter)
{
    m_pathFilter = std::move(filter);
    rebuildColumns();
}
void ECascader::setLazyLoad(
    std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString &)>)> load)
{
    setLoad(std::move(load));
}
bool ECascader::isChecked(const QVariantList &path) const
{
    return isSelected(pathValue(path));
}
int ECascader::checkedState(const QVariantList &path) const
{
    if (!multiple() || m_strict)
        return isChecked(path) ? 2 : 0;
    int count = 0, selected = 0;
    for (const auto &entry : treeOptions())
    {
        const auto node = entry.toMap();
        if (!node.value("branch").toBool() && !node.value("disabled").toBool() &&
            pathStartsWith(node.value("path").toList(), path))
        {
            ++count;
            if (isChecked(node.value("path").toList()))
                ++selected;
        }
    }
    return selected == 0 ? 0 : selected == count ? 2 : 1;
}
bool ECascader::commitPath(const QVariantList &path)
{
    const auto node = pathOption(path);
    if (!isEnabled() || path.isEmpty() || node.isEmpty() || node.value("disabled").toBool() ||
        !m_strict && node.value("branch").toBool())
        return false;
    if (multiple())
        return checkPath(path, !isChecked(path));
    setValue(pathValue(path));
    if (!m_strict || !node.value("branch").toBool())
        close();
    emit changed(value());
    return true;
}
bool ECascader::checkPath(const QVariantList &path, bool checked)
{
    const auto node = pathOption(path);
    if (!isEnabled() || path.isEmpty() || node.isEmpty() || node.value("disabled").toBool())
        return false;
    if (!multiple())
        return commitPath(path);
    for (int index = m_pendingPaths.size() - 1; index >= 0; --index)
        if (valuesEqual(m_pendingPaths.at(index), path) ||
            !checked && pathStartsWith(m_pendingPaths.at(index).toList(), path))
            m_pendingPaths.removeAt(index);
    if (checked && !m_strict && lazy())
    {
        for (const auto &entry : treeOptions())
        {
            const auto child     = entry.toMap();
            const auto childPath = child.value("path").toList();
            if (!child.value("disabled").toBool() && child.value("branch").toBool() &&
                !child.value("loaded").toBool() && pathStartsWith(childPath, path))
            {
                m_pendingPaths.append(QVariant(path));
                if (m_loadingPaths.contains(childPath))
                    return true;
                m_loadingPaths.append(QVariant(childPath));
                return loadTreePath(childPath);
            }
        }
    }
    QVariantList affected;
    if (m_strict || !node.value("branch").toBool())
        affected.append(pathValue(path));
    else
        for (const auto &entry : treeOptions())
        {
            const auto child = entry.toMap();
            if (!child.value("disabled").toBool() && !child.value("branch").toBool() &&
                pathStartsWith(child.value("path").toList(), path))
                affected.append(pathValue(child.value("path").toList()));
        }
    auto values = selectedValues();
    for (int index = values.size() - 1; index >= 0; --index)
        for (const auto &key : affected)
            if (valuesEqual(values.at(index), key))
            {
                values.removeAt(index);
                break;
            }
    if (checked)
        for (const auto &key : affected)
            values.append(key);
    if (multipleLimit() > 0 && values.size() > multipleLimit())
        return false;
    setValue(values);
    emit changed(value());
    return true;
}
bool ECascader::selectValue(const QVariant &value)
{
    for (const auto &entry : treeOptions())
    {
        const auto path = entry.toMap().value("path").toList();
        if (valuesEqual(pathValue(path), value))
            return multiple() ? checkPath(path, checkedState(path) != 2) : commitPath(path);
    }
    return false;
}
bool ECascader::selectLevel(int level, int index, bool expandOnly)
{
    if (!isEnabled() || level < 0 || level >= m_levels.size() || index < 0 || index >= m_levels.at(level).size())
        return false;
    const auto node = m_levels.at(level).at(index).toMap();
    if (node.value("disabled").toBool())
        return false;
    const auto path = node.value("path").toList();
    m_path          = path;
    if (lazy() && node.value("branch").toBool() && !node.value("loaded").toBool())
    {
        if (m_loadingPaths.contains(path))
            return true;
        m_loadingPaths.append(QVariant(path));
        return loadTreePath(path);
    }
    if (!expandOnly && (!node.value("branch").toBool() || m_strict && !multiple()))
        commitPath(path);
    rebuildColumns();
    return true;
}
void ECascader::clearSelection()
{
    m_pendingPaths.clear();
    clearValue();
}
void ECascader::rebuildColumns()
{
    if (m_rebuildingColumns)
        return;
    m_rebuildingColumns = true;
    auto *layout        = static_cast<QHBoxLayout *>(m_columns->layout());
    while (auto *item = layout->takeAt(0))
    {
        item->widget()->hide();
        item->widget()->setObjectName(QString());
        item->widget()->deleteLater();
        delete item;
    }
    m_lists.clear();
    m_levels.clear();
    const auto all = treeOptions();
    if (!query().isEmpty())
        m_levels.append(filteredPaths());
    else
    {
        QVariantList parent;
        for (int level = 0; level <= m_path.size(); ++level)
        {
            QVariantList nodes;
            for (const auto &entry : all)
            {
                const auto node = entry.toMap();
                const auto path = node.value("path").toList();
                if (path.size() == level + 1 && pathStartsWith(path, parent))
                    nodes.append(node);
            }
            if (nodes.isEmpty() && level > 0)
                break;
            m_levels.append(nodes);
            if (level == m_path.size())
                break;
            parent.append(m_path.at(level));
        }
    }
    const auto tokens = EControlStyle::tokens();
    for (int level = 0; level < m_levels.size(); ++level)
    {
        auto *list = new QListWidget(m_columns);
        list->setObjectName(QString("cascaderColumn%1").arg(level));
        list->setFixedSize(query().isEmpty() ? 190 : 300, 230);
        list->setMouseTracking(true);
        list->setFrameShape(QFrame::NoFrame);
        list->setProperty("level", level);
        list->installEventFilter(this);
        list->viewport()->installEventFilter(this);
        list->setStyleSheet(
            QString(
                "QListWidget {background:transparent;color:%1;border:0;}QListWidget::item {min-height:30px;padding:0 "
                "8px;}QListWidget::item:selected {background:%2;color:%1;}QListWidget::item:disabled {color:%3;}")
                .arg(tokens.textRegular.name(), tokens.surfaceHover.name(), tokens.textDisabled.name()));
        list->setItemDelegate(m_nodeDelegate ? m_nodeDelegate : new EChoiceItemDelegate(list));
        for (const auto &entry : m_levels.at(level))
        {
            const auto node = entry.toMap();
            const auto path = node.value("path").toList();
            QString label   = query().isEmpty() ? node.value("label").toString()
                                                : node.value("labels").toStringList().join(m_separator);
            if (m_loadingPaths.contains(path))
                label += QStringLiteral(" …");
            else if (node.value("branch").toBool())
                label += QStringLiteral("  ›");
            auto *item = new QListWidgetItem(label, list);
            item->setData(Qt::UserRole, node.value("node"));
            item->setData(Qt::UserRole + 1, path);
            if (node.value("disabled").toBool())
                item->setFlags(Qt::NoItemFlags);
            if (multiple())
                item->setCheckState(Qt::CheckState(checkedState(path)));
            if (pathStartsWith(m_path, path))
                list->setCurrentItem(item);
        }
        connect(list,
                &QListWidget::itemClicked,
                this,
                [this, list, level](QListWidgetItem *item)
                {
                    if (!item || !item->flags().testFlag(Qt::ItemIsEnabled))
                        return;
                    const int index     = list->row(item);
                    const auto path     = item->data(Qt::UserRole + 1).toList();
                    const bool filtered = !query().isEmpty();
                    QTimer::singleShot(0,
                                       this,
                                       [this, level, index, path, filtered]
                                       {
                                           if (filtered)
                                           {
                                               if (multiple())
                                                   checkPath(path, checkedState(path) != 2);
                                               else
                                                   commitPath(path);
                                           }
                                           else
                                               selectLevel(level, index);
                                       });
                });
        connect(list,
                &QListWidget::itemEntered,
                this,
                [this, list, level](QListWidgetItem *item)
                {
                    if (m_expandTrigger != "hover" || !query().isEmpty() || !item)
                        return;
                    const auto path = item->data(Qt::UserRole + 1).toList();
                    if (!pathOption(path).value("branch").toBool() || pathStartsWith(m_path, path))
                        return;
                    const int index = list->row(item);
                    QTimer::singleShot(0, this, [this, level, index] { selectLevel(level, index, true); });
                });
        layout->addWidget(list);
        m_lists.append(list);
    }
    m_columns->setFixedWidth(qMax(190, int(m_lists.size()) * (query().isEmpty() ? 192 : 302)));
    m_columns->setFixedHeight(230);
    if (!m_lists.isEmpty())
        m_columns->setFocusProxy(m_lists.first());
    m_rebuildingColumns = false;
    refreshPopupGeometry();
}
void ECascader::showPopup()
{
    if (!isEnabled())
        return;
    setQuery(QString());
    m_path.clear();
    rebuildColumns();
    ESelect::showPopup();
}
void ECascader::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Down || event->key() == Qt::Key_Up || event->key() == Qt::Key_Return ||
        event->key() == Qt::Key_Space)
    {
        open();
        if (!m_lists.isEmpty())
        {
            m_lists.first()->setFocus();
            m_lists.first()->setCurrentRow(0);
        }
        event->accept();
        return;
    }
    ESelect::keyPressEvent(event);
}
bool ECascader::eventFilter(QObject *object, QEvent *event)
{
    auto *list = qobject_cast<QListWidget *>(object);
    if (!list)
        for (auto *candidate : m_lists)
            if (candidate->viewport() == object)
                list = candidate;
    if (list && event->type() == QEvent::MouseButtonRelease && multiple())
    {
        const auto *mouse = static_cast<QMouseEvent *>(event);
        if (mouse->button() == Qt::LeftButton && mouse->pos().x() < 30)
        {
            if (auto *item = list->itemAt(mouse->pos()))
            {
                const auto path = item->data(Qt::UserRole + 1).toList();
                QTimer::singleShot(0, this, [this, path] { checkPath(path, checkedState(path) != 2); });
                return true;
            }
        }
    }
    if (list && event->type() == QEvent::KeyPress)
    {
        const int level = m_lists.indexOf(list);
        const auto key  = static_cast<QKeyEvent *>(event)->key();
        if (level < 0)
            return ESelect::eventFilter(object, event);
        if (key == Qt::Key_Escape)
        {
            close();
            setFocus();
            return true;
        }
        if (key == Qt::Key_Left && level > 0)
        {
            m_lists.at(level - 1)->setFocus();
            return true;
        }
        if (key == Qt::Key_Right || key == Qt::Key_Return || key == Qt::Key_Enter || key == Qt::Key_Space)
        {
            if (auto *item = list->currentItem())
            {
                const auto path = item->data(Qt::UserRole + 1).toList();
                if (key == Qt::Key_Space && multiple())
                    checkPath(path, checkedState(path) != 2);
                else
                    selectLevel(level, list->row(item), key == Qt::Key_Right);
                if (key == Qt::Key_Right && level + 1 < m_lists.size())
                {
                    m_lists.at(level + 1)->setFocus();
                    m_lists.at(level + 1)->setCurrentRow(0);
                }
            }
            return true;
        }
    }
    return ESelect::eventFilter(object, event);
}
}
