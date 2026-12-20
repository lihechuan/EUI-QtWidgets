#include <QEvent>
#include <QPainter>
#include <QKeyEvent>
#include <algorithm>
#include <QMouseEvent>
#include <QApplication>
#include <QSignalBlocker>
#include <QStyledItemDelegate>

#include "../../EIcons.h"
#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class TransferDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

QSize TransferDelegate::sizeHint(const QStyleOptionViewItem &, const QModelIndex &) const
{
    return QSize(0, EControlStyle::height(int(ESize::Medium)));
}
void TransferDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    const auto tokens  = EControlStyle::tokens();
    const bool enabled = option.state & QStyle::State_Enabled && index.flags() & Qt::ItemIsEnabled;
    const bool checked = index.data(Qt::CheckStateRole).toInt() == Qt::Checked;
    const bool hover   = enabled && option.state & QStyle::State_MouseOver;
    const int size     = EControlStyle::indicatorSize(int(ESize::Medium));
    const int padding  = EControlStyle::padding(int(ESize::Medium));
    const auto box     = option.rect;
    const auto mark    = QStyle::visualRect(option.direction, box, QRect(box.x() + padding,
                                                                       box.y() + (box.height() - size) / 2,
                                                                       size,
                                                                       size));
    const int start    = padding + size + 18;
    const auto label   = QStyle::visualRect(option.direction, box, box.adjusted(start, 0, -padding, 0));
    const auto primary = EControlStyle::seed(1);
    const auto border  = !enabled ? tokens.borderDisabled : hover || checked ? primary : tokens.border;
    const auto fill    = !enabled ? tokens.borderDisabled : checked ? primary : tokens.surface;
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    EControlStyle::drawSurface(*painter, mark, 3, fill, border);
    if (checked)
        EControlStyle::drawIcon(*painter, mark, int(EIcons::IconType::CHECK), enabled ? Qt::white : tokens.textDisabled, size);
    painter->setPen(!enabled ? tokens.textDisabled : hover ? primary : tokens.textRegular);
    painter->setFont(EControlStyle::font(int(ESize::Medium), true));
    const auto text = painter->fontMetrics().elidedText(index.data().toString(), Qt::ElideRight, label.width());
    const auto side = option.direction == Qt::RightToLeft ? Qt::AlignRight : Qt::AlignLeft;
    EControlStyle::drawText(*painter, label, side | Qt::AlignVCenter, text);
    painter->restore();
}
}

