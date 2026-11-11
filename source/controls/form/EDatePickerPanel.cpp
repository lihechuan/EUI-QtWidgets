#include <QEvent>
#include <memory>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QTextCharFormat>
#include <QAbstractItemView>

#include "EFormControls.h"
#include "EPickerFormats.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EDatePickerPanel::EDatePickerPanel(QWidget *parent)
    : QCalendarWidget(parent), m_footer(new QWidget(this)),
      m_confirm(new EButton(EConfigProvider::textFor(this, "Confirm"), m_footer)), m_periods(new QWidget(this))
{
    m_focusedDate = QDate::currentDate();
    setGridVisible(false);
    setFirstDayOfWeek(Qt::Monday);
    setNavigationBarVisible(false);
    setVerticalHeaderFormat(NoVerticalHeader);
    setFocusPolicy(Qt::StrongFocus);
    auto *header = new QWidget(this);
    auto *row    = new QHBoxLayout(header);
    row->setContentsMargins(4, 4, 4, 4);
    row->setSpacing(0);
    for (int index = 0; index < 5; ++index)
    {
        auto *button = new ETextButton(header);
        if (index == 2)
        {
            button->setObjectName("datePanelTitle");
            row->addWidget(button, 1);
            connect(button, &EButton::clicked, this, [this] { setViewMode(m_viewMode == "date" ? "month" : "year"); });
        }
        else
        {
            button->setText(index == 0 ? "«" : index == 1 ? "‹" : index == 3 ? "›" : "»");
            button->setFixedWidth(28);
            row->addWidget(button);
            connect(button,
                    &EButton::clicked,
                    this,
                    [this, index]
                    {
                        const int offset = index < 2 ? -1 : 1;
                        if (index == 0 || index == 4)
                        {
                            const auto date =
                                QDate(yearShown(), monthShown(), 1).addYears(offset * (m_viewMode == "year" ? 12 : 1));
                            if (setView(date))
                                emit panelChanged(date, m_viewMode);
                        }
                        else
                            shiftMonth(offset);
                    });
        }
    }
    auto *calendarLayout = qobject_cast<QBoxLayout *>(layout());
    calendarLayout->insertWidget(0, header);
    auto *footer = new QHBoxLayout(m_footer);
    footer->setContentsMargins(6, 4, 6, 4);
    auto *today = new ETextButton(EConfigProvider::textFor(this, "Today"), m_footer);
    today->setObjectName("datePanelToday");
    footer->addWidget(today);
    footer->addStretch();
    footer->addWidget(m_confirm);
    m_confirm->hide();
    calendarLayout->addWidget(m_footer);
    connect(today, &EButton::clicked, this, [this] { selectDate(QDate::currentDate()); });
    connect(m_confirm, &EButton::clicked, this, [this] { emit picked(m_value); });
    new QGridLayout(m_periods);
    m_periods->setObjectName("datePanelPeriods");
    m_periods->hide();
    connect(this, &QCalendarWidget::clicked, this, &EDatePickerPanel::selectDate);
    connect(this,
            &QCalendarWidget::currentPageChanged,
            this,
            [this](int year, int month)
            {
                refreshPanel();
                emit panelChanged(QDate(year, month, 1), m_viewMode);
            });
    if (auto *view = findChild<QAbstractItemView *>())
    {
        auto policy = view->sizePolicy();
        policy.setRetainSizeWhenHidden(true);
        view->setSizePolicy(policy);
        view->viewport()->setMouseTracking(true);
        view->viewport()->installEventFilter(this);
    }
    connect(ETheme::instance(), &ETheme::changed, this, &EDatePickerPanel::refreshPanel);
    setSize(ESize::Medium);
    refreshPanel();
}
QVariant EDatePickerPanel::value() const
{
    return m_value;
}
QString EDatePickerPanel::type() const
{
    return m_type;
}
QString EDatePickerPanel::viewMode() const
{
    return m_viewMode;
}
void EDatePickerPanel::setType(const QString &type)
{
    const QStringList types{"date",
                            "week",
                            "month",
                            "year",
                            "dates",
                            "months",
                            "years",
                            "daterange",
                            "monthrange",
                            "yearrange",
                            "quarter",
                            "quarters",
                            "quarterrange"};
    if (!types.contains(type))
        return;
    m_type = type;
    m_rangeStart.clear();
    setViewMode(type.startsWith("year")                                  ? "year"
                : type.startsWith("month") || type.startsWith("quarter") ? "month"
                                                                         : "date");
}
void EDatePickerPanel::setValue(const QVariant &value)
{
    const bool changed = m_value != value;
    m_value            = value;
    m_rangeStart.clear();
    m_hoverValue.clear();
    const auto list = EPickerFormats::list(value);
    if (m_type.contains("range") && list.size() == 1)
        m_rangeStart = list.first().toString();
    const auto date = parseDate(list.isEmpty() ? value : list.first());
    if (date.isValid())
    {
        m_focusedDate  = date;
        const int year = yearShown(), month = monthShown();
        QCalendarWidget::setSelectedDate(date);
        if (m_fixedView)
            setCurrentPage(year, month);
    }
    refreshPanel();
    if (changed)
        emit valueChanged(value);
}
void EDatePickerPanel::setViewMode(const QString &mode)
{
    if (mode != "date" && mode != "month" && mode != "year")
        return;
    m_viewMode = mode;
    refreshPanel();
    emit panelChanged(QDate(yearShown(), monthShown(), 1), mode);
}
void EDatePickerPanel::setSize(ESize size)
{
    setFont(EControlStyle::font(int(size)));
    for (auto *button : findChildren<EButton *>())
        button->setSize(size);
    updateGeometry();
}
void EDatePickerPanel::setFixedView(bool fixed)
{
    m_fixedView = fixed;
}
void EDatePickerPanel::setShowFooter(bool visible)
{
    m_footer->setVisible(visible);
    updateGeometry();
}
void EDatePickerPanel::setShowConfirm(bool visible)
{
    m_confirm->setVisible(visible);
}
void EDatePickerPanel::setShowWeekNumber(bool visible)
{
    setVerticalHeaderFormat(visible ? ISOWeekNumbers : NoVerticalHeader);
}
void EDatePickerPanel::setMinimumDate(const QDate &date)
{
    m_minimum = date;
    QCalendarWidget::setMinimumDate(date.isValid() ? date : QDate(100, 1, 1));
    refreshPanel();
}
void EDatePickerPanel::setMaximumDate(const QDate &date)
{
    m_maximum = date;
    QCalendarWidget::setMaximumDate(date.isValid() ? date : QDate(9999, 12, 31));
    refreshPanel();
}
void EDatePickerPanel::setDisabledDate(std::function<bool(const QDate &)> disabled)
{
    m_disabled = std::move(disabled);
    refreshPanel();
}
void EDatePickerPanel::setCellDelegate(std::function<QWidget *(const QDate &, bool, bool, QWidget *)> factory)
{
    m_cellFactory = std::move(factory);
    updateCells();
}
bool EDatePickerPanel::dateAllowed(const QDate &date) const
{
    if (!date.isValid() || m_minimum.isValid() && date < m_minimum || m_maximum.isValid() && date > m_maximum)
        return false;
    try
    {
        const auto disabled = m_disabled;
        return !disabled || !disabled(date);
    }
    catch (...)
    {
        return false;
    }
}
QDate EDatePickerPanel::periodDate(const QDate &date, const QString &mode) const
{
    if (!date.isValid())
        return {};
    const auto period  = mode.isEmpty() ? m_type : mode;
    const bool year    = period.startsWith("year");
    const bool quarter = period.startsWith("quarter");
    if (!year && !quarter && !period.startsWith("month"))
        return dateAllowed(date) ? date : QDate();
    QDate first(date.year(), year ? 1 : quarter ? (date.month() - 1) / 3 * 3 + 1 : date.month(), 1);
    QDate last = first.addMonths(year ? 12 : quarter ? 3 : 1).addDays(-1);
    if (m_minimum.isValid() && first < m_minimum)
        first = m_minimum;
    if (m_maximum.isValid() && last > m_maximum)
        last = m_maximum;
    for (auto candidate = first; candidate.isValid() && candidate <= last; candidate = candidate.addDays(1))
        if (dateAllowed(candidate))
            return candidate;
    return {};
}
QString EDatePickerPanel::valueFor(const QDate &date) const
{
    if (!date.isValid())
        return {};
    if (m_type.startsWith("year"))
        return QString::number(date.year());
    if (m_type.startsWith("quarter"))
        return QString::number(date.year()) + "-Q" + QString::number((date.month() - 1) / 3 + 1);
    if (m_type.startsWith("month"))
        return date.toString("yyyy-MM");
    return (m_type == "week" ? date.addDays(1 - date.dayOfWeek()) : date).toString(Qt::ISODate);
}
QDate EDatePickerPanel::parseDate(const QVariant &value) const
{
    const auto text    = value.toString();
    const auto pattern = text.size() == 4      ? "YYYY"
                         : text.contains("-Q") ? "YYYY-[Q]Q"
                         : text.size() == 7    ? "YYYY-MM"
                                               : "YYYY-MM-DD";
    return EPickerFormats::parse(value, pattern, locale()).date();
}
bool EDatePickerPanel::isSelectedDate(const QDate &date) const
{
    const auto key  = valueFor(date);
    const auto list = EPickerFormats::list(m_value);
    return list.isEmpty() ? m_value.toString() == key : list.contains(key);
}
bool EDatePickerPanel::isInRange(const QDate &date) const
{
    if (!m_type.contains("range"))
        return false;
    auto ends = EPickerFormats::list(m_value);
    if (!m_rangeStart.isEmpty() && !m_hoverValue.isEmpty())
        ends = {m_rangeStart, m_hoverValue};
    if (ends.size() != 2)
        return false;
    const auto first = qMin(ends.first().toString(), ends.last().toString());
    const auto last  = qMax(ends.first().toString(), ends.last().toString());
    const auto key   = valueFor(date);
    return key > first && key < last;
}
bool EDatePickerPanel::setView(const QDate &date)
{
    if (!date.isValid())
        return false;
    m_focusedDate = date;
    setCurrentPage(date.year(), date.month());
    refreshPanel();
    return true;
}
void EDatePickerPanel::focusCalendar()
{
    auto dates    = EPickerFormats::list(m_value);
    m_focusedDate = parseDate(dates.isEmpty() ? m_value : dates.first());
    if (!m_focusedDate.isValid())
        m_focusedDate = QDate(yearShown(), monthShown(), 1);
    setFocus();
}
void EDatePickerPanel::hoverDate(const QDate &date)
{
    m_hoverValue = !m_rangeStart.isEmpty() && dateAllowed(date) ? valueFor(date) : QString();
    updateCells();
}
bool EDatePickerPanel::selectDate(const QDate &date)
{
    if (!isEnabled())
        return false;
    const auto allowed = periodDate(date);
    if (!allowed.isValid())
        return false;
    const auto key = valueFor(allowed);
    if (m_type.contains("range"))
    {
        if (m_rangeStart.isEmpty())
        {
            m_rangeStart = key;
            m_value      = QVariantList{key};
            emit valueChanged(m_value);
            emit calendarChanged(m_value);
            updateCells();
            return true;
        }
        m_value = QVariantList{qMin(m_rangeStart, key), qMax(m_rangeStart, key)};
        m_rangeStart.clear();
    }
    else if (QStringList{"dates", "months", "years", "quarters"}.contains(m_type))
    {
        auto values = EPickerFormats::list(m_value);
        if (values.contains(key))
            values.removeAll(key);
        else
            values.append(key);
        m_value = values;
    }
    else
        m_value = key;
    m_focusedDate = allowed;
    m_hoverValue.clear();
    if (!m_fixedView)
        setView(allowed);
    refreshPanel();
    emit valueChanged(m_value);
    if (m_type.contains("range"))
        emit calendarChanged(m_value);
    emit picked(m_value);
    return true;
}
bool EDatePickerPanel::selectPeriod(const QDate &date)
{
    if (m_viewMode == "year" && !m_type.startsWith("year") ||
        m_viewMode == "month" && !m_type.startsWith("month") && !m_type.startsWith("quarter"))
    {
        setView(date);
        setViewMode(m_viewMode == "year" ? "month" : "date");
        return true;
    }
    return selectDate(date);
}
bool EDatePickerPanel::shiftMonth(int offset)
{
    const auto next = QDate(yearShown(), monthShown(), 1)
                          .addMonths(offset * (m_viewMode == "year"    ? 144
                                               : m_viewMode == "month" ? 12
                                                                       : 1));
    if (!setView(next))
        return false;
    emit panelChanged(next, m_viewMode);
    return true;
}
bool EDatePickerPanel::navigate(int offset)
{
    auto next           = m_focusedDate.isValid() ? m_focusedDate : QDate(yearShown(), monthShown(), 1);
    next                = m_viewMode == "year"    ? next.addYears(offset)
                          : m_viewMode == "month" ? next.addMonths(offset)
                                                  : next.addDays(offset);
    const int direction = offset < 0 ? -1 : 1;
    for (int attempt = 0; attempt < 3660 && next.isValid(); ++attempt)
    {
        if (direction < 0 && m_minimum.isValid() && next < m_minimum ||
            direction > 0 && m_maximum.isValid() && next > m_maximum)
            return false;
        if (periodDate(next).isValid())
        {
            setView(next);
            hoverDate(next);
            return true;
        }
        next = m_viewMode == "year"    ? next.addYears(direction)
               : m_viewMode == "month" ? next.addMonths(direction)
                                       : next.addDays(direction);
    }
    return false;
}
void EDatePickerPanel::rebuildPeriods()
{
    qDeleteAll(m_periodButtons);
    m_periodButtons.clear();
    auto *grid = qobject_cast<QGridLayout *>(m_periods->layout());
    grid->setContentsMargins(12, 6, 12, 6);
    grid->setSpacing(6);
    const bool quarters = m_type.startsWith("quarter") && m_viewMode == "month";
    const int count     = quarters ? 4 : 12;
    for (int index = 0; index < count; ++index)
    {
        const auto date = m_viewMode == "year" ? QDate(yearShown() / 12 * 12 + index, 1, 1)
                                               : QDate(yearShown(), quarters ? index * 3 + 1 : index + 1, 1);
        auto *button    = new EButton(m_periods);
        button->setText(m_viewMode == "year" ? QString::number(date.year())
                        : quarters           ? "Q" + QString::number(index + 1)
                                             : locale().monthName(index + 1, QLocale::ShortFormat));
        button->setEnabled(periodDate(date, m_viewMode == "year" ? "year" : quarters ? "quarter" : "month").isValid());
        button->setStyleType(isSelectedDate(date) ? EStyle::Primary : EStyle::Default);
        grid->addWidget(button, index / (quarters ? 2 : 3), index % (quarters ? 2 : 3));
        connect(button, &EButton::clicked, this, [this, date] { selectPeriod(date); });
        m_periodButtons.append(button);
    }
}
void EDatePickerPanel::refreshPanel()
{
    const auto tokens = EControlStyle::tokens();
    m_confirm->setText(EPickerFormats::text(this, "Confirm"));
    if (auto *today = findChild<ETextButton *>("datePanelToday"))
        today->setText(EPickerFormats::text(this, "Today"));
    QTextCharFormat header;
    header.setForeground(tokens.textSecondary);
    header.setBackground(tokens.surface);
    setHeaderTextFormat(header);
    setWeekdayTextFormat(Qt::Saturday, header);
    setWeekdayTextFormat(Qt::Sunday, header);
    setStyleSheet(
        QString("EUI--EDatePickerPanel {background:%1;color:%2;border:1px solid %3;border-radius:4px;}"
                "QAbstractItemView {background:%1;color:%2;selection-background-color:transparent;outline:0;}")
            .arg(tokens.surface.name(), tokens.textRegular.name(), tokens.border.name()));
    if (auto *title = findChild<ETextButton *>("datePanelTitle"))
        title->setText(m_viewMode == "year" ? QString::number(yearShown() / 12 * 12) + " – " +
                                                  QString::number(yearShown() / 12 * 12 + 11)
                       : m_viewMode == "month" ? QString::number(yearShown())
                                               : locale().monthName(monthShown()) + " " + QString::number(yearShown()));
    if (auto *view = findChild<QAbstractItemView *>())
        view->setVisible(m_viewMode == "date");
    m_periods->setVisible(m_viewMode != "date");
    if (m_viewMode != "date")
        rebuildPeriods();
    arrangePeriods();
    updateCells();
}
void EDatePickerPanel::arrangePeriods()
{
    if (auto *view = findChild<QAbstractItemView *>())
        m_periods->setGeometry(view->geometry());
    m_periods->raise();
}
QSize EDatePickerPanel::sizeHint() const
{
    return QSize(300, m_footer->isHidden() ? 280 : 320);
}
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
void EDatePickerPanel::paintCell(QPainter *painter, const QRect &rect, QDate date) const
#else
void EDatePickerPanel::paintCell(QPainter *painter, const QRect &rect, const QDate &date) const
#endif
{
    const auto tokens   = EControlStyle::tokens();
    const bool selected = isSelectedDate(date);
    const bool allowed  = dateAllowed(date);
    painter->save();
    if (isInRange(date))
        painter->fillRect(rect, EControlStyle::mix(EControlStyle::seed(1), tokens.surface, .9));
    if (selected)
    {
        painter->setPen(Qt::NoPen);
        painter->setBrush(EControlStyle::seed(1));
        painter->drawRoundedRect(rect.adjusted(2, 2, -2, -2), 4, 4);
    }
    if (date == m_focusedDate && hasFocus())
    {
        painter->setBrush(Qt::NoBrush);
        painter->setPen(EControlStyle::seed(1));
        painter->drawRoundedRect(rect.adjusted(1, 1, -1, -1), 4, 4);
    }
    bool rendered = false;
    if (m_cellFactory)
    {
        try
        {
            std::unique_ptr<QWidget> widget(
                m_cellFactory(date, selected, allowed, const_cast<EDatePickerPanel *>(this)));
            if (widget)
            {
                widget->resize(rect.size());
                QPixmap image(rect.size());
                image.fill(Qt::transparent);
                widget->render(&image);
                painter->drawPixmap(rect.topLeft(), image);
                rendered = true;
            }
        }
        catch (...)
        {
        }
    }
    if (!rendered)
    {
        painter->setPen(!allowed || !isEnabled()       ? tokens.textDisabled
                        : selected                     ? QColor(Qt::white)
                        : date.month() != monthShown() ? tokens.textSecondary
                        : date == QDate::currentDate() ? EControlStyle::seed(1)
                                                       : tokens.textRegular);
        painter->drawText(rect, Qt::AlignCenter, QString::number(date.day()));
    }
    painter->restore();
}
void EDatePickerPanel::keyPressEvent(QKeyEvent *event)
{
    int offset = event->key() == Qt::Key_Left    ? -1
                 : event->key() == Qt::Key_Right ? 1
                 : event->key() == Qt::Key_Up    ? m_viewMode == "date" ? -7 : -3
                 : event->key() == Qt::Key_Down  ? m_viewMode == "date" ? 7 : 3
                                                 : 0;
    if (event->key() == Qt::Key_Home)
        offset = -((m_focusedDate.dayOfWeek() + 6) % 7);
    if (event->key() == Qt::Key_End)
        offset = 6 - (m_focusedDate.dayOfWeek() + 6) % 7;
    if (offset || event->key() == Qt::Key_Home || event->key() == Qt::Key_End)
    {
        navigate(offset);
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter || event->key() == Qt::Key_Space)
    {
        selectPeriod(m_focusedDate);
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_PageUp || event->key() == Qt::Key_PageDown)
    {
        shiftMonth(event->key() == Qt::Key_PageUp ? -1 : 1);
        event->accept();
        return;
    }
    QCalendarWidget::keyPressEvent(event);
}
void EDatePickerPanel::resizeEvent(QResizeEvent *event)
{
    QCalendarWidget::resizeEvent(event);
    arrangePeriods();
}
bool EDatePickerPanel::event(QEvent *event)
{
    const bool result = QCalendarWidget::event(event);
    if (event->type() == QEvent::LocaleChange)
        refreshPanel();
    return result;
}
bool EDatePickerPanel::eventFilter(QObject *object, QEvent *event)
{
    if (event->type() == QEvent::MouseMove)
    {
        if (auto *view = findChild<QAbstractItemView *>(); view && object == view->viewport())
        {
            const auto index  = view->indexAt(static_cast<QMouseEvent *>(event)->pos());
            const auto number = view->model()->data(index).toInt();
            if (index.isValid() && number >= 1 && number <= 31)
            {
                QDate first(yearShown(), monthShown(), 1);
                first            = first.addDays(1 - first.dayOfWeek());
                const int column = index.column() - (verticalHeaderFormat() == ISOWeekNumbers ? 1 : 0);
                const auto date  = first.addDays((index.row() - 1) * 7 + column);
                hoverDate(date);
            }
        }
    }
    return QCalendarWidget::eventFilter(object, event);
}
}
