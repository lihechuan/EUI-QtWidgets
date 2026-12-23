#include <cmath>
#include <QPainter>
#include <QScrollBar>
#include <functional>
#include <QMouseEvent>
#include <QPainterPath>

#include "EVisualPlanning.h"
#include "../../style/ETheme.h"

namespace EUI
{
namespace
{
constexpr int LabelWidth = 164;

int durationOf(const QVariantMap &task)
{
    return task.value("milestone").toBool() ? 0 : task.value("duration").toInt();
}
bool dayNumber(const QVariant &value)
{
    bool ok      = false;
    const auto n = value.toDouble(&ok);
    return ok && n >= 0 && n <= 3660 && std::floor(n) == n && value.userType() != QMetaType::Bool;
}
}

EGantt::EGantt(QWidget *parent) : QAbstractScrollArea(parent)
{
    m_date = QDate::currentDate();
    setFrameShape(NoFrame);
    viewport()->setMouseTracking(true);
    connect(ETheme::instance(), &ETheme::changed, viewport(), qOverload<>(&QWidget::update));
    updateRanges();
}
QSize EGantt::sizeHint() const
{
    return QSize(720, qBound(140, int(m_rows.size() + 1) * m_rowHeight + 18, 520));
}
int EGantt::dayCount() const
{
    return m_days;
}
int EGantt::dayWidth() const
{
    return m_dayWidth;
}
int EGantt::rowHeight() const
{
    return m_rowHeight;
}
bool EGantt::editable() const
{
    return m_editable;
}
QDate EGantt::startDate() const
{
    return m_date;
}
QVariantList EGantt::tasks() const
{
    return m_tasks;
}
QVariantList EGantt::rows() const
{
    return m_rows;
}
void EGantt::setDayCount(int value)
{
    m_days = qBound(1, value, 3660);
    updateRanges();
}
void EGantt::setDayWidth(int value)
{
    m_dayWidth = qBound(16, value, 800);
    updateRanges();
}
void EGantt::setRowHeight(int value)
{
    m_rowHeight = qBound(24, value, 512);
    updateRanges();
}
void EGantt::setEditable(bool value)
{
    m_editable = value;
    m_active   = -1;
    viewport()->update();
}
void EGantt::setStartDate(const QDate &date)
{
    if (date.isValid())
    {
        m_date = date;
        viewport()->update();
    }
}
void EGantt::setTasks(const QVariantList &tasks)
{
    m_active = -1;
    m_tasks  = tasks;
    m_rows.clear();
    QMap<QString, QVariantList> children;
    for (const auto &entry : tasks)
    {
        const auto task = entry.toMap();
        if (!task.contains("id") || task.value("id").toString().isEmpty() || !dayNumber(task.value("start")))
            continue;
        if (!task.value("milestone").toBool() && (!dayNumber(task.value("duration")) || durationOf(task) < 1))
            continue;
        children[task.value("parentId").toString()].append(task);
    }
    QSet<QString> seen;
    std::function<void(const QString &, int)> append = [&](const QString &parent, int level)
    {
        if (level > 100)
            return;
        const auto list = children.value(parent);
        for (const auto &item : list)
        {
            const auto id  = item.toMap().value("id");
            const auto key = id.toString();
            if (seen.contains(key))
                continue;
            seen.insert(key);
            m_rows.append(QVariantMap{{"task", item}, {"level", level}, {"branch", children.contains(key)}});
            if (!m_collapsed.contains(id))
                append(key, level + 1);
        }
    };
    append({}, 0);
    updateRanges();
}
int EGantt::indexOf(const QVariant &id) const
{
    for (int i = 0; i < m_tasks.size(); ++i)
        if (m_tasks.at(i).toMap().value("id") == id)
            return i;
    return -1;
}
bool EGantt::toggle(const QVariant &id)
{
    if (indexOf(id) < 0)
        return false;
    if (!m_collapsed.removeAll(id))
        m_collapsed.append(id);
    setTasks(m_tasks);
    return true;
}
bool EGantt::dependencyValid(const QVariantList &next, const QVariantMap &changed) const
{
    for (const auto &entry : next)
    {
        const auto task = entry.toMap();
        const auto ids  = task.value("dependsOn").toList();
        for (const auto &source : ids)
        {
            if (changed.value("id") != source && task.value("id") != changed.value("id"))
                continue;
            const auto before = next.value(indexOf(source)).toMap();
            if (before.isEmpty() || source == task.value("id") ||
                before.value("start").toLongLong() + durationOf(before) > task.value("start").toLongLong())
                return false;
        }
    }
    return true;
}
bool EGantt::schedule(const QVariant &id, int start, int duration)
{
    const int i = indexOf(id);
    auto task   = m_tasks.value(i).toMap();
    if (!isEnabled() || !m_editable || i < 0 || task.value("locked").toBool() || start < 0 || start > m_days)
        return false;
    if (task.value("milestone").toBool())
        duration = 0;
    else if (duration < 1 || duration > m_days - start)
        return false;
    task["start"]    = start;
    task["duration"] = duration;
    auto next        = m_tasks;
    next[i]          = task;
    if (!dependencyValid(next, task))
    {
        emit scheduleRejected(id);
        return false;
    }
    setTasks(next);
    emit taskChanged(task);
    return true;
}
void EGantt::updateRanges()
{
    const int w = qMax(1, viewport()->width() - LabelWidth);
    const int h = qMax(1, viewport()->height() - m_rowHeight);
    horizontalScrollBar()->setPageStep(w);
    verticalScrollBar()->setPageStep(h);
    horizontalScrollBar()->setRange(0, qMax(0, m_days * m_dayWidth - w));
    verticalScrollBar()->setRange(0, qMax(0, int(m_rows.size()) * m_rowHeight - h));
    viewport()->update();
    updateGeometry();
}
void EGantt::resizeEvent(QResizeEvent *event)
{
    QAbstractScrollArea::resizeEvent(event);
    updateRanges();
}
void EGantt::scrollContentsBy(int, int)
{
    viewport()->update();
}
QRect EGantt::taskRect(int row) const
{
    const auto task   = m_rows.value(row).toMap().value("task").toMap();
    const bool active = m_active == row;
    const int start   = qBound(0, task.value("start").toInt() + (active && !m_resize ? m_delta : 0), m_days);
    const int length  = qMax(1, durationOf(task) + (active && m_resize ? m_delta : 0));
    int x             = LabelWidth + start * m_dayWidth - horizontalScrollBar()->value();
    const int y       = (row + 1) * m_rowHeight - verticalScrollBar()->value();
    if (task.value("milestone").toBool())
        return QRect(x - 9, y + m_rowHeight / 2 - 9, 18, 18);
    return QRect(x + 2, y + m_rowHeight / 5, length * m_dayWidth - 4, m_rowHeight * 3 / 5);
}
void EGantt::paintEvent(QPaintEvent *)
{
    QPainter painter(viewport());
    const auto *theme  = ETheme::instance();
    const auto rect    = viewport()->rect();
    const auto scrollX = horizontalScrollBar()->value();
    const auto scrollY = verticalScrollBar()->value();
    painter.fillRect(rect, theme->surface());
    painter.setFont(font());
    painter.setClipRect(QRect(LabelWidth, 0, rect.width(), rect.height()));
    for (int d = scrollX / m_dayWidth; d < m_days; ++d)
    {
        const int x = LabelWidth + d * m_dayWidth - scrollX;
        if (x > rect.width())
            break;
        const auto date = m_date.addDays(d);
        if (date.dayOfWeek() > 5)
            painter.fillRect(QRect(x, 0, m_dayWidth, rect.height()), theme->background());
        painter.setPen(theme->border());
        painter.drawLine(x, 0, x, rect.height());
        painter.setPen(theme->text());
        painter.drawText(
            QRect(x, 0, m_dayWidth, m_rowHeight), Qt::AlignCenter, date.toString(m_dayWidth < 45 ? "dd" : "MM-dd"));
    }
    painter.setClipping(false);
    painter.setPen(theme->text());
    painter.drawText(QRect(8, 0, LabelWidth - 12, m_rowHeight),
                     Qt::AlignVCenter,
                     m_date.addDays(scrollX / m_dayWidth).toString("yyyy-MM"));
    painter.setClipRect(rect.adjusted(0, m_rowHeight, 0, 0));
    QMap<QString, int> positions;
    for (int i = 0; i < m_rows.size(); ++i)
        positions[m_rows.at(i).toMap().value("task").toMap().value("id").toString()] = i;
    painter.setRenderHint(QPainter::Antialiasing);
    for (int i = scrollY / m_rowHeight; i < m_rows.size(); ++i)
    {
        const int y = (i + 1) * m_rowHeight - scrollY;
        if (y >= rect.height())
            break;
        const auto row   = m_rows.at(i).toMap();
        const auto task  = row.value("task").toMap();
        const auto id    = task.value("id");
        const int offset = qMin(LabelWidth - 30, 8 + row.value("level").toInt() * 15);
        const auto title = task.value("label", task.value("title", task.value("name", id))).toString();
        painter.setPen(theme->border());
        painter.drawLine(0, y, rect.width(), y);
        painter.setPen(theme->text());
        if (row.value("branch").toBool())
            painter.drawText(QRect(offset, y, 14, m_rowHeight),
                             Qt::AlignCenter,
                             m_collapsed.contains(id) ? QStringLiteral("›") : QStringLiteral("⌄"));
        painter.drawText(QRect(offset + 16, y, LabelWidth - offset - 20, m_rowHeight),
                         Qt::AlignVCenter,
                         fontMetrics().elidedText(title, Qt::ElideRight, LabelWidth - offset - 20));
        painter.save();
        painter.setClipRect(rect.adjusted(LabelWidth, m_rowHeight, 0, 0));
        const auto bar = taskRect(i);
        const auto ids = task.value("dependsOn").toList();
        for (const auto &source : ids)
        {
            const auto before = positions.value(source.toString(), -1);
            if (before < 0)
                continue;
            const auto from = taskRect(before);
            QPainterPath link;
            link.moveTo(from.right(), from.center().y());
            const int bend = from.right() + 8;
            link.lineTo(bend, from.center().y());
            link.lineTo(bend, bar.center().y());
            link.lineTo(bar.left(), bar.center().y());
            painter.setPen(QPen(theme->text(), 1));
            painter.drawPath(link);
        }
        QColor fill = task.value("color").value<QColor>();
        if (!fill.isValid())
            fill = task.value("locked").toBool() ? QColor("#8192ac") : theme->primary();
        painter.setPen(Qt::NoPen);
        painter.setBrush(fill);
        if (task.value("milestone").toBool())
        {
            QPolygon points;
            points << QPoint(bar.center().x(), bar.top()) << QPoint(bar.right(), bar.center().y())
                   << QPoint(bar.center().x(), bar.bottom()) << QPoint(bar.left(), bar.center().y());
            painter.drawPolygon(points);
        }
        else
        {
            painter.drawRoundedRect(bar, 4, 4);
            painter.setPen(Qt::white);
            if (bar.width() > 36)
                painter.drawText(bar.adjusted(5, 0, -5, 0),
                                 Qt::AlignVCenter,
                                 fontMetrics().elidedText(title, Qt::ElideRight, bar.width() - 10));
        }
        painter.restore();
    }
}
void EGantt::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || event->pos().y() < m_rowHeight)
        return;
    const int row = (event->pos().y() + verticalScrollBar()->value()) / m_rowHeight - 1;
    if (row < 0 || row >= m_rows.size())
        return;
    const auto item = m_rows.at(row).toMap();
    const auto task = item.value("task").toMap();
    if (event->pos().x() < LabelWidth)
    {
        if (item.value("branch").toBool())
            toggle(task.value("id"));
        return;
    }
    const auto bar = taskRect(row);
    if (!m_editable || !bar.contains(event->pos()) || task.value("locked").toBool())
        return;
    m_resize = !task.value("milestone").toBool() && event->pos().x() >= bar.right() - 7;
    m_active = row;
    m_origin = event->pos().x();
    m_delta  = 0;
}
void EGantt::mouseMoveEvent(QMouseEvent *event)
{
    if (m_active < 0)
        return;
    m_delta = qRound(qreal(event->pos().x() - m_origin) / m_dayWidth);
    viewport()->update();
}
void EGantt::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_active < 0 || event->button() != Qt::LeftButton)
        return;
    const auto task  = m_rows.at(m_active).toMap().value("task").toMap();
    const auto delta = qRound(qreal(event->pos().x() - m_origin) / m_dayWidth);
    m_active         = -1;
    viewport()->update();
    if (delta)
        schedule(task.value("id"),
                 task.value("start").toInt() + (m_resize ? 0 : delta),
                 durationOf(task) + (m_resize ? delta : 0));
}
}
