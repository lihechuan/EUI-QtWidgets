#include <QEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QSignalBlocker>

#include "../../EIcons.h"
#include "EFormControls.h"
#include "EPickerFormats.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
ETimePicker::ETimePicker(QWidget *parent) : EInput(parent), m_end(0, 0), m_start(0, 0)
{
    setReadOnly(true);
    setClearable(true);
    setPrefixIcon(int(EIcons::IconType::CLOCK));
    setPlaceholderText(EConfigProvider::textFor(this, "SelectATime"));
    connect(this, &EInput::cleared, this, &ETimePicker::clearValue);
    connect(this,
            &EInput::editingFinished,
            this,
            [this]
            {
                if (!isReadOnly())
                    commitInput(text());
            });
    connect(ETheme::instance(), &ETheme::changed, this, &ETimePicker::refreshPopup);
}
QVariant ETimePicker::value() const
{
    return m_value;
}
bool ETimePicker::isRange() const
{
    return m_isRange;
}
QTime ETimePicker::time() const
{
    const auto values = EPickerFormats::list(m_value);
    return parseTime(values.isEmpty() ? m_value : values.first());
}
QString ETimePicker::canonicalFormat() const
{
    return m_showSeconds ? "HH:mm:ss" : "HH:mm";
}
QTime ETimePicker::parseTime(const QVariant &value) const
{
    for (const auto &empty : emptyValues())
        if (value == empty)
            return {};
    auto parsed = EPickerFormats::parse(value, m_valueFormat.isEmpty() ? canonicalFormat() : m_valueFormat, locale());
    if (!parsed.isValid())
        parsed = EPickerFormats::parse(value, canonicalFormat(), locale());
    return parsed.isValid() ? parsed.time() : QTime();
}
QString ETimePicker::encode(const QTime &time) const
{
    return EPickerFormats::format(
        QDateTime(QDate(2000, 1, 1), time), m_valueFormat.isEmpty() ? canonicalFormat() : m_valueFormat, locale());
}
void ETimePicker::setValue(const QVariant &value)
{
    const bool changed = m_value != value;
    m_value            = value;
    syncText();
    if (changed)
        emit valueChanged(value);
}
void ETimePicker::setTime(const QTime &time)
{
    if (time.isValid())
        setValue(encode(time));
}
void ETimePicker::setIsRange(bool range)
{
    m_isRange = range;
    updateGeometry();
    syncText();
    refreshPopup();
}
void ETimePicker::setShowSeconds(bool visible)
{
    m_showSeconds = visible;
    syncText();
    refreshPopup();
}
void ETimePicker::setSaveOnBlur(bool enabled)
{
    m_saveOnBlur = enabled;
}
void ETimePicker::setArrowControl(bool enabled)
{
    m_arrowControl = enabled;
    refreshPopup();
}
void ETimePicker::setFormat(const QString &format)
{
    m_format = format;
    syncText();
}
void ETimePicker::setDisplayFormat(const QString &format)
{
    setFormat(format);
}
void ETimePicker::setValueFormat(const QString &format)
{
    m_valueFormat = format;
    syncText();
}
void ETimePicker::setMinimumTime(const QTime &time)
{
    m_minimum = time;
    refreshPopup();
}
void ETimePicker::setMaximumTime(const QTime &time)
{
    m_maximum = time;
    refreshPopup();
}
void ETimePicker::setDefaultValue(const QVariant &value)
{
    m_defaultValue = value;
}
void ETimePicker::setValueOnClear(std::function<QVariant()> factory)
{
    setValueOnClear(QVariant::fromValue(std::move(factory)));
}
void ETimePicker::setValueOnClear(const QVariant &value)
{
    setProperty("euiOwnValueOnClear", true);
    m_valueOnClear = value;
}
void ETimePicker::setEmptyValues(const QVariantList &values)
{
    setProperty("euiOwnEmptyValues", true);
    m_emptyValues = values;
    syncText();
}
void ETimePicker::setRangeSeparator(const QString &separator)
{
    if (separator.isEmpty())
        return;
    m_rangeSeparator = separator;
    syncText();
}
void ETimePicker::setRangePlaceholders(const QString &start, const QString &end)
{
    setPlaceholderText(start + m_rangeSeparator + end);
}
void ETimePicker::setPlacement(const QString &placement)
{
    m_placement = placement;
    positionPopup();
}
void ETimePicker::setFallbackPlacements(const QStringList &placements)
{
    m_fallbacks = placements;
    positionPopup();
}
void ETimePicker::setRole(const QString &role)
{
    m_role = role;
    refreshPopup();
}
void ETimePicker::setComparingDate(const QVariant &date)
{
    m_comparingDate = date;
    refreshPopup();
}
void ETimePicker::setDisabledHours(std::function<QList<int>(const QString &, const QVariant &)> disabled)
{
    m_disabledHours = std::move(disabled);
    refreshPopup();
}
void ETimePicker::setDisabledMinutes(std::function<QList<int>(int, const QString &, const QVariant &)> disabled)
{
    m_disabledMinutes = std::move(disabled);
    refreshPopup();
}
void ETimePicker::setDisabledSeconds(std::function<QList<int>(int, int, const QString &, const QVariant &)> disabled)
{
    m_disabledSeconds = std::move(disabled);
    refreshPopup();
}
void ETimePicker::syncText()
{
    const auto values = m_value.userType() == QMetaType::QVariantList || m_value.userType() == QMetaType::QStringList
                            ? EPickerFormats::list(m_value)
                            : QVariantList{m_value};
    QStringList labels;
    for (const auto &value : values)
    {
        const auto time = parseTime(value);
        labels.append(time.isValid() ? EPickerFormats::format(QDateTime(QDate(2000, 1, 1), time),
                                                              m_format.isEmpty() ? canonicalFormat() : m_format,
                                                              locale())
                                     : QString());
    }
    setText(labels.join(m_rangeSeparator));
}
bool ETimePicker::isValidTime(const QVariant &value, const QString &which) const
{
    const auto time = parseTime(value);
    if (!time.isValid() || m_minimum.isValid() && time < m_minimum || m_maximum.isValid() && time > m_maximum)
        return false;
    const auto role = m_role.isEmpty() ? m_isRange ? which : QString() : m_role;
    try
    {
        return (!m_disabledHours || !m_disabledHours(role, m_comparingDate).contains(time.hour())) &&
               (!m_disabledMinutes || !m_disabledMinutes(time.hour(), role, m_comparingDate).contains(time.minute())) &&
               (!m_disabledSeconds ||
                !m_disabledSeconds(time.hour(), time.minute(), role, m_comparingDate).contains(time.second()));
    }
    catch (...)
    {
        return false;
    }
}
bool ETimePicker::choiceAllowed(int part, int number, const QString &which) const
{
    auto time        = which == "end" ? m_end : m_start;
    const auto role  = m_role.isEmpty() ? m_isRange ? which : QString() : m_role;
    const int hour   = part == 0 ? number : time.hour();
    const int minute = part == 1 ? number : time.minute();
    const int second = part == 2 ? number : time.second();
    try
    {
        if (m_disabledHours && m_disabledHours(role, m_comparingDate).contains(hour))
            return false;
        if (part > 0 && m_disabledMinutes && m_disabledMinutes(hour, role, m_comparingDate).contains(minute))
            return false;
        if (part > 1 && m_disabledSeconds && m_disabledSeconds(hour, minute, role, m_comparingDate).contains(second))
            return false;
    }
    catch (...)
    {
        return false;
    }
    const QTime first(hour, part > 0 ? minute : 0, part > 1 ? second : 0);
    const QTime last(hour, part > 0 ? minute : 59, part > 1 ? second : m_showSeconds ? 59 : 0);
    return first.isValid() && last.isValid() && (!m_minimum.isValid() || last >= m_minimum) &&
           (!m_maximum.isValid() || first <= m_maximum);
}
QTime ETimePicker::draftTime(const QString &which) const
{
    const auto time = which == "end" ? m_end : m_start;
    return m_showSeconds ? time : QTime(time.hour(), time.minute());
}
bool ETimePicker::setDraft(int part, int number, const QString &which, int direction)
{
    if (part < 0 || part > 2 || !isEnabled())
        return false;
    const int limit = part == 0 ? 24 : 60;
    while (number >= 0 && number < limit && !choiceAllowed(part, number, which))
    {
        if (!direction)
            return false;
        number += direction < 0 ? -1 : 1;
    }
    if (number < 0 || number >= limit)
        return false;
    auto &time = which == "end" ? m_end : m_start;
    time =
        QTime(part == 0 ? number : time.hour(), part == 1 ? number : time.minute(), part == 2 ? number : time.second());
    refreshPopup();
    return true;
}
bool ETimePicker::draftValid() const
{
    return isValidTime(draftTime(), "start") &&
           (!m_isRange || isValidTime(draftTime("end"), "end") && draftTime("end") >= draftTime());
}
bool ETimePicker::selectTime(const QVariant &value)
{
    if (!isEnabled() || !isValidTime(value))
        return false;
    setValue(encode(parseTime(value)));
    emit picked(m_value);
    emit changed(m_value);
    close();
    return true;
}
bool ETimePicker::selectRange(const QVariant &start, const QVariant &end)
{
    const auto first = parseTime(start), last = parseTime(end);
    if (!isEnabled() || !m_isRange || !isValidTime(start, "start") || !isValidTime(end, "end") || last < first)
        return false;
    setValue(QVariantList{encode(first), encode(last)});
    emit picked(m_value);
    emit changed(m_value);
    close();
    return true;
}
bool ETimePicker::confirm()
{
    return m_isRange ? selectRange(draftTime(), draftTime("end")) : selectTime(draftTime());
}
bool ETimePicker::commitInput(const QString &input)
{
    if (!isEnabled() || isReadOnly())
        return false;
    if (input.trimmed().isEmpty())
    {
        clearValue();
        return true;
    }
    const auto parts = m_isRange ? input.trimmed().split(m_rangeSeparator) : QStringList{input.trimmed()};
    QList<QTime> times;
    for (const auto &part : parts)
    {
        const auto date =
            EPickerFormats::parse(part.trimmed(), m_format.isEmpty() ? canonicalFormat() : m_format, locale());
        if (!date.isValid())
        {
            emit inputRejected(input);
            syncText();
            return false;
        }
        times.append(date.time());
    }
    const bool valid = m_isRange ? times.size() == 2 && selectRange(times.first(), times.last())
                                 : times.size() == 1 && selectTime(times.first());
    if (!valid)
    {
        emit inputRejected(input);
        syncText();
    }
    return valid;
}
void ETimePicker::clearValue()
{
    QVariant next;
    const QPointer<ETimePicker> guard(this);
    if (!EConfigProvider::resolveValueOnClear(valueOnClear(), next) || !guard)
        return;
    setValue(next.isValid() ? next : m_isRange ? QVariant(QVariantList()) : QVariant(QString()));
    if (guard)
        emit changed(m_value);
}
void ETimePicker::ensurePopup()
{
    if (m_popup)
        return;
    m_popup = new QFrame(this, Qt::Popup);
    m_popup->setObjectName("timePickerPopup");
    m_popup->setAttribute(Qt::WA_DontShowOnScreen, testAttribute(Qt::WA_DontShowOnScreen));
    m_popup->installEventFilter(this);
    auto *box  = new QVBoxLayout(m_popup);
    auto *rows = new QHBoxLayout;
    box->addLayout(rows);
    for (int side = 0; side < 2; ++side)
    {
        auto *row = new QWidget(m_popup);
        row->setObjectName(side == 0 ? "startTimeColumns" : "endTimeColumns");
        auto *layout = new QHBoxLayout(row);
        layout->setContentsMargins(0, 0, 0, 0);
        rows->addWidget(row);
        for (int part = 0; part < 3; ++part)
        {
            auto *column = new QWidget(row);
            auto *stack  = new QVBoxLayout(column);
            stack->setContentsMargins(0, 0, 0, 0);
            auto *label = new QLabel(part == 0 ? tr("Hour") : part == 1 ? tr("Minute") : tr("Second"), column);
            label->setAlignment(Qt::AlignCenter);
            stack->addWidget(label);
            auto *spin = new QSpinBox(column);
            spin->setRange(0, part == 0 ? 23 : 59);
            stack->addWidget(spin);
            auto *list = new QListWidget(column);
            list->setObjectName(QString("timeColumn%1%2").arg(side).arg(part));
            list->setFixedSize(80, 160);
            list->installEventFilter(this);
            list->setProperty("spin", QVariant::fromValue<QObject *>(spin));
            stack->addWidget(list);
            layout->addWidget(column);
            m_columns.append(list);
            const QString which = side == 0 ? "start" : "end";
            connect(list,
                    &QListWidget::itemClicked,
                    this,
                    [this, part, which](QListWidgetItem *item)
                    {
                        if (!m_refreshing && item && item->flags().testFlag(Qt::ItemIsEnabled))
                            setDraft(part, item->data(Qt::UserRole).toInt(), which);
                    });
            connect(spin,
                    QOverload<int>::of(&QSpinBox::valueChanged),
                    this,
                    [this, part, which](int value)
                    {
                        if (m_refreshing)
                            return;
                        const auto time = draftTime(which);
                        const int old   = part == 0 ? time.hour() : part == 1 ? time.minute() : time.second();
                        if (!setDraft(part, value, which, value < old ? -1 : 1))
                            refreshPopup();
                    });
        }
    }
    auto *footer = new QHBoxLayout;
    auto *cancel = new EButton(EConfigProvider::textFor(this, "Cancel"), m_popup);
    cancel->setObjectName("timePickerCancel");
    m_confirm = new EButton(EConfigProvider::textFor(this, "Confirm"), m_popup);
    footer->addStretch();
    footer->addWidget(cancel);
    footer->addWidget(m_confirm);
    box->addLayout(footer);
    connect(cancel, &EButton::clicked, this, &ETimePicker::close);
    connect(m_confirm, &EButton::clicked, this, &ETimePicker::confirm);
}
void ETimePicker::refreshPopup()
{
    if (!m_popup || m_refreshing)
        return;
    m_refreshing      = true;
    const auto tokens = EControlStyle::tokens();
    m_confirm->setText(EPickerFormats::text(this, "Confirm"));
    if (auto *cancel = m_popup->findChild<EButton *>("timePickerCancel"))
        cancel->setText(EPickerFormats::text(this, "Cancel"));
    int titleIndex = 0;
    for (auto *label : m_popup->findChildren<QLabel *>())
    {
        const int part = titleIndex++ % 3;
        label->setText(EPickerFormats::text(this, part == 0 ? "Hour" : part == 1 ? "Minute" : "Second"));
    }
    m_popup->setStyleSheet(
        QString("QFrame#timePickerPopup {background:%1;border:1px solid %2;border-radius:4px;}"
                "QListWidget {background:%1;color:%3;border:0;}QListWidget::item {min-height:28px;}"
                "QListWidget::item:disabled {color:%4;}")
            .arg(tokens.surface.name(), tokens.border.name(), tokens.textRegular.name(), tokens.textDisabled.name()));
    for (int index = 0; index < m_columns.size(); ++index)
    {
        auto *list     = m_columns.at(index);
        const int side = index / 3, part = index % 3;
        const auto which = side == 0 ? "start" : "end";
        const auto time  = draftTime(which);
        const int value  = part == 0 ? time.hour() : part == 1 ? time.minute() : time.second();
        list->parentWidget()->setVisible((side == 0 || m_isRange) && (part < 2 || m_showSeconds));
        list->parentWidget()->parentWidget()->setVisible(side == 0 || m_isRange);
        list->clear();
        for (int number = 0; number < (part == 0 ? 24 : 60); ++number)
        {
            auto *item = new QListWidgetItem(QString::number(number).rightJustified(2, '0'), list);
            item->setData(Qt::UserRole, number);
            if (!choiceAllowed(part, number, which))
                item->setFlags(Qt::NoItemFlags);
        }
        list->setCurrentRow(value);
        list->scrollToItem(list->currentItem(), QAbstractItemView::PositionAtCenter);
        auto *spin = qobject_cast<QSpinBox *>(list->property("spin").value<QObject *>());
        spin->setValue(value);
        spin->setVisible(m_arrowControl);
        list->setVisible(!m_arrowControl);
    }
    m_confirm->setEnabled(draftValid());
    m_refreshing = false;
    if (m_popup->isVisible())
    {
        m_popup->adjustSize();
        positionPopup();
    }
}
void ETimePicker::positionPopup()
{
    if (m_popup)
        EPickerFormats::position(this, m_popup, m_placement, m_fallbacks);
}
void ETimePicker::open()
{
    if (!isEnabled())
        return;
    const auto values   = EPickerFormats::list(m_value);
    const auto defaults = EPickerFormats::list(m_defaultValue);
    m_start             = parseTime(values.isEmpty() ? m_value : values.first());
    if (!m_start.isValid())
        m_start = parseTime(defaults.isEmpty() ? m_defaultValue : defaults.first());
    if (!m_start.isValid())
        m_start = QTime(0, 0);
    m_end = parseTime(values.size() > 1 ? values.last() : m_value);
    if (!m_end.isValid())
        m_end = parseTime(defaults.size() > 1 ? defaults.last() : m_defaultValue);
    if (!m_end.isValid())
        m_end = m_start;
    ensurePopup();
    refreshPopup();
    m_popup->adjustSize();
    positionPopup();
    m_popup->show();
    emit popupVisibleChanged(true);
}
void ETimePicker::close()
{
    if (m_popup)
        m_popup->hide();
}
QSize ETimePicker::sizeHint() const
{
    auto hint = EInput::sizeHint();
    hint.setWidth(m_isRange ? 320 : 220);
    return hint;
}
void ETimePicker::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isEnabled())
    {
        if (clearable() && !text().isEmpty() && event->pos().x() > width() - 34)
        {
            clearValue();
            return;
        }
        if (isReadOnly() || event->pos().x() < 34)
        {
            setFocus();
            open();
            return;
        }
    }
    EInput::mousePressEvent(event);
}
void ETimePicker::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Down ||
        isReadOnly() && (event->key() == Qt::Key_Return || event->key() == Qt::Key_Space))
    {
        open();
        event->accept();
        return;
    }
    if (!isReadOnly() && (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter))
    {
        commitInput(text());
        event->accept();
        return;
    }
    EInput::keyPressEvent(event);
}
bool ETimePicker::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_popup && event->type() == QEvent::Hide)
        emit popupVisibleChanged(false);
    if (event->type() == QEvent::KeyPress)
    {
        const auto key = static_cast<QKeyEvent *>(event)->key();
        if (key == Qt::Key_Escape)
        {
            close();
            setFocus();
            return true;
        }
        if (key == Qt::Key_Return || key == Qt::Key_Enter)
        {
            confirm();
            return true;
        }
        const int column = m_columns.indexOf(qobject_cast<QListWidget *>(object));
        if (column >= 0 && (key == Qt::Key_Up || key == Qt::Key_Down))
        {
            const auto time     = draftTime(column < 3 ? "start" : "end");
            const int part      = column % 3;
            const int value     = part == 0 ? time.hour() : part == 1 ? time.minute() : time.second();
            const int direction = key == Qt::Key_Up ? -1 : 1;
            setDraft(part, value + direction, column < 3 ? "start" : "end", direction);
            return true;
        }
    }
    return EInput::eventFilter(object, event);
}
bool ETimePicker::event(QEvent *event)
{
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        close();
    if (event->type() == QEvent::LocaleChange)
    {
        syncText();
        refreshPopup();
    }
    if (event->type() == QEvent::FocusOut && m_saveOnBlur && !m_value.isValid() && (!m_popup || !m_popup->isVisible()))
        selectTime(QTime::currentTime());
    return EInput::event(event);
}
QVariant ETimePicker::valueOnClear() const
{
    return property("euiOwnValueOnClear").toBool() ? m_valueOnClear
                                                   : EConfigProvider::valueFor(this, "valueOnClear", m_valueOnClear);
}
QVariantList ETimePicker::emptyValues() const
{
    return property("euiOwnEmptyValues").toBool()
               ? m_emptyValues
               : EConfigProvider::valueFor(this, "emptyValues", m_emptyValues).toList();
}
}
