#include <cmath>
#include <QPainter>
#include <QMouseEvent>
#include <QToolButton>
#include <QCoreApplication>

#include "EAdaptive.h"
#include "../data/EData.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"

namespace EUI
{
namespace
{
QString labelFor(const QVariant &item)
{
    return item.toMap().value("label", item).toString();
}

QPoint screenPoint(QMouseEvent *event)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return event->globalPosition().toPoint();
#else
    return event->globalPos();
#endif
}
}

EOverflowList::EOverflowList(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    m_more = new QToolButton(this);
    m_more->hide();
    connect(m_more, &QToolButton::clicked, this, [this] { emit overflowClicked(hiddenItems()); });
}
QToolButton *EOverflowList::overflowButton() const
{
    return m_more;
}
QVariantList EOverflowList::items() const
{
    return m_items;
}
int EOverflowList::maxVisible() const
{
    return m_limit;
}
int EOverflowList::visibleCount() const
{
    return m_shown;
}
bool EOverflowList::collapseStart() const
{
    return m_start;
}
QVariantList EOverflowList::hiddenItems() const
{
    return m_start ? m_items.mid(0, m_items.size() - m_shown) : m_items.mid(m_shown);
}
void EOverflowList::setMaxVisible(int count)
{
    m_limit = qMax(-1, count);
    fit();
}
void EOverflowList::setCollapseStart(bool start)
{
    m_start = start;
    fit();
}
void EOverflowList::setItems(const QVariantList &items)
{
    m_items = items;
    rebuild();
    emit itemsChanged();
}
void EOverflowList::setItemFactory(std::function<QWidget *(const QVariant &, int)> factory)
{
    m_factory = std::move(factory);
    rebuild();
}
QSize EOverflowList::sizeHint() const
{
    QSize size(0, 32);
    for (auto *item : m_widgets)
    {
        size.rwidth() += item->sizeHint().width() + 6;
        size.setHeight(qMax(size.height(), item->sizeHint().height()));
    }
    return size;
}
void EOverflowList::rebuild()
{
    for (auto *widget : m_widgets)
    {
        widget->hide();
        widget->deleteLater();
    }
    m_widgets.clear();
    for (int i = 0; i < m_items.size(); ++i)
    {
        const auto item = m_items.at(i);
        auto *widget    = m_factory ? m_factory(item, i) : nullptr;
        if (!widget)
        {
            auto *label = new QLabel(labelFor(item), this);
            label->setTextFormat(Qt::PlainText);
            widget = label;
        }
        widget->setParent(this);
        m_widgets.append(widget);
    }
    updateGeometry();
    fit();
}
void EOverflowList::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    fit();
}
void EOverflowList::fit()
{
    const int count    = m_widgets.size();
    const int previous = m_shown;
    int occupied       = 0;
    m_shown            = 0;
    const auto token   = [count](int n) { return "+" + QString::number(count - n); };
    for (int i = 0; i < count && (m_limit < 0 || i < m_limit); ++i)
    {
        auto *widget   = m_widgets.at(m_start ? count - 1 - i : i);
        const int next = occupied + (i ? 6 : 0) + widget->sizeHint().width();
        m_more->setText(token(i + 1));
        if (next + (i + 1 < count ? m_more->sizeHint().width() + 6 : 0) > width())
            break;
        occupied = next;
        ++m_shown;
    }
    const auto hidden = hiddenItems();
    QStringList labels;
    for (const auto &value : hidden)
        labels.append(labelFor(value).toHtmlEscaped());
    m_more->setToolTip(labels.join("\n"));
    m_more->setText(token(m_shown));
    m_more->setVisible(!hidden.isEmpty());
    int x            = 0;
    const auto place = [this, &x](QWidget *item)
    {
        const auto size = item->sizeHint().boundedTo(QSize(qMax(0, width() - x), height()));
        item->setGeometry(x, (height() - size.height()) / 2, size.width(), size.height());
        x += size.width() + 6;
    };
    if (m_start && !hidden.isEmpty())
        place(m_more);
    for (int i = 0; i < count; ++i)
    {
        auto *item      = m_widgets.at(i);
        const bool show = m_start ? i >= count - m_shown : i < m_shown;
        item->setVisible(show);
        if (show)
            place(item);
    }
    if (!m_start && !hidden.isEmpty())
        place(m_more);
    if (previous != m_shown)
        emit overflowChanged();
}

