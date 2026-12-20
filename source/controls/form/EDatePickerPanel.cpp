#include <QEvent>
#include <memory>
#include <QPainter>
#include <QPointer>
#include <QKeyEvent>
#include <QTableView>
#include <QHeaderView>
#include <QMouseEvent>
#include <QTextLayout>
#include <QTextCharFormat>
#include <QStyledItemDelegate>

#include "../../EIcons.h"
#include "EFormControls.h"
#include "EPickerFormats.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class CalendarHeaderDelegate : public QStyledItemDelegate
{
public:
    CalendarHeaderDelegate(QTableView *view, EDatePickerPanel *panel)
        : QStyledItemDelegate(view), m_view(view), m_panel(panel)
    {
    }

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override
    {
        const bool weekdays   = m_panel->horizontalHeaderFormat() != QCalendarWidget::NoHorizontalHeader;
        const bool weeks      = m_panel->verticalHeaderFormat() != QCalendarWidget::NoVerticalHeader;
        const bool weekday    = weekdays && index.row() == 0;
        const bool weekNumber = weeks && index.column() == 0;
        if (!weekday && !weekNumber)
        {
            m_view->itemDelegate()->paint(painter, option, index);
            return;
        }
        if (weekday && weekNumber)
            return;
        const int width = m_view->viewport()->width();
        QRectF area;
        QString text = index.data().toString();
        if (weekday)
        {
            const int week   = weeks ? 24 : 0;
            const qreal step = (width - week + 6) / 7.;
            area             = QRectF(week + (index.column() - weeks) * step, 0, qMax(0., step - 6), 24);
        }
        else
        {
            const int header   = weekdays ? 30 : 0;
            const int row      = index.row() - weekdays;
            const qreal height = (m_view->viewport()->height() - header) / 6.;
            area               = QRectF(0, header + row * height, 24, height);
            const QDate first(m_panel->yearShown(), m_panel->monthShown(), 1);
            const int offset = (first.dayOfWeek() - m_panel->firstDayOfWeek() + 7) % 7;
            text             = QString::number(first.addDays(row * 7 - offset).weekNumber());
        }
        if (m_view->isRightToLeft())
            area.moveLeft(width - area.right());
        painter->save();
        auto font = m_panel->font();
        font.setPixelSize(weekday ? 12 : 10);
        const auto tokens = EControlStyle::tokens();
        painter->setPen(weekday ? tokens.textRegular : tokens.textSecondary);
        QTextLayout layout(text, font);
        auto textOption = layout.textOption();
        textOption.setAlignment(Qt::AlignHCenter);
        layout.setTextOption(textOption);
        layout.beginLayout();
        auto line = layout.createLine();
        if (line.isValid())
            line.setLineWidth(area.width());
        layout.endLayout();
        if (line.isValid())
            EControlStyle::drawTextLayout(
                *painter, layout, QPointF(area.x(), area.y() + (area.height() - line.height()) / 2));
        painter->restore();
    }

private:
    QTableView *m_view;
    EDatePickerPanel *m_panel;
};
}
EDatePickerPanel::EDatePickerPanel(QWidget *parent)
    : QCalendarWidget(parent), m_footer(new QWidget(this)),
      m_confirm(new EButton(EConfigProvider::textFor(this, "Confirm"), m_footer)), m_periods(new QWidget(this)),
      m_periodFocus(new QWidget(m_periods))
{
    m_focusedDate = QDate(yearShown(), monthShown(), 1);
    setGridVisible(false);
    setFirstDayOfWeek(locale().firstDayOfWeek());
    setNavigationBarVisible(false);
    setVerticalHeaderFormat(NoVerticalHeader);
    setFocusPolicy(Qt::StrongFocus);
    auto *header = new QWidget(this);
    auto *row    = new QHBoxLayout(header);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(0);
    for (int index = 0; index < 5; ++index)
    {
        auto *button = new ETextButton(header);
        if (index == 2)
        {
            button->setObjectName("datePanelTitle");
            button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            auto titleFont = button->font();
            titleFont.setBold(true);
            button->setFont(titleFont);
            row->addWidget(button, 1);
            connect(button, &EButton::clicked, this, [this] { setViewMode(m_viewMode == "date" ? "month" : "year"); });
        }
        else
        {
            button->setIconSource(int(index == 0   ? EIcons::IconType::CHEVRONS_LEFT
                                      : index == 1 ? EIcons::IconType::CHEVRON_LEFT
                                      : index == 3 ? EIcons::IconType::CHEVRON_RIGHT
                                                   : EIcons::IconType::CHEVRONS_RIGHT));
            button->setAccessibleName(EConfigProvider::textFor(this, index < 2 ? "Previous" : "Next"));
            if (index == 1 || index == 3)
                button->setObjectName("datePanelShiftMonth");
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
    calendarLayout->setContentsMargins(12, 12, 12, 12);
    calendarLayout->setSpacing(6);
    calendarLayout->insertWidget(0, header);
    const auto addDivider = [this, calendarLayout](int index)
    {
        auto *line = new QWidget(this);
        line->setObjectName("datePanelDivider");
        line->setFixedHeight(1);
        calendarLayout->insertWidget(index, line);
    };
    addDivider(1);
    addDivider(calendarLayout->count());
    auto *footer = EControlStyle::buttonRow(m_footer, 8);
    auto *today = new ETextButton(EConfigProvider::textFor(this, "Today"), m_footer);
    today->setObjectName("datePanelToday");
    footer->addWidget(today);
    footer->addWidget(m_confirm);
    footer->addStretch();
    m_confirm->hide();
    calendarLayout->addWidget(m_footer);
    connect(today, &EButton::clicked, this, [this] { selectDate(QDate::currentDate()); });
    connect(m_confirm, &EButton::clicked, this, [this] { emit picked(m_value); });
    new QGridLayout(m_periods);
    m_periods->setObjectName("datePanelPeriods");
    m_periodFocus->setObjectName("datePanelFocus");
    m_periodFocus->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_periodFocus->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    m_periodFocus->hide();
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
        calendarLayout->insertWidget(calendarLayout->indexOf(view) + 1, m_periods, 1);
        view->installEventFilter(this);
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
    for (auto *button : m_footer->findChildren<EButton *>())
        button->setSize(ESize::Small);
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
    updateGridSections();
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
    if (m_viewMode != "date")
        rebuildPeriods();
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
        if (!isEnabled() || !setView(periodDate(date, m_viewMode)))
            return false;
        setViewMode(m_viewMode == "year" ? "month" : "date");
        return true;
    }
    return selectDate(date);
}
bool EDatePickerPanel::shiftMonth(int offset)
{
    const QDate first(yearShown(), monthShown(), 1);
    const QDate current(yearShown(), monthShown(), qBound(1, m_focusedDate.day(), first.daysInMonth()));
    QDate next;
    if (m_viewMode == "year")
        next = current.addMonths(offset * 144);
    else if (m_viewMode == "month")
        next = current.addYears(offset);
    else
        next = current.addMonths(offset);

    if (!setView(next))
        return false;
    emit panelChanged(QDate(next.year(), next.month(), 1), m_viewMode);
    return true;
}
QString EDatePickerPanel::periodMode() const
{
    return m_viewMode == "month" && m_type.startsWith("quarter") ? QStringLiteral("quarter") : m_viewMode;
}
bool EDatePickerPanel::navigate(int offset)
{
    if (!isEnabled())
        return false;
    const auto mode    = periodMode();
    auto next          = m_focusedDate.isValid() ? m_focusedDate : QDate(yearShown(), monthShown(), 1);
    const auto advance = [&](int step)
    {
        if (mode == "year")
            return next.addYears(step);
        if (mode == "quarter")
            return next.addYears(step / 4).addMonths(step % 4 * 3);
        return mode == "month" ? next.addMonths(step) : next.addDays(step);
    };
    const int direction = offset < 0 ? -1 : 1;
    next                = advance(offset);
    for (int attempt = 0; attempt < 3660 && next.isValid(); ++attempt)
    {
        const auto allowed = periodDate(next, mode);
        if (allowed.isValid())
        {
            setView(allowed);
            hoverDate(allowed);
            return true;
        }
        if ((direction < 0 && m_minimum.isValid() && next <= m_minimum) ||
            (direction > 0 && m_maximum.isValid() && next >= m_maximum))
            return false;
        next = advance(direction);
    }
    return false;
}
void EDatePickerPanel::rebuildPeriods()
{
    if (m_periods->isAncestorOf(focusWidget()))
        setFocus();
    qDeleteAll(m_periodButtons);
    m_periodButtons.clear();
    auto *grid = qobject_cast<QGridLayout *>(m_periods->layout());
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(6);
    grid->removeWidget(m_periodFocus);
    m_periodFocus->hide();
    const auto mode     = periodMode();
    const bool quarters = mode == "quarter";
    const int count     = quarters ? 4 : 12;
    for (int index = 0; index < count; ++index)
    {
        const auto date = m_viewMode == "year" ? QDate(yearShown() / 12 * 12 + index, 1, 1)
                                               : QDate(yearShown(), quarters ? index * 3 + 1 : index + 1, 1);
        auto *button    = new EButton(m_periods);
        button->setTextButton(true);
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        button->setFixedHeight(40);
        button->setText(m_viewMode == "year" ? QString::number(date.year())
                        : quarters           ? "Q" + QString::number(index + 1)
                                             : locale().monthName(index + 1, QLocale::ShortFormat));
        const auto allowed = periodDate(date, mode);
        button->setEnabled(allowed.isValid());
        button->setProperty("datePanelDate", allowed);
        button->installEventFilter(this);
        button->setStyleType(isSelectedDate(date) ? EStyle::Primary : EStyle::Default);
        grid->addWidget(button, index / 3, index % 3);
        const int focusedIndex = (m_focusedDate.month() - 1) / (quarters ? 3 : 1);
        if (button->isEnabled() && date.year() == m_focusedDate.year() && (mode == "year" || index == focusedIndex))
        {
            grid->addWidget(m_periodFocus, index / 3, index % 3);
            m_periodFocus->raise();
            m_periodFocus->setVisible(hasFocus());
        }
        connect(button, &EButton::clicked, this, [this, date] { selectPeriod(date); });
        m_periodButtons.append(button);
    }
}
void EDatePickerPanel::refreshPanel()
{
    const auto tokens = EControlStyle::tokens();
    m_confirm->setText(EPickerFormats::text(this, "Confirm"));
    m_confirm->setEnabled(!m_type.contains("range") || EPickerFormats::list(m_value).size() == 2);
    if (auto *today = findChild<ETextButton *>("datePanelToday"))
    {
        today->setText(EPickerFormats::text(this, "Today"));
        today->setEnabled(periodDate(QDate::currentDate()).isValid());
    }
    QTextCharFormat header;
    auto weekdayFont = font();
    weekdayFont.setPixelSize(12);
    header.setFont(weekdayFont);
    header.setForeground(tokens.textRegular);
    header.setBackground(tokens.surface);
    setHeaderTextFormat(header);
    setWeekdayTextFormat(Qt::Saturday, header);
    setWeekdayTextFormat(Qt::Sunday, header);
    setStyleSheet(
        QString("QWidget#datePanelDivider {background:%3;}"
                "QWidget#datePanelFocus {background:transparent;border:1px solid %4;border-radius:4px;}"
                "QAbstractItemView {background:%1;color:%2;border:0;selection-background-color:transparent;outline:0;}"
                "QAbstractItemView:disabled {background:%5;}")
            .arg(tokens.surface.name(),
                 tokens.textRegular.name(),
                 tokens.border.name(),
                 EControlStyle::seed(1).name(),
                 tokens.surfaceDisabled.name()));
    if (auto *title = findChild<ETextButton *>("datePanelTitle"))
        title->setText(m_viewMode == "year" ? QString::number(yearShown() / 12 * 12) + " – " +
                                                  QString::number(yearShown() / 12 * 12 + 11)
                       : m_viewMode == "month"
                           ? QString::number(yearShown())
                           : EConfigProvider::textFor(this, "Value12").arg(yearShown()).arg(monthShown()));
    for (auto *button : findChildren<ETextButton *>("datePanelShiftMonth"))
        button->setVisible(m_viewMode == "date");
    if (auto *view = findChild<QAbstractItemView *>())
    {
        setFocusProxy(m_viewMode == "date" ? view : nullptr);
        view->setVisible(m_viewMode == "date");
    }
    m_periods->setVisible(m_viewMode != "date");
    if (m_viewMode != "date")
        rebuildPeriods();
    updateCells();
    updateGeometry();
}
void EDatePickerPanel::updateGridSections()
{
    auto *view = findChild<QTableView *>();
    if (!view || !layout()->isEnabled())
        return;
    const bool weekdays = horizontalHeaderFormat() != NoHorizontalHeader;
    const bool weeks    = verticalHeaderFormat() != NoVerticalHeader;
    const int width     = view->viewport()->width();
    const int height    = view->viewport()->height();
    if (width <= 0 || height <= 0)
        return;
    auto *rows    = view->verticalHeader();
    auto *columns = view->horizontalHeader();
    if (!view->itemDelegateForRow(0))
    {
        auto *delegate = new CalendarHeaderDelegate(view, this);
        view->setItemDelegateForRow(0, delegate);
        view->setItemDelegateForColumn(0, delegate);
    }
    rows->setMinimumSectionSize(0);
    columns->setMinimumSectionSize(0);
    rows->setSectionResizeMode(QHeaderView::Fixed);
    columns->setSectionResizeMode(QHeaderView::Fixed);
    const int header = weekdays ? qMin(height, 27) : 0;
    if (weekdays)
        rows->resizeSection(0, header);
    // Keep native selection and accessible cell bounds aligned with the six-pixel gaps.
    const auto fitSections = [](QHeaderView *sections, int first, int count, int begin, int end, int contentStart)
    {
        const qreal step = (end - contentStart + 6) / qreal(count);
        for (int index = 0; index < count; ++index)
        {
            const int next =
                index + 1 == count ? end : qBound(begin, qRound(contentStart + (index + 1) * step - 3), end);
            sections->resizeSection(first + index, next - begin);
            begin = next;
        }
    };
    fitSections(rows, weekdays, 6, header, height, weekdays ? 30 : 0);
    const int week = weeks ? qMin(width, 24) : 0;
    if (weeks)
        columns->resizeSection(0, week);
    fitSections(columns, weeks, 7, week, width, week);
}
QSize EDatePickerPanel::sizeHint() const
{
    const bool quarters    = m_viewMode == "month" && m_type.startsWith("quarter");
    const int periodRows   = quarters ? 2 : 4;
    const int bodyHeight   = m_viewMode == "date" ? 24 + 6 + 192 : periodRows * 40 + (periodRows - 1) * 6;
    const int footerHeight = m_footer->isHidden() ? 0 : 24 + 6;
    return QSize(300, 2 * 12 + 32 + 2 + 3 * 6 + bodyHeight + footerHeight);
}
void EDatePickerPanel::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(painter,
                               rect(),
                               4,
                               isEnabled() ? tokens.surface : tokens.surfaceDisabled,
                               isEnabled() ? tokens.border : tokens.borderDisabled);
}
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
void EDatePickerPanel::paintCell(QPainter *painter, const QRect &, QDate date) const
#else
void EDatePickerPanel::paintCell(QPainter *painter, const QRect &, const QDate &date) const
#endif
{
    const auto tokens   = EControlStyle::tokens();
    const bool selected = isSelectedDate(date);
    const bool allowed  = isEnabled() && dateAllowed(date);
    painter->save();
    const auto *view       = findChild<QTableView *>();
    const bool weeks       = verticalHeaderFormat() != NoVerticalHeader;
    const int week         = weeks ? 24 : 0;
    const int header       = horizontalHeaderFormat() != NoHorizontalHeader ? 30 : 0;
    const int dayWidth     = view->viewport()->width() - week;
    const auto first       = QDate(yearShown(), monthShown(), 1);
    const int offset       = (first.dayOfWeek() - firstDayOfWeek() + 7) % 7;
    const int index        = first.addDays(offset ? -offset : -7).daysTo(date);
    const qreal stepX      = (dayWidth + 6) / 7.;
    const qreal stepY      = (view->viewport()->height() - header + 6) / 6.;
    const qreal cellWidth  = stepX - 6;
    const qreal cellHeight = stepY - 6;
    const qreal position   = week + (index % 7) * stepX;
    const qreal left       = view->isRightToLeft() ? view->viewport()->width() - position - cellWidth : position;
    const qreal top        = header + (index / 7) * stepY;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const qreal dayLeft = left + qRound((cellWidth - 24) / 2);
#else
    // Qt 5 composes each item's fractional translation through a separate float scene-graph matrix.
    const qreal dayLeft = qreal(float(left)) + qreal(float((cellWidth - 24) / 2));
#endif
    const QRectF day(dayLeft, top + qRound((cellHeight - 24) / 2), 24, 24);
    if (isInRange(date))
    {
        auto rangeColor = EControlStyle::seed(1);
        rangeColor.setAlphaF(.12);
        painter->fillRect(QRectF(left, day.y(), cellWidth, 24), rangeColor);
    }
    const bool focused = date == m_focusedDate && hasFocus();
    if (!allowed || selected || focused)
    {
        const QColor fill   = !allowed ? tokens.surfaceDisabled : selected ? EControlStyle::seed(1) : Qt::transparent;
        const QColor border = focused ? EControlStyle::seed(1) : Qt::transparent;
        EControlStyle::drawSurface(*painter, day, 12, fill, border);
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
                const QSize size(qMax(0, qRound(cellWidth)), qMax(0, qRound(cellHeight)));
                widget->resize(size);
                QPixmap image(size);
                image.fill(Qt::transparent);
                widget->render(&image);
                painter->drawPixmap(QPointF(left, top), image);
                rendered = true;
            }
        }
        catch (...)
        {
        }
    }
    if (!rendered)
    {
        QFont dayFont = font();
        dayFont.setPixelSize(12);
        dayFont.setBold(date == QDate::currentDate());
        painter->setFont(dayFont);
        painter->setPen(!allowed || !isEnabled()       ? tokens.textDisabled
                        : selected                     ? QColor(Qt::white)
                        : date.month() != monthShown() ? tokens.textSecondary
                        : date == QDate::currentDate() ? EControlStyle::seed(1)
                                                       : tokens.textRegular);
        const auto text = QString::number(date.day());
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        EControlStyle::drawText(*painter, day, Qt::AlignCenter, text);
#else
        EControlStyle::drawCenteredText(*painter, day, text);
#endif
    }
    painter->restore();
}
void EDatePickerPanel::keyPressEvent(QKeyEvent *event)
{
    if (!handleCalendarKey(event))
        QCalendarWidget::keyPressEvent(event);
}
bool EDatePickerPanel::handleCalendarKey(QKeyEvent *event)
{
    const bool dayGrid = m_viewMode == "date";
    QPointer<EDatePickerPanel> guard(this);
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
        event->accept();
        if (navigate(offset) && guard && dayGrid)
            QCalendarWidget::setSelectedDate(m_focusedDate);
        return true;
    }
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter || event->key() == Qt::Key_Space)
    {
        event->accept();
        const auto date     = m_focusedDate;
        const bool activate = dayGrid && event->key() != Qt::Key_Space;
        if (selectPeriod(date) && guard && activate)
        {
            QCalendarWidget::setSelectedDate(date);
            if (guard)
                emit activated(date);
        }
        return true;
    }
    if (event->key() == Qt::Key_PageUp || event->key() == Qt::Key_PageDown)
    {
        event->accept();
        if (shiftMonth(event->key() == Qt::Key_PageUp ? -1 : 1) && guard && dayGrid)
            QCalendarWidget::setSelectedDate(m_focusedDate);
        return true;
    }
    return false;
}
bool EDatePickerPanel::event(QEvent *event)
{
    const bool result = QCalendarWidget::event(event);
    if (event->type() == QEvent::LocaleChange)
    {
        setFirstDayOfWeek(locale().firstDayOfWeek());
        refreshPanel();
    }
    if ((event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut) && m_viewMode != "date")
        m_periodFocus->setVisible(hasFocus() && m_periods->layout()->indexOf(m_periodFocus) >= 0);
    return result;
}
bool EDatePickerPanel::eventFilter(QObject *object, QEvent *event)
{
    if (event->type() == QEvent::Resize)
    {
        if (auto *view = findChild<QTableView *>(); view && object == view->viewport())
            updateGridSections();
    }
    if (object->parent() == m_periods && object != m_periodFocus)
    {
        if (event->type() == QEvent::FocusIn)
        {
            const int index = m_periodButtons.indexOf(qobject_cast<EButton *>(object));
            if (index >= 0)
            {
                m_focusedDate = object->property("datePanelDate").toDate();
                auto *grid    = qobject_cast<QGridLayout *>(m_periods->layout());
                grid->removeWidget(m_periodFocus);
                grid->addWidget(m_periodFocus, index / 3, index % 3);
                m_periodFocus->raise();
                m_periodFocus->show();
            }
        }
        else if (event->type() == QEvent::FocusOut)
            m_periodFocus->hide();
    }
    if (event->type() == QEvent::KeyPress && object == focusProxy() &&
        handleCalendarKey(static_cast<QKeyEvent *>(event)))
        return true;
    if (event->type() == QEvent::MouseMove)
    {
        if (auto *view = findChild<QAbstractItemView *>(); view && object == view->viewport())
        {
            const auto index = view->indexAt(static_cast<QMouseEvent *>(event)->pos());
            const int row    = index.row() - (horizontalHeaderFormat() == NoHorizontalHeader ? 0 : 1);
            const int column = index.column() - (verticalHeaderFormat() == ISOWeekNumbers ? 1 : 0);
            if (index.isValid() && row >= 0 && column >= 0)
            {
                const QDate first(yearShown(), monthShown(), 1);
                const int preceding = (first.dayOfWeek() - firstDayOfWeek() + 7) % 7;
                // QCalendarWidget displays the preceding week when the month starts in its first column.
                hoverDate(first.addDays(7 * row + column - (preceding ? preceding : 7)));
            }
        }
    }
    return QCalendarWidget::eventFilter(object, event);
}
}
