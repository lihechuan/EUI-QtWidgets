#include <QSet>
#include <QEvent>
#include <QStyle>
#include <memory>
#include <QScreen>
#include <QThread>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QApplication>
#include <QSignalBlocker>
#include <QStandardItemModel>
#include <QStyledItemDelegate>
#include <QAbstractItemDelegate>

#include "../../EIcons.h"
#include "../data/EData.h"
#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
QString selectString(const QVariant &value)
{
    if (value.userType() == QMetaType::QString)
        return value.toString();
    if (value.isNull())
        return "null";
    if (value.userType() == QMetaType::QVariantMap)
        return "[object Object]";
    if (value.userType() == QMetaType::QVariantList || value.userType() == QMetaType::QStringList)
    {
        QStringList parts;
        for (const auto &part : value.toList())
            parts.append(part.isNull() ? QString() : selectString(part));
        return parts.join(',');
    }
    return value.toString();
}
class SelectPopupFrame : public QFrame
{
public:
    explicit SelectPopupFrame(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};

SelectPopupFrame::SelectPopupFrame(QWidget *parent) : QFrame(parent, Qt::Popup)
{
    setAttribute(Qt::WA_TranslucentBackground);
}
void SelectPopupFrame::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(painter, rect(), 4, tokens.surface, tokens.border);
}

class SelectStatus : public QLabel
{
public:
    explicit SelectStatus(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};

SelectStatus::SelectStatus(QWidget *parent) : QLabel(parent)
{
}
void SelectStatus::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setFont(EControlStyle::font(int(ESize::Medium)));
    painter.setPen(EControlStyle::tokens().textSecondary);
    EControlStyle::drawCenteredText(painter, rect(), text());
}

class SelectOptionDelegate : public QStyledItemDelegate
{
public:
    SelectOptionDelegate(ESelect *select, QListWidget *view);

    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
    QListWidget *m_view;
    QPointer<ESelect> m_select;
};