ETagGroup::ETagGroup(QWidget *parent) : EOverflowList(parent)
{
    setItemFactory(
        [this](const QVariant &item, int index)
        {
            auto *tag = new ETag(this);
            tag->setText(labelFor(item));
            tag->setClosable(m_closable);
            tag->setStyleType(m_style);
            connect(tag, &ETag::closed, this, [this, index] { remove(index); });
            return tag;
        });
}
bool ETagGroup::closable() const
{
    return m_closable;
}
void ETagGroup::setClosable(bool enabled)
{
    m_closable = enabled;
    rebuild();
}
void ETagGroup::setStyleType(EStyle style)
{
    m_style = style;
    rebuild();
}
bool ETagGroup::remove(int index)
{
    auto next = items();
    if (!isEnabled() || index < 0 || index >= next.size())
        return false;
    const auto value = next.takeAt(index);
    setItems(next);
    emit removed(index, value);
    return true;
}

EDragMove::EDragMove(QWidget *parent) : QFrame(parent)
{
    setHandle(this);
}
QWidget *EDragMove::handle() const
{
    return m_handle;
}
bool EDragMove::bounded() const
{
    return m_bounded;
}
void EDragMove::setBounded(bool enabled)
{
    m_bounded = enabled;
}
void EDragMove::setAxes(Qt::Orientations axes)
{
    m_axes = axes;
}
void EDragMove::setHandle(QWidget *handle)
{
    if (handle && handle != this && !isAncestorOf(handle))
        return;
    if (m_handle)
        m_handle->removeEventFilter(this);
    m_handle = handle ? handle : this;
    m_handle->installEventFilter(this);
    m_dragging = false;
}
bool EDragMove::moveTo(int left, int top)
{
    if (!isEnabled())
        return false;
    if (m_bounded && parentWidget())
    {
        const auto bounds = parentWidget()->contentsRect();
        left              = qBound(bounds.left(), left, qMax(bounds.left(), bounds.right() + 1 - width()));
        top               = qBound(bounds.top(), top, qMax(bounds.top(), bounds.bottom() + 1 - height()));
    }
    move(m_axes.testFlag(Qt::Horizontal) ? left : x(), m_axes.testFlag(Qt::Vertical) ? top : y());
    emit moved(pos());
    return true;
}
bool EDragMove::eventFilter(QObject *target, QEvent *event)
{
    if (target == m_handle && isEnabled())
    {
        if (event->type() == QEvent::MouseButtonPress)
        {
            auto *mouse = static_cast<QMouseEvent *>(event);
            if (mouse->button() != Qt::LeftButton)
                return false;
            m_offset   = screenPoint(mouse) - pos();
            m_dragging = true;
            return true;
        }
        if (m_dragging && event->type() == QEvent::MouseMove)
        {
            auto *mouse = static_cast<QMouseEvent *>(event);
            if (!(mouse->buttons() & Qt::LeftButton))
            {
                m_dragging = false;
                return false;
            }
            const auto point = screenPoint(mouse) - m_offset;
            moveTo(point.x(), point.y());
            return true;
        }
        if (m_dragging && event->type() == QEvent::MouseButtonRelease)
        {
            m_dragging = false;
            emit dragFinished(pos());
            return true;
        }
        if (event->type() == QEvent::UngrabMouse || event->type() == QEvent::Hide)
            m_dragging = false;
    }
    return QFrame::eventFilter(target, event);
}

