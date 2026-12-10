#include <QEvent>
#include <QTimer>
#include <QScreen>
#include <QPainter>
#include <QKeyEvent>
#include <QFocusEvent>
#include <QMouseEvent>
#include <QTextCursor>
#include <QApplication>
#include <QInputMethodEvent>
#include <QRegularExpression>

#include "EFormControls.h"
#include "EPickerFormats.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EMention::EMention(QWidget *parent)
    : ETextArea(parent), m_popup(new QFrame(this, Qt::ToolTip)), m_status(new QLabel(this)),
      m_list(new QListWidget(this))
{
    setAcceptRichText(false);
    setType("input");
    m_popup->setObjectName("mentionPopup");
    m_popup->installEventFilter(this);
    m_list->setObjectName("mentionSuggestionList");
    m_list->setFocusPolicy(Qt::NoFocus);
    m_list->setFrameShape(QFrame::NoFrame);
    m_status->setAlignment(Qt::AlignCenter);
    auto *layout = new QVBoxLayout(m_popup);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(0);
    layout->addWidget(m_list);
    layout->addWidget(m_status);
    m_status->hide();
    connect(m_list, &QListWidget::itemClicked, this, [this](QListWidgetItem *item) { choose(m_list->row(item)); });
    connect(this, &QTextEdit::textChanged, this, &EMention::syncSuggestions);
    connect(this, &QTextEdit::cursorPositionChanged, this, &EMention::syncSuggestions);
    connect(ETheme::instance(), &ETheme::changed, this, &EMention::syncSuggestions);
    qApp->installEventFilter(this);
}
QString EMention::text() const
{
    return toPlainText();
}
void EMention::setText(const QString &text)
{
    if (toPlainText() != text)
        setPlainText(text);
}
bool EMention::loading() const
{
    return m_loading;
}
bool EMention::dropdownVisible() const
{
    return m_popup->isVisible();
}
QVariantMap EMention::token() const
{
    const QString input = text();
    const int cursor    = textCursor().position();
    int position        = -1;
    QString prefix;
    for (const auto &candidate : m_prefixes)
    {
        if (candidate.isEmpty() || cursor < candidate.size())
            continue;
        const int found = input.lastIndexOf(candidate, cursor - candidate.size());
        if (found > position)
        {
            position = found;
            prefix   = candidate;
        }
    }
    return {{"position", position}, {"prefix", prefix}};
}
QString EMention::activePrefix() const
{
    return token().value("prefix").toString();
}
int EMention::mentionPosition() const
{
    return token().value("position").toInt();
}
QVariantList EMention::matches() const
{
    return m_matches;
}
QString EMention::optionLabel(const QVariant &option) const
{
    if (option.userType() != QMetaType::QVariantMap)
        return option.toString();
    const auto map   = option.toMap();
    const auto label = map.value(m_props.value("label", "label").toString());
    return label.isValid() ? label.toString() : map.value(m_props.value("value", "value").toString()).toString();
}
QString EMention::optionValue(const QVariant &option) const
{
    if (option.userType() != QMetaType::QVariantMap)
        return option.toString();
    const auto map   = option.toMap();
    const auto value = map.value(m_props.value("value", "value").toString());
    return value.isValid() ? value.toString() : optionLabel(option);
}
void EMention::setSuggestions(const QStringList &suggestions)
{
    QVariantList options;
    for (const auto &suggestion : suggestions)
        options.append(suggestion);
    setOptions(options);
}
void EMention::setOptions(const QVariantList &options)
{
    m_options = options;
    syncSuggestions();
}
void EMention::setProps(const QVariantMap &props)
{
    m_props = props;
    syncSuggestions();
}
void EMention::setPrefix(const QString &prefix)
{
    setPrefixes({prefix});
}
void EMention::setPrefixes(const QStringList &prefixes)
{
    m_prefixes = prefixes;
    syncSuggestions();
}
void EMention::setWhole(bool enabled)
{
    m_whole = enabled;
}
void EMention::setSplit(const QString &split)
{
    m_split = split;
}
void EMention::setLoading(bool loading)
{
    m_loading = loading;
    syncSuggestions();
}
void EMention::setFilterEnabled(bool enabled)
{
    m_filterEnabled = enabled;
    syncSuggestions();
}
void EMention::setFilterOption(std::function<bool(const QString &, const QVariant &)> filter)
{
    m_filter = std::move(filter);
    syncSuggestions();
}
void EMention::setCheckIsWhole(std::function<bool(const QString &, const QString &)> check)
{
    m_check = std::move(check);
}
void EMention::setOffset(int offset)
{
    m_offset = offset;
    positionPopup();
}
void EMention::setShowArrow(bool visible)
{
    m_showArrow = visible;
    m_popup->update();
}
void EMention::setPopupWidth(int width)
{
    m_popupWidth = qMax(0, width);
    positionPopup();
}
void EMention::setPopupMaxHeight(int height)
{
    m_popupMaxHeight = qMax(30, height);
    syncSuggestions();
}
void EMention::setFitInputWidth(bool enabled)
{
    m_fitWidth = enabled;
    positionPopup();
}
void EMention::setPlacement(const QString &placement)
{
    m_placement = placement;
    positionPopup();
}
void EMention::setType(const QString &type)
{
    const bool multiline = type == "textarea";
    setProperty("euiFieldRadius", multiline ? 0 : 4);
    setLineWrapMode(multiline ? QTextEdit::WidgetWidth : QTextEdit::NoWrap);
    setVerticalScrollBarPolicy(multiline ? Qt::ScrollBarAsNeeded : Qt::ScrollBarAlwaysOff);
    setRows(multiline ? 3 : 1);
    setAdaptiveHeight(multiline);
}
QSize EMention::sizeHint() const
{
    auto size = ETextArea::sizeHint();
    if (lineWrapMode() == QTextEdit::NoWrap)
        size.setHeight(EControlStyle::height(int(controlSize())));
    else
        size.setHeight(qMax(80, size.height()));
    return size;
}
void EMention::setOptionDelegate(QAbstractItemDelegate *delegate)
{
    if (delegate)
        m_list->setItemDelegate(delegate);
}
void EMention::setSlot(QPointer<QWidget> &slot, QWidget *widget, int position)
{
    if (slot == widget)
        return;
    if (slot)
    {
        m_popup->layout()->removeWidget(slot);
        slot->hide();
        slot->setParent(this);
    }
    slot = widget;
    if (widget)
    {
        widget->setParent(m_popup);
        qobject_cast<QVBoxLayout *>(m_popup->layout())->insertWidget(position, widget);
        widget->show();
    }
    syncSuggestions();
}
void EMention::setHeaderWidget(QWidget *widget)
{
    setSlot(m_header, widget, 0);
}
void EMention::setFooterWidget(QWidget *widget)
{
    setSlot(m_footer, widget, m_popup->layout()->count());
}
void EMention::setLoadingWidget(QWidget *widget)
{
    setSlot(m_loadingWidget, widget, m_header ? 2 : 1);
}
void EMention::syncSuggestions()
{
    if (m_choosing)
        return;
    const auto current   = token();
    const int position   = current.value("position").toInt();
    const QString prefix = current.value("prefix").toString();
    const QString query =
        position < 0 ? QString()
                     : text().mid(position + prefix.size(), textCursor().position() - position - prefix.size());
    if (m_lastPosition != position || m_lastQuery != query || m_lastPrefix != prefix)
    {
        m_lastPosition = position;
        m_lastQuery    = query;
        m_lastPrefix   = prefix;
        if (position >= 0 && !prefix.isEmpty())
            emit searched(query, prefix);
    }
    m_matches.clear();
    static const QRegularExpression whitespace("\\s");
    if (position >= 0 && !prefix.isEmpty() && !query.contains(whitespace))
    {
        for (const auto &option : m_options)
        {
            if (option.userType() != QMetaType::QString && option.userType() != QMetaType::QVariantMap)
                continue;
            const auto map = option.toMap();
            if (map.value(m_props.value("disabled", "disabled").toString()).toBool())
                continue;
            if (option.userType() == QMetaType::QVariantMap &&
                !map.contains(m_props.value("label", "label").toString()) &&
                !map.contains(m_props.value("value", "value").toString()))
                continue;
            bool match = !m_filterEnabled || optionLabel(option).contains(query, Qt::CaseInsensitive);
            if (m_filterEnabled && m_filter)
            {
                try
                {
                    match = m_filter(query, option);
                }
                catch (...)
                {
                    match = false;
                }
            }
            if (match)
                m_matches.append(option);
        }
    }
    const auto tokens = EControlStyle::tokens();
    m_list->setStyleSheet(QString("QListWidget{background:transparent;color:%1;border:0;}QListWidget::item{min-height:"
                                  "30px;padding:0 8px;}QListWidget::item:selected{background:%2;color:%1;}")
                              .arg(tokens.textRegular.name(), tokens.surfaceHover.name()));
    m_list->clear();
    for (const auto &option : m_matches)
    {
        auto *item = new QListWidgetItem(prefix + optionLabel(option), m_list);
        item->setData(Qt::UserRole, option);
    }
    m_list->setCurrentRow(m_matches.isEmpty() ? -1 : 0);
    m_list->setVisible(!m_loading && !m_matches.isEmpty());
    m_list->setFixedHeight(qMin(m_popupMaxHeight, qMax(30, int(m_matches.size()) * 30)));
    m_status->setText(EPickerFormats::text(this, m_loading ? "Loading" : "No matching results"));
    m_status->setVisible(m_loading ? !m_loadingWidget : m_matches.isEmpty());
    m_status->setFixedHeight(40);
    if (m_loadingWidget)
        m_loadingWidget->setVisible(m_loading);
    if (hasFocus() && position >= 0 && !query.contains(whitespace) && (!m_matches.isEmpty() || m_loading) &&
        isEnabled() && !isReadOnly())
        open();
    else
        close();
}
void EMention::positionPopup()
{
    if (!m_popup->isVisible())
        return;
    m_popup->setFixedWidth(m_fitWidth ? width() : qMax(width(), m_popupWidth));
    m_popup->adjustSize();
    const QRect cursor = cursorRect();
    QPoint point = viewport()->mapToGlobal(m_placement.startsWith("top") ? cursor.topLeft() : cursor.bottomLeft());
    point.ry() += m_placement.startsWith("top") ? -m_popup->height() - m_offset : m_offset;
    auto *screen = QGuiApplication::screenAt(point);
    if (!screen)
        screen = QGuiApplication::primaryScreen();
    if (screen)
    {
        const auto area = screen->availableGeometry();
        point.setX(qBound(area.left(), point.x(), qMax(area.left(), area.right() - m_popup->width() + 1)));
        point.setY(qBound(area.top(), point.y(), qMax(area.top(), area.bottom() - m_popup->height() + 1)));
    }
    m_popup->move(point);
}
void EMention::open()
{
    if (!isEnabled() || isReadOnly() || (m_matches.isEmpty() && !m_loading))
        return;
    const bool was = m_popup->isVisible();
    m_popup->show();
    positionPopup();
    if (!was)
        emit popupVisibleChanged(true);
}
void EMention::close()
{
    if (!m_popup->isVisible())
        return;
    m_popup->hide();
    m_list->setCurrentRow(-1);
    emit popupVisibleChanged(false);
}
bool EMention::choose(int index)
{
    if (!isEnabled() || isReadOnly() || m_loading || index < 0 || index >= m_matches.size())
        return false;
    const int position   = mentionPosition();
    const QString prefix = activePrefix();
    if (position < 0 || prefix.isEmpty())
        return false;
    const auto option   = m_matches.at(index);
    const QString input = text();
    int end             = textCursor().position();
    while (end < input.size() && !input.at(end).isSpace() &&
           (m_split.isEmpty() || input.mid(end, m_split.size()) != m_split))
        ++end;
    const QString after     = input.mid(end);
    const QString separator = !m_split.isEmpty() && after.startsWith(m_split) ? QString() : m_split;
    auto cursor             = textCursor();
    cursor.setPosition(position);
    cursor.setPosition(end, QTextCursor::KeepAnchor);
    m_choosing = true;
    cursor.insertText(prefix + optionValue(option) + separator);
    if (separator.isEmpty() && !m_split.isEmpty())
        cursor.setPosition(cursor.position() + m_split.size());
    setTextCursor(cursor);
    m_choosing = false;
    close();
    emit mentioned(optionValue(option));
    emit selected(option, prefix);
    return true;
}
bool EMention::removeWhole()
{
    if (!isEnabled() || isReadOnly() || (!m_whole && !m_check) || textCursor().hasSelection() ||
        textCursor().position() <= 0)
        return false;
    const int end  = textCursor().position();
    QString before = text().left(end);
    if (!m_split.isEmpty() && before.endsWith(m_split))
        before.chop(m_split.size());
    for (const auto &prefix : m_prefixes)
    {
        if (prefix.isEmpty())
            continue;
        const int position = before.lastIndexOf(prefix);
        if (position < 0)
            continue;
        const QString pattern = before.mid(position + prefix.size());
        if (pattern.isEmpty() || pattern.contains(QRegularExpression("\\s")))
            continue;
        bool allowed = false;
        if (m_check)
        {
            try
            {
                allowed = m_check(pattern, prefix);
            }
            catch (...)
            {
                allowed = false;
            }
        }
        else
            for (const auto &option : m_options)
                if (optionValue(option) == pattern)
                {
                    allowed = true;
                    break;
                }
        if (!allowed)
            continue;
        auto cursor = textCursor();
        cursor.setPosition(position);
        cursor.setPosition(end, QTextCursor::KeepAnchor);
        m_choosing = true;
        cursor.removeSelectedText();
        setTextCursor(cursor);
        m_choosing = false;
        close();
        emit wholeRemoved(pattern, prefix);
        return true;
    }
    return false;
}
void EMention::inputMethodEvent(QInputMethodEvent *event)
{
    m_composing = !event->preeditString().isEmpty();
    ETextArea::inputMethodEvent(event);
}
void EMention::keyPressEvent(QKeyEvent *event)
{
    if (m_composing)
    {
        ETextArea::keyPressEvent(event);
        return;
    }
    if (event->key() == Qt::Key_Backspace && removeWhole())
    {
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_Escape && dropdownVisible())
    {
        close();
        event->accept();
        return;
    }
    if ((event->key() == Qt::Key_Down || event->key() == Qt::Key_Up) && !m_matches.isEmpty())
    {
        const bool was = dropdownVisible();
        open();
        const int count = m_matches.size();
        m_list->setCurrentRow(was ? (m_list->currentRow() + (event->key() == Qt::Key_Down ? 1 : count - 1)) % count
                                  : 0);
        m_list->scrollToItem(m_list->currentItem());
        event->accept();
        return;
    }
    if ((event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) && dropdownVisible())
    {
        choose(m_list->currentRow());
        event->accept();
        return;
    }
    ETextArea::keyPressEvent(event);
}
void EMention::focusOutEvent(QFocusEvent *event)
{
    ETextArea::focusOutEvent(event);
    QTimer::singleShot(0,
                       this,
                       [this]
                       {
                           const auto *focus = QApplication::focusWidget();
                           if (!hasFocus() && (!focus || !m_popup->isAncestorOf(focus)))
                               close();
                       });
}
bool EMention::event(QEvent *event)
{
    const bool result = ETextArea::event(event);
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        close();
    if (event->type() == QEvent::Hide)
        close();
    return result;
}
bool EMention::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_popup && event->type() == QEvent::Paint)
    {
        QPainter painter(m_popup);
        painter.setRenderHint(QPainter::Antialiasing);
        const auto tokens = EControlStyle::tokens();
        EControlStyle::drawSurface(painter, m_popup->rect().adjusted(0, 0, -1, -1), 4, tokens.surface, tokens.border);
        if (m_showArrow)
        {
            const qreal y         = m_placement.startsWith("top") ? m_popup->height() - 1 : 1;
            const qreal direction = m_placement.startsWith("top") ? -1 : 1;
            painter.setPen(tokens.border);
            painter.setBrush(tokens.surface);
            QPolygonF arrow;
            arrow << QPointF(12, y + direction * 5) << QPointF(17, y) << QPointF(22, y + direction * 5);
            painter.drawPolygon(arrow);
        }
        return true;
    }
    if (event->type() == QEvent::MouseButtonPress && dropdownVisible())
    {
        auto *mouse = static_cast<QMouseEvent *>(event);
        if (!m_popup->frameGeometry().contains(mouse->globalPos()) &&
            !QRect(mapToGlobal(QPoint(0, 0)), size()).contains(mouse->globalPos()))
            close();
    }
    return ETextArea::eventFilter(object, event);
}
}