ETransfer::ETransfer(QWidget *parent) : QWidget(parent)
{
    auto *row = new QHBoxLayout(this);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(12);
    for (int side = 0; side < 2; ++side)
    {
        auto *panel = new ERectangle(this);
        auto *box   = new QVBoxLayout(panel);
        panel->setRadius(4);
        panel->setBorderWidth(1);
        panel->setObjectName(QString("transferPanel%1").arg(side));
        box->setContentsMargins(1, 1, 1, 1);
        box->setSpacing(0);
        auto *header = new QWidget(panel);
        header->setObjectName("transferHeader");
        header->setFixedHeight(40);
        auto *head = new QHBoxLayout(header);
        head->setContentsMargins(8, 0, 14, 0);
        head->setSpacing(0);
        auto *all   = new ECheckBox(header);
        auto *title = new EText(header);
        title->setTruncated(true);
        title->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        title->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        auto *count     = new EText(header);
        QFont countFont = count->font();
        countFont.setPixelSize(12);
        count->setFont(countFont);
        count->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        all->setBorderVisible(false);
        all->setFixedWidth(28);
        head->addWidget(all);
        head->addSpacing(4);
        head->addWidget(title, 1, Qt::AlignVCenter);
        head->addSpacing(8);
        head->addWidget(count, 0, Qt::AlignVCenter);
        box->addWidget(header);
        auto *search    = new QWidget(panel);
        auto *searchBox = new QHBoxLayout(search);
        searchBox->setContentsMargins(12, 12, 12, 12);
        auto *filter = new EInput(search);
        filter->setObjectName("transferSearch");
        filter->setPrefixIcon(int(EIcons::IconType::MAGNIFIER));
        filter->setClearable(true);
        searchBox->addWidget(filter);
        box->addWidget(search);
        auto *list = new QListWidget(panel);
        list->setObjectName(side ? "transferTarget" : "transferSource");
        list->setFrameShape(QFrame::NoFrame);
        list->setItemDelegate(new TransferDelegate(list));
        list->setSelectionMode(QAbstractItemView::MultiSelection);
        list->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        auto *empty = new EText(list->viewport());
        empty->setAttribute(Qt::WA_TransparentForMouseEvents);
        box->addWidget(list, 1);
        list->installEventFilter(this);
        list->viewport()->installEventFilter(this);
        box->addSpacing(6);
        auto *order = new QHBoxLayout;
        order->setSpacing(6);
        order->addStretch();
        for (int delta : {-1, 1})
        {
            auto *button = new ETextButton(delta < 0 ? "↑" : "↓", panel);
            button->setObjectName("transferReorder");
            order->addWidget(button);
            connect(button, &EButton::clicked, this, [this, side, delta] { moveSelection(side, delta); });
        }
        order->addStretch();
        box->addLayout(order);
        m_panels.append(panel);
        m_counts.append(count);
        m_emptyLabels.append(empty);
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
            buttons->setSpacing(12);
            buttons->addStretch();
            for (int direction : {1, 0})
            {
                auto *button = new EButton(this);
                button->setFixedWidth(48);
                button->setIconSource(
                    int(direction ? EIcons::IconType::CHEVRON_RIGHT : EIcons::IconType::CHEVRON_LEFT));
                buttons->addWidget(button);
                m_buttons.append(button);
                connect(
                    button, &EButton::clicked, this, [this, direction] { move(checkedKeys(!direction), direction); });
            }
            buttons->addStretch();
            row->addLayout(buttons);
        }
    }
    connect(ETheme::instance(), &ETheme::changed, this, &ETransfer::refreshColors);
    refreshTexts();
    refreshColors();
    refreshPanels();
}
QSize ETransfer::sizeHint() const
{
    return QSize(520, 280);
}
bool ETransfer::hasHeightForWidth() const
{
    // A wrapping footer must not shrink the two scrollable lists to their zero minimum height.
    return false;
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
bool ETransfer::canCheck(const QVariant &key, bool right) const
{
    const auto node = itemFor(key);
    return !node.isEmpty() && !node.value(m_props.value("disabled", "disabled").toString()).toBool() &&
           containsKey(m_value, key) == right;
}
QVariantList ETransfer::data() const
{
    QVariantList rows;
    rows.reserve(m_rowIndexes.size());
    for (int index : m_rowIndexes)
        rows.append(m_sourceData.at(index));
    return rows;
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
    for (int index : m_rowIndexes)
    {
        const auto node = m_sourceData.at(index).toMap();
        if (sameKey(node.value(m_props.value("key", "key").toString()), key))
            return node;
    }
    return {};
}
QVariantList ETransfer::panelData(bool right) const
{
    QVariantList result;
    for (int index : m_rowIndexes)
    {
        const auto node = m_sourceData.at(index).toMap();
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
    m_checked = {QVariantList(), QVariantList()};
    m_props   = {{"key", "key"}, {"label", "label"}, {"disabled", "disabled"}};
    const QPointer<ETransfer> guard(this);
    setData(data);
    if (guard)
        setValue({});
}
void ETransfer::setSelectedKeys(const QStringList &keys)
{
    QVariantList values;
    for (const auto &key : keys)
        values.append(key);
    const QPointer<ETransfer> guard(this);
    setValue(values);
    if (guard)
        emit changed(selectedKeys());
}
void ETransfer::setValue(const QVariantList &value)
{
    QVariantList next;
    for (const auto &key : value)
        if (!containsKey(next, key))
            next.append(key);
    const bool changed = !std::equal(m_value.cbegin(),
                                     m_value.cend(),
                                     next.cbegin(),
                                     next.cend(),
                                     [this](const QVariant &a, const QVariant &b) { return sameKey(a, b); });
    m_value            = next;
    const QPointer<ETransfer> guard(this);
    refreshPanels();
    if (guard && changed)
        emit valueChanged(m_value);
}
void ETransfer::setData(const QVariantList &data)
{
    m_sourceData = data;
    updateRows();
}
void ETransfer::setProps(const QVariantMap &props)
{
    m_props = props;
    updateRows();
}
void ETransfer::updateRows()
{
    // A later role change can make an omitted or duplicate row usable again.
    m_rowIndexes.clear();
    const auto role = m_props.value("key", "key").toString();
    QVariantList keys;
    for (int index = 0; index < m_sourceData.size(); ++index)
    {
        const auto &raw = m_sourceData.at(index);
        if (raw.userType() != QMetaType::QVariantMap)
            continue;
        const auto key = raw.toMap().value(role);
        if (!key.isValid() || containsKey(keys, key))
            continue;
        keys.append(key);
        m_rowIndexes.append(index);
    }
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
    m_customTitles = true;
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
    if (!isEnabled() || !canCheck(key, right))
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
        if (canCheck(key, !toRight) && !containsKey(allowed, key))
            allowed.append(key);
    if (allowed.isEmpty())
        return true;
    auto next = m_value;
    if (toRight)
        next = m_targetOrder == "unshift" ? allowed + next : next + allowed;
    else
        for (int index = next.size() - 1; index >= 0; --index)
            if (containsKey(allowed, next.at(index)))
                next.removeAt(index);
    m_checked = {QVariantList(), QVariantList()};
    const QPointer<ETransfer> guard(this);
    setValue(next);
    if (guard)
        emit moved(next, toRight ? "right" : "left", allowed);
    if (guard)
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
    const QPointer<ETransfer> guard(this);
    items.move(from, to);
    if (right)
    {
        m_targetOrder = "push";
        QVariantList keys;
        for (const auto &item : items)
            keys.append(item.toMap().value("key"));
        auto next    = m_value;
        int position = 0;
        for (auto &key : next)
            if (containsKey(keys, key))
                key = keys.at(position++);
        setValue(next);
        if (guard)
            emit changed(selectedKeys());
    }
    else
    {
        int position    = 0;
        const auto role = m_props.value("key", "key").toString();
        for (int index : m_rowIndexes)
            if (!containsKey(m_value, m_sourceData.at(index).toMap().value(role)))
                m_sourceData[index] = items.at(position++).toMap().value("raw");
        refreshPanels();
    }
    if (guard)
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
    const QPointer<ETransfer> guard(this);
    for (int index = delta > 0 ? items.size() - 2 : 1; delta > 0 ? index >= 0 : index < items.size();
         index += delta > 0 ? -1 : 1)
        if (containsKey(keys, items.at(index).toMap().value("key")) &&
            !containsKey(keys, items.at(index + delta).toMap().value("key")) && reorder(right, index, index + delta))
        {
            if (!guard)
                return true;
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
        for (auto *button : m_panels[side]->findChildren<ETextButton *>("transferReorder"))
            button->setEnabled(checked > 0);
        m_all[side]->setTristate(true);
        m_all[side]->setEnabled(total > 0);
        m_all[side]->setCheckState(checked == 0       ? Qt::Unchecked
                                   : checked == total ? Qt::Checked
                                                      : Qt::PartiallyChecked);
        m_buttons[side == 0 ? 0 : 1]->setEnabled(isEnabled() && !m_checked.at(side).isEmpty());
    }
    m_refreshing = was;
}
void ETransfer::refreshTexts()
{
    for (int side = 0; side < 2; ++side)
    {
        const auto title = EConfigProvider::textFor(this, side ? "SelectedItems" : "AvailableItems");
        if (!m_customTitles)
            m_titles[side]->setText(title);
        m_buttons[!side]->setAccessibleName(title);
        m_filters[side]->setPlaceholderText(EConfigProvider::textFor(this, "Search2"));
        auto *empty = m_emptyLabels[side];
        empty->setText(EConfigProvider::textFor(this, "NoOptions"));
        EControlStyle::centerLabel(empty, empty->sizeHint());
    }
}
void ETransfer::refreshColors()
{
    const auto tokens = EControlStyle::tokens();
    for (int side = 0; side < 2; ++side)
    {
        auto *panel = m_panels[side];
        panel->setColor(isEnabled() ? tokens.surface : tokens.surfaceDisabled);
        panel->setBorderColor(isEnabled() ? tokens.border : tokens.borderDisabled);
        m_titles[side]->setColor(tokens.textPrimary);
        m_counts[side]->setColor(tokens.textSecondary);
        m_emptyLabels[side]->setColor(tokens.textSecondary);
        panel->setStyleSheet(
            QString("QWidget#transferHeader {background:%1;border-bottom:1px solid %2;} QListWidget "
                    "{background:transparent;color:%3;border:0;}QListWidget::item "
                    "{min-height:32px;}QListWidget::item:disabled {color:%4;}QListWidget::item:selected "
                    "{background:%1;color:%3;}")
                .arg(tokens.surfaceHover.name(),
                     tokens.border.name(),
                     tokens.textRegular.name(),
                     tokens.textDisabled.name()));
    }
}
void ETransfer::refreshPanels()
{
    if (m_lists.size() != 2)
        return;
    if (m_refreshing)
    {
        m_refreshPending = true;
        return;
    }
    m_refreshing = true;
    const QPointer<ETransfer> guard(this);
    m_refreshPending = false;
    populatePanels(true);
    if (!guard)
        return;
    if (m_refreshPending)
    {
        // A predicate can replace itself or update the model. Replay at most once.
        m_refreshPending = false;
        populatePanels(false);
        if (!guard)
            return;
    }
    m_refreshing = false;
    refreshChecks();
}
void ETransfer::populatePanels(bool restartOnChange)
{
    const QPointer<ETransfer> guard(this);
    const auto filter = m_filter;
    for (int side = 0; side < 2; ++side)
    {
        auto *list = m_lists.at(side);
        auto &keys = m_checked[side];
        for (int index = keys.size() - 1; index >= 0; --index)
            if (!canCheck(keys.at(index), side))
                keys.removeAt(index);
        list->clear();
        m_filters[side]->parentWidget()->setVisible(m_filterable);
        for (auto *button : m_panels[side]->findChildren<EButton *>("transferReorder"))
            button->setVisible(m_reorderable);
        const auto entries = panelData(side);
        const auto query   = m_filters[side]->text();
        m_counts[side]->setText(QString::number(entries.size()));
        bool hasMatches = false;
        for (const auto &entry : entries)
        {
            const auto node = entry.toMap();
            auto *item      = new QListWidgetItem(node.value("label").toString(), list);
            item->setData(Qt::UserRole, node.value("key"));
            item->setData(Qt::UserRole + 1, node.value("raw"));
            item->setFlags(node.value("disabled").toBool()
                               ? Qt::NoItemFlags
                               : Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable);
            bool matches;
            try
            {
                matches = filter ? filter(query, node.value("raw").toMap())
                                 : node.value("label").toString().contains(query, Qt::CaseInsensitive);
            }
            catch (...)
            {
                matches = false;
            }
            if (!guard || (restartOnChange && m_refreshPending))
                return;
            item->setHidden(!matches);
            hasMatches |= matches;
        }
        m_emptyLabels[side]->setVisible(!hasMatches);
    }
}
bool ETransfer::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (m_lists.size() != 2)
        return result;
    if (event->type() == QEvent::LocaleChange || event->type() == QEvent::LanguageChange)
        refreshTexts();
    if (event->type() == QEvent::EnabledChange)
    {
        refreshColors();
        refreshChecks();
    }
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
    if (object == list->viewport() && event->type() == QEvent::Resize)
        EControlStyle::centerLabel(m_emptyLabels[side], m_emptyLabels[side]->sizeHint());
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