EResizeBox::EResizeBox(QWidget *parent) : QFrame(parent)
{
    setMouseTracking(true);
    setMinimumSize(32, 32);
    setFrameShape(StyledPanel);
    setHandleSize(6);
}
void EResizeBox::setHandleSize(int size)
{
    m_handleSize = qBound(1, size, 64);
    setContentsMargins(m_handleSize, m_handleSize, m_handleSize, m_handleSize);
}
void EResizeBox::setEdges(Qt::Edges edges)
{
    m_edges = edges;
}
bool EResizeBox::resizeTo(int width, int height)
{
    if (!isEnabled())
        return false;
    resize(QSize(width, height).expandedTo(minimumSize()).boundedTo(maximumSize()));
    return true;
}
Qt::Edges EResizeBox::hit(const QPoint &point) const
{
    Qt::Edges edges;
    if (point.x() < m_handleSize)
        edges |= Qt::LeftEdge;
    else if (point.x() >= width() - m_handleSize)
        edges |= Qt::RightEdge;
    if (point.y() < m_handleSize)
        edges |= Qt::TopEdge;
    else if (point.y() >= height() - m_handleSize)
        edges |= Qt::BottomEdge;
    return edges & m_edges;
}
void EResizeBox::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && (m_active = hit(event->pos())))
    {
        m_rect   = geometry();
        m_origin = screenPoint(event);
        event->accept();
        return;
    }
    QFrame::mousePressEvent(event);
}
void EResizeBox::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_active)
    {
        const auto edges      = hit(event->pos());
        const bool horizontal = edges & (Qt::LeftEdge | Qt::RightEdge);
        const bool vertical   = edges & (Qt::TopEdge | Qt::BottomEdge);
        if (horizontal && vertical)
            setCursor(edges.testFlag(Qt::TopEdge) == edges.testFlag(Qt::LeftEdge) ? Qt::SizeFDiagCursor
                                                                                  : Qt::SizeBDiagCursor);
        else if (horizontal || vertical)
            setCursor(horizontal ? Qt::SizeHorCursor : Qt::SizeVerCursor);
        else
            unsetCursor();
        return;
    }
    if (!(event->buttons() & Qt::LeftButton))
    {
        m_active = {};
        return;
    }
    const auto delta = screenPoint(event) - m_origin;
    auto size        = m_rect.size();
    if (m_active & Qt::LeftEdge)
        size.rwidth() -= delta.x();
    if (m_active & Qt::RightEdge)
        size.rwidth() += delta.x();
    if (m_active & Qt::TopEdge)
        size.rheight() -= delta.y();
    if (m_active & Qt::BottomEdge)
        size.rheight() += delta.y();
    size       = size.expandedTo(minimumSize()).boundedTo(maximumSize());
    auto point = m_rect.topLeft();
    if (m_active & Qt::LeftEdge)
        point.rx() += m_rect.width() - size.width();
    if (m_active & Qt::TopEdge)
        point.ry() += m_rect.height() - size.height();
    setGeometry(QRect(point, size));
}
void EResizeBox::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_active && event->button() == Qt::LeftButton)
    {
        m_active = {};
        emit resizeFinished(size());
        return;
    }
    QFrame::mouseReleaseEvent(event);
}

ELoadingBar::ELoadingBar(QWidget *parent) : QProgressBar(parent)
{
    setTextVisible(false);
    setFixedHeight(4);
    m_hide.setSingleShot(true);
    connect(&m_hide, &QTimer::timeout, this, &QWidget::hide);
    reset();
}
int ELoadingBar::pendingCount() const
{
    return m_pending;
}
bool ELoadingBar::failed() const
{
    return m_failed;
}
void ELoadingBar::reset()
{
    m_hide.stop();
    m_pending = 0;
    m_failed  = false;
    setRange(0, 100);
    setValue(0);
    hide();
}
void ELoadingBar::start()
{
    if (m_pending++ == 0)
    {
        m_hide.stop();
        m_failed = false;
        setStyleSheet({});
        setRange(0, 0);
        show();
    }
}
bool ELoadingBar::fail()
{
    return finish(false);
}
bool ELoadingBar::finish(bool success)
{
    if (!m_pending)
        return false;
    --m_pending;
    if (!success)
    {
        m_failed = true;
        setStyleSheet("QProgressBar::chunk {background:#e45656}");
    }
    if (!m_pending)
    {
        setRange(0, 100);
        setValue(100);
        m_hide.start(350);
    }
    return true;
}

