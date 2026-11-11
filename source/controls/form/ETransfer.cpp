#include <QEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QApplication>
#include <QSignalBlocker>

#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "EChoiceItemDelegate.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
ETransfer::ETransfer(QWidget *parent) : QWidget(parent)
{
    auto *row = new QHBoxLayout(this);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(12);
    for (int side = 0; side < 2; ++side)
    {
        auto *panel = new QWidget(this);
        auto *box   = new QVBoxLayout(panel);
        box->setContentsMargins(8, 8, 8, 8);
        auto *head  = new QHBoxLayout;
        auto *all   = new ECheckBox(panel);
        auto *title = new QLabel(side ? EConfigProvider::textFor(this, "SelectedItems")
                                      : EConfigProvider::textFor(this, "AvailableItems"),
                                 panel);
        all->setBorderVisible(false);
        all->setFixedWidth(32);
        head->addWidget(all);
        head->addWidget(title, 1);
        box->addLayout(head);
        auto *filter = new EInput(panel);
        filter->setPlaceholderText(EConfigProvider::textFor(this, "Search"));
        filter->setClearable(true);
        box->addWidget(filter);
        auto *list = new QListWidget(panel);
        list->setObjectName(side ? "transferTarget" : "transferSource");
        list->setFrameShape(QFrame::NoFrame);
        list->setItemDelegate(new EChoiceItemDelegate(list));
        list->setSelectionMode(QAbstractItemView::ExtendedSelection);
        list->setMinimumSize(160, 160);
        box->addWidget(list, 1);
        list->installEventFilter(this);
        list->viewport()->installEventFilter(this);
        auto *order = new QHBoxLayout;
        for (int delta : {-1, 1})
        {
            auto *button = new EButton(delta < 0 ? "↑" : "↓", panel);
            button->setObjectName("transferReorder");
            order->addWidget(button);
            connect(button, &EButton::clicked, this, [this, side, delta] { moveSelection(side, delta); });
        }
        box->addLayout(order);
        m_panels.append(panel);
        m_titles.append(title);
        m_filters.append(filter);
        m_lists.append(list);
        m_all.append(all);
        m_footers.append(nullptr);
        m_checked.append(QVariantList());
        connect(filter, &EInput::textChanged, this, &ETransfer::refreshPanels);
        connect(all,
                &ECheckBox::clicked,
                this,
                [this, side](bool checked)
                {
                    for (int index = 0; index < m_lists.at(side)->count(); ++index)
                    {
                        auto *item = m_lists.at(side)->item(index);
                        if (!item->isHidden() && item->flags().testFlag(Qt::ItemIsEnabled))
                            checkKey(item->data(Qt::UserRole), checked, side);
                    }
                });
        connect(list,
                &QListWidget::itemChanged,
                this,
                [this, side](QListWidgetItem *item)
                {
                    if (!m_refreshing)
                        checkKey(item->data(Qt::UserRole), item->checkState() == Qt::Checked, side);
                });
        connect(list,
                &QListWidget::itemSelectionChanged,
                this,
                [this, side]
                {
                    if (m_refreshing)
                        return;
                    m_checked[side].clear();
                    for (auto *item : m_lists.at(side)->selectedItems())
                        if (item->flags().testFlag(Qt::ItemIsEnabled))
                            m_checked[side].append(item->data(Qt::UserRole));
                    refreshChecks();
                });
        row->addWidget(panel, 1);
        if (side == 0)
        {
            auto *buttons = new QVBoxLayout;
            buttons->addStretch();
            for (int direction : {1, 0})
            {
                auto *button = new EButton(direction ? "→" : "←", this);
                buttons->addWidget(button);
                m_buttons.append(button);
                connect(
                    button, &EButton::clicked, this, [this, direction] { move(checkedKeys(!direction), direction); });
            }
            buttons->addStretch();
            row->addLayout(buttons);
        }
    }
    connect(ETheme::instance(), &ETheme::changed, this, &ETransfer::refreshPanels);
    refreshPanels();
}
bool ETransfer::sameKey(const QVariant &left, const QVariant &right) const
{
    const auto numeric = [](const QVariant &value)
    {
        const int type = value.userType();
        return type == QMetaType::Int || type == QMetaType::UInt || type == QMetaType::LongLong ||
               type == QMetaType::ULongLong || type == QMetaType::Double || type == QMetaType::Float;
    };
    return (left.userType() == right.userType() || numeric(left) && numeric(right)) && left == right;
}
bool ETransfer::containsKey(const QVariantList &keys, const QVariant &key) const
{
    for (const auto &candidate : keys)
        if (sameKey(candidate, key))
            return true;
    return false;
}
QVariantList ETransfer::data() const
{
    return m_data;
}
QVariantList ETransfer::value() const
{
    return m_value;
}
QStringList ETransfer::selectedKeys() const
{
    QStringList keys;
    for (const auto &key : m_value)
        keys.append(key.toString());
    return keys;
}
QVariantList ETransfer::checkedKeys(bool right) const
{
    return m_checked.at(right);
}
QVariantMap ETransfer::itemFor(const QVariant &key) const
{
    for (const auto &raw : m_data)
    {
        const auto node = raw.toMap();
        if (sameKey(node.value(m_props.value("key", "key").toString()), key))
            return node;
    }
    return {};
}
QVariantList ETransfer::panelData(bool right) const
{
    QVariantList result;
    for (const auto &raw : m_data)
    {
        const auto node = raw.toMap();
        const auto key  = node.value(m_props.value("key", "key").toString());
        if (containsKey(m_value, key) == right)
            result.append(
                QVariantMap{{"key", key},
                            {"label", node.value(m_props.value("label", "label").toString())},
                            {"disabled", node.value(m_props.value("disabled", "disabled").toString()).toBool()},
                            {"raw", node}});
    }
    if (right && m_targetOrder != "original")
    {
        QVariantList ordered;
        for (const auto &key : m_value)
            for (const auto &entry : result)
                if (sameKey(entry.toMap().value("key"), key))
                {
                    ordered.append(entry);
                    break;
                }
        return ordered;
    }
    return result;
}
void ETransfer::setItems(const QStringList &items)
{
    QVariantList data;
    QStringList keys;
    for (const auto &item : items)
        if (!keys.contains(item))
        {
            keys.append(item);
            data.append(QVariantMap{{"key", item}, {"label", item}});
        }
    setProps({{"key", "key"}, {"label", "label"}, {"disabled", "disabled"}});
    setData(data);
    setValue({});
}
void ETransfer::setSelectedKeys(const QStringList &keys)
{
    QVariantList values;
    for (const auto &key : keys)
        values.append(key);
    setValue(values);
    emit changed(selectedKeys());
}
void ETransfer::setValue(const QVariantList &value)
{
    QVariantList next;
    for (const auto &key : value)
        if (!containsKey(next, key))
            next.append(key);
    const bool changed = m_value != next;
    m_value            = next;
    refreshPanels();
    if (changed)
        emit valueChanged(m_value);
}
void ETransfer::setData(const QVariantList &data)
{
    m_data.clear();
    QVariantList keys;
    for (const auto &raw : data)
        if (raw.userType() == QMetaType::QVariantMap)
        {
            const auto key = raw.toMap().value(m_props.value("key", "key").toString());
            if (key.isValid() && !containsKey(keys, key))
            {
                keys.append(key);
                m_data.append(raw);
            }
        }
    m_checked = {QVariantList(), QVariantList()};
    refreshPanels();
}
void ETransfer::setProps(const QVariantMap &props)
{
    m_props = props;
    refreshPanels();
}
void ETransfer::setDraggable(bool enabled)
{
    m_draggable = enabled;
}
void ETransfer::setFilterable(bool enabled)
{
    m_filterable = enabled;
    refreshPanels();
}
void ETransfer::setReorderable(bool enabled)
{
    m_reorderable = enabled;
    refreshPanels();
}
void ETransfer::setTargetOrder(const QString &order)
{
    if (order == "original" || order == "push" || order == "unshift")
    {
        m_targetOrder = order;
        refreshPanels();
    }
}
void ETransfer::setTitles(const QString &left, const QString &right)
{
    m_titles[0]->setText(left);
    m_titles[1]->setText(right);
}
void ETransfer::setFilterText(bool right, const QString &text)
{
    m_filters[right]->setText(text);
}
void ETransfer::setOptionDelegate(QAbstractItemDelegate *delegate)
{
    if (delegate)
        for (auto *list : m_lists)
            list->setItemDelegate(delegate);
}
void ETransfer::setFilterMethod(std::function<bool(const QString &, const QVariantMap &)> filter)
{
    m_filter = std::move(filter);
    refreshPanels();
}
void ETransfer::setFooterWidget(bool right, QWidget *widget)
{
    if (m_footers[right] == widget)
        return;
    if (m_footers[right])
    {
        m_footers[right]->hide();
        m_footers[right]->setParent(nullptr);
    }
    m_footers[right] = widget;
    if (widget)
    {
        m_panels[right]->layout()->addWidget(widget);
        widget->show();
    }
}
void ETransfer::checkKey(const QVariant &key, bool checked, bool right)
{
    const auto node = itemFor(key);
    if (!isEnabled() || node.isEmpty() || node.value(m_props.value("disabled", "disabled").toString()).toBool() ||
        containsKey(m_value, key) != right)
        return;
    auto &keys = m_checked[right];
    for (int index = keys.size() - 1; index >= 0; --index)
        if (sameKey(keys.at(index), key))
            keys.removeAt(index);
    if (checked)
        keys.append(key);
    refreshChecks();
}
bool ETransfer::move(const QVariantList &keys, bool toRight)
{
    if (!isEnabled())
        return false;
    QVariantList allowed;
    for (const auto &key : keys)
    {
        const auto node = itemFor(key);
        if (!node.isEmpty() && !node.value(m_props.value("disabled", "disabled").toString()).toBool() &&
            !containsKey(allowed, key))
            allowed.append(key);
    }
    auto next = m_value;
    QVariantList fresh;
    if (toRight)
    {
        for (const auto &key : allowed)
            if (!containsKey(next, key))
                fresh.append(key);
        next = m_targetOrder == "unshift" ? fresh + next : next + fresh;
    }
    else
        for (int index = next.size() - 1; index >= 0; --index)
            if (containsKey(allowed, next.at(index)))
                next.removeAt(index);
    m_checked = {QVariantList(), QVariantList()};
    setValue(next);
    emit moved(m_value, toRight ? "right" : "left", allowed);
    emit changed(selectedKeys());
    return true;
}
bool ETransfer::reorder(bool right, int from, int to)
{
    auto items = panelData(right);
    if (!isEnabled() || !m_reorderable || from < 0 || to < 0 || from >= items.size() || to >= items.size() ||
        from == to || items.at(from).toMap().value("disabled").toBool() ||
        items.at(to).toMap().value("disabled").toBool())
        return false;
    items.move(from, to);
    if (right)
    {
        m_targetOrder = "push";
        QVariantList keys;
        for (const auto &item : items)
            keys.append(item.toMap().value("key"));
        setValue(keys);
        emit changed(selectedKeys());
    }
    else
    {
        QList<int> positions;
        for (int index = 0; index < m_data.size(); ++index)
            if (!containsKey(m_value, m_data.at(index).toMap().value(m_props.value("key", "key").toString())))
                positions.append(index);
        for (int index = 0; index < positions.size(); ++index)
            m_data[positions.at(index)] = items.at(index).toMap().value("raw");
        refreshPanels();
    }
    emit reordered(right);
    return true;
}
bool ETransfer::moveSelection(bool right, int delta)
{
    if (delta != -1 && delta != 1)
        return false;
    auto items      = panelData(right);
    const auto keys = checkedKeys(right);
    bool moved      = false;
    for (int index = delta > 0 ? items.size() - 2 : 1; delta > 0 ? index >= 0 : index < items.size();
         index += delta > 0 ? -1 : 1)
        if (containsKey(keys, items.at(index).toMap().value("key")) &&
            !containsKey(keys, items.at(index + delta).toMap().value("key")) && reorder(right, index, index + delta))
        {
            items.move(index, index + delta);
            moved = true;
        }
    return moved;
}
void ETransfer::refreshChecks()
{
    const bool was = m_refreshing;
    m_refreshing   = true;
    for (int side = 0; side < 2; ++side)
    {
        int total = 0, checked = 0;
        for (int index = 0; index < m_lists.at(side)->count(); ++index)
        {
            auto *item          = m_lists.at(side)->item(index);
            const bool selected = containsKey(m_checked.at(side), item->data(Qt::UserRole));
            item->setCheckState(selected ? Qt::Checked : Qt::Unchecked);
            item->setSelected(selected);
            if (!item->isHidden() && item->flags().testFlag(Qt::ItemIsEnabled))
            {
                ++total;
                if (selected)
                    ++checked;
            }
        }
        m_all[side]->setTristate(true);
        m_all[side]->setCheckState(checked == 0       ? Qt::Unchecked
                                   : checked == total ? Qt::Checked
                                                      : Qt::PartiallyChecked);
        m_buttons[side == 0 ? 0 : 1]->setEnabled(isEnabled() && !m_checked.at(side).isEmpty());
    }
    m_refreshing = was;
}
void ETransfer::refreshPanels()
{
    if (m_refreshing || m_lists.size() != 2)
        return;
    m_refreshing      = true;
    const auto tokens = EControlStyle::tokens();
    for (int side = 0; side < 2; ++side)
    {
        auto *list = m_lists.at(side);
        list->clear();
        m_filters[side]->setVisible(m_filterable);
        m_panels[side]->setStyleSheet(
            QString("QWidget#transferPanel%1 {background:%2;border:1px solid %3;border-radius:4px;}QListWidget "
                    "{background:transparent;color:%4;border:0;}QListWidget::item "
                    "{min-height:30px;}QListWidget::item:disabled {color:%5;}QListWidget::item:selected "
                    "{background:%6;color:%4;}")
                .arg(side)
                .arg(tokens.surface.name(),
                     tokens.border.name(),
                     tokens.textRegular.name(),
                     tokens.textDisabled.name(),
                     tokens.surfaceHover.name()));
        m_panels[side]->setObjectName(QString("transferPanel%1").arg(side));
        for (auto *button : m_panels[side]->findChildren<EButton *>("transferReorder"))
            button->setVisible(m_reorderable);
        for (const auto &entry : panelData(side))
        {
            const auto node = entry.toMap();
            auto *item      = new QListWidgetItem(node.value("label").toString(), list);
            item->setData(Qt::UserRole, node.value("key"));
            item->setData(Qt::UserRole + 1, node.value("raw"));
            item->setFlags(node.value("disabled").toBool()
                               ? Qt::NoItemFlags
                               : Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable);
            bool matches = m_filters[side]->text().isEmpty();
            try
            {
                if (!matches)
                    matches = m_filter ? m_filter(m_filters[side]->text(), node.value("raw").toMap())
                                       : node.value("label").toString().contains(m_filters[side]->text(),
                                                                                 Qt::CaseInsensitive);
            }
            catch (...)
            {
                matches = false;
            }
            item->setHidden(!matches);
        }
    }
    m_refreshing = false;
    refreshChecks();
}
bool ETransfer::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (event->type() == QEvent::EnabledChange)
        refreshChecks();
    return result;
}
bool ETransfer::eventFilter(QObject *object, QEvent *event)
{
    int side = -1;
    for (int index = 0; index < m_lists.size(); ++index)
        if (m_lists[index] == object || m_lists[index]->viewport() == object)
            side = index;
    if (side < 0)
        return QWidget::eventFilter(object, event);
    auto *list = m_lists[side];
    if (event->type() == QEvent::MouseButtonPress)
        m_dragStart = static_cast<QMouseEvent *>(event)->pos();
    if (event->type() == QEvent::MouseButtonRelease && (m_draggable || m_reorderable))
    {
        auto *mouse = static_cast<QMouseEvent *>(event);
        if ((mouse->pos() - m_dragStart).manhattanLength() >= QApplication::startDragDistance())
        {
            auto *source = list->itemAt(m_dragStart);
            if (!source || !source->flags().testFlag(Qt::ItemIsEnabled))
                return false;
            const auto key    = source->data(Qt::UserRole);
            const auto global = list->viewport()->mapToGlobal(mouse->pos());
            auto *target      = m_lists[!side];
            if (m_draggable && target->viewport()->rect().contains(target->viewport()->mapFromGlobal(global)))
            {
                move({key}, !side);
                return true;
            }
            if (m_reorderable)
                if (auto *destination = list->itemAt(mouse->pos()))
                {
                    const auto items = panelData(side);
                    int from = -1, to = -1;
                    for (int index = 0; index < items.size(); ++index)
                    {
                        if (sameKey(items[index].toMap().value("key"), key))
                            from = index;
                        if (sameKey(items[index].toMap().value("key"), destination->data(Qt::UserRole)))
                            to = index;
                    }
                    return reorder(side, from, to);
                }
        }
    }
    if (event->type() == QEvent::KeyPress && static_cast<QKeyEvent *>(event)->modifiers().testFlag(Qt::ControlModifier))
    {
        const auto key = static_cast<QKeyEvent *>(event)->key();
        if (key == Qt::Key_Right && side == 0)
            return move(checkedKeys(false), true);
        if (key == Qt::Key_Left && side == 1)
            return move(checkedKeys(true), false);
    }
    return QWidget::eventFilter(object, event);
}
}
