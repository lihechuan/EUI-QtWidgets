#include <QTimer>
#include <QtMath>
#include <QPainter>
#include <QKeyEvent>
#include <QTableView>
#include <QHeaderView>
#include <QMouseEvent>
#include <QTextLayout>
#include <QApplication>
#include <QResizeEvent>
#include <QCalendarWidget>
#include <QAbstractItemView>
#include <QStyledItemDelegate>

#include "EData.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class CalendarDelegate : public QStyledItemDelegate
{
public:
    CalendarDelegate(QTableView *view, std::function<void(QPainter *, const QRect &, const QDate &)> draw);

    QDate dateAt(const QModelIndex &index) const;
    void setMonth(const QDate &date, const QSizeF &size);

protected:
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
    QDate m_first;
    QSizeF m_size;
    QTableView *m_view;
    std::function<void(QPainter *, const QRect &, const QDate &)> m_draw;
};

CalendarDelegate::CalendarDelegate(QTableView *view, std::function<void(QPainter *, const QRect &, const QDate &)> draw)
    : QStyledItemDelegate(view), m_view(view), m_draw(std::move(draw))
{
}
void CalendarDelegate::setMonth(const QDate &date, const QSizeF &size)
{
    m_size     = size;
    int offset = (date.dayOfWeek() - m_view->locale().firstDayOfWeek() + 7) % 7;
    m_first    = date.addDays(offset ? -offset : -7);
}
QDate CalendarDelegate::dateAt(const QModelIndex &index) const
{
    return index.isValid() && index.row() > 0 ? m_first.addDays((index.row() - 1) * 7 + index.column()) : QDate();
}
void CalendarDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    if (index.row() != 0)
    {
        const qreal width  = m_size.width() / 7.;
        const qreal height = qMax(0., m_size.height() - 32) / 6.;
        // Qt Quick stores each item's local translation in a float scene graph matrix.
        const QPointF position(qreal(float(index.column() * width)), 32 + qreal(float((index.row() - 1) * height)));
        auto aligned = option;
        aligned.rect = QRect(qRound(position.x()), qRound(position.y()), qCeil(width), qCeil(height));
        painter->save();
        painter->setFont(m_view->font());
        painter->translate(position - QPointF(aligned.rect.topLeft()));
        m_draw(painter, aligned.rect, dateAt(index));
        painter->restore();
        return;
    }
    const qreal width = qMax(0., (m_size.width() - 36) / 7.);
    const QRectF rect(index.column() * (width + 6), option.rect.y(), width, 24);
    painter->save();
    painter->setFont(m_view->font());
    painter->setPen(EControlStyle::tokens().textRegular);
    QTextLayout layout(index.data().toString(), m_view->font());
    auto textOption = layout.textOption();
    textOption.setAlignment(Qt::AlignHCenter);
    layout.setTextOption(textOption);
    layout.beginLayout();
    auto line = layout.createLine();
    line.setLineWidth(width);
    layout.endLayout();
    EControlStyle::drawTextLayout(*painter, layout, QPointF(rect.x(), rect.y() + (24 - line.height()) / 2));
    painter->restore();
}

}
ECalendar::ECalendar(QWidget *parent) : EDatePickerPanel(parent)
{
    setFont(QApplication::font());
    setAutoFillBackground(false);
    setAttribute(Qt::WA_StyledBackground, false);
    layout()->setEnabled(false);
    m_heading        = new EText(this);
    m_year           = new ESelect(this);
    m_month          = new ESelect(this);
    m_controller     = new ESpace(this);
    m_second         = new QCalendarWidget(this);
    m_originalHeader = findChild<ETextButton *>("datePanelTitle")->parentWidget();
    setShowFooter(false);
    m_originalHeader->hide();
    for (auto *divider : findChildren<QWidget *>("datePanelDivider", Qt::FindDirectChildrenOnly))
        divider->hide();
    m_controller->setSize(4);
    m_controller->contentLayout()->setEnabled(false);
    m_heading->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    auto font = m_heading->font();
    font.setPixelSize(18);
    m_heading->setFont(font);
    m_controller->addWidget(m_heading, 1);
    m_controller->addWidget(m_year, 1);
    m_month->setFixedWidth(96);
    m_controller->addWidget(m_month);
    for (int action : {-1, 0, 1})
    {
        auto *button = new EButton(m_controller);
        if (action)
            button->setText(action < 0 ? QStringLiteral("‹") : QStringLiteral("›"));
        else
            button->setIconSource(int(EIcons::IconType::CALENDAR));
        button->setFixedWidth(36);
        button->setObjectName("calendarAction" + QString::number(action));
        m_controller->addWidget(button);
        connect(button,
                &EButton::clicked,
                this,
                [this, action]
                {
                    if (action)
                        selectDate(QVariant(action < 0 ? "prev-month" : "next-month"));
                    else
                        selectDate(QVariant("today"));
                });
    }
    auto *column = qobject_cast<QBoxLayout *>(layout());
    column->insertWidget(0, m_controller);
    const int monthIndex = column->indexOf(findChild<QAbstractItemView *>());
    if (monthIndex >= 0)
        column->setStretch(monthIndex, 1);
    column->addWidget(m_second, 1);
    m_second->hide();
    m_second->setNavigationBarVisible(false);
    m_second->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    m_second->layout()->setEnabled(false);
    for (auto *view : findChildren<QTableView *>())
    {
        const int index = view->parentWidget() == m_second ? 1 : 0;
        view->setItemDelegate(
            new CalendarDelegate(view,
                                 [this, index](QPainter *painter, const QRect &rect, const QDate &date)
                                 { drawDate(painter, rect, date, index); }));
        view->viewport()->installEventFilter(this);
        view->installEventFilter(this);
        view->setStyleSheet("QTableView{background:transparent;border:0;border-radius:0;}");
        view->viewport()->setAutoFillBackground(false);
        view->setShowGrid(false);
        view->horizontalHeader()->setMinimumSectionSize(0);
        view->verticalHeader()->setMinimumSectionSize(0);
        view->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
        view->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
        view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    }
    connect(m_second, &QCalendarWidget::clicked, this, [this](const QDate &date) { selectDate(date); });
    connect(m_year,
            &ESelect::changed,
            this,
            [this](const QVariant &value)
            {
                if (!m_refreshing)
                    setCurrentPage(value.toInt(), monthShown());
            });
    connect(m_month,
            &ESelect::changed,
            this,
            [this](const QVariant &value)
            {
                if (!m_refreshing)
                    setCurrentPage(yearShown(), value.toInt());
            });
    connect(this,
            &QCalendarWidget::currentPageChanged,
            this,
            [this] { QTimer::singleShot(0, this, &ECalendar::refreshCalendar); });
    connect(this, &EDatePickerPanel::valueChanged, this, [this] { refreshCalendar(); });
    connect(
        this, &EDatePickerPanel::picked, this, [this](const QVariant &value) { emit dateSelected(value.toString()); });
    connect(ETheme::instance(), &ETheme::changed, this, &ECalendar::refreshCalendar);
    EDatePickerPanel::setDisabledDate(
        [this](const QDate &date)
        {
            if (m_validated.size() == 2 && (date < m_validated[0].toDate() || date > m_validated[1].toDate()))
                return true;
            try
            {
                const auto disabled = m_calendarDisabled;
                return disabled && disabled(date);
            }
            catch (...)
            {
                return true;
            }
        });
    refreshCalendar();
}
QDate ECalendar::selectedDay() const
{
    return parseDate(value());
}
QVariantList ECalendar::range() const
{
    return m_range;
}
QVariantList ECalendar::validatedRange() const
{
    return m_validated;
}
int ECalendar::displayedMonths() const
{
    return m_validated.size() == 2 && m_validated[0].toDate().month() != m_validated[1].toDate().month() ? 2 : 1;
}
QString ECalendar::controllerType() const
{
    return m_controllerType;
}
QSize ECalendar::sizeHint() const
{
    return QSize(440, displayedMonths() == 2 ? 760 : 480);
}
void ECalendar::setRange(const QVariantList &range)
{
    QPointer<ECalendar> guard(this);
    m_range = range;
    m_validated.clear();
    if (range.size() == 2)
    {
        const auto first = parseDate(range[0]), last = parseDate(range[1]);
        const int distance  = (last.year() - first.year()) * 12 + last.month() - first.month(),
                  weekStart = int(locale().firstDayOfWeek());
        if (first.isValid() && last.isValid() && first <= last && distance <= 1 && first.dayOfWeek() == weekStart &&
            last.dayOfWeek() == (weekStart + 5) % 7 + 1)
            m_validated = {first, last};
    }
    if (m_validated.size() == 2)
        setCurrentPage(m_validated[0].toDate().year(), m_validated[0].toDate().month());
    if (!guard)
        return;
    refreshCalendar();
    if (guard)
        updateGeometry();
}
void ECalendar::setControllerType(const QString &type)
{
    m_controllerType = type;
    refreshCalendar();
}
void ECalendar::setHeaderWidget(QWidget *widget)
{
    if (m_header == widget)
        return;
    const auto *view = findChild<QAbstractItemView *>("qt_calendar_calendarview");
    if (widget && (widget == this || widget->isAncestorOf(this) || widget == m_originalHeader ||
                   m_originalHeader->isAncestorOf(widget) || view && (widget == view || view->isAncestorOf(widget)) ||
                   widget == m_second || m_second->isAncestorOf(widget) || widget == m_controller ||
                   m_controller->isAncestorOf(widget) || widget->objectName() == "qt_calendar_calendarview"))
        return;
    QPointer<ECalendar> guard(this);
    const auto previous = m_header;
    m_header            = widget;
    if (widget)
    {
        widget->setParent(this);
        if (!guard || !m_header || m_header != widget)
            return;
        m_header->show();
        if (!guard || m_header != widget)
            return;
        connect(
            widget, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &ECalendar::refreshCalendar); });
    }
    if (previous)
    {
        previous->hide();
        if (!guard || m_header != widget)
            return;
        if (previous)
            previous->deleteLater();
    }
    refreshCalendar();
}
void ECalendar::setFormatter(std::function<QString(int, const QString &)> formatter)
{
    m_formatter = std::move(formatter);
    refreshCalendar();
}
void ECalendar::setDateCellFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory)
{
    QPointer<ECalendar> guard(this);
    const auto previous = m_cells;
    m_cells.clear();
    m_cellContexts.clear();
    m_dateFactory = std::move(factory);
    for (const auto &widget : previous)
        if (widget)
            widget->deleteLater();
    if (guard)
        refreshCalendar();
}
void ECalendar::setDisabledDate(std::function<bool(const QDate &)> disabled)
{
    m_calendarDisabled = std::move(disabled);
    refreshCalendar();
}
void ECalendar::setMinimumDate(const QDate &date)
{
    QPointer<ECalendar> guard(this);
    EDatePickerPanel::setMinimumDate(date);
    if (!guard)
        return;
    m_second->setMinimumDate(minimumDate());
    refreshCalendar();
}
void ECalendar::setMaximumDate(const QDate &date)
{
    QPointer<ECalendar> guard(this);
    EDatePickerPanel::setMaximumDate(date);
    if (!guard)
        return;
    m_second->setMaximumDate(maximumDate());
    refreshCalendar();
}
void ECalendar::markDate(const QDate &date, const QColor &color)
{
    if (!date.isValid())
        return;
    if (color.isValid())
        m_marks[date] = color;
    else
        m_marks.remove(date);
    updateCells();
    m_second->findChild<QTableView *>()->viewport()->update();
}
bool ECalendar::pickDay(const QDate &date)
{
    return selectDate(date);
}
bool ECalendar::selectDate(const QDate &date)
{
    if (!isEnabled())
        return false;
    QPointer<ECalendar> guard(this);
    const bool allowed = dateAllowed(date);
    if (!guard || !allowed)
        return false;
    const QString selected = date.toString(Qt::ISODate);
    const bool same        = value().toString() == selected;
    setValue(selected);
    if (!guard || value().toString() != selected)
        return true;
    setCurrentPage(date.year(), date.month());
    if (!guard)
        return true;
    if (same)
        emit valueChanged(selected);
    if (guard && value().toString() == selected)
        emit picked(selected);
    return true;
}
bool ECalendar::selectDate(const QVariant &value)
{
    if (!isEnabled())
        return false;
    const auto command = value.toString();
    const QMap<QString, int> offsets{{"prev-month", -1}, {"next-month", 1}, {"prev-year", -12}, {"next-year", 12}};
    if (offsets.contains(command))
        return shiftMonth(offsets.value(command));
    return selectDate(command == "today" ? QDate::currentDate() : parseDate(value));
}
void ECalendar::refreshCalendar()
{
    if (!m_second)
        return;
    const auto revision = ++m_calendarRevision;
    if (m_refreshing)
        return;
    const QPointer<ECalendar> guard(this);
    const auto stale = [&]
    {
        if (!guard)
            return true;
        if (revision == m_calendarRevision)
            return false;
        m_refreshing = false;
        QTimer::singleShot(0, this, &ECalendar::refreshCalendar);
        return true;
    };
    m_refreshing = true;
    m_originalHeader->hide();
    m_controller->setVisible(!m_header && m_controllerType != "none");
    m_heading->setVisible(m_controllerType != "select");
    m_year->setVisible(m_controllerType == "select");
    m_month->setVisible(m_controllerType == "select");
    m_heading->setText(QDate(yearShown(), monthShown(), 1).toString("yyyy-MM"));
    if (m_header)
    {
        const auto header = m_header;
        header->setProperty("year", yearShown());
        if (stale())
            return;
        if (!header || header != m_header)
        {
            m_refreshing = false;
            QTimer::singleShot(0, this, &ECalendar::refreshCalendar);
            return;
        }
        header->setProperty("month", monthShown() - 1);
        if (stale())
            return;
        if (!header || header != m_header)
        {
            m_refreshing = false;
            QTimer::singleShot(0, this, &ECalendar::refreshCalendar);
            return;
        }
    }
    const auto formatter = m_formatter;
    QVariantList years, months;
    for (int year = qMax(1, yearShown() - 100); year <= qMin(9999, yearShown() + 100); ++year)
    {
        QString label = QString::number(year);
        if (formatter)
            try
            {
                label = formatter(year, "year");
            }
            catch (...)
            {
            }
        if (stale())
            return;
        years.append(QVariantMap{{"label", label}, {"value", year}});
    }
    for (int month = 1; month <= 12; ++month)
    {
        QString label = locale().standaloneMonthName(month, QLocale::ShortFormat);
        if (formatter)
            try
            {
                label = formatter(month, "month");
            }
            catch (...)
            {
            }
        if (stale())
            return;
        months.append(QVariantMap{{"label", label}, {"value", month}});
    }
    m_year->setOptions(years);
    m_month->setOptions(months);
    m_year->setValue(yearShown());
    m_month->setValue(monthShown());
    const auto tokens = EControlStyle::tokens();
    m_heading->setColor(tokens.textPrimary);
    const bool todayAllowed = dateAllowed(QDate::currentDate());
    if (stale())
        return;
    m_controller->findChild<EButton *>("calendarAction0")->setEnabled(todayAllowed);
    const auto first  = m_validated.size() == 2 ? m_validated.first().toDate() : QDate(yearShown(), monthShown(), 1);
    const auto second = QDate(first.year(), first.month(), 1).addMonths(1);
    m_second->setVisible(displayedMonths() == 2);
    m_second->setCurrentPage(second.year(), second.month());
    m_second->setSelectedDate(selectedDay().isValid() ? selectedDay() : first);
    m_second->setCurrentPage(second.year(), second.month());
    setFirstDayOfWeek(locale().firstDayOfWeek());
    m_second->setFirstDayOfWeek(firstDayOfWeek());
    m_second->setLocale(locale());
    m_second->setFont(font());
    QTextCharFormat header;
    header.setForeground(tokens.textRegular);
    header.setBackground(tokens.surface);
    m_second->setHeaderTextFormat(header);
    m_second->setWeekdayTextFormat(Qt::Saturday, header);
    m_second->setWeekdayTextFormat(Qt::Sunday, header);
    m_second->setStyleSheet(QString("QCalendarWidget,QAbstractItemView "
                                    "{background:%1;color:%2;selection-background-color:transparent;outline:0;}")
                                .arg(tokens.surface.name(), tokens.textRegular.name()));
    refreshDateCells();
    if (stale())
        return;
    updateCells();
    m_second->findChild<QTableView *>()->viewport()->update();
    m_refreshing = false;
    arrangeCalendar();
    if (guard)
        update();
}
QDate ECalendar::displayMonth(int index) const
{
    const auto first = m_validated.size() == 2 ? m_validated.first().toDate() : QDate(yearShown(), monthShown(), 1);
    return QDate(first.year(), first.month(), 1).addMonths(index);
}
void ECalendar::refreshDateCells()
{
    QPointer<ECalendar> guard(this);
    const auto revision = m_calendarRevision;
    const auto factory  = m_dateFactory;
    QSet<QWidget *> reserved;
    for (auto *widget : findChildren<QWidget *>())
        reserved.insert(widget);
    for (auto *widget = static_cast<QWidget *>(this); widget; widget = widget->parentWidget())
        reserved.insert(widget);
    const int count = displayedMonths() * 42;
    while (m_cells.size() > count)
    {
        if (m_cells.last())
            m_cells.last()->deleteLater();
        m_cells.removeLast();
        m_cellContexts.removeLast();
    }
    m_cells.resize(count);
    m_cellContexts.resize(count);
    QSet<QDate> allowed;
    for (int index = 0; index < count; ++index)
    {
        const auto month   = displayMonth(index / 42);
        const int offset   = (month.dayOfWeek() - locale().firstDayOfWeek() + 7) % 7;
        const auto date    = month.addDays((offset ? -offset : -7) + index % 42);
        const bool enabled = dateAllowed(date);
        if (!guard || revision != m_calendarRevision)
            return;
        if (enabled)
            allowed.insert(date);
        if (!factory)
            continue;
        const QVariantMap context{{"date", date},
                                  {"day", date.toString(Qt::ISODate)},
                                  {"isSelected", value().toString() == date.toString(Qt::ISODate)},
                                  {"type",
                                   date.month() == month.month() ? "current-month"
                                   : date < month                ? "prev-month"
                                                                 : "next-month"}};
        if (m_cellContexts[index] == context && m_cells[index])
            continue;
        const bool created       = !m_cells[index];
        QPointer<QWidget> widget = m_cells[index];
        if (created)
            try
            {
                widget = factory(context, this);
            }
            catch (...)
            {
            }
        if (!guard)
        {
            if (widget && !reserved.contains(widget))
                widget->deleteLater();
            return;
        }
        if (revision != m_calendarRevision)
        {
            if (created && widget && !reserved.contains(widget))
                widget->deleteLater();
            return;
        }
        if (widget && (created && reserved.contains(widget) || widget == this || widget->isAncestorOf(this) ||
                       widget == m_header || widget == m_heading || widget == m_year || widget == m_month ||
                       widget == m_controller || widget == m_originalHeader || widget == m_second ||
                       widget->objectName() == "qt_calendar_calendarview" || created && m_cells.contains(widget)))
            widget = nullptr;
        m_cells[index]        = widget;
        m_cellContexts[index] = context;
        if (!widget)
            continue;
        widget->setParent(this);
        if (!guard || revision != m_calendarRevision)
            return;
        if (!widget)
            continue;
        widget->hide();
        if (!guard || revision != m_calendarRevision)
            return;
        if (!widget)
            continue;
        for (auto it = context.cbegin(); it != context.cend(); ++it)
        {
            widget->setProperty(it.key().toUtf8().constData(), it.value());
            if (!guard || revision != m_calendarRevision)
                return;
            if (!widget)
                break;
        }
        if (created && widget)
            connect(widget,
                    &QObject::destroyed,
                    this,
                    [this]
                    {
                        QTimer::singleShot(0,
                                           this,
                                           [this]
                                           {
                                               updateCells();
                                               m_second->findChild<QTableView *>()->viewport()->update();
                                           });
                    });
    }
    m_allowedDates = allowed;
}
void ECalendar::arrangeCalendar()
{
    if (!m_second)
        return;
    const QPointer<ECalendar> guard(this);
    if (auto *periods = findChild<QWidget *>("datePanelPeriods", Qt::FindDirectChildrenOnly))
        periods->hide();
    const int width  = qMax(0, this->width() - 24);
    int headerHeight = 0;
    if (m_header)
    {
        const auto header = m_header;
        const int hint    = header->sizeHint().height();
        if (!guard || !header || header != m_header)
            return;
        headerHeight = hint < 0 ? header->height() : hint;
        header->setGeometry(12, 12, width, headerHeight);
        if (!guard || header != m_header)
            return;
    }
    const bool controller = !m_header && m_controllerType != "none";
    m_controller->setGeometry(12, 12, width, 32);
    m_heading->setGeometry(0, 0, qMax(0, width - 128), 32);
    const int yearWidth = qMax(80, width - 228);
    m_year->setGeometry(0, 0, yearWidth, 32);
    m_month->setGeometry(yearWidth + 4, 0, 96, 32);
    const int start = m_controllerType == "select" ? yearWidth + 104 : qMax(0, width - 128) + 4;
    for (int index = 0; index < 3; ++index)
        m_controller->findChild<EButton *>("calendarAction" + QString::number(index - 1))
            ->setGeometry(start + index * 40, 0, 36, 32);
    const int count = displayedMonths();
    const qreal monthHeight =
        qMax(0., (height() - 24. - headerHeight - (m_controllerType == "none" ? 0 : 32) - 16 * count) / count);
    const qreal top = 12 + headerHeight + (headerHeight > 0 || controller ? 16 : 0) + (controller ? 32 : 0);
    for (int index = 0; index < count; ++index)
    {
        auto *calendar = index == 0 ? static_cast<QCalendarWidget *>(this) : m_second;
        auto *view     = calendar->findChild<QTableView *>();
        static_cast<CalendarDelegate *>(view->itemDelegate())
            ->setMonth(displayMonth(index), QSizeF(width, monthHeight));
        const int paintWidth  = qCeil(6 * width / 7. + qCeil(width / 7.));
        const qreal dayHeight = qMax(0., monthHeight - 32) / 6.;
        const int paintHeight = qCeil(32 + 5 * dayHeight + qCeil(dayHeight));
        const QRect geometry(12, qRound(top + index * (monthHeight + 16)), paintWidth, paintHeight);
        if (index)
        {
            m_second->setGeometry(geometry);
            view->setGeometry(m_second->rect());
        }
        else
            view->setGeometry(geometry);
        view->show();
        for (int column = 0; column < 7; ++column)
            view->setColumnWidth(column, qRound((column + 1) * width / 7.) - qRound(column * width / 7.));
        view->setRowHeight(0, 32);
        for (int row = 0; row < 6; ++row)
            view->setRowHeight(row + 1,
                               qRound((row + 1) * (monthHeight - 32) / 6.) - qRound(row * (monthHeight - 32) / 6.));
        view->viewport()->update();
    }
}
void ECalendar::resizeEvent(QResizeEvent *event)
{
    QPointer<ECalendar> guard(this);
    EDatePickerPanel::resizeEvent(event);
    if (guard)
        arrangeCalendar();
}
void ECalendar::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(painter,
                               rect(),
                               4,
                               isEnabled() ? tokens.surface : tokens.surfaceDisabled,
                               isEnabled() ? tokens.border : tokens.borderDisabled);
}
bool ECalendar::event(QEvent *event)
{
    QPointer<ECalendar> guard(this);
    const bool result = EDatePickerPanel::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::LocaleChange && m_second)
    {
        QTimer::singleShot(0, this, [this] { setRange(m_range); });
    }
    if (event->type() == QEvent::FontChange && m_second)
        QTimer::singleShot(0, this, &ECalendar::refreshCalendar);
    if (guard && (event->type() == QEvent::LayoutRequest || event->type() == QEvent::Show) && m_second)
        arrangeCalendar();
    return result;
}
bool ECalendar::eventFilter(QObject *object, QEvent *event)
{
    for (auto *view : findChildren<QTableView *>())
        if (object == view->viewport())
        {
            if (event->type() == QEvent::MouseMove)
                return false;
            if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonRelease ||
                event->type() == QEvent::MouseButtonDblClick)
            {
                const auto *mouse = static_cast<QMouseEvent *>(event);
                if (mouse->button() != Qt::LeftButton)
                    return false;
                if (event->type() == QEvent::MouseButtonRelease)
                {
                    const auto date =
                        static_cast<CalendarDelegate *>(view->itemDelegate())->dateAt(view->indexAt(mouse->pos()));
                    if (date.isValid())
                        selectDate(date);
                }
                return true;
            }
        }
    for (auto *view : findChildren<QTableView *>())
        if (object == view && event->type() == QEvent::KeyPress)
        {
            EDatePickerPanel::keyPressEvent(static_cast<QKeyEvent *>(event));
            return true;
        }
    return EDatePickerPanel::eventFilter(object, event);
}
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
void ECalendar::paintCell(QPainter *painter, const QRect &rect, QDate date) const
#else
void ECalendar::paintCell(QPainter *painter, const QRect &rect, const QDate &date) const
#endif
{
    drawDate(painter, rect, date, 0);
}
void ECalendar::drawDate(QPainter *painter, const QRect &rect, const QDate &date, int month) const
{
    const auto tokens   = EControlStyle::tokens();
    const auto display  = displayMonth(month);
    const bool selected = value().toString() == date.toString(Qt::ISODate), allowed = m_allowedDates.contains(date);
    painter->save();
    painter->setFont(font());
    EControlStyle::drawSurface(*painter, rect, 0, selected ? tokens.surfacePressed : tokens.surface, tokens.border);
    if (m_marks.contains(date))
        painter->fillRect(rect.adjusted(1, 1, -1, -1), m_marks.value(date));
    bool rendered    = false;
    const int offset = (display.dayOfWeek() - locale().firstDayOfWeek() + 7) % 7;
    const int cell   = month * 42 + display.addDays(offset ? -offset : -7).daysTo(date);
    if (cell >= 0 && cell < m_cells.size())
    {
        const auto widget = m_cells[cell];
        if (widget)
        {
            widget->resize(rect.size());
            QPixmap pixmap(rect.size());
            pixmap.fill(Qt::transparent);
            widget->render(&pixmap, QPoint(), QRegion(), QWidget::DrawChildren);
            painter->drawPixmap(rect.topLeft(), pixmap);
            rendered = true;
        }
    }
    if (!rendered)
    {
        if (date.month() != display.month() || !allowed)
            painter->setOpacity(.35);
        painter->setPen(selected || date == QDate::currentDate() ? ETheme::instance()->primary() : tokens.textRegular);
        EControlStyle::drawText(
            *painter, rect.adjusted(10, 10, -4, -4), Qt::AlignLeft | Qt::AlignTop, QString::number(date.day()));
    }
    painter->restore();
}
}
