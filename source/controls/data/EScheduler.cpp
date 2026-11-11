#include <QDrag>
#include <QPainter>
#include <QMimeData>
#include <algorithm>
#include <QDropEvent>
#include <QGridLayout>
#include <QMouseEvent>
#include <QScrollArea>
#include <QApplication>
#include <QDragEnterEvent>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
const auto eventMime = "application/x-eui-scheduler-event";
bool equalKey(const QVariant &a, const QVariant &b)
{
    return a.userType() == b.userType() && a == b;
}
class EventCard : public ETextButton
{
public:
    explicit EventCard(QWidget *parent) : ETextButton(parent) {}
    QVariant key;
    bool draggable = false;
    QColor accent;

protected:
    void paintEvent(QPaintEvent *) override
    {
        const QColor color = accent.isValid() ? accent : ETheme::instance()->primary();
        auto background    = color;
        background.setAlphaF(underMouse() ? .24 : ETheme::instance()->dark() ? .18 : .1);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        painter.setBrush(background);
        painter.drawRoundedRect(rect(), 4, 4);
        painter.setBrush(color);
        painter.drawRoundedRect(QRectF(0, 5, 3, qMax(0, height() - 10)), 1, 1);
        painter.setPen(!isEnabled()                 ? EControlStyle::tokens().textDisabled
                       : ETheme::instance()->dark() ? color.lighter(140)
                                                    : color.darker(115));
        auto font = painter.font();
        font.setPixelSize(12);
        painter.setFont(font);
        painter.drawText(rect().adjusted(8, 0, -6, 0),
                         Qt::AlignLeft | Qt::AlignVCenter,
                         painter.fontMetrics().elidedText(text(), Qt::ElideRight, qMax(0, width() - 14)));
        if (hasFocus())
        {
            painter.setPen(color);
            painter.setBrush(Qt::NoBrush);
            painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 4, 4);
        }
    }
    void mousePressEvent(QMouseEvent *event) override
    {
        m_start = event->pos();
        ETextButton::mousePressEvent(event);
    }
    void mouseMoveEvent(QMouseEvent *event) override
    {
        if (draggable && isEnabled() && event->buttons().testFlag(Qt::LeftButton) &&
            (event->pos() - m_start).manhattanLength() >= QApplication::startDragDistance())
        {
            QByteArray bytes;
            QDataStream stream(&bytes, QIODevice::WriteOnly);
            stream << key;
            auto *data = new QMimeData;
            data->setData(eventMime, bytes);
            auto *drag = new QDrag(this);
            drag->setMimeData(data);
            setDown(false);
            drag->exec(Qt::MoveAction);
            return;
        }
        ETextButton::mouseMoveEvent(event);
    }