EMarquee::EMarquee(QWidget *parent) : QWidget(parent)
{
    m_timer.setInterval(16);
    connect(&m_timer,
            &QTimer::timeout,
            this,
            [this]
            {
                const int distance = fontMetrics().horizontalAdvance(m_text) + 32;
                m_offset           = std::fmod(m_offset + m_speed * m_elapsed.restart() / 1000., distance);
                update();
            });
}
QString EMarquee::text() const
{
    return m_text;
}
bool EMarquee::paused() const
{
    return m_paused;
}
bool EMarquee::running() const
{
    return m_timer.isActive();
}
qreal EMarquee::speed() const
{
    return m_speed;
}
bool EMarquee::overflowing() const
{
    return fontMetrics().horizontalAdvance(m_text) > width();
}
QSize EMarquee::sizeHint() const
{
    return QSize(240, fontMetrics().height() + 8);
}
void EMarquee::setPaused(bool value)
{
    m_paused = value;
    refresh();
}
void EMarquee::setText(const QString &text)
{
    m_text   = text;
    m_offset = 0;
    refresh();
}
void EMarquee::setSpeed(qreal speed)
{
    if (qIsFinite(speed) && speed >= 0)
        m_speed = speed;
    refresh();
}
void EMarquee::refresh()
{
    if (!overflowing())
        m_offset = 0;
    if (isVisible() && !m_paused && !underMouse() && overflowing() && m_speed > 0)
    {
        m_elapsed.start();
        m_timer.start();
    }
    else
        m_timer.stop();
    update();
}
bool EMarquee::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    switch (event->type())
    {
    case QEvent::Show:
    case QEvent::Hide:
    case QEvent::Resize:
    case QEvent::FontChange:
    case QEvent::Enter:
    case QEvent::Leave:
        refresh();
        break;
    default:
        break;
    }
    return result;
}
void EMarquee::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto metrics = fontMetrics();
    const int y        = (height() - metrics.height()) / 2 + metrics.ascent();
    painter.drawText(QPointF(-m_offset, y), m_text);
    if (overflowing())
        painter.drawText(QPointF(metrics.horizontalAdvance(m_text) + 32 - m_offset, y), m_text);
}

ERelativeTime::ERelativeTime(QWidget *parent) : QLabel(parent)
{
    static QPointer<QTimer> clock;
    if (!clock)
    {
        clock = new QTimer(QCoreApplication::instance());
        clock->start(15000);
    }
    connect(clock, &QTimer::timeout, this, &ERelativeTime::refresh);
}
QDateTime ERelativeTime::timestamp() const
{
    return m_timestamp;
}
void ERelativeTime::setTimestamp(const QDateTime &value)
{
    m_timestamp = value;
    refresh();
}
void ERelativeTime::setAbsoluteDays(int days)
{
    m_absoluteDays = qMax(0, days);
    refresh();
}
void ERelativeTime::refresh()
{
    setText(display(m_timestamp, QDateTime::currentDateTime()));
}
QString ERelativeTime::display(const QDateTime &value, const QDateTime &now) const
{
    if (!value.isValid() || !now.isValid())
        return {};
    const auto seconds = qAbs(value.secsTo(now));
    if (m_absoluteDays && seconds >= 86400LL * m_absoluteDays)
        return value.toString("yyyy-MM-dd hh:mm");
    if (seconds < 60)
        return EConfigProvider::textFor(this, "TimeNow");
    const int unit    = seconds < 3600 ? 60 : seconds < 86400 ? 3600 : 86400;
    const auto phrase = EConfigProvider::textFor(this,
                                                 unit == 60     ? "TimeMinutes"
                                                 : unit == 3600 ? "TimeHours"
                                                                : "TimeDays")
                            .arg(seconds / unit);
    return EConfigProvider::textFor(this, value < now ? "TimeBefore" : "TimeAfter").arg(phrase);
}

EKbd::EKbd(QWidget *parent) : QLabel(parent)
{
    setFrameShape(StyledPanel);
    setAlignment(Qt::AlignCenter);
    setTextFormat(Qt::PlainText);
    setMargin(4);
}
QKeySequence EKbd::sequence() const
{
    return m_sequence;
}
void EKbd::setSequence(const QKeySequence &sequence)
{
    m_sequence = sequence;
    setText(sequence.toString(QKeySequence::NativeText));
}
}
