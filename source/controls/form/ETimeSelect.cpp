#include <QEvent>

#include "../../EIcons.h"
#include "EFormControls.h"
#include "EPickerFormats.h"
#include "../effects/EEffects.h"

namespace EUI
{
ETimeSelect::ETimeSelect(QWidget *parent) : ESelect(parent), m_end(18, 30), m_start(8, 30)
{
    setInsertPolicy(QComboBox::NoInsert);
    setPrefixIcon(int(EIcons::IconType::CLOCK));
    setPlaceholderText(EConfigProvider::textFor(this, "SelectATimeSlot"));
    refreshOptions();
}
bool ETimeSelect::setRange(const QTime &start, const QTime &end, int step)
{
    if (!start.isValid() || !end.isValid() || start > end || step < 1 || step > 1440)
        return false;
    m_start = start;
    m_end   = end;
    m_step  = step;
    refreshOptions();
    return true;
}
void ETimeSelect::setIncludeEndTime(bool included)
{
    m_includeEnd = included;
    refreshOptions();
}
void ETimeSelect::setMinimumTime(const QTime &time)
{
    m_minimum = time;
    refreshOptions();
}
void ETimeSelect::setMaximumTime(const QTime &time)
{
    m_maximum = time;
    refreshOptions();
}
void ETimeSelect::setFormat(const QString &format)
{
    m_format = format;
    refreshOptions();
}
QString ETimeSelect::optionLabel(const QString &time) const
{
    return EPickerFormats::format(EPickerFormats::parse(time, "HH:mm", locale()), m_format, locale());
}
QStringList ETimeSelect::timeOptions() const
{
    QStringList result;
    if (!m_start.isValid() || !m_end.isValid() || m_start > m_end || m_step < 1)
        return result;
    QList<int> minutes;
    const int first = m_start.hour() * 60 + m_start.minute(), last = m_end.hour() * 60 + m_end.minute();
    for (int minute = first; minute <= last; minute += m_step)
        minutes.append(minute);
    if (m_includeEnd && (minutes.isEmpty() || minutes.last() != last))
        minutes.append(last);
    for (const int minute : minutes)
    {
        const QTime time(minute / 60, minute % 60);
        if ((!m_minimum.isValid() || time > m_minimum) && (!m_maximum.isValid() || time < m_maximum))
            result.append(time.toString("HH:mm"));
    }
    return result;
}
void ETimeSelect::refreshOptions()
{
    QVariantList options;
    for (const auto &time : timeOptions())
        options.append(QVariantMap{{"label", optionLabel(time)}, {"value", time}});
    setOptions(options);
}
bool ETimeSelect::commitInput(const QString &text)
{
    if (!isEnabled() || !isEditable())
        return false;
    const auto date = EPickerFormats::parse(text.trimmed(), m_format, locale());
    const auto time = date.isValid() ? date.time().toString("HH:mm") : QString();
    if (!timeOptions().contains(time))
    {
        setEditText(value().isValid() ? optionLabel(value().toString()) : QString());
        return false;
    }
    setValue(time);
    setEditText(optionLabel(time));
    emit changed(time);
    return true;
}
void ETimeSelect::setEditable(bool editable)
{
    if (isEditable() == editable)
        return;
    QComboBox::setEditable(editable);
    if (auto *editor = lineEdit())
    {
        editor->setPlaceholderText(placeholderText());
        updateEditor();
        connect(editor,
                &QLineEdit::editingFinished,
                this,
                [this]
                {
                    if (currentText() != itemText(currentIndex()))
                        commitInput(currentText());
                });
        setEditText(value().isValid() ? optionLabel(value().toString()) : QString());
    }
}
}