SelectOptionDelegate::SelectOptionDelegate(ESelect *select, QListWidget *view)
    : QStyledItemDelegate(view), m_view(view), m_select(select)
{
}
QSize SelectOptionDelegate::sizeHint(const QStyleOptionViewItem &, const QModelIndex &) const
{
    return QSize(0, qMax(30, EControlStyle::height(m_view->property("euiSelectSize").toInt()) + 2));
}
void SelectOptionDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    if (!m_select)
        return;
    const int size      = m_view->property("euiSelectSize").toInt();
    const bool enabled  = option.state.testFlag(QStyle::State_Enabled);
    const bool selected = m_select->isSelected(index.data(Qt::UserRole + 1));
    const auto tokens   = EControlStyle::tokens();
    const auto accent   = EControlStyle::seed(1);
    painter->save();
    if (enabled && selected)
    {
        auto fill = accent;
        fill.setAlphaF(ETheme::instance()->dark() ? 0.18 : 0.1);
        painter->fillRect(option.rect, fill);
    }
    else if (enabled && option.state.testFlag(QStyle::State_MouseOver))
        painter->fillRect(option.rect, tokens.surfaceHover);
    auto font = EControlStyle::font(size);
    font.setBold(selected);
    painter->setFont(font);
    painter->setPen(EControlStyle::colors(selected ? 1 : 0, false, true, false, false, enabled).text);
    const int indent = qMax(0, index.data(Qt::UserRole + 3).toInt()) * 16;
    const auto textRect =
        option.rect.adjusted(EControlStyle::padding(size) + 8 + indent, 0, -EControlStyle::padding(size), 0);
    const auto text = painter->fontMetrics().elidedText(index.data().toString(), Qt::ElideRight, textRect.width());
    EControlStyle::drawText(*painter, textRect, Qt::AlignLeft | Qt::AlignVCenter, text);
    painter->restore();
}

}
ESelect::ESelect(QWidget *parent) : QComboBox(parent)
{
    setAttribute(Qt::WA_Hover);
    QComboBox::setPlaceholderText(EConfigProvider::textFor(this, "SelectAnOption"));
    setStyleSheet(QStringLiteral("EUI--ESelect {min-height:0;border:0;padding:0;background:transparent;}"));
    m_remoteTimer.setSingleShot(true);
    m_remoteTimer.setInterval(300);
    connect(&m_remoteTimer, &QTimer::timeout, this, &ESelect::requestRemote);
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this]
            {
                const QPointer<ESelect> guard(this);
                refreshPopup();
                if (guard)
                {
                    updateEditor();
                    update();
                }
            });
    connect(this,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            [this](int index)
            {
                if (m_syncing || m_multiple)
                    return;
                const auto next = index < 0                   ? QVariant()
                                  : itemData(index).isValid() ? itemData(index)
                                                              : QVariant(itemText(index));
                if (valuesEqual(m_value, next))
                    return;
                m_value = next;
                const QPointer<ESelect> guard(this);
                emit valueChanged(next);
                if (guard)
                    update();
            });
    connect(this, QOverload<int>::of(&QComboBox::activated), this, [this] { emit changed(value()); });
}
bool ESelect::advanced() const
{
    return m_multiple || m_filterable || m_remote || m_grouped || m_delegate || m_header || m_footer || m_loading ||
           m_content;
}
QVariant ESelect::value() const
{
    if (m_multiple || m_usingOptions || advanced())
        return m_value;
    return currentIndex() < 0 ? QVariant() : currentData().isValid() ? currentData() : QVariant(currentText());
}
QVariantList ESelect::selectedValues() const
{
    return m_multiple ? m_value.toList() : QVariantList();
}
bool ESelect::multiple() const
{
    return m_multiple;
}
int ESelect::multipleLimit() const
{
    return m_multipleLimit;
}
bool ESelect::loading() const
{
    return m_loading;
}
QString ESelect::query() const
{
    return m_query;
}
QVariantList ESelect::options() const
{
    if (m_usingOptions)
        return m_options;
    QVariantList result;
    for (int index = 0; index < count(); ++index)
        result.append(QVariantMap{{"label", itemText(index)},
                                  {"value", itemData(index).isValid() ? itemData(index) : QVariant(itemText(index))}});
    return result;
}
QVariantList ESelect::sourceOptions() const
{
    if (m_usingOptions)
        return m_normalized;
    QVariantList result;
    for (int index = 0; index < count(); ++index)
    {
        const auto raw =
            QVariantMap{{"label", itemText(index)},
                        {"value", itemData(index).isValid() ? itemData(index) : QVariant(itemText(index))}};
        result.append(QVariantMap{
            {"label", itemText(index)},
            {"value", raw.value("value")},
            {"raw", raw},
            {"disabled",
             !model()->flags(model()->index(index, modelColumn(), rootModelIndex())).testFlag(Qt::ItemIsEnabled)}});
    }
    return result;
}
bool ESelect::valuesEqual(const QVariant &left, const QVariant &right) const
{
    const auto equal = [](const QVariant &a, const QVariant &b)
    {
        const auto number = [](const QVariant &v)
        {
            const auto type = v.userType();
            return type == QMetaType::Int || type == QMetaType::UInt || type == QMetaType::LongLong ||
                   type == QMetaType::ULongLong || type == QMetaType::Double || type == QMetaType::Float;
        };
        return (a.userType() == b.userType() || number(a) && number(b)) && a == b;
    };
    if (left.userType() == QMetaType::QVariantMap && right.userType() == QMetaType::QVariantMap)
    {
        const auto a = left.toMap();
        const auto b = right.toMap();
        if (a.contains(m_valueKey) && b.contains(m_valueKey))
            return equal(a.value(m_valueKey), b.value(m_valueKey));
    }
    return equal(left, right);
}
bool ESelect::empty() const
{
    if (m_multiple)
        return selectedValues().isEmpty();
    for (const auto &empty : emptyValues())
        if (valuesEqual(empty, value()))
            return true;
    return !value().isValid() || value().isNull();
}
bool ESelect::isSelected(const QVariant &key) const
{
    if (!m_multiple)
        return valuesEqual(value(), key);
    for (const auto &selected : selectedValues())
        if (valuesEqual(selected, key))
            return true;
    return false;
}
QString ESelect::labelFor(const QVariant &key) const
{
    for (const auto &item : sourceOptions() + m_selectedCache)
    {
        const auto option = item.toMap();
        if (!option.value("group").toBool() && valuesEqual(option.value("value"), key))
            return option.value("label").toString();
    }
    return !key.isValid() || key.isNull() ? QString() : selectString(key);
}
void ESelect::setValue(const QVariant &next)
{
    const QPointer<ESelect> guard(this);
    const auto previous = value();
    m_value             = m_multiple ? QVariant(next.toList()) : next;
    syncValue();
    if (!guard)
        return;
    if (previous != value())
        emit valueChanged(value());
}
void ESelect::syncValue()
{
    const QPointer<ESelect> guard(this);
    int current = -1;
    if (!m_multiple)
    {
        for (int index = 0; index < count(); ++index)
            if (valuesEqual(itemData(index).isValid() ? itemData(index) : QVariant(itemText(index)), m_value))
            {
                current = index;
                break;
            }
    }
    m_syncing = true;
    setCurrentIndex(current);
    if (!guard)
        return;
    m_syncing = false;
    rebuildTags();
    if (!guard)
        return;
    refreshPopup();
    if (!guard)
        return;
    updateGeometry();
    update();
}
void ESelect::setOptions(const QVariantList &options)
{
    ++m_revision;
    m_remoteTimer.stop();
    const auto old = sourceOptions() + m_selectedCache;
    m_selectedCache.clear();
    for (const auto &entry : old)
        if (isSelected(entry.toMap().value("value")))
        {
            bool cached = false;
            for (const auto &existing : m_selectedCache)
                cached = cached || valuesEqual(existing.toMap().value("value"), entry.toMap().value("value"));
            if (!cached)
                m_selectedCache.append(entry);
        }
    m_options      = options;
    m_usingOptions = true;
    const QPointer<ESelect> guard(this);
    setLoading(false);
    if (guard)
        rebuildOptions();
}
void ESelect::rebuildOptions()
{
    m_normalized.clear();
    m_grouped = false;
    std::function<void(const QVariant &, bool, int)> append;
    append = [this, &append](const QVariant &raw, bool disabled, int depth)
    {
        if (!raw.isValid() || raw.isNull() || depth > 128)
            return;
        const auto object   = raw.toMap();
        const auto children = object.value("options");
        if (children.userType() == QMetaType::QVariantList || children.userType() == QMetaType::QStringList)
        {
            m_grouped = true;
            m_normalized.append(QVariantMap{{"label", object.value("label")}, {"group", true}, {"disabled", true}});
            for (const auto &child : children.toList())
                append(child, disabled || object.value("disabled").toBool(), depth + 1);
            return;
        }
        const bool isObject = raw.userType() == QMetaType::QVariantMap || raw.userType() == QMetaType::QVariantList ||
                              raw.userType() == QMetaType::QStringList;
        const auto label = isObject ? object.value(m_textRole.isEmpty() ? "label" : m_textRole) : raw;
        if (!label.isValid())
            return;
        const auto key = isObject && !m_valueRole.isEmpty() ? object.value(m_valueRole) : raw;
        m_normalized.append(QVariantMap{{"label", selectString(label)},
                                        {"value", key},
                                        {"raw", raw},
                                        {"disabled", disabled || object.value("disabled").toBool()}});
    };
    for (const auto &raw : m_options)
        append(raw, false, 0);
    const QPointer<ESelect> guard(this);
    const bool blocked = blockSignals(true);
    QComboBox::clear();
    for (const auto &entry : m_normalized)
    {
        const auto option = entry.toMap();
        addItem(option.value("label").toString(), option.value("value"));
        setItemData(count() - 1, option.value("raw"), Qt::UserRole + 1);
        if (option.value("disabled").toBool())
            if (auto *standard = qobject_cast<QStandardItemModel *>(model()))
                if (auto *item = standard->item(count() - 1))
                    item->setFlags(Qt::NoItemFlags);
    }
    syncValue();
    if (guard)
        blockSignals(blocked);
}
QVariantList ESelect::visibleOptions() const
{
    const QPointer<const ESelect> guard(this);
    const auto source      = sourceOptions();
    const auto filter      = m_filter;
    const auto query       = m_query;
    const bool remote      = m_remote;
    const bool filterable  = m_filterable;
    const bool allowCreate = m_allowCreate;
    QVariantList result;
    bool exact = false;
    for (const auto &entry : source)
    {
        const auto option = entry.toMap();
        exact             = exact || option.value("label").toString() == query.trimmed();
        bool visible      = option.value("group").toBool() || remote || !filterable || query.isEmpty();
        if (!visible)
        {
            try
            {
                visible = filter ? filter(query, option.value("raw"))
                                 : option.value("label").toString().contains(query, Qt::CaseInsensitive);
            }
            catch (...)
            {
                visible = false;
            }
            if (!guard)
                return {};
        }
        if (visible)
            result.append(entry);
    }
    if (filterable && allowCreate && !query.trimmed().isEmpty() && !exact)
        result.prepend(QVariantMap{{"label", query.trimmed()}, {"value", query.trimmed()}, {"created", true}});
    for (int index = result.size() - 1; index >= 0; --index)
        if (result.at(index).toMap().value("group").toBool() &&
            (index + 1 == result.size() || result.at(index + 1).toMap().value("group").toBool()))
            result.removeAt(index);
    return result;
}
bool ESelect::selectValue(const QVariant &key)
{
    if (!isEnabled() || m_loading)
        return false;
    bool found = false;
    for (const auto &entry : sourceOptions())
    {
        const auto option = entry.toMap();
        if (!option.value("group").toBool() && valuesEqual(option.value("value"), key))
        {
            if (option.value("disabled").toBool())
                return false;
            found = true;
            break;
        }
    }
    if (!found &&
        !(m_filterable && m_allowCreate && key.toString() == m_query.trimmed() && !m_query.trimmed().isEmpty()))
        return false;
    const QPointer<ESelect> guard(this);
    if (m_multiple)
    {
        if (isSelected(key))
            return removeValue(key);
        auto values = selectedValues();
        if (m_multipleLimit > 0 && values.size() >= m_multipleLimit)
            return false;
        values.append(key);
        setValue(values);
    }
    else
    {
        setValue(key);
        if (!guard)
            return true;
        close();
    }
    if (!guard)
        return true;
    if (!m_reserveKeyword)
        setQuery(QString());
    if (guard)
        emit changed(value());
    return true;
}
bool ESelect::removeValue(const QVariant &key)
{
    if (!isEnabled() || !m_multiple)
        return false;
    auto values        = selectedValues();
    const int previous = values.size();
    for (int index = values.size() - 1; index >= 0; --index)
        if (valuesEqual(values.at(index), key))
            values.removeAt(index);
    if (values.size() == previous)
        return false;
    const QPointer<ESelect> guard(this);
    setValue(values);
    if (!guard)
        return true;
    emit removedTag(key);
    if (guard)
        emit changed(value());
    return true;
}
void ESelect::clearValue()
{
    const QPointer<ESelect> guard(this);
    ++m_revision;
    m_remoteTimer.stop();
    setLoading(false);
    if (!guard)
        return;
    QVariant next = QVariantList();
    if (!m_multiple && !EConfigProvider::resolveValueOnClear(valueOnClear(), next) || !guard)
        return;
    setValue(next);
    if (!guard)
        return;
    setQuery(QString());
    if (!guard)
        return;
    emit cleared();
    if (guard)
        emit changed(value());
}
void ESelect::setMultiple(bool enabled)
{
    if (m_multiple == enabled)
        return;
    m_multiple = enabled;
    setEditable(false);
    setValue(enabled ? QVariant(QVariantList()) : QVariant());
}
void ESelect::setFilterable(bool enabled)
{
    m_filterable = enabled;
    setEditable(false);
    refreshPopup();
}
void ESelect::setRemote(bool enabled)
{
    ++m_revision;
    m_remoteTimer.stop();
    m_remote = enabled;
    const QPointer<ESelect> guard(this);
    setLoading(false);
    if (guard)
        refreshPopup();
}
void ESelect::setLoading(bool loading)
{
    if (m_loading == loading)
        return;
    m_loading = loading;
    const QPointer<ESelect> guard(this);
    refreshPopup();
    if (guard)
        emit loadingChanged(loading);
}
void ESelect::setQuery(const QString &query)
{
    if (m_query == query)
        return;
    ++m_revision;
    m_query = query;
    const QPointer<ESelect> guard(this);
    if (m_search && m_search->text() != query)
        m_search->setText(query);
    if (!guard)
        return;
    if (m_remote)
        m_remoteTimer.start();
    refreshPopup();
    if (guard)
        emit queryChanged(query);
}
bool ESelect::requestRemote()
{
    if (!m_remote || !m_remoteMethod)
        return false;
    m_remoteTimer.stop();
    const auto revision = ++m_revision;
    const QPointer<ESelect> guard(this);
    auto completed    = std::make_shared<bool>(false);
    const auto method = m_remoteMethod;
    const auto query  = m_query;
    setLoading(true);
    if (!guard || revision != m_revision)
        return false;
    const auto done = [guard, revision, completed](const QVariantList &options, const QString &error)
    {
        if (!guard)
            return;
        const auto deliver = [guard, revision, completed, options, error]
        {
            if (!guard || *completed || revision != guard->m_revision)
                return;
            *completed = true;
            guard->setLoading(false);
            if (!guard || revision != guard->m_revision)
                return;
            if (error.isEmpty())
                guard->setOptions(options);
            else
                emit guard->searchFailed(error);
        };
        if (QThread::currentThread() == guard->thread())
            deliver();
        else
            QMetaObject::invokeMethod(guard, deliver, Qt::QueuedConnection);
    };
    try
    {
        method(query, done);
    }
    catch (const std::exception &error)
    {
        done({}, QString::fromUtf8(error.what()));
    }
    catch (...)
    {
        done({}, tr("Search failed"));
    }
    return true;
}
void ESelect::setRemoteMethod(
    std::function<void(const QString &, std::function<void(const QVariantList &, const QString &)>)> method)
{
    ++m_revision;
    m_remoteTimer.stop();
    m_remoteMethod = std::move(method);
    setLoading(false);
}
void ESelect::setDebounce(int milliseconds)
{
    m_remoteTimer.setInterval(qMax(0, milliseconds));
}
void ESelect::setAllowCreate(bool enabled)
{
    m_allowCreate = enabled;
    refreshPopup();
}
void ESelect::setReserveKeyword(bool enabled)
{
    m_reserveKeyword = enabled;
}
void ESelect::setMultipleLimit(int maximum)
{
    m_multipleLimit = qMax(0, maximum);
}
void ESelect::setCollapseTags(bool enabled)
{
    m_collapseTags = enabled;
    rebuildTags();
}
void ESelect::setMaxCollapseTags(int maximum)
{
    m_maxCollapseTags = qMax(1, maximum);
    rebuildTags();
}
void ESelect::setTextRole(const QString &role)
{
    m_textRole = role;
    if (m_usingOptions)
        rebuildOptions();
}
void ESelect::setValueRole(const QString &role)
{
    m_valueRole = role;
    if (m_usingOptions)
        rebuildOptions();
}
void ESelect::setValueKey(const QString &key)
{
    m_valueKey = key;
    syncValue();
}
void ESelect::setIndentRole(const QString &role)
{
    m_indentRole = role;
    refreshPopup();
}
void ESelect::setNoDataText(const QString &text)
{
    m_noDataText = text;
    refreshPopup();
}
void ESelect::setNoMatchText(const QString &text)
{
    m_noMatchText = text;
    refreshPopup();
}
void ESelect::setLoadingText(const QString &text)
{
    m_loadingText = text;
    refreshPopup();
}
void ESelect::setPlaceholderText(const QString &text)
{
    setProperty("euiOwnPlaceholder", true);
    QComboBox::setPlaceholderText(text);
    if (lineEdit())
        lineEdit()->setPlaceholderText(text);
}
void ESelect::setValueOnClear(std::function<QVariant()> factory)
{
    setValueOnClear(QVariant::fromValue(std::move(factory)));
}
void ESelect::setValueOnClear(const QVariant &value)
{
    setProperty("euiOwnValueOnClear", true);
    m_valueOnClear = value;
}
void ESelect::setEmptyValues(const QVariantList &values)
{
    setProperty("euiOwnEmptyValues", true);
    m_emptyValues = values;
    update();
}
void ESelect::setValidationState(int state, const QString &message)
{
    m_validationState = qBound(0, state, 3);
    setAccessibleDescription(message);
    setToolTip(message);
    update();
}
void ESelect::setFilterMethod(std::function<bool(const QString &, const QVariant &)> filter)
{
    m_filter = std::move(filter);
    refreshPopup();
}
void ESelect::setTagDelegate(std::function<QWidget *(const QVariant &, const QString &, QWidget *)> factory)
{
    m_tagFactory = std::move(factory);
    rebuildTags();
}
void ESelect::setOptionDelegate(QAbstractItemDelegate *delegate)
{
    m_delegate = delegate;
    const QPointer<ESelect> guard(this);
    ensurePopup();
    if (!guard)
        return;
    m_optionList->setItemDelegate(delegate ? delegate : new SelectOptionDelegate(this, m_optionList));
    refreshPopup();
}
void ESelect::setPopupHeader(QWidget *widget)
{
    if (widget && (widget == this || widget->isAncestorOf(this) || widget == m_popupFrame || widget == m_search ||
                   widget == m_status || widget == m_optionList || m_search && m_search->isAncestorOf(widget) ||
                   m_optionList && m_optionList->isAncestorOf(widget) || widget == m_footer || widget == m_content))
        return;
    const QPointer<ESelect> guard(this);
    if (m_header == widget)
        return;
    if (m_header)
        m_header->setParent(nullptr);
    if (!guard)
        return;
    m_header = widget;
    ensurePopup();
    if (!guard)
        return;
    if (widget)
        qobject_cast<QVBoxLayout *>(m_popupFrame->layout())->insertWidget(0, widget);
    refreshPopup();
}
void ESelect::setPopupFooter(QWidget *widget)
{
    if (widget && (widget == this || widget->isAncestorOf(this) || widget == m_popupFrame || widget == m_search ||
                   widget == m_status || widget == m_optionList || m_search && m_search->isAncestorOf(widget) ||
                   m_optionList && m_optionList->isAncestorOf(widget) || widget == m_header || widget == m_content))
        return;
    const QPointer<ESelect> guard(this);
    if (m_footer == widget)
        return;
    if (m_footer)
        m_footer->setParent(nullptr);
    if (!guard)
        return;
    m_footer = widget;
    ensurePopup();
    if (!guard)
        return;
    if (widget)
        m_popupFrame->layout()->addWidget(widget);
    refreshPopup();
}
void ESelect::ensurePopup()
{
    if (m_popupFrame)
        return;
    m_popupFrame = new SelectPopupFrame(this);
    m_popupFrame->setObjectName("selectPopup");
    m_popupFrame->setAttribute(Qt::WA_DontShowOnScreen, testAttribute(Qt::WA_DontShowOnScreen));
    m_popupFrame->installEventFilter(this);
    auto *box = new QVBoxLayout(m_popupFrame);
    box->setContentsMargins(1, 6, 1, 6);
    box->setSpacing(6);
    m_search = new EInput(m_popupFrame);
    m_search->setObjectName("selectSearchInput");
    m_search->installEventFilter(this);
    m_optionList = new QListWidget(m_popupFrame);
    m_optionList->setObjectName("selectOptionList");
    m_optionList->setFrameShape(QFrame::NoFrame);
    m_optionList->setItemDelegate(new SelectOptionDelegate(this, m_optionList));
    m_optionList->setMouseTracking(true);
    m_optionList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_optionList->installEventFilter(this);
    m_status = new SelectStatus(m_popupFrame);
    box->addWidget(m_search);
    box->addWidget(m_optionList);
    connect(m_search, &EInput::textEdited, this, &ESelect::setQuery);
    connect(m_optionList,
            &QListWidget::itemClicked,
            this,
            [this](QListWidgetItem *item)
            {
                if (item && item->flags().testFlag(Qt::ItemIsEnabled))
                    selectValue(item->data(Qt::UserRole + 1));
            });
    refreshPopup();
}
void ESelect::setPopupContent(QWidget *widget)
{
    if (m_content == widget ||
        widget && (widget == this || widget->isAncestorOf(this) || widget == m_popupFrame || widget == m_search ||
                   widget == m_status || widget == m_optionList || m_search && m_search->isAncestorOf(widget) ||
                   m_optionList && m_optionList->isAncestorOf(widget) || widget == m_header || widget == m_footer))
        return;
    const QPointer<ESelect> guard(this);
    if (m_content)
    {
        m_content->hide();
        m_content->setParent(this);
    }
    if (!guard)
        return;
    m_content = widget;
    ensurePopup();
    if (!guard)
        return;
    if (widget)
        static_cast<QVBoxLayout *>(m_popupFrame->layout())->insertWidget(m_header ? 2 : 1, widget);
    refreshPopup();
}
void ESelect::refreshPopup()
{
    if (!m_popupFrame)
        return;
    const auto revision = ++m_popupRevision;
    if (m_refreshingPopup)
        return;
    m_refreshingPopup = true;
    const QPointer<ESelect> guard(this);
    const auto stale = [&]
    {
        if (!guard)
            return true;
        if (revision == m_popupRevision)
            return false;
        m_refreshingPopup = false;
        QTimer::singleShot(0, this, &ESelect::refreshPopup);
        return true;
    };
    const auto tokens = EControlStyle::tokens();
    m_popupFrame->setStyleSheet(QString("QFrame#selectPopup {background:transparent;border:0;}"
                                        "QListWidget {background:transparent;color:%1;border:0;}"
                                        "QListWidget::item:disabled {color:%2;}")
                                    .arg(tokens.textRegular.name(), tokens.textDisabled.name()));
    m_search->setVisible(m_filterable);
    m_search->setSize(ESize::Medium);
    m_search->setPlaceholderText(placeholderText());
    {
        const QSignalBlocker blocker(m_search);
        m_search->setText(m_query);
    }
    m_optionList->setProperty("euiSelectSize", int(m_size));
    m_optionList->setFont(EControlStyle::font(int(m_size)));
    const auto previous =
        m_optionList->currentItem() ? m_optionList->currentItem()->data(Qt::UserRole + 1) : QVariant();
    m_optionList->clear();
    if (stale())
        return;
    const auto visible = visibleOptions();
    if (stale())
        return;
    int selectable = 0;
    for (const auto &entry : visible)
    {
        const auto option = entry.toMap();
        auto *item        = new QListWidgetItem(option.value("label").toString(), m_optionList);
        item->setData(Qt::UserRole, option.value("raw"));
        item->setData(Qt::UserRole + 1, option.value("value"));
        const bool group    = option.value("group").toBool();
        const bool disabled = option.value("disabled").toBool() || group;
        if (disabled)
            item->setFlags(Qt::NoItemFlags);
        if (!group)
        {
            ++selectable;
            if (valuesEqual(option.value("value"), previous))
                m_optionList->setCurrentItem(item);
        }
        if (stale())
            return;
        if (!m_indentRole.isEmpty())
            item->setData(Qt::UserRole + 3, qMax(0, option.value("raw").toMap().value(m_indentRole).toInt()));
    }
    m_optionList->setEnabled(!m_loading);
    m_optionList->setVisible(true);
    const auto text = m_loading ? (m_loadingText.isEmpty() ? EConfigProvider::textFor(this, "Loading") : m_loadingText)
                      : m_query.isEmpty()
                          ? (m_noDataText.isEmpty() ? EConfigProvider::textFor(this, "NoOptions") : m_noDataText)
                      : m_noMatchText.isEmpty() ? EConfigProvider::textFor(this, "NoMatchingResults2")
                                                : m_noMatchText;
    m_status->setText(text);
    m_status->setVisible(m_loading || selectable == 0);
    if (m_content)
    {
        m_optionList->hide();
        m_status->hide();
        m_content->show();
    }
    const int rowHeight =
        m_optionList->count() > 0 ? qMax(EControlStyle::height(int(m_size)), m_optionList->sizeHintForRow(0)) : 40;
    m_optionList->setMinimumWidth(0);
    m_optionList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_optionList->setFixedHeight(qMin(228, qMax(40, m_optionList->count() * rowHeight)));
    m_status->raise();
    m_refreshingPopup = false;
    m_popupFrame->update();
    if (m_popupFrame->isVisible())
        arrangePopup();
}
void ESelect::refreshPopupGeometry()
{
    if (m_popupFrame && m_popupFrame->isVisible())
        arrangePopup();
}
void ESelect::arrangePopup()
{
    if (!m_popupFrame)
        return;
    m_popupFrame->setFixedWidth(m_content ? qMax(width(), m_content->sizeHint().width() + 12) : width());
    m_popupFrame->adjustSize();
    m_status->setGeometry(m_optionList->geometry());
    const auto *screen = QGuiApplication::screenAt(mapToGlobal(rect().center()));
    const QRect bounds = screen ? screen->availableGeometry() : QRect(mapToGlobal(QPoint()), QSize(1920, 1080));
    QPoint position    = mapToGlobal(QPoint(0, height() + 6));
    if (position.y() + m_popupFrame->height() > bounds.bottom())
        position.setY(mapToGlobal(QPoint()).y() - m_popupFrame->height() - 6);
    position.setX(qBound(bounds.left(), position.x(), qMax(bounds.left(), bounds.right() - m_popupFrame->width() + 1)));
    position.setY(qMax(bounds.top(), position.y()));
    m_popupFrame->move(position);
}
bool ESelect::highlightOption(int direction)
{
    const QPointer<ESelect> guard(this);
    ensurePopup();
    if (!guard)
        return false;
    int row = m_optionList->currentRow() + direction;
    if (m_optionList->currentRow() < 0 && direction > 0)
        row = 0;
    while (row >= 0 && row < m_optionList->count())
    {
        auto *item = m_optionList->item(row);
        if (item->flags().testFlag(Qt::ItemIsEnabled))
        {
            m_optionList->setCurrentRow(row);
            m_optionList->scrollToItem(item);
            return true;
        }
        if (!direction)
            break;
        row += direction;
    }
    return false;
}
bool ESelect::chooseHighlighted()
{
    const QPointer<ESelect> guard(this);
    ensurePopup();
    if (!guard)
        return false;
    if (m_optionList->currentRow() < 0)
        highlightOption(1);
    if (!guard)
        return false;
    auto *item = m_optionList->currentItem();
    return item && item->flags().testFlag(Qt::ItemIsEnabled) && selectValue(item->data(Qt::UserRole + 1));
}
void ESelect::rebuildTags()
{
    const auto revision = ++m_tagRevision;
    if (m_rebuildingTags)
        return;
    m_rebuildingTags = true;
    const QPointer<ESelect> guard(this);
    const auto stale = [&]
    {
        if (!guard)
            return true;
        if (revision == m_tagRevision)
            return false;
        m_rebuildingTags = false;
        QTimer::singleShot(0, this, &ESelect::rebuildTags);
        return true;
    };
    const auto factory = m_tagFactory;
    QSet<QWidget *> existingWidgets;
    for (auto *widget : findChildren<QWidget *>())
        existingWidgets.insert(widget);
    for (auto *widget = static_cast<QWidget *>(this); widget; widget = widget->parentWidget())
        existingWidgets.insert(widget);
    for (const auto &tag : m_tags)
    {
        if (!tag)
            continue;
        tag->hide();
        if (stale())
            return;
        if (tag)
            tag->deleteLater();
    }
    m_tags.clear();
    if (m_multiple)
    {
        const auto values = selectedValues();
        const int maximum = m_collapseTags ? qMin(m_maxCollapseTags, int(values.size())) : int(values.size());
        for (int index = 0; index < maximum; ++index)
        {
            const auto key   = values.at(index);
            QWidget *created = nullptr;
            try
            {
                if (factory)
                    created = factory(key, labelFor(key), this);
            }
            catch (const std::exception &error)
            {
                if (guard)
                    emit searchFailed(QString::fromUtf8(error.what()));
            }
            catch (...)
            {
                if (guard)
                    emit searchFailed(tr("Cannot create selected tag"));
            }
            if (!guard)
            {
                if (created && !existingWidgets.contains(created))
                    created->deleteLater();
                return;
            }
            QPointer<QWidget> widget(created);
            if (stale())
            {
                if (widget && !existingWidgets.contains(widget))
                    widget->deleteLater();
                return;
            }
            if (widget && (existingWidgets.contains(widget) || m_tags.contains(widget) || widget->isAncestorOf(this)))
                widget = nullptr;
            if (!widget)
            {
                auto *tag = new ETag(this);
                tag->setText(labelFor(key));
                tag->setSize(ESize::Small);
                tag->setClosable(true);
                widget = tag;
            }
            widget->setParent(this);
            if (stale())
                return;
            if (!widget)
                continue;
            widget->setProperty("value", key);
            if (stale())
                return;
            if (!widget)
                continue;
            if (auto *tag = qobject_cast<ETag *>(widget.data()))
                connect(tag, &ETag::closed, this, [this, key] { removeValue(key); });
            widget->show();
            if (stale())
                return;
            m_tags.append(widget);
        }
        if (maximum < values.size())
        {
            auto *tag = new ETag(this);
            tag->setText("+" + QString::number(values.size() - maximum));
            tag->setSize(ESize::Small);
            QStringList labels;
            for (const auto &key : values)
                labels.append(labelFor(key));
            tag->setToolTip(labels.join(", "));
            tag->show();
            m_tags.append(tag);
        }
    }
    m_rebuildingTags = false;
    arrangeTags(width(), true);
    updateGeometry();
    update();
}
int ESelect::arrangeTags(int availableWidth, bool apply) const
{
    const int padding = EControlStyle::padding(int(m_size));
    const int top     = qMax(0, property("euiLabelPadding").toInt());
    int x             = padding;
    int y             = top + 6;
    int rowHeight     = 0;
    const int right   = qMax(padding, availableWidth - padding - 28);
    for (const auto &tag : m_tags)
    {
        if (!tag)
            continue;
        const auto hint    = tag->sizeHint();
        const int tagWidth = qMin(qMax(0, right - padding), hint.width());
        if (x > padding && x + tagWidth > right)
        {
            x = padding;
            y += rowHeight + 4;
            rowHeight = 0;
        }
        if (apply)
            tag->setGeometry(x, y, tagWidth, hint.height());
        x += tagWidth + 4;
        rowHeight = qMax(rowHeight, hint.height());
    }
    if (apply)
    {
        const int contentHeight = y - top - 6 + rowHeight;
        const int offset        = qRound((height() - top) / 2.) - qRound(contentHeight / 2.) - 6;
        for (const auto &tag : m_tags)
            if (tag)
                tag->move(tag->x(), tag->y() + offset);
    }
    return qMax(EControlStyle::height(int(m_size)) + top, y + rowHeight + 6);
}
QSize ESelect::sizeHint() const
{
    return QSize(200, heightForWidth(200));
}
bool ESelect::hasHeightForWidth() const
{
    return m_multiple;
}
int ESelect::heightForWidth(int width) const
{
    return m_multiple ? arrangeTags(width, false)
                      : EControlStyle::height(int(m_size)) +
                            (property("euiLabelPadding").toInt() > 0 ? property("euiLabelPadding").toInt() + 2 : 0);
}
void ESelect::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    const QPointer<ESelect> guard(this);
    updateEditor();
    refreshPopup();
    if (!guard)
        return;
    arrangeTags(width(), true);
    updateGeometry();
    update();
}
void ESelect::setClearable(bool clearable)
{
    m_clearable = clearable;
    update();
}
void ESelect::setPrefixIcon(int icon)
{
    m_prefixIcon = qMax(0, icon);
    updateEditor();
    update();
}
void ESelect::updateEditor()
{
    if (lineEdit())
    {
        lineEdit()->setStyleSheet(QStringLiteral("border:0;padding:0;min-height:0;background:transparent;"));
        lineEdit()->setFont(EControlStyle::font(int(m_size)));
        const int padding = EControlStyle::padding(int(m_size));
        const bool time   = qobject_cast<ETimeSelect *>(this);
        const int prefix  = (m_prefixIcon > 0 ? 22 : 0) + (time ? 4 : 0);
        if (time)
        {
            const auto tokens = EControlStyle::tokens();
            auto colors       = lineEdit()->palette();
            colors.setColor(QPalette::PlaceholderText, tokens.textSecondary);
            colors.setColor(QPalette::Disabled, QPalette::PlaceholderText, tokens.textDisabled);
            lineEdit()->setPalette(colors);
        }
        lineEdit()->setGeometry(padding - 2 + prefix, 0, qMax(0, width() - 2 * padding - 28 - prefix), height());
    }
}
QRectF ESelect::indicatorRect() const
{
    const bool input = qobject_cast<const ECascader *>(this);
    const int extent = input ? (m_size == ESize::Small ? 12 : 14) : 16;
    const int inset  = EControlStyle::padding(int(m_size)) + (m_prefixIcon > 0 ? 22 : 0);
    return QRectF(width() - inset - extent, (height() - extent) / 2., extent, extent);
}
void ESelect::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens   = EControlStyle::tokens();
    const QColor border = !isEnabled()                                                ? tokens.borderDisabled
                          : property("euiInvalid").toBool() || m_validationState == 3 ? QColor("#f56c6c")
                          : m_validationState == 2                                    ? QColor("#e6a23c")
                          : m_validationState == 1                                    ? QColor("#67c23a")
                          : hasFocus() || m_popupOpen                                 ? EControlStyle::seed(1)
                          : underMouse()                                              ? tokens.borderHover
                                                                                      : tokens.border;
    EControlStyle::drawSurface(painter, rect(), 4, isEnabled() ? tokens.surface : tokens.surfaceDisabled, border);
    const int padding = EControlStyle::padding(int(m_size));
    const int prefix  = m_prefixIcon > 0 ? 22 : 0;
    if (m_prefixIcon > 0)
        EControlStyle::drawIcon(painter,
                                QRectF(padding, (height() - 16) / 2., 16, 16),
                                m_prefixIcon,
                                ETheme::instance()->dark() ? tokens.onDark : QColor("#141414"),
                                16);
    if (!isEditable() && (!m_multiple || selectedValues().isEmpty()))
    {
        painter.setFont(EControlStyle::font(int(m_size)));
        painter.setPen(!isEnabled() ? tokens.textDisabled : empty() ? tokens.textSecondary : tokens.textRegular);
        const QString label = empty() ? placeholderText() : labelFor(value());
        const int textInset = qobject_cast<const ETimeSelect *>(this) ? 4 : 0;
        const int available = qMax(0, width() - padding * 2 - 28 - prefix - textInset);
        const int top       = qMax(0, property("euiLabelPadding").toInt());
        EControlStyle::drawText(painter,
                                QRect(padding + prefix + textInset, top, available, height() - top),
                                Qt::AlignVCenter | Qt::AlignLeft,
                                painter.fontMetrics().elidedText(label, Qt::ElideRight, available));
    }
    const bool input = qobject_cast<const ECascader *>(this);
    const bool clear = isEnabled() && m_clearable && !empty() && (input || underMouse());
    const QRectF indicator = indicatorRect();
    const auto arrow       = m_popupOpen && !input ? EIcons::IconType::CHEVRON_UP : EIcons::IconType::CHEVRON_DOWN;
    const auto icon        = clear ? EIcons::IconType::CIRCLE_XMARK : arrow;
    const auto color       = !isEnabled() ? tokens.textDisabled : input ? tokens.textRegular : tokens.textSecondary;
    EControlStyle::drawIcon(painter, indicator, int(icon), color, input ? int(indicator.width()) : 14);
}
void ESelect::resizeEvent(QResizeEvent *event)
{
    QComboBox::resizeEvent(event);
    updateEditor();
    arrangeTags(width(), true);
    if (m_popupFrame && m_popupFrame->isVisible())
        arrangePopup();
}
void ESelect::open()
{
    showPopup();
}
void ESelect::close()
{
    hidePopup();
}
void ESelect::showPopup()
{
    if (!isEnabled())
        return;
    m_popupOpen = true;
    const QPointer<ESelect> guard(this);
    if (advanced())
    {
        ensurePopup();
        if (!guard)
            return;
        refreshPopup();
        if (!guard)
            return;
        arrangePopup();
        m_popupFrame->show();
        if (m_filterable)
            m_search->setFocus();
        else if (m_content)
            m_content->setFocus();
        else
            m_optionList->setFocus();
    }
    else
        QComboBox::showPopup();
    if (!guard)
        return;
    emit popupVisibleChanged(true);
    if (guard)
        update();
}
void ESelect::hidePopup()
{
    const QPointer<ESelect> guard(this);
    const bool wasOpen = m_popupOpen;
    m_popupOpen        = false;
    if (m_popupFrame)
        m_popupFrame->hide();
    if (!guard)
        return;
    QComboBox::hidePopup();
    if (!guard)
        return;
    if (wasOpen)
        emit popupVisibleChanged(false);
    if (guard)
        update();
}
void ESelect::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && m_clearable && !empty() && isEnabled() &&
        indicatorRect().contains(event->pos()))
    {
        clearValue();
        return;
    }
    if (event->button() == Qt::LeftButton && advanced())
    {
        if (m_popupOpen)
            close();
        else
            open();
        return;
    }
    QComboBox::mousePressEvent(event);
}
void ESelect::keyPressEvent(QKeyEvent *event)
{
    const QPointer<ESelect> guard(this);
    if (advanced() && (event->key() == Qt::Key_Down || event->key() == Qt::Key_Up || event->key() == Qt::Key_Space))
    {
        if (!m_popupOpen)
            open();
        if (guard && event->key() != Qt::Key_Space)
            highlightOption(event->key() == Qt::Key_Up ? -1 : 1);
        event->accept();
        return;
    }
    QComboBox::keyPressEvent(event);
}
bool ESelect::eventFilter(QObject *object, QEvent *event)
{
    const QPointer<ESelect> guard(this);
    if (object == m_popupFrame && event->type() == QEvent::Hide && m_popupOpen)
    {
        m_popupOpen = false;
        emit popupVisibleChanged(false);
        if (!guard)
            return true;
        update();
    }
    if ((object == m_search || object == m_optionList) && event->type() == QEvent::KeyPress)
    {
        const auto key = static_cast<QKeyEvent *>(event)->key();
        if (m_content && object == m_search && (key == Qt::Key_Down || key == Qt::Key_Up))
        {
            m_content->setFocus();
            return true;
        }
        if (key == Qt::Key_Down || key == Qt::Key_Up)
            return highlightOption(key == Qt::Key_Up ? -1 : 1);
        if (key == Qt::Key_Return || key == Qt::Key_Enter)
        {
            chooseHighlighted();
            return true;
        }
        if (key == Qt::Key_Escape)
        {
            close();
            if (guard)
                setFocus();
            return true;
        }
        if (key == Qt::Key_Backspace && object == m_search && m_query.isEmpty() && !selectedValues().isEmpty())
            return removeValue(selectedValues().last());
    }
    return QComboBox::eventFilter(object, event);
}
bool ESelect::event(QEvent *event)
{
    const QPointer<ESelect> guard(this);
    if (event->type() == QEvent::LocaleChange)
    {
        if (!property("euiOwnPlaceholder").toBool())
            QComboBox::setPlaceholderText(EConfigProvider::textFor(this, "SelectAnOption"));
        refreshPopup();
    }
    if (!guard)
        return true;
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        close();
    if (!guard)
        return true;
    if (event->type() == QEvent::DynamicPropertyChange)
    {
        const auto property = static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName();
        if (property == "euiLabelPadding")
        {
            arrangeTags(width(), true);
            updateGeometry();
        }
    }
    if (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave ||
        event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
        update();
    return QComboBox::event(event);
}
QVariant ESelect::valueOnClear() const
{
    return property("euiOwnValueOnClear").toBool() ? m_valueOnClear
                                                   : EConfigProvider::valueFor(this, "valueOnClear", m_valueOnClear);
}
QVariantList ESelect::emptyValues() const
{
    return property("euiOwnEmptyValues").toBool()
               ? m_emptyValues
               : EConfigProvider::valueFor(this, "emptyValues", m_emptyValues).toList();
}
}