private:
    QPoint m_start;
};
class DayCell : public QFrame
{
public:
    explicit DayCell(QWidget *parent) : QFrame(parent) { setAcceptDrops(true); }
    std::function<void()> clicked;
    std::function<bool(const QVariant &)> dropped;

protected:
    void mousePressEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton && clicked)
        {
            clicked();
            event->accept();
        }
        else
            QFrame::mousePressEvent(event);
    }
    void dragEnterEvent(QDragEnterEvent *event) override
    {
        if (isEnabled() && dropped && event->mimeData()->hasFormat(eventMime))
            event->acceptProposedAction();
    }
    void dragMoveEvent(QDragMoveEvent *event) override
    {
        if (isEnabled() && dropped && event->mimeData()->hasFormat(eventMime))
            event->acceptProposedAction();
    }
    void dropEvent(QDropEvent *event) override
    {
        if (!isEnabled() || !dropped || !event->mimeData()->hasFormat(eventMime))
            return;
        QDataStream stream(event->mimeData()->data(eventMime));
        QVariant key;
        stream >> key;
        if (stream.status() == QDataStream::Ok && dropped(key))
            event->acceptProposedAction();
    }
};
}
EScheduler::EScheduler(QWidget *parent)
    : EContainer(parent), m_title(new EText(this)), m_grid(new QWidget(this)), m_toolbar(new ESpace(this))
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    setSpacing(12);
    m_toolbar->setSize(8);
    auto *today = new EButton(m_toolbar);
    today->setObjectName("schedulerToday");
    m_toolbar->addWidget(today);
    connect(today, &EButton::clicked, this, [this] { setDate(QDate::currentDate()); });
    for (int delta : {-1, 1})
    {
        auto *button = new ETextButton(m_toolbar);
        button->setText(delta < 0 ? QStringLiteral("‹") : QStringLiteral("›"));
        button->setFixedWidth(32);
        m_toolbar->addWidget(button);
        connect(button, &ETextButton::clicked, this, [this, delta] { navigate(delta); });
    }
    auto font = m_title->font();
    font.setPixelSize(16);
    font.setBold(true);
    m_title->setFont(font);
    m_toolbar->addWidget(m_title, 1);
    for (const auto &view : QStringList{"day", "week", "month"})
    {
        auto *button = new ETextButton(m_toolbar);
        button->setCheckable(true);
        button->setObjectName("schedulerView-" + view);
        button->setProperty("schedulerView", view);
        m_toolbar->addWidget(button);
        connect(button, &ETextButton::clicked, this, [this, view] { setView(view); });
    }
    addWidget(m_toolbar);
    addWidget(m_grid, 1);
    new QGridLayout(m_grid);
    connect(ETheme::instance(), &ETheme::changed, this, &EScheduler::rebuild);
    rebuild();
}
QDate EScheduler::date() const
{
    return m_date;
}
QString EScheduler::view() const
{
    return m_view;
}
bool EScheduler::readOnly() const
{
    return m_readOnly;
}
bool EScheduler::draggable() const
{
    return m_draggable;
}
int EScheduler::firstDayOfWeek() const
{
    return m_firstDay;
}
QString EScheduler::errorString() const
{
    return m_error;
}
QVariantList EScheduler::events() const
{
    return m_events;
}
QSize EScheduler::sizeHint() const
{
    return QSize(840, m_view == "month" ? 580 : 400);
}
QList<QDate> EScheduler::visibleDays() const
{
    if (!m_date.isValid())
        return {};
    QDate first = m_view == "month" ? QDate(m_date.year(), m_date.month(), 1) : m_date;
    if (m_view != "day")
        first = first.addDays(-((first.dayOfWeek() % 7 - m_firstDay + 7) % 7));
    QList<QDate> result;
    const int count = m_view == "day" ? 1 : m_view == "week" ? 7 : 42;
    for (int index = 0; index < count; ++index)
        result.append(first.addDays(index));
    return result;
}
QVariantList EScheduler::eventsFor(const QDate &day) const
{
    if (!m_error.isEmpty() || !day.isValid())
        return {};
    const QDateTime start(day, QTime(0, 0)), end(day.addDays(1), QTime(0, 0));
    QVariantList result;
    for (const auto &raw : m_events)
    {
        const auto event = raw.toMap();
        if (event.value("start").toDateTime() < end && event.value("end").toDateTime() > start)
            result.append(raw);
    }
    std::stable_sort(result.begin(),
                     result.end(),
                     [](const QVariant &a, const QVariant &b)
                     { return a.toMap().value("start").toDateTime() < b.toMap().value("start").toDateTime(); });
    return result;
}
void EScheduler::setDate(const QDate &date)
{
    if (!date.isValid() || date == m_date)
        return;
    m_date = date;
    rebuild();
    emit dateChanged(date);
}
void EScheduler::setView(const QString &view)
{
    if (!QStringList{"day", "week", "month"}.contains(view) || view == m_view)
        return;
    m_view = view;
    rebuild();
    updateGeometry();
    emit viewChanged(view);
}
void EScheduler::setFirstDayOfWeek(int day)
{
    if (day < 0 || day > 6 || day == m_firstDay)
        return;
    m_firstDay = day;
    rebuild();
}
void EScheduler::setReadOnly(bool value)
{
    m_readOnly = value;
    rebuild();
}
void EScheduler::setDraggable(bool value)
{
    m_draggable = value;
    rebuild();
}
void EScheduler::setEventFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory)
{
    m_factory = std::move(factory);
    rebuild();
}
bool EScheduler::navigate(int delta)
{
    if (!isEnabled())
        return false;
    QDate next =
        m_view == "month" ? m_date.addMonths(delta) : m_date.addDays(qint64(delta) * (m_view == "week" ? 7 : 1));
    if (!next.isValid())
        return false;
    setDate(next);
    return true;
}
bool EScheduler::setEvents(const QVariantList &events)
{
    QVariantList keys;
    for (const auto &raw : events)
    {
        const auto event = raw.toMap();
        const auto key   = event.value("key");
        bool duplicate   = false;
        for (const auto &existing : keys)
            duplicate = duplicate || equalKey(existing, key);
        const auto start = event.value("start").toDateTime(), end = event.value("end").toDateTime();
        if (raw.userType() != QMetaType::QVariantMap || !event.contains("key") || duplicate || !start.isValid() ||
            !end.isValid() || end <= start)
        {
            m_error = "invalid-event";
            return false;
        }
        keys.append(key);
    }
    m_error.clear();
    m_events = events;
    rebuild();
    emit changed(events);
    return true;
}
bool EScheduler::moveEvent(const QVariant &key, const QDateTime &start)
{
    if (!isEnabled() || m_readOnly || !m_error.isEmpty() || !start.isValid())
        return false;
    for (int index = 0; index < m_events.size(); ++index)
    {
        auto event = m_events[index].toMap();
        if (!equalKey(event.value("key"), key) || event.value("disabled").toBool())
            continue;
        const auto previous = event.value("start").toDateTime();
        const auto end      = start.addMSecs(previous.msecsTo(event.value("end").toDateTime()));
        if (!end.isValid() || end <= start)
            return false;
        event["start"]  = start;
        event["end"]    = end;
        m_events[index] = event;
        rebuild();
        emit eventMoved(event, previous);
        emit changed(m_events);
        return true;
    }
    return false;
}
bool EScheduler::resizeEvent(const QVariant &key, const QDateTime &end)
{
    if (!isEnabled() || m_readOnly || !m_error.isEmpty() || !end.isValid())
        return false;
    for (int index = 0; index < m_events.size(); ++index)
    {
        auto event = m_events[index].toMap();
        if (!equalKey(event.value("key"), key) || event.value("disabled").toBool() ||
            end <= event.value("start").toDateTime())
            continue;
        event["end"]    = end;
        m_events[index] = event;
        rebuild();
        emit changed(m_events);
        return true;
    }
    return false;
}
bool EScheduler::dropEvent(const QVariant &key, const QDate &day)
{
    if (!m_draggable || !day.isValid())
        return false;
    for (const auto &raw : m_events)
    {
        const auto event = raw.toMap();
        if (equalKey(event.value("key"), key))
        {
            const auto original = event.value("start").toDateTime();
            auto next           = original;
            next.setDate(day);
            return moveEvent(key, next);
        }
    }
    return false;
}
void EScheduler::changeEvent(QEvent *event)
{
    EContainer::changeEvent(event);
    if (event->type() == QEvent::LocaleChange || event->type() == QEvent::LanguageChange)
        rebuild();
}
void EScheduler::rebuild()
{
    if (!m_grid)
        return;
    const bool chinese = locale().language() == QLocale::Chinese;
    m_toolbar->findChild<EButton *>("schedulerToday")->setText(chinese ? QStringLiteral("今天") : QString("Today"));
    m_title->setText(m_date.toString(m_view == "month" ? "yyyy / MM" : "yyyy / MM / dd"));
    for (auto *button : m_toolbar->findChildren<ETextButton *>())
    {
        const auto view = button->property("schedulerView").toString();
        if (view.isEmpty())
            continue;
        button->setText(chinese ? (view == "day"    ? QStringLiteral("日")
                                   : view == "week" ? QStringLiteral("周")
                                                    : QStringLiteral("月"))
                                : view.left(1).toUpper() + view.mid(1));
        button->setChecked(view == m_view);
        button->setStyleType(view == m_view ? EStyle::Primary : EStyle::Default);
    }
    auto *grid = qobject_cast<QGridLayout *>(m_grid->layout());
    while (auto *item = grid->takeAt(0))
    {
        if (item->widget())
        {
            item->widget()->hide();
            item->widget()->deleteLater();
        }
        delete item;
    }
    for (int row = 0; row < grid->rowCount(); ++row)
        grid->setRowStretch(row, 0);
    for (int column = 0; column < grid->columnCount(); ++column)
        grid->setColumnStretch(column, 0);
    grid->setContentsMargins(1, 1, 1, 1);
    grid->setSpacing(1);
    const int columns = m_view == "day" ? 1 : 7, offset = m_view == "month" ? 1 : 0;
    const auto days = visibleDays();
    for (int column = 0; column < columns; ++column)
    {
        grid->setColumnStretch(column, 1);
        if (offset)
        {
            auto *weekday =
                new EText(locale().standaloneDayName((column + m_firstDay + 6) % 7 + 1, QLocale::ShortFormat), m_grid);
            weekday->setAlignment(Qt::AlignCenter);
            weekday->setFixedHeight(32);
            grid->addWidget(weekday, 0, column);
        }
    }
    for (int index = 0; index < days.size(); ++index)
    {
        const auto day = days[index];
        auto *cell     = new DayCell(m_grid);
        cell->setObjectName("schedulerDay");
        cell->setProperty("date", day);
        const auto tokens = EControlStyle::tokens();
        cell->setStyleSheet(QString("EUI--EScheduler QFrame#schedulerDay {background:%1;border-right:1px solid "
                                    "%2;border-bottom:1px solid %2;}")
                                .arg(day.month() == m_date.month() ? tokens.surface.name() : tokens.surfaceHover.name(),
                                     tokens.border.name()));
        auto *column = new QVBoxLayout(cell);
        column->setContentsMargins(6, 6, 6, 3);
        column->setSpacing(4);
        auto *label = new ETextButton(cell);
        label->setObjectName("schedulerDayLabel");
        label->setText(m_view == "month" ? QString::number(day.day())
                                         : locale().standaloneDayName(day.dayOfWeek(), QLocale::ShortFormat) + " " +
                                               day.toString("M/d"));
        label->setFixedHeight(24);
        label->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
        if (day == QDate::currentDate())
            label->setStyleType(EStyle::Primary);
        column->addWidget(label);
        cell->clicked = [this, day]
        {
            if (isEnabled())
                emit slotClicked(day);
        };
        connect(label,
                &ETextButton::clicked,
                this,
                [this, day]
                {
                    if (isEnabled())
                        emit slotClicked(day);
                });
        if (m_draggable && !m_readOnly)
            cell->dropped = [this, day](const QVariant &key) { return dropEvent(key, day); };
        auto *scroll = new QScrollArea(cell);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setWidgetResizable(true);
        scroll->setStyleSheet("QScrollArea {background:transparent;border:0;}");
        scroll->viewport()->setAutoFillBackground(false);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        auto *events = new DayCell(scroll);
        events->setStyleSheet("background:transparent;border:0;");
        events->clicked   = cell->clicked;
        events->dropped   = cell->dropped;
        auto *eventColumn = new QVBoxLayout(events);
        eventColumn->setContentsMargins(0, 0, 0, 0);
        eventColumn->setSpacing(4);
        for (const auto &raw : eventsFor(day))
        {
            const auto event = raw.toMap();
            auto *card       = new EventCard(events);
            card->setObjectName("schedulerEvent");
            card->key = event.value("key");
            card->setProperty("eventKey", card->key);
            card->draggable = m_draggable && !m_readOnly;
            card->setEnabled(!event.value("disabled").toBool());
            card->setMinimumHeight(28);
            card->setText((event.value("allDay").toBool() ? QString()
                                                          : event.value("start").toDateTime().toString("hh:mm") + " ") +
                          event.value("title").toString());
            card->setToolTip(card->text());
            card->setStyleType(EStyle::Primary);
            card->accent = QColor(event.value("color").toString());
            connect(card, &EventCard::clicked, this, [this, event] { emit eventClicked(event); });
            if (m_factory)
                try
                {
                    if (auto *content = m_factory(event, card))
                    {
                        auto *layout = new QVBoxLayout(card);
                        layout->setContentsMargins(0, 0, 0, 0);
                        layout->addWidget(content);
                        card->setText({});
                    }
                }
                catch (...)
                {
                }
            eventColumn->addWidget(card);
        }
        eventColumn->addStretch();
        scroll->setWidget(events);
        column->addWidget(scroll, 1);
        const int row = index / columns + offset;
        grid->addWidget(cell, row, index % columns);
        grid->setRowStretch(row, 1);
    }
}
}
