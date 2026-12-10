#include <QEvent>
#include <QKeyEvent>
#include <QMouseEvent>

#include "../../EIcons.h"
#include "EFormControls.h"
#include "EPickerFormats.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EDatePicker::EDatePicker(QWidget *parent) : EDatePicker(false, parent)
{
}
EDateTimePicker::EDateTimePicker(QWidget *parent) : EDatePicker(true, parent)
{
}
EDatePicker::EDatePicker(bool dateTime, QWidget *parent)
    : EInput(parent), m_now(new EButton(EConfigProvider::textFor(this, "Now"), this)),
      m_popup(new QFrame(this, Qt::Popup)), m_footer(new QWidget(m_popup)),
      m_confirm(new EButton(EConfigProvider::textFor(this, "Confirm"), m_footer)), m_endTime(new ETimePicker(m_popup)),
      m_shortcutRow(new QWidget(m_popup)), m_dateTime(dateTime), m_startTime(new ETimePicker(m_popup)),
      m_panel(new EDatePickerPanel(m_popup)), m_endPanel(new EDatePickerPanel(m_popup))
{
    m_startDate = new EInput(m_popup);
    m_endDate   = new EInput(m_popup);
    setReadOnly(true);
    setClearable(true);
    setPrefixIcon(int(EIcons::IconType::CALENDAR));
    setPlaceholderText(EConfigProvider::textFor(this, dateTime ? "SelectADateAndTime" : "SelectADate"));
    m_popup->setObjectName(dateTime ? "dateTimePickerPopup" : "datePickerPopup");
    m_popup->installEventFilter(this);
    auto *box = new QVBoxLayout(m_popup);
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(8);
    auto *shortcuts = new QHBoxLayout(m_shortcutRow);
    shortcuts->setContentsMargins(8, 6, 8, 0);
    box->addWidget(m_shortcutRow);
    auto *panels = new QHBoxLayout;
    panels->setContentsMargins(0, 0, 0, 0);
    panels->setSpacing(0);
    panels->addWidget(m_panel);
    panels->addWidget(m_endPanel);
    box->addLayout(panels);
    auto *times = new QHBoxLayout;
    times->setContentsMargins(8, 0, 8, 0);
    for (int side = 0; side < 2; ++side)
    {
        auto *date   = side == 0 ? m_startDate : m_endDate;
        auto *time   = side == 0 ? m_startTime : m_endTime;
        auto *column = new QVBoxLayout;
        column->addWidget(date);
        column->addWidget(time);
        times->addLayout(column);
        date->setObjectName(side == 0 ? "dateTimeStartDate" : "dateTimeEndDate");
        connect(date,
                &EInput::editingFinished,
                this,
                [this, date, side]
                {
                    if (side && !isRange())
                        return;
                    const auto parsed = EPickerFormats::parse(date->text(), m_dateFormat, locale()).date();
                    if (!parsed.isValid() || !m_panel->dateAllowed(parsed))
                    {
                        emit inputRejected(date->text());
                        syncDraftEditors();
                        return;
                    }
                    auto values = isRange() ? EPickerFormats::list(m_draft) : QVariantList{m_draft};
                    while (values.size() < (isRange() ? 2 : 1))
                        values.append(QString());
                    values[side] = m_panel->valueFor(parsed);
                    panelSelection(m_panel, isRange() ? QVariant(values) : values.first(), false);
                    (side == 0 ? m_panel : m_endPanel)->setView(parsed);
                });
    }
    box->addLayout(times);
    auto *footer = new QHBoxLayout(m_footer);
    footer->setContentsMargins(8, 0, 8, 8);
    footer->addWidget(m_now);
    footer->addStretch();
    footer->addWidget(m_confirm);
    box->addWidget(m_footer);
    m_startTime->setObjectName("dateTimeStart");
    m_endTime->setObjectName("dateTimeEnd");
    m_startTime->setRole("start");
    m_endTime->setRole("end");
    for (auto *panel : {m_panel, m_endPanel})
    {
        panel->setShowFooter(false);
        panel->setFixedView(true);
        connect(panel,
                &EDatePickerPanel::picked,
                this,
                [this, panel](const QVariant &value) { panelSelection(panel, value, true); });
        connect(panel,
                &EDatePickerPanel::calendarChanged,
                this,
                [this, panel](const QVariant &value) { panelSelection(panel, value, false); });
        connect(panel,
                &EDatePickerPanel::panelChanged,
                this,
                [this, panel](const QDate &date, const QString &mode) { linkPanels(panel, date, mode); });
    }
    connect(m_confirm, &EButton::clicked, this, &EDatePicker::confirm);
    connect(m_now,
            &EButton::clicked,
            this,
            [this]
            {
                const auto now = QDateTime::currentDateTime();
                if (m_dateTime)
                {
                    if (isRange())
                        selectDateTimeRange(now, now);
                    else
                        selectDateTime(now);
                }
                else
                    commitDate(isRange() || multiple() ? QVariant(QVariantList{now.date(), now.date()})
                                                       : QVariant(now.date()));
            });
    connect(this, &EInput::cleared, this, &EDatePicker::clearValue);
    connect(this,
            &EInput::editingFinished,
            this,
            [this]
            {
                if (!isReadOnly())
                    commitInput(text());
            });
    connect(ETheme::instance(), &ETheme::changed, this, &EDatePicker::refreshPopup);
    refreshPopup();
}
QVariant EDatePicker::value() const
{
    return m_value;
}
QString EDatePicker::type() const
{
    return m_type;
}
bool EDatePicker::isRange() const
{
    return m_type.contains("range");
}
bool EDatePicker::multiple() const
{
    return QStringList{"dates", "months", "years", "quarters"}.contains(m_type);
}
EDatePickerPanel *EDatePicker::panel() const
{
    return m_panel;
}
EDatePickerPanel *EDatePicker::endPanel() const
{
    return m_endPanel;
}
QString EDatePicker::canonicalFormat() const
{
    return m_dateTime                     ? "YYYY-MM-DD HH:mm:ss"
           : m_type.startsWith("year")    ? "YYYY"
           : m_type.startsWith("month")   ? "YYYY-MM"
           : m_type.startsWith("quarter") ? "YYYY-[Q]Q"
                                          : "YYYY-MM-DD";
}
QDateTime EDatePicker::parseValue(const QVariant &value) const
{
    for (const auto &empty : emptyValues())
        if (empty == value)
            return {};
    auto date = EPickerFormats::parse(value, m_valueFormat.isEmpty() ? canonicalFormat() : m_valueFormat, locale());
    if (!date.isValid())
        date = EPickerFormats::parse(value, canonicalFormat(), locale());
    return date;
}
QString EDatePicker::encode(const QDateTime &date) const
{
    return EPickerFormats::format(date, m_valueFormat.isEmpty() ? canonicalFormat() : m_valueFormat, locale());
}
QDate EDatePicker::date() const
{
    return dateTime().date();
}
QDateTime EDatePicker::dateTime() const
{
    const auto values = EPickerFormats::list(m_value);
    return parseValue(values.isEmpty() ? m_value : values.first());
}
void EDatePicker::setDate(const QDate &date)
{
    if (date.isValid())
        setValue(encode(QDateTime(date, QTime(0, 0))));
}
void EDatePicker::setDateTime(const QDateTime &date)
{
    if (date.isValid())
        setValue(encode(date));
}
void EDatePicker::setValue(const QVariant &value)
{
    const bool changed = m_value != value;
    m_value            = value;
    syncText();
    if (changed)
        emit valueChanged(value);
}
void EDatePicker::syncText()
{
    const auto values = m_value.userType() == QMetaType::QVariantList || m_value.userType() == QMetaType::QStringList
                            ? EPickerFormats::list(m_value)
                            : QVariantList{m_value};
    QStringList labels;
    for (const auto &value : values)
        labels.append(
            EPickerFormats::format(parseValue(value), m_format.isEmpty() ? canonicalFormat() : m_format, locale()));
    setText(labels.join(isRange() ? m_rangeSeparator : ", "));
}
void EDatePicker::setType(const QString &type)
{
    m_panel->setType(type);
    if (m_panel->type() != type)
        return;
    m_type = type;
    m_endPanel->setType(type);
    syncText();
    refreshPopup();
    updateGeometry();
}
void EDatePicker::setIsRange(bool range)
{
    setType(range ? "daterange" : "date");
}
void EDatePicker::setShowNow(bool visible)
{
    m_showNow = visible;
    refreshPopup();
}
void EDatePicker::setShowFooter(bool visible)
{
    m_showFooter = visible;
    refreshPopup();
}
void EDatePicker::setShowConfirm(bool visible)
{
    m_showConfirm = visible;
    refreshPopup();
}
void EDatePicker::setSinglePanel(bool single)
{
    m_singlePanel = single;
    refreshPopup();
}
void EDatePicker::setUnlinkPanels(bool unlinked)
{
    m_unlinkPanels = unlinked;
}
void EDatePicker::setShowWeekNumber(bool visible)
{
    m_panel->setShowWeekNumber(visible);
    m_endPanel->setShowWeekNumber(visible);
}
void EDatePicker::setAutomaticDropdown(bool enabled)
{
    m_automaticDropdown = enabled;
}
void EDatePicker::setFormat(const QString &format)
{
    m_format = format;
    syncText();
}
void EDatePicker::setValueFormat(const QString &format)
{
    m_valueFormat = format;
    syncText();
}
void EDatePicker::setDisplayFormat(const QString &format)
{
    setFormat(format);
}
void EDatePicker::setDateFormat(const QString &format)
{
    m_dateFormat = format;
    syncDraftEditors();
}
void EDatePicker::setArrowControl(bool enabled)
{
    m_startTime->setArrowControl(enabled);
    m_endTime->setArrowControl(enabled);
}
void EDatePicker::setTimeFormat(const QString &format)
{
    m_timeFormat = format;
    m_startTime->setFormat(format);
    m_endTime->setFormat(format);
}
void EDatePicker::setMinimumDate(const QDate &date)
{
    m_panel->setMinimumDate(date);
    m_endPanel->setMinimumDate(date);
}
void EDatePicker::setMaximumDate(const QDate &date)
{
    m_panel->setMaximumDate(date);
    m_endPanel->setMaximumDate(date);
}
void EDatePicker::setMinimumTime(const QTime &time)
{
    m_startTime->setMinimumTime(time);
    m_endTime->setMinimumTime(time);
}
void EDatePicker::setMaximumTime(const QTime &time)
{
    m_startTime->setMaximumTime(time);
    m_endTime->setMaximumTime(time);
}
void EDatePicker::setDefaultValue(const QVariant &value)
{
    m_defaultValue = value;
}
void EDatePicker::setDefaultTime(const QVariant &value)
{
    m_defaultTime = value;
}
void EDatePicker::setValueOnClear(std::function<QVariant()> factory)
{
    setValueOnClear(QVariant::fromValue(std::move(factory)));
}
void EDatePicker::setValueOnClear(const QVariant &value)
{
    setProperty("euiOwnValueOnClear", true);
    m_valueOnClear = value;
}
void EDatePicker::setEmptyValues(const QVariantList &values)
{
    setProperty("euiOwnEmptyValues", true);
    m_emptyValues = values;
    syncText();
}
void EDatePicker::setRangeSeparator(const QString &separator)
{
    if (separator.isEmpty())
        return;
    m_rangeSeparator = separator;
    syncText();
}
void EDatePicker::setRangePlaceholders(const QString &start, const QString &end)
{
    setPlaceholderText(start + m_rangeSeparator + end);
}
void EDatePicker::setPlacement(const QString &placement)
{
    m_placement = placement;
    positionPopup();
}
void EDatePicker::setFallbackPlacements(const QStringList &placements)
{
    m_fallbacks = placements;
    positionPopup();
}
void EDatePicker::setShortcuts(const QVariantList &shortcuts)
{
    m_shortcuts  = shortcuts;
    auto *layout = m_shortcutRow->layout();
    while (auto *item = layout->takeAt(0))
    {
        delete item->widget();
        delete item;
    }
    for (const auto &entry : shortcuts)
    {
        const auto shortcut = entry.toMap();
        auto *button        = new ETextButton(shortcut.value("text").toString(), m_shortcutRow);
        layout->addWidget(button);
        connect(button,
                &EButton::clicked,
                this,
                [this, shortcut]
                {
                    const auto value = shortcut.value("value");
                    if (m_dateTime)
                    {
                        const auto values = EPickerFormats::list(value);
                        if (isRange() && values.size() == 2)
                            selectDateTimeRange(values.first(), values.last());
                        else
                            selectDateTime(value);
                    }
                    else
                    {
                        QVariantList canonical;
                        for (const auto &value :
                             EPickerFormats::list(value).isEmpty() ? QVariantList{value} : EPickerFormats::list(value))
                            canonical.append(m_panel->valueFor(parseValue(value).date()));
                        commitDate(isRange() || multiple() ? QVariant(canonical) : canonical.value(0));
                    }
                });
    }
    refreshPopup();
}
void EDatePicker::setDisabledDate(std::function<bool(const QDate &)> disabled)
{
    m_panel->setDisabledDate(disabled);
    m_endPanel->setDisabledDate(std::move(disabled));
}
void EDatePicker::setDisabledHours(std::function<QList<int>(const QString &, const QVariant &)> disabled)
{
    m_startTime->setDisabledHours(disabled);
    m_endTime->setDisabledHours(std::move(disabled));
}
void EDatePicker::setDisabledMinutes(std::function<QList<int>(int, const QString &, const QVariant &)> disabled)
{
    m_startTime->setDisabledMinutes(disabled);
    m_endTime->setDisabledMinutes(std::move(disabled));
}
void EDatePicker::setDisabledSeconds(std::function<QList<int>(int, int, const QString &, const QVariant &)> disabled)
{
    m_startTime->setDisabledSeconds(disabled);
    m_endTime->setDisabledSeconds(std::move(disabled));
}
void EDatePicker::setCellDelegate(std::function<QWidget *(const QDate &, bool, bool, QWidget *)> factory)
{
    m_panel->setCellDelegate(factory);
    m_endPanel->setCellDelegate(std::move(factory));
}
bool EDatePicker::commitValues(const QList<QDateTime> &dates)
{
    if (!isEnabled() || (isRange() && dates.size() != 2) || (!isRange() && !multiple() && dates.size() != 1))
        return false;
    QVariantList encoded;
    for (int index = 0; index < dates.size(); ++index)
    {
        const auto date = dates.at(index);
        if (!date.isValid() || !m_panel->periodDate(date.date()).isValid() ||
            m_dateTime && !isValidDateTime(date, index == 0 ? "start" : "end"))
            return false;
        encoded.append(encode(date));
    }
    if (isRange() && dates.last() < dates.first())
        return false;
    setValue(isRange() || multiple() ? QVariant(encoded) : encoded.first());
    emit picked(m_value);
    emit changed(m_value);
    if (!multiple() || !m_showConfirm)
        close();
    return true;
}
bool EDatePicker::commitDate(const QVariant &value)
{
    const auto values = value.userType() == QMetaType::QVariantList || value.userType() == QMetaType::QStringList
                            ? EPickerFormats::list(value)
                            : QVariantList{value};
    QList<QDateTime> dates;
    for (int index = 0; index < values.size(); ++index)
    {
        const auto date = m_panel->parseDate(values.at(index));
        if (!date.isValid())
            return false;
        const auto defaults = EPickerFormats::list(m_defaultTime);
        auto clock =
            EPickerFormats::parse(defaults.isEmpty() ? m_defaultTime : defaults.value(index), "HH:mm:ss", locale())
                .time();
        if (!clock.isValid() || !isRange())
            clock = QTime(0, 0);
        dates.append(QDateTime(date, clock));
    }
    return commitValues(dates);
}
bool EDatePicker::selectDateTime(const QVariant &value)
{
    return commitValues({parseValue(value)});
}
bool EDatePicker::selectDateTimeRange(const QVariant &start, const QVariant &end)
{
    return isRange() && commitValues({parseValue(start), parseValue(end)});
}
bool EDatePicker::isValidDateTime(const QVariant &value, const QString &role) const
{
    const auto date = parseValue(value);
    auto *time      = role == "end" ? m_endTime : m_startTime;
    time->setComparingDate(date.date());
    return date.isValid() && m_panel->dateAllowed(date.date()) && time->isValidTime(date.time(), role);
}
bool EDatePicker::confirm()
{
    if (multiple() && !m_dateTime)
    {
        close();
        return true;
    }
    if (!m_dateTime)
        return commitDate(m_draft);
    const auto values =
        m_draft.userType() == QMetaType::QVariantList ? EPickerFormats::list(m_draft) : QVariantList{m_draft};
    if (values.size() != (isRange() ? 2 : 1))
        return false;
    QList<QDateTime> dates;
    for (int index = 0; index < values.size(); ++index)
        dates.append(
            QDateTime(m_panel->parseDate(values.at(index)), index == 0 ? m_startTime->time() : m_endTime->time()));
    return commitValues(dates);
}
bool EDatePicker::commitInput(const QString &input)
{
    if (!isEnabled() || isReadOnly())
        return false;
    if (input.trimmed().isEmpty())
    {
        clearValue();
        return true;
    }
    const auto parts = isRange()    ? input.trimmed().split(m_rangeSeparator)
                       : multiple() ? input.trimmed().split(',')
                                    : QStringList{input.trimmed()};
    QList<QDateTime> dates;
    for (const auto &part : parts)
    {
        auto date = EPickerFormats::parse(part.trimmed(), m_format.isEmpty() ? canonicalFormat() : m_format, locale());
        if (!date.isValid())
        {
            emit inputRejected(input);
            syncText();
            return false;
        }
        if (m_type == "week")
            date.setDate(date.date().addDays(1 - date.date().dayOfWeek()));
        dates.append(date);
    }
    const bool valid = commitValues(dates);
    if (!valid)
    {
        emit inputRejected(input);
        syncText();
    }
    return valid;
}
void EDatePicker::clearValue()
{
    QVariant next;
    const QPointer<EDatePicker> guard(this);
    if (!EConfigProvider::resolveValueOnClear(valueOnClear(), next) || !guard)
        return;
    setValue(next.isValid() ? next : isRange() || multiple() ? QVariant(QVariantList()) : QVariant(QString()));
    if (!guard)
        return;
    m_draft = m_value;
    m_panel->setValue(m_draft);
    m_endPanel->setValue(m_draft);
    emit changed(m_value);
}
void EDatePicker::panelSelection(EDatePickerPanel *source, const QVariant &value, bool picked)
{
    if (m_linking)
        return;
    m_linking   = true;
    m_draft     = value;
    auto *other = source == m_panel ? m_endPanel : m_panel;
    other->setValue(value);
    m_linking = false;
    syncDraftEditors();
    emit calendarChanged(value);
    if (picked && !m_dateTime)
        commitDate(value);
    if (picked && m_dateTime && !m_showConfirm)
        confirm();
}
void EDatePicker::linkPanels(EDatePickerPanel *source, const QDate &date, const QString &mode)
{
    if (m_linking)
        return;
    m_linking = true;
    if (isRange() && !m_singlePanel && !m_unlinkPanels)
    {
        auto *other = source == m_panel ? m_endPanel : m_panel;
        const int step =
            m_type.startsWith("year") || m_type.startsWith("month") || m_type.startsWith("quarter") ? 12 : 1;
        other->setView(date.addMonths(source == m_panel ? step : -step));
        other->setViewMode(mode);
    }
    m_linking = false;
    emit viewChanged(date, mode);
}
void EDatePicker::refreshPopup()
{
    if (!m_popup)
        return;
    const auto tokens = EControlStyle::tokens();
    m_now->setText(EPickerFormats::text(this, "Now"));
    m_confirm->setText(EPickerFormats::text(this, "Confirm"));
    m_popup->setStyleSheet(QString("QFrame#%1 {background:%2;border:1px solid %3;border-radius:4px;}")
                               .arg(m_popup->objectName(), tokens.surface.name(), tokens.border.name()));
    m_shortcutRow->setVisible(!m_shortcuts.isEmpty());
    m_footer->setVisible(m_showFooter);
    m_now->setVisible(m_showNow);
    m_confirm->setVisible(m_showConfirm);
    m_endPanel->setVisible(isRange() && !m_singlePanel);
    m_startTime->setVisible(m_dateTime);
    m_endTime->setVisible(m_dateTime && isRange());
    m_startDate->setVisible(m_dateTime);
    m_endDate->setVisible(m_dateTime && isRange());
    m_panel->setFixedWidth(300);
    m_endPanel->setFixedWidth(300);
    if (m_popup->isVisible())
    {
        m_popup->adjustSize();
        positionPopup();
    }
}
void EDatePicker::positionPopup()
{
    if (m_popup)
        EPickerFormats::position(this, m_popup, m_placement, m_fallbacks);
}
void EDatePicker::open()
{
    if (!isEnabled())
        return;
    m_popup->setAttribute(Qt::WA_DontShowOnScreen, testAttribute(Qt::WA_DontShowOnScreen));
    const auto values =
        m_value.userType() == QMetaType::QVariantList ? EPickerFormats::list(m_value) : QVariantList{m_value};
    const auto defaults = EPickerFormats::list(m_defaultValue);
    QList<QDateTime> dates;
    QVariantList canonical;
    for (int index = 0; index < (isRange() ? 2 : 1); ++index)
    {
        auto date           = parseValue(values.value(index));
        const bool selected = date.isValid();
        if (!date.isValid())
            date = parseValue(defaults.isEmpty() ? m_defaultValue : defaults.value(index));
        if (!date.isValid())
        {
            const auto raw = defaults.isEmpty() ? m_defaultValue : defaults.value(index);
            date           = EPickerFormats::parse(raw, "YYYY-MM-DD", locale());
        }
        if (!date.isValid())
            date = QDateTime(QDate::currentDate(), QTime(0, 0));
        if (m_dateTime && !selected)
        {
            const auto times = EPickerFormats::list(m_defaultTime);
            const auto clock =
                EPickerFormats::parse(times.isEmpty() ? m_defaultTime : times.value(index), "HH:mm:ss", locale())
                    .time();
            if (clock.isValid())
                date.setTime(clock);
        }
        dates.append(date);
        if (selected)
            canonical.append(m_panel->valueFor(date.date()));
    }
    if (multiple())
    {
        canonical.clear();
        for (const auto &value : values)
            if (parseValue(value).isValid())
                canonical.append(m_panel->valueFor(parseValue(value).date()));
    }
    m_draft   = isRange() || multiple() ? QVariant(canonical) : canonical.value(0, QString());
    m_linking = true;
    m_panel->setValue(m_draft);
    m_endPanel->setValue(m_draft);
    m_panel->setView(dates.first().date());
    m_endPanel->setView(m_unlinkPanels && dates.size() > 1
                            ? dates.last().date()
                            : dates.first().date().addMonths(m_type.startsWith("date") ? 1 : 12));
    m_startTime->setTime(dates.first().time());
    m_endTime->setTime(dates.last().time());
    m_linking = false;
    syncDraftEditors();
    refreshPopup();
    m_popup->adjustSize();
    positionPopup();
    m_popup->show();
    m_panel->focusCalendar();
    emit popupVisibleChanged(true);
}
void EDatePicker::close()
{
    m_startTime->close();
    m_endTime->close();
    m_popup->hide();
}
void EDatePicker::syncDraftEditors()
{
    const auto values = isRange() ? EPickerFormats::list(m_draft) : QVariantList{m_draft};
    for (int side = 0; side < 2; ++side)
    {
        const auto date = m_panel->parseDate(values.value(side));
        auto *input     = side == 0 ? m_startDate : m_endDate;
        input->setText(date.isValid() ? EPickerFormats::format(QDateTime(date, QTime(0, 0)), m_dateFormat, locale())
                                      : QString());
        input->setPlaceholderText(m_dateFormat);
        (side == 0 ? m_startTime : m_endTime)->setComparingDate(date);
    }
}
QSize EDatePicker::sizeHint() const
{
    auto hint = EInput::sizeHint();
    if (m_dateTime)
        hint.setWidth(isRange() ? 440 : 280);
    else
        hint.setWidth(isRange() ? 360 : 220);
    return hint;
}
void EDatePicker::mousePressEvent(QMouseEvent *event)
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
void EDatePicker::keyPressEvent(QKeyEvent *event)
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
bool EDatePicker::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_popup && event->type() == QEvent::Hide)
        emit popupVisibleChanged(false);
    if (object == m_popup && event->type() == QEvent::KeyPress &&
        static_cast<QKeyEvent *>(event)->key() == Qt::Key_Escape)
    {
        close();
        setFocus();
        return true;
    }
    return EInput::eventFilter(object, event);
}
bool EDatePicker::event(QEvent *event)
{
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        close();
    if (event->type() == QEvent::LocaleChange)
    {
        syncText();
        m_panel->setLocale(locale());
        m_endPanel->setLocale(locale());
        refreshPopup();
    }
    if (event->type() == QEvent::FocusIn && m_automaticDropdown)
        open();
    return EInput::event(event);
}
QVariant EDatePicker::valueOnClear() const
{
    return property("euiOwnValueOnClear").toBool() ? m_valueOnClear
                                                   : EConfigProvider::valueFor(this, "valueOnClear", m_valueOnClear);
}
QVariantList EDatePicker::emptyValues() const
{
    return property("euiOwnEmptyValues").toBool()
               ? m_emptyValues
               : EConfigProvider::valueFor(this, "emptyValues", m_emptyValues).toList();
}
}
