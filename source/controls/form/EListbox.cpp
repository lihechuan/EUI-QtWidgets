#include <QEvent>
#include <QPainter>
#include <QKeyEvent>
#include <QDropEvent>
#include <QJsonValue>
#include <QMouseEvent>
#include <QApplication>
#include <QSignalBlocker>
#include <QStyledItemDelegate>
#include <QStyleOptionViewItem>

#include "../../EIcons.h"
#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
class EListboxOptionDelegate : public QStyledItemDelegate
{
public:
    explicit EListboxOptionDelegate(EListbox *list) : QStyledItemDelegate(list), m_list(list), m_text(new EText(list))
    {
        m_text->hide();
        m_text->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_text->setTruncated(true);
    }
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override
    {
        const auto tokens   = EControlStyle::tokens();
        const auto accent   = EControlStyle::seed(1);
        const bool enabled  = m_list->isEnabled() && index.flags().testFlag(Qt::ItemIsEnabled);
        const bool selected = m_list->item(index.row())->isSelected();
        const bool hovered  = enabled && option.state.testFlag(QStyle::State_MouseOver);
        const bool focused  = m_list->hasFocus() && m_list->currentRow() == index.row();
        const auto rect     = QRectF(option.rect.x(), option.rect.y(), option.rect.width(), 40);
        auto selectedColor  = accent;
        selectedColor.setAlphaF(ETheme::instance()->dark() ? .2 : .1);
        painter->save();
        EControlStyle::drawSurface(*painter,
                                   rect,
                                   4,
                                   selected  ? selectedColor
                                   : hovered ? tokens.surfaceHover
                                             : QColor(Qt::transparent),
                                   focused ? accent : QColor(Qt::transparent),
                                   focused ? 1 : 0);
        if (index.row() < m_list->m_customRows.size() && m_list->m_customRows[index.row()])
        {
            QPointer<EListbox> guard(m_list);
            const auto custom = m_list->m_customRows[index.row()];
            custom->resize(option.rect.width(), 40);
            if (guard && custom)
            {
                const auto frame = custom->grab();
                if (guard)
                    painter->drawPixmap(option.rect.topLeft(), frame);
            }
            painter->restore();
            return;
        }
        int left = 12;
        if (m_list->multiple())
        {
            const QRectF indicator(rect.x() + 12, rect.y() + 12, 16, 16);
            const auto border = !enabled ? tokens.borderDisabled : selected ? accent : tokens.border;
            EControlStyle::drawSurface(*painter,
                                       indicator,
                                       3,
                                       selected  ? border
                                       : enabled ? tokens.surface
                                                 : tokens.borderDisabled,
                                       border);
            if (selected)
                EControlStyle::drawIcon(*painter,
                                        indicator,
                                        int(EIcons::IconType::CHECK),
                                        enabled ? QColor(Qt::white) : tokens.textDisabled,
                                        16);
            left += 28;
        }
        const int textWidth = qMax(0, option.rect.width() - 12 - left - (m_list->m_reorderable ? 24 : 0));
        auto font           = m_list->font();
        font.setPixelSize(14);
        font.setBold(false);
        m_text->setFont(font);
        m_text->setText(index.data().toString());
        m_text->setColor(!enabled ? tokens.textDisabled : selected ? accent : tokens.textRegular);
        const auto textSize = m_text->layoutText(nullptr, textWidth);
        painter->save();
        painter->setFont(font);
        painter->setPen(m_text->color());
        painter->translate(option.rect.x() + left, option.rect.y() + (40 - textSize.height()) / 2);
        m_text->layoutText(painter, textWidth);
        painter->restore();
        if (m_list->m_reorderable)
            EControlStyle::drawIcon(*painter,
                                    QRectF(option.rect.x() + left + textWidth + (textWidth ? 10 : 0), rect.y(), 16, 40),
                                    int(EIcons::IconType::GRIP),
                                    tokens.textSecondary,
                                    16);
        painter->restore();
    }

private:
    EListbox *m_list;
    EText *m_text;
};
EListbox::EListbox(QWidget *parent) : QListWidget(parent), m_empty(new EText(viewport())), m_search(new EInput(this))
{
    setFrameShape(QFrame::NoFrame);
    setMinimumSize(0, 0);
    setMouseTracking(true);
    viewport()->setAutoFillBackground(false);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    EControlStyle::installScrollHandles(this);
    setItemDelegate(new EListboxOptionDelegate(this));
    setViewportMargins(8, 8, 8, 8);
    m_empty->setAlignment(Qt::AlignCenter);
    m_empty->setText(EConfigProvider::textFor(this, "NoOptions"));
    setObjectName("euiListbox");
    m_search->hide();
    m_search->setClearable(true);
    m_search->setPrefixIcon(int(EIcons::IconType::MAGNIFIER));
    m_search->setPlaceholderText(EConfigProvider::textFor(this, "Search2"));
    connect(m_search, &EInput::textChanged, this, &EListbox::refreshItems);
    connect(this, &QListWidget::itemSelectionChanged, this, &EListbox::selectionEdited);
    connect(this,
            &QListWidget::itemChanged,
            this,
            [this](QListWidgetItem *item)
            {
                if (m_syncing || !m_multiple || !item->flags().testFlag(Qt::ItemIsEnabled))
                    return;
                item->setSelected(item->checkState() == Qt::Checked);
            });
    connect(ETheme::instance(), &ETheme::changed, this, &EListbox::refreshItems);
    refreshItems();
}
QSize EListbox::sizeHint() const
{
    return QSize(260, 240);
}
bool EListbox::multiple() const
{
    return m_multiple;
}
QVariant EListbox::value() const
{
    return m_value;
}
QString EListbox::filterText() const
{
    return m_search->text();
}
QVariantList EListbox::modelData() const
{
    return m_model;
}
QVariantList EListbox::selectedValues() const
{
    return m_values;
}
QStringList EListbox::values() const
{
    QStringList values;
    for (auto *item : selectedItems())
        values.append(item->text());
    return values;
}
bool EListbox::isTruthy(const QVariant &value)
{
    const auto json = QJsonValue::fromVariant(value);
    return json.isString()   ? !json.toString().isEmpty()
           : json.isBool()   ? json.toBool()
           : json.isDouble() ? json.toDouble() != 0
                             : json.isArray() || json.isObject();
}
bool EListbox::sameValue(const QVariant &left, const QVariant &right) const
{
    const auto numeric = [](const QVariant &value)
    {
        const int type = value.userType();
        return type == QMetaType::Int || type == QMetaType::UInt || type == QMetaType::LongLong ||
               type == QMetaType::ULongLong || type == QMetaType::Double || type == QMetaType::Float;
    };
    return (left.userType() == right.userType() || numeric(left) && numeric(right)) && left == right;
}
void EListbox::setMultiple(bool multiple)
{
    m_multiple = multiple;
    const QSignalBlocker blocker(this);
    setSelectionMode(multiple ? QAbstractItemView::MultiSelection : QAbstractItemView::SingleSelection);
    refreshSelection();
}
void EListbox::setFilterable(bool enabled)
{
    m_filterable = enabled;
    m_search->setVisible(enabled);
    setViewportMargins(8, enabled ? 48 : 8, 8, 8);
    m_search->setGeometry(8, 8, width() - 16, 32);
    refreshItems();
}
void EListbox::setReorderable(bool enabled)
{
    m_reorderable = enabled;
    setDragDropMode(enabled ? QAbstractItemView::InternalMove : QAbstractItemView::NoDragDrop);
    setDefaultDropAction(Qt::MoveAction);
    refreshItems();
}
void EListbox::setValue(const QVariant &value)
{
    const bool changed = !sameValue(m_value, value);
    QPointer<EListbox> guard(this);
    m_value = value;
    refreshSelection();
    if (guard && changed)
        emit valueChanged(value);
}
void EListbox::setSelectedValues(const QVariantList &values)
{
    const bool changed = m_values != values;
    QPointer<EListbox> guard(this);
    m_values = values;
    refreshSelection();
    if (guard && changed)
        emit selectedValuesChanged(m_values);
}
void EListbox::setLabelKey(const QString &role)
{
    m_labelKey = role;
    refreshItems();
}
void EListbox::setValueKey(const QString &role)
{
    m_valueKey = role;
    refreshItems();
}
void EListbox::setFilterText(const QString &text)
{
    m_search->setText(text);
}
void EListbox::setItemFactory(std::function<QWidget *(const QVariant &, bool, QWidget *)> factory)
{
    m_factory = std::move(factory);
    refreshItems();
}
void EListbox::setModelData(const QVariantList &model)
{
    QPointer<EListbox> guard(this);
    ++m_generation;
    const bool initialized = m_usingModel;
    m_model                = model;
    m_usingModel           = true;
    refreshItems();
    if (guard && initialized && count() > 0)
    {
        const QSignalBlocker blocker(this);
        setCurrentRow(0, QItemSelectionModel::NoUpdate);
    }
}
void EListbox::refreshItems()
{
    if (m_refreshing)
    {
        m_refreshAgain = true;
        return;
    }
    m_refreshing          = true;
    const auto generation = ++m_generation;
    QPointer<EListbox> guard(this);
    const auto oldRows = m_customRows;
    m_customRows.clear();
    for (const auto &row : oldRows)
    {
        if (row)
            row->setParent(nullptr);
        if (!guard)
        {
            delete row.data();
            return;
        }
        delete row.data();
        if (!guard)
            return;
    }
    m_syncing         = true;
    const auto tokens = EControlStyle::tokens();
    setStyleSheet("QListWidget#euiListbox{border:0;padding:0;background:transparent;}");
    m_empty->setColor(tokens.textSecondary);
    if (m_usingModel)
    {
        clear();
        for (int index = 0; index < m_model.size(); ++index)
        {
            const auto raw    = m_model.at(index);
            const auto object = raw.toMap();
            const bool map    = raw.userType() == QMetaType::QVariantMap;
            const auto label  = map ? object.value(m_labelKey, QString()) : raw;
            auto *item        = new QListWidgetItem(
                !label.isValid() || label.isNull() ? QStringLiteral("null") : label.toString(), this);
            item->setData(Qt::UserRole, raw);
            item->setData(Qt::UserRole + 1, map ? object.value(m_valueKey, raw) : raw);
            item->setData(Qt::UserRole + 2, index);
            if (isTruthy(object.value("disabled")))
                item->setFlags(Qt::NoItemFlags);
            else if (m_reorderable)
                item->setFlags(item->flags() | Qt::ItemIsDragEnabled | Qt::ItemIsDropEnabled);
        }
    }
    QList<QListWidgetItem *> visible;
    for (int index = 0; index < count(); ++index)
    {
        auto *row = item(index);
        row->setHidden(row->text().isEmpty() || !row->text().contains(filterText(), Qt::CaseInsensitive));
        row->setSizeHint(QSize(1, 44));
        if (!row->isHidden())
            visible.append(row);
    }
    if (!visible.isEmpty())
        visible.last()->setSizeHint(QSize(1, 40));
    m_empty->setVisible(visible.isEmpty());
    m_empty->setGeometry(viewport()->rect());
    const int textHeight = m_empty->sizeHint().height();
    m_empty->setProperty("euiTextOffsetY",
                         qRound(viewport()->height() / 2.) - qRound(textHeight / 2.) -
                             (viewport()->height() - textHeight) / 2.);
    m_syncing = false;
    refreshSelection();
    if (!guard)
        return;
    const auto factory = m_factory;
    const auto rows    = m_model;
    if (factory)
    {
        for (int i = 0; i < rows.size(); ++i)
        {
            QPointer<QWidget> content;
            try
            {
                content = factory(rows[i], item(i)->isSelected(), viewport());
            }
            catch (...)
            {
            }
            if (!guard)
            {
                if (content && !content->parentWidget())
                    delete content.data();
                return;
            }
            if (m_refreshAgain || generation != m_generation)
            {
                if (content && content != this && !content->isAncestorOf(this))
                    delete content.data();
                break;
            }
            if (content && content != this && content != viewport() && content != m_search && content != m_empty &&
                !content->isAncestorOf(this) && !m_customRows.contains(content))
            {
                content->setParent(viewport());
                if (!guard)
                    return;
                if (content)
                {
                    content->hide();
                    content->setProperty("optionData", rows[i]);
                    content->setProperty("selected", item(i)->isSelected());
                }
            }
            else
                content = nullptr;
            if (!guard)
                return;
            m_customRows.append(content);
        }
    }
    m_refreshing = false;
    if (m_refreshAgain)
    {
        m_refreshAgain = false;
        refreshItems();
    }
}
void EListbox::refreshSelection()
{
    QPointer<EListbox> guard(this);
    const auto generation = m_generation;
    const bool was        = m_syncing;
    m_syncing             = true;
    for (int index = 0; index < count(); ++index)
    {
        auto *row      = item(index);
        const auto key = m_usingModel ? row->data(Qt::UserRole + 1) : QVariant(row->text());
        bool selected  = !m_multiple && sameValue(m_value, key);
        if (m_multiple)
            for (const auto &value : m_values)
                selected = selected || sameValue(value, key);
        row->setSelected(selected);
        if (m_multiple)
            row->setCheckState(selected ? Qt::Checked : Qt::Unchecked);
        else
            row->setData(Qt::CheckStateRole, QVariant());
        if (index < m_customRows.size() && m_customRows[index])
        {
            m_customRows[index]->setProperty("selected", selected);
            if (!guard || generation != m_generation)
                return;
            if (m_customRows[index])
                m_customRows[index]->update();
        }
    }
    m_syncing = was;
}
void EListbox::selectionEdited()
{
    if (m_syncing)
        return;
    if (m_multiple)
    {
        auto values = m_values;
        for (int index = 0; index < count(); ++index)
        {
            auto *row = item(index);
            if (row->isHidden() || !row->flags().testFlag(Qt::ItemIsEnabled))
                continue;
            const auto key = m_usingModel ? row->data(Qt::UserRole + 1) : QVariant(row->text());
            for (int pos = values.size() - 1; pos >= 0; --pos)
                if (sameValue(values.at(pos), key))
                    values.removeAt(pos);
            if (row->isSelected())
                values.append(key);
        }
        setSelectedValues(values);
        emit changed(m_values);
    }
    else if (!selectedItems().isEmpty())
    {
        const auto *row = selectedItems().first();
        setValue(m_usingModel ? row->data(Qt::UserRole + 1) : QVariant(row->text()));
        emit changed(m_value);
    }
}
bool EListbox::select(int index)
{
    QList<QListWidgetItem *> visible;
    for (int row = 0; row < count(); ++row)
        if (!item(row)->isHidden())
            visible.append(item(row));
    if (!isEnabled() || index < 0 || index >= visible.size() || !visible.at(index)->flags().testFlag(Qt::ItemIsEnabled))
        return false;
    auto *row = visible.at(index);
    QPointer<EListbox> guard(this);
    const auto generation = m_generation;
    const auto raw        = m_usingModel ? row->data(Qt::UserRole) : QVariant(row->text());
    const int originalIndex =
        row->data(Qt::UserRole + 2).isValid() ? row->data(Qt::UserRole + 2).toInt() : this->row(row);
    const auto key = m_usingModel ? row->data(Qt::UserRole + 1) : QVariant(row->text());
    if (m_multiple)
    {
        auto values = m_values;
        bool found  = false;
        for (int pos = 0; pos < values.size(); ++pos)
            if (sameValue(values.at(pos), key))
            {
                values.removeAt(pos);
                found = true;
                break;
            }
        if (!found)
            values.append(key);
        setSelectedValues(values);
        if (!guard)
            return true;
        emit changed(m_values);
    }
    else
    {
        setValue(key);
        if (!guard)
            return true;
        emit changed(m_value);
    }
    if (!guard)
        return true;
    if (generation == m_generation)
    {
        const QSignalBlocker blocker(this);
        setCurrentItem(row, QItemSelectionModel::NoUpdate);
    }
    if (guard)
        emit itemActivated(raw, originalIndex);
    return true;
}
bool EListbox::navigate(int delta)
{
    if (!isEnabled() || count() == 0 || delta != -1 && delta != 1)
        return false;
    int next = currentRow() < 0 && delta < 0 ? 0 : currentRow();
    for (int offset = 0; offset < count(); ++offset)
    {
        next      = (next + delta + count()) % count();
        auto *row = item(next);
        if (!row->isHidden() && row->flags().testFlag(Qt::ItemIsEnabled))
        {
            const QSignalBlocker blocker(this);
            setCurrentItem(row, QItemSelectionModel::NoUpdate);
            scrollToItem(row);
            return true;
        }
    }
    return false;
}
bool EListbox::reorder(int from, int to)
{
    if (!isEnabled() || !m_reorderable || from < 0 || to < 0 || from >= count() || to >= count() || from == to ||
        !item(from)->flags().testFlag(Qt::ItemIsEnabled) || !item(to)->flags().testFlag(Qt::ItemIsEnabled))
        return false;
    QPointer<EListbox> guard(this);
    const auto generation = m_generation;
    emit reorderRequested(from, to);
    if (!guard || generation != m_generation)
        return true;
    if (m_usingModel)
    {
        m_model.move(from, to);
        refreshItems();
        if (count() > 0)
        {
            const QSignalBlocker blocker(this);
            setCurrentRow(0, QItemSelectionModel::NoUpdate);
        }
    }
    else
    {
        const QSignalBlocker blocker(this);
        insertItem(to, takeItem(from));
    }
    return true;
}
void EListbox::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
    {
        event->ignore();
        return;
    }
    m_pressPoint = event->pos();
    auto *item   = itemAt(event->pos());
    m_pressRow   = item && event->pos().y() < visualItemRect(item).y() + 40 ? row(item) : -1;
    event->accept();
}
void EListbox::mouseMoveEvent(QMouseEvent *event)
{
    if (!event->buttons().testFlag(Qt::LeftButton))
        QListWidget::mouseMoveEvent(event);
    else
        event->accept();
}
void EListbox::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
    {
        event->ignore();
        return;
    }
    event->accept();
    const int from    = m_pressRow;
    m_pressRow        = -1;
    auto *destination = itemAt(event->pos());
    const int to      = row(destination);
    if (from < 0 || to < 0 || !isEnabled() || event->pos().y() >= visualItemRect(destination).y() + 40)
        return;
    const bool dragged = (event->pos() - m_pressPoint).manhattanLength() >= QApplication::startDragDistance();
    QPointer<EListbox> guard(this);
    if (m_reorderable && dragged)
    {
        reorder(from, to);
        return;
    }
    if (dragged || from != to || !destination->flags().testFlag(Qt::ItemIsEnabled))
        return;
    setFocus(Qt::MouseFocusReason);
    if (!guard)
        return;
    int visible = -1;
    for (int i = 0; i <= to; ++i)
        if (!item(i)->isHidden())
            ++visible;
    const auto generation = m_generation;
    select(visible);
    if (guard && generation == m_generation)
        emit itemClicked(destination);
}
void EListbox::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Up || event->key() == Qt::Key_Down)
    {
        navigate(event->key() == Qt::Key_Up ? -1 : 1);
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter || event->key() == Qt::Key_Space)
    {
        int visible = -1;
        for (int index = 0; index <= currentRow(); ++index)
            if (!item(index)->isHidden())
                ++visible;
        if (currentRow() >= 0)
            select(visible);
        event->accept();
        return;
    }
    QListWidget::keyPressEvent(event);
}
void EListbox::resizeEvent(QResizeEvent *event)
{
    QListWidget::resizeEvent(event);
    m_search->setGeometry(8, 8, qMax(0, width() - 16), 32);
    m_empty->setGeometry(viewport()->rect());
    const int textHeight = m_empty->sizeHint().height();
    m_empty->setProperty("euiTextOffsetY",
                         qRound(viewport()->height() / 2.) - qRound(textHeight / 2.) -
                             (viewport()->height() - textHeight) / 2.);
}
void EListbox::focusInEvent(QFocusEvent *event)
{
    QPointer<EListbox> guard(this);
    const int row = currentRow();
    QListWidget::focusInEvent(event);
    if (guard && row < 0)
        setCurrentRow(-1, QItemSelectionModel::NoUpdate);
}
bool EListbox::event(QEvent *event)
{
    if (event->type() == QEvent::Paint)
    {
        QPainter painter(this);
        const auto tokens = EControlStyle::tokens();
        EControlStyle::drawSurface(
            painter, rect(), 6, tokens.surface, hasFocus() ? EControlStyle::seed(1) : tokens.border);
        return true;
    }
    QPointer<EListbox> guard(this);
    const auto type    = event->type();
    const bool handled = QListWidget::event(event);
    if (guard && type == QEvent::LocaleChange)
    {
        m_search->setPlaceholderText(EConfigProvider::textFor(this, "Search2"));
        m_empty->setText(EConfigProvider::textFor(this, "NoOptions"));
    }
    return handled;
}
void EListbox::dropEvent(QDropEvent *event)
{
    const int from = currentRow();
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    auto *destination = itemAt(event->position().toPoint());
#else
    auto *destination = itemAt(event->pos());
#endif
    const int to = row(destination);
    if (reorder(from, to))
        event->acceptProposedAction();
    else
        event->ignore();
}
}
