#include <cmath>
#include <QtMath>
#include <QPainter>
#include <QKeyEvent>
#include <QScrollBar>
#include <QMouseEvent>
#include <QStyleHints>
#include <QTextLayout>
#include <QVBoxLayout>
#include <QWheelEvent>
#include <QApplication>
#include <QPainterPath>
#include <QElapsedTimer>
#include <QVariantAnimation>
#include <QDynamicPropertyChangeEvent>

#include "EData.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../form/EPickerFormats.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class OrgChartMotion : public QAbstractAnimation
{
public:
    OrgChartMotion(QObject *parent, std::function<void(int)> tick) : QAbstractAnimation(parent), m_tick(std::move(tick))
    {
    }

    int duration() const override { return -1; }

protected:
    void updateCurrentTime(int time) override { m_tick(time); }

private:
    std::function<void(int)> m_tick;
};
class OrgChartToggle : public EButton
{
public:
    explicit OrgChartToggle(QWidget *parent) : EButton(parent)
    {
        setProperty("euiCustomButtonPainting", true);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        const auto area = property("orgChartArea").toRectF();
        const auto colors =
            EControlStyle::colors(int(EStyle::Default), false, false, underMouse(), isDown(), isEnabled());
        EControlStyle::drawSurface(painter, area, 12, colors.background, colors.border);
        EControlStyle::drawIcon(painter,
                                QRectF(area.topLeft() + QPointF(6, 6), QSizeF(12, 12)),
                                iconSource(),
                                QColor::fromRgb(colors.text.rgb()),
                                12);
    }
};
class OrgChartNode : public EButton
{
public:
    OrgChartNode(bool selected, QWidget *parent) : EButton(parent), m_selected(selected)
    {
        setProperty("euiCustomButtonPainting", true);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        const auto area   = property("orgChartArea").toRectF();
        const auto tokens = EControlStyle::tokens();
        const auto accent = ETheme::instance()->primary();
        const auto fill =
            m_selected ? QColor::fromRgbF(
                             accent.redF(), accent.greenF(), accent.blueF(), ETheme::instance()->dark() ? .2 : .08)
                       : tokens.surface;
        const auto border = m_selected || underMouse() || hasFocus() && testAttribute(Qt::WA_KeyboardFocusChange)
                                ? accent
                                : tokens.border;
        EControlStyle::drawSurface(painter, area, 6, fill, border);
        const int padding     = EControlStyle::padding(int(controlSize()));
        const qreal available = area.width() - 2 * padding;
        if (available <= 0 || text().isEmpty() || findChild<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
            return;
        painter.setFont(font());
        painter.setPen(!isEnabled() ? tokens.textDisabled : m_selected ? accent : tokens.textRegular);
        painter.setRenderHint(QPainter::Antialiasing, false);
        QTextLayout layout(QFontMetricsF(font()).elidedText(text(), Qt::ElideRight, available), font());
        QTextOption option;
        option.setUseDesignMetrics(true);
        option.setWrapMode(QTextOption::NoWrap);
        option.setAlignment(Qt::AlignHCenter);
        layout.setTextOption(option);
        layout.beginLayout();
        auto line = layout.createLine();
        if (line.isValid())
            line.setLineWidth(available);
        layout.endLayout();
        if (line.isValid())
            EControlStyle::drawTextLine(
                painter, line, area.topLeft() + QPointF(padding, (area.height() - qCeil(line.height())) / 2.));
    }

private:
    bool m_selected;
};
class OrgChartScroll : public QObject
{
public:
    OrgChartScroll(EOrgChart *owner, std::function<void()> refresh)
        : QObject(owner), m_owner(owner), m_refresh(std::move(refresh))
    {
        qApp->installEventFilter(this);
        m_opacityDelay = new QVariantAnimation(this);
        m_opacityDelay->setDuration(1);
        m_opacityDelay->setStartValue(0.);
        m_opacityDelay->setEndValue(1.);
        connect(m_opacityDelay,
                &QVariantAnimation::finished,
                this,
                [this]
                {
                    if (!m_owner || moving())
                        return;
                    QPointer<OrgChartScroll> guard(this);
                    m_owner->setProperty("euiScrollActive", false);
                    if (guard && m_owner)
                        m_owner->setProperty("euiScrollPosition", QVariant());
                });
        for (int axis = 0; axis < 2; ++axis)
        {
            m_axes[axis].clock = new OrgChartMotion(this, [this, axis](int time) { advance(axis, time); });
            m_axes[axis].clock->setObjectName(axis ? "orgChartVerticalInertia" : "orgChartHorizontalInertia");
            connect(m_axes[axis].clock, &QAbstractAnimation::stateChanged, this, [this] { updateActive(); });
            connect(bar(axis),
                    &QScrollBar::valueChanged,
                    this,
                    [this, axis]
                    {
                        if (m_updating)
                            return;
                        QPointer<OrgChartScroll> guard(this);
                        m_axes[axis].clock->stop();
                        if (!guard || !m_owner)
                            return;
                        m_owner->setProperty(axis ? "orgChartScrollY" : "orgChartScrollX", QVariant());
                        if (guard && m_owner)
                        {
                            const auto refresh = m_refresh;
                            refresh();
                        }
                    });
            connect(bar(axis),
                    &QScrollBar::rangeChanged,
                    this,
                    [this, axis]
                    {
                        QPointer<OrgChartScroll> guard(this);
                        m_axes[axis].clock->stop();
                        if (guard && m_owner)
                            m_owner->setProperty(axis ? "orgChartScrollY" : "orgChartScrollX", QVariant());
                    });
        }
    }

protected:
    bool eventFilter(QObject *object, QEvent *event) override
    {
        if (!m_owner)
            return false;
        if (!m_owner->isEnabled())
        {
            m_pressed = false;
            return false;
        }
        if (event->type() == QEvent::DynamicPropertyChange)
        {
            auto *handle = qobject_cast<QScrollBar *>(object);
            if (!handle || !handle->isSliderDown() || handle->parentWidget() != m_owner->viewport() ||
                static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName() != "euiScrollHandlePosition")
                return false;
            const int axis    = handle->orientation() == Qt::Vertical;
            const qreal value = handle->property("euiScrollHandlePosition").toReal();
            QPointer<QObject> receiver(object);
            QPointer<OrgChartScroll> guard(this);
            m_axes[axis].clock->stop();
            if (guard && m_owner)
                setPosition(axis, value);
            return !guard || !receiver;
        }
        auto *widget = qobject_cast<QWidget *>(object);
        if (!widget || widget != m_owner->viewport() && !m_owner->viewport()->isAncestorOf(widget))
            return false;
        if (event->type() == QEvent::MouseButtonPress)
        {
            const auto *mouse = static_cast<QMouseEvent *>(event);
            if (mouse->button() != Qt::LeftButton || qobject_cast<QScrollBar *>(widget))
                return false;
            m_pressed     = true;
            m_pressPoint  = mousePosition(mouse);
            m_pressScroll = QPointF(position(0), position(1));
            m_dragClock.start();
            m_pressTime  = mouse->timestamp();
            m_stolen     = false;
            m_dragged[0] = m_dragged[1] = false;
            m_lastDelta                 = QPointF();
            m_lastMousePoint            = m_pressPoint;
            m_lastMouseTime             = mouse->timestamp();
            m_samples[0].clear();
            m_samples[1].clear();
            m_heldMotion   = moving();
            m_swallowClick = false;
            QPointer<OrgChartScroll> guard(this);
            for (int axis = 0; axis < 2; ++axis)
                if (m_axes[axis].clock->state() == QAbstractAnimation::Running &&
                    m_axes[axis].phase < Motion::ReturnStart)
                {
                    m_swallowClick = m_swallowClick ||
                                     m_axes[axis].phase == Motion::Inertia && qAbs(m_axes[axis].smoothVelocity) > 100;
                    m_axes[axis].clock->stop();
                    if (!guard)
                        return true;
                }
            m_stolen = m_swallowClick;
            return m_swallowClick && widget != m_owner->viewport();
        }
        if (event->type() == QEvent::MouseMove && m_pressed)
        {
            const auto *mouse = static_cast<QMouseEvent *>(event);
            if (!(mouse->buttons() & Qt::LeftButton))
                return false;
            const auto delta = mousePosition(mouse) - m_pressPoint;
            const bool overThreshold =
                (bar(0)->maximum() > 0 && qAbs(delta.x()) > qApp->styleHints()->startDragDistance()) ||
                (bar(1)->maximum() > 0 && qAbs(delta.y()) > qApp->styleHints()->startDragDistance());
            const qint64 elapsed =
                mouse->timestamp() ? qint64(mouse->timestamp() - m_pressTime) : m_dragClock.elapsed();
            QPointer<OrgChartScroll> guard(this);
            for (int axis = 0; axis < 2; ++axis)
                if (bar(axis)->maximum() > 0 && (overThreshold || elapsed > 200))
                {
                    const qreal distance = axis ? delta.y() : delta.x();
                    if (!m_dragged[axis])
                        m_dragOffset[axis] = distance;
                    const qreal raw = (axis ? m_pressScroll.y() : m_pressScroll.x()) - distance + m_dragOffset[axis];
                    const qreal bounded = qBound(qreal(bar(axis)->minimum()), raw, qreal(bar(axis)->maximum()));
                    const qreal value   = bounded + (raw - bounded) / 2;
                    if (m_stolen && distance != (axis ? m_lastDelta.y() : m_lastDelta.x()))
                    {
                        setPosition(axis, value);
                        if (!guard)
                            return true;
                        m_dragged[axis] = true;
                    }
                }
            const auto point      = mousePosition(mouse);
            const qint64 interval = mouse->timestamp() ? qint64(mouse->timestamp() - m_lastMouseTime) : 0;
            if (interval > 0)
                for (int axis = 0; axis < 2; ++axis)
                {
                    const qreal distance = axis ? point.y() - m_lastMousePoint.y() : point.x() - m_lastMousePoint.x();
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                    const qreal velocity = float(distance) / float(interval / 1000.);
#else
                    const qreal velocity = float(distance / (interval / 1000.));
#endif
                    m_samples[axis].append(qBound(qreal(-2500), velocity, qreal(2500)));
                    if (m_samples[axis].size() > 3)
                        m_samples[axis].removeFirst();
                }
            m_lastMousePoint = point;
            m_lastMouseTime  = mouse->timestamp();
            m_lastDelta      = delta;
            m_stolen         = m_stolen || overThreshold;
            m_heldMotion     = m_heldMotion || m_dragged[0] || m_dragged[1];
            if (m_stolen)
                if (auto *button = qobject_cast<QAbstractButton *>(widget))
                    button->setDown(false);
            if (!guard)
                return true;
            updateActive();
            return !guard || m_stolen;
        }
        if (event->type() == QEvent::MouseButtonRelease && (m_pressed || m_heldMotion))
        {
            m_pressed = false;
            if (!m_heldMotion)
                return false;
            const bool swallow = (m_swallowClick || m_stolen) && widget != m_owner->viewport();
            m_heldMotion       = false;
            m_swallowClick     = false;
            m_stolen           = false;
            QPointer<OrgChartScroll> guard(this);
            for (int axis = 0; axis < 2; ++axis)
            {
                const qreal value   = position(axis);
                const qreal bounded = qBound(qreal(bar(axis)->minimum()), value, qreal(bar(axis)->maximum()));
                const auto *mouse   = static_cast<QMouseEvent *>(event);
                const qint64 elapsed =
                    mouse->timestamp() ? qint64(mouse->timestamp() - m_lastMouseTime) : m_dragClock.elapsed();
                qreal velocity          = 0;
                const auto displacement = mousePosition(mouse) - m_pressPoint;
                if (elapsed < 100 && qAbs(axis ? displacement.y() : displacement.x()) > 15 &&
                    !m_samples[axis].isEmpty())
                {
                    for (qreal sample : m_samples[axis])
                        velocity -= sample;
                    velocity /= m_samples[axis].size();
                    if (value <= bar(axis)->minimum() && velocity < 0 || value >= bar(axis)->maximum() && velocity > 0)
                        velocity /= 2;
                }
                if (qAbs(velocity) > 75)
                {
                    auto &motion          = m_axes[axis];
                    motion.origin         = value;
                    motion.lastPosition   = value;
                    motion.lastTime       = 0;
                    motion.velocity       = velocity;
                    motion.smoothVelocity = velocity;
                    motion.target         = qRound(value + velocity * qAbs(velocity) / 3000);
                    motion.acceleration   = velocity * velocity / (2 * (motion.target - value));
                    motion.duration       = qMax(1, int(1000 * velocity / motion.acceleration));
                    motion.phase          = Motion::Inertia;
                    motion.epoch          = 0;
                    motion.clock->start();
                }
                else if (value != bounded)
                {
                    auto &motion        = m_axes[axis];
                    motion.origin       = value;
                    motion.lastPosition = value;
                    motion.lastTime     = 0;
                    motion.target       = (value + bounded) / 2;
                    motion.phase        = Motion::ReturnStart;
                    motion.duration     = 100;
                    motion.epoch        = 0;
                    motion.clock->start();
                }
                else
                    setPosition(axis, qRound(value));
                if (!guard)
                    return true;
                if (m_axes[axis].clock->state() == QAbstractAnimation::Stopped)
                    m_axes[axis].smoothVelocity = 0;
            }
            updateActive();
            return swallow;
        }
        if (event->type() != QEvent::Wheel)
            return false;
        auto *wheel = static_cast<QWheelEvent *>(event);
        if (wheel->phase() == Qt::ScrollBegin)
        {
            m_pixelPhase    = true;
            m_pixelDelta    = QPointF();
            m_pixelVelocity = QPointF();
            m_pixelTime     = wheel->timestamp();
            m_pressScroll   = QPointF(position(0), position(1));
            m_dragged[0] = m_dragged[1] = false;
            m_stolen                    = false;
            QPointer<OrgChartScroll> guard(this);
            m_axes[0].clock->stop();
            if (!guard)
                return true;
            m_axes[1].clock->stop();
            wheel->accept();
            return true;
        }
        if (wheel->phase() == Qt::ScrollEnd && m_pixelPhase)
        {
            m_pixelPhase = false;
            m_heldMotion = false;
            QPointer<OrgChartScroll> guard(this);
            for (int axis = 0; axis < 2; ++axis)
            {
                setPosition(axis, qRound(position(axis)));
                if (!guard)
                    return true;
            }
            updateActive();
            wheel->accept();
            return true;
        }
        if (!wheel->pixelDelta().isNull() && wheel->source() != Qt::MouseEventNotSynthesized)
        {
            if (!m_pixelPhase)
                return false;
            const int elapsed = qMax(1, int(wheel->timestamp() - m_pixelTime));
            m_pixelTime       = wheel->timestamp();
            m_pixelDelta += QPointF(wheel->pixelDelta());
            QPointer<OrgChartScroll> guard(this);
            for (int axis = 0; axis < 2; ++axis)
                if (bar(axis)->maximum() > 0)
                {
                    const qreal delta = axis ? m_pixelDelta.y() : m_pixelDelta.x();
                    const qreal velocity =
                        qBound(qreal(-2500),
                               (axis ? wheel->pixelDelta().y() : wheel->pixelDelta().x()) * 1000. / elapsed / 8,
                               qreal(2500));
                    qreal &maximumVelocity = axis ? m_pixelVelocity.ry() : m_pixelVelocity.rx();
                    if (qAbs(velocity) > qAbs(maximumVelocity))
                        maximumVelocity = velocity;
                    if (!m_dragged[axis])
                        m_dragOffset[axis] = delta;
                    const qreal raw     = (axis ? m_pressScroll.y() : m_pressScroll.x()) - delta + m_dragOffset[axis];
                    const qreal bounded = qBound(qreal(bar(axis)->minimum()), raw, qreal(bar(axis)->maximum()));
                    const qreal ratio   = m_owner->devicePixelRatioF();
                    const qreal distance =
                        150 * ratio * std::atan(qAbs(raw - bounded) * qAbs(maximumVelocity) / 2500 / 8 / 150 / ratio);
                    const qreal value = raw == bounded ? raw : bounded + std::copysign(distance, raw - bounded);
                    if (m_stolen)
                    {
                        setPosition(axis, value);
                        if (!guard)
                            return true;
                        m_dragged[axis] = true;
                    }
                }
            m_stolen     = true;
            m_heldMotion = m_dragged[0] || m_dragged[1];
            updateActive();
            wheel->accept();
            return true;
        }
        if (!wheel->pixelDelta().isNull())
            return false;
        QPointer<OrgChartScroll> guard(this);
        bool accepted = false;
        for (int axis = 0; axis < 2; ++axis)
        {
            const int delta     = axis ? wheel->angleDelta().y() : wheel->angleDelta().x();
            const auto *source  = bar(axis);
            const qreal current = position(axis);
            if (!delta || delta > 0 && current <= source->minimum() || delta < 0 && current >= source->maximum())
                continue;
            auto &motion               = m_axes[axis];
            const qreal smoothVelocity = motion.smoothVelocity;
            motion.clock->stop();
            if (!guard || !m_owner)
                return true;
            motion.origin       = current;
            motion.lastPosition = current;
            motion.epoch        = 0;
            motion.lastTime     = motion.epoch;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            motion.velocity     = -qBound(qreal(-2500),
                                      delta > 0 ? qMax(delta * 2 - smoothVelocity, qreal(625))
                                                    : qMin(delta * 2 - smoothVelocity, qreal(-625)),
                                      qreal(2500));
            motion.target       = qRound(current + motion.velocity * qAbs(motion.velocity) / 3000);
            motion.acceleration = motion.velocity * motion.velocity / (2 * (motion.target - current));
            motion.duration     = qMax(1, int(1000 * motion.velocity / motion.acceleration));
            motion.phase        = Motion::Inertia;
#else
            motion.target = current - delta / 120. * qApp->styleHints()->wheelScrollLines() * 24;
            motion.duration = 300;
            motion.phase = Motion::Wheel;
#endif
            if (motion.clock->state() == QAbstractAnimation::Stopped)
                motion.clock->start();
            if (!guard || !m_owner)
                return true;
            accepted = true;
        }
        if (accepted)
            wheel->accept();
        return accepted;
    }

private:
    struct Motion
    {
        enum Phase
        {
            Inertia,
            Overshoot,
            ReturnStart,
            ReturnEnd,
            Wheel
        };

        int epoch             = 0;
        int duration          = 0;
        int lastTime          = 0;
        qreal origin          = 0;
        qreal target          = 0;
        qreal velocity        = 0;
        Phase phase           = Inertia;
        qreal acceleration    = 0;
        qreal lastPosition    = 0;
        qreal smoothVelocity  = 0;
        OrgChartMotion *clock = nullptr;
    };

    QPointF mousePosition(const QMouseEvent *event) const
    {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        const auto global = event->screenPos();
#else
        const auto global = event->globalPosition();
#endif
        return global - QPointF(m_owner->viewport()->mapToGlobal(QPoint()));
    }
    bool moving() const
    {
        return m_heldMotion || m_axes[0].clock->state() == QAbstractAnimation::Running ||
               m_axes[1].clock->state() == QAbstractAnimation::Running;
    }
    QScrollBar *bar(int axis) const { return axis ? m_owner->verticalScrollBar() : m_owner->horizontalScrollBar(); }
    qreal position(int axis) const
    {
        const auto value = m_owner->property(axis ? "orgChartScrollY" : "orgChartScrollX");
        return value.isValid() ? value.toReal() : bar(axis)->value();
    }
    void updateActive()
    {
        if (!m_owner)
            return;
        const bool active = moving();
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        if (!active && m_delayOpacity)
        {
            // Qt 5 starts the bound opacity Behavior on the next animation tick.
            if (m_opacityDelay->state() == QAbstractAnimation::Stopped)
                m_opacityDelay->start();
            return;
        }
        m_opacityDelay->stop();
#endif
        QPointer<OrgChartScroll> guard(this);
        m_owner->setProperty("euiScrollActive", active);
        if (guard && m_owner)
            m_owner->setProperty("euiScrollPosition",
                                 active ? QVariant(QPointF(position(0), position(1))) : QVariant());
    }
    void setPosition(int axis, qreal value)
    {
        if (!m_owner)
            return;
        QPointer<OrgChartScroll> guard(this);
        m_owner->setProperty(axis ? "orgChartScrollY" : "orgChartScrollX", value);
        if (!guard || !m_owner)
            return;
        m_owner->setProperty("euiScrollPosition", QPointF(position(0), position(1)));
        if (!guard || !m_owner)
            return;
        const bool updating = m_updating;
        m_updating          = true;
        bar(axis)->setValue(qRound(value));
        if (!guard || !m_owner)
            return;
        m_updating         = updating;
        const auto refresh = m_refresh;
        refresh();
    }
    void advance(int axis, int time)
    {
        if (!m_owner)
            return;
        QPointer<OrgChartScroll> guard(this);
        auto &motion = m_axes[axis];
        while (true)
        {
            const int elapsed    = qBound(0, time - motion.epoch, motion.duration);
            const qreal seconds  = elapsed / 1000.;
            const qreal progress = qreal(elapsed) / motion.duration;
            const qreal value =
                motion.phase < Motion::ReturnStart
                    ? motion.origin + motion.velocity * seconds - motion.acceleration * seconds * seconds / 2
                    : motion.origin + (motion.target - motion.origin) * QEasingCurve(motion.phase == Motion::ReturnStart
                                                                                         ? QEasingCurve::InQuad
                                                                                         : QEasingCurve::OutExpo)
                                                                            .valueForProgress(progress);
            if (time - motion.lastTime > 2)
                motion.smoothVelocity = (value - motion.lastPosition) * 1000 / (time - motion.lastTime);
            motion.lastTime      = time;
            motion.lastPosition  = value;
            const qreal previous = position(axis);
            setPosition(axis, value);
            if (!guard || !m_owner)
                return;
            const qreal bounded = qBound(qreal(bar(axis)->minimum()), value, qreal(bar(axis)->maximum()));
            if (motion.phase == Motion::Inertia && value != previous && value != bounded &&
                qAbs(motion.smoothVelocity) > 10)
            {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                const qreal limit = (axis ? m_owner->viewport()->height() : m_owner->viewport()->width()) / 3.;
#else
                const qreal limit = qAbs(motion.smoothVelocity) / 3;
#endif
                const qreal overshoot = qMin(qreal(150), limit) - qAbs(value - bounded);
                motion.origin         = value;
                motion.epoch          = time;
                if (overshoot <= 0)
                {
                    motion.phase    = Motion::ReturnStart;
                    motion.target   = (value + bounded) / 2;
                    motion.duration = 100;
                }
                else
                {
                    motion.phase        = Motion::Overshoot;
                    motion.velocity     = motion.smoothVelocity;
                    motion.acceleration = std::copysign(
                        qMax(qreal(12000), motion.velocity * motion.velocity / (2 * overshoot)), motion.velocity);
                    motion.duration = int(1000 * motion.velocity / motion.acceleration);
                    if (motion.duration <= 0)
                    {
                        motion.phase    = Motion::ReturnStart;
                        motion.target   = (value + bounded) / 2;
                        motion.duration = 100;
                    }
                }
                return;
            }
            if (elapsed < motion.duration)
                return;
            const int end = motion.epoch + motion.duration;
            if (motion.phase < Motion::ReturnStart || motion.phase == Motion::Wheel)
            {
                if (value == bounded)
                {
                    setPosition(axis, qRound(value));
                    if (!guard)
                        return;
                    motion.smoothVelocity = 0;
                    m_delayOpacity        = time == end;
                    motion.clock->stop();
                    return;
                }
                motion.origin   = value;
                motion.target   = (value + bounded) / 2;
                motion.phase    = Motion::ReturnStart;
                motion.duration = 100;
                motion.epoch    = end;
            }
            else if (motion.phase == Motion::ReturnStart)
            {
                motion.origin   = value;
                motion.target   = bounded;
                motion.phase    = Motion::ReturnEnd;
                motion.duration = 300;
                motion.epoch    = end;
            }
            else
            {
                setPosition(axis, motion.target);
                if (guard)
                {
                    motion.smoothVelocity = 0;
                    m_delayOpacity        = false;
                    motion.clock->stop();
                }
                return;
            }
        }
    }

    Motion m_axes[2];
    bool m_dragged[2]{};
    QPointF m_lastDelta;
    QPointF m_pixelDelta;
    QPointF m_pressPoint;
    ulong m_pixelTime = 0;
    QPointF m_pressScroll;
    ulong m_pressTime = 0;
    bool m_stolen     = false;
    bool m_pressed    = false;
    qreal m_dragOffset[2]{};
    QPointF m_pixelVelocity;
    bool m_updating = false;
    QPointF m_lastMousePoint;
    QElapsedTimer m_dragClock;
    bool m_heldMotion     = false;
    ulong m_lastMouseTime = 0;
    bool m_pixelPhase     = false;
    QList<qreal> m_samples[2];
    bool m_delayOpacity = true;
    QPointer<EOrgChart> m_owner;
    bool m_swallowClick = false;
    std::function<void()> m_refresh;
    QVariantAnimation *m_opacityDelay;
};
bool isTruthy(const QVariant &value)
{
    return value.isValid() && !value.isNull() &&
           (value.userType() == QMetaType::QString ? !value.toString().isEmpty()
            : value.userType() == QMetaType::Bool  ? value.toBool()
            : value.canConvert<double>()           ? value.toDouble() != 0 && !std::isnan(value.toDouble())
                                                   : true);
}
void positionButton(QWidget *button, const QRectF &area)
{
    // Qt Quick stores item translations in its float scene transform.
    const QRectF visual(QPointF(float(area.x()), float(area.y())), area.size());
    const auto bounds = QRectF(visual.topLeft(), QSizeF(qCeil(visual.width()), qCeil(visual.height()))).toAlignedRect();
    QPointer<QWidget> guard(button);
    button->setProperty("orgChartArea", QRectF(visual.topLeft() - bounds.topLeft(), visual.size()));
    if (!guard)
        return;
    button->setGeometry(bounds);
    if (guard)
        button->update();
}
bool hasKey(const QVariantList &keys, const QVariant &key)
{
    for (const auto &candidate : keys)
        if ((candidate.userType() == key.userType() ||
             candidate.canConvert<double>() && key.canConvert<double>() && candidate.userType() != QMetaType::QString &&
                 key.userType() != QMetaType::QString && candidate.userType() != QMetaType::Bool &&
                 key.userType() != QMetaType::Bool) &&
            candidate == key)
            return true;
    return false;
}
}
EOrgChart::EOrgChart(QWidget *parent) : ETree(parent)
{
    setFrameShape(QFrame::NoFrame);
    setFocusPolicy(Qt::StrongFocus);
    setStyleSheet("QTreeWidget{border:0;background:transparent;}");
    viewport()->setAutoFillBackground(false);
    new OrgChartScroll(this,
                       [this]
                       {
                           QPointer<EOrgChart> guard(this);
                           positionNodes();
                           if (guard)
                               viewport()->update();
                       });
    connect(this,
            &ETree::nodesChanged,
            this,
            [this]
            {
                if (!m_settingModel)
                    m_model = nodes();
                rebuildChart();
            });
    connect(ETheme::instance(), &ETheme::changed, this, &EOrgChart::rebuildChart);
    rebuildChart();
}
QVariant EOrgChart::model() const
{
    return m_model;
}
qreal EOrgChart::nodeWidth() const
{
    return m_nodeWidth;
}
qreal EOrgChart::nodeHeight() const
{
    return m_nodeHeight;
}
qreal EOrgChart::verticalGap() const
{
    return m_verticalGap;
}
qreal EOrgChart::horizontalGap() const
{
    return m_horizontalGap;
}
QVariantMap EOrgChart::chartLayout() const
{
    return m_chart;
}
QString EOrgChart::errorString() const
{
    return m_chart.value("error").toString();
}
QVariantList EOrgChart::selectedKeys() const
{
    return m_selected;
}
QVariantList EOrgChart::collapsedKeys() const
{
    return m_collapsed;
}
QString EOrgChart::selectionMode() const
{
    return m_mode;
}
QSize EOrgChart::sizeHint() const
{
    return QSize(qBound(200, m_chart.value("width").toInt() + 24, 800),
                 qBound(80, m_chart.value("height").toInt() + 32, 480));
}
void EOrgChart::setModel(const QVariant &value)
{
    m_model                 = value;
    const bool settingModel = m_settingModel;
    m_settingModel          = true;
    QPointer<EOrgChart> guard(this);
    setNodes(value.userType() == QMetaType::QVariantMap ? QVariantList{value} : EPickerFormats::list(value));
    if (guard)
        m_settingModel = settingModel;
}
void EOrgChart::setNodeWidth(qreal value)
{
    if (!std::isfinite(value))
        return;
    m_nodeWidth = value;
    rebuildChart();
}
void EOrgChart::setNodeHeight(qreal value)
{
    if (!std::isfinite(value))
        return;
    m_nodeHeight = value;
    rebuildChart();
}
void EOrgChart::setHorizontalGap(qreal value)
{
    if (!std::isfinite(value))
        return;
    m_horizontalGap = value;
    rebuildChart();
}
void EOrgChart::setVerticalGap(qreal value)
{
    if (!std::isfinite(value))
        return;
    m_verticalGap = value;
    rebuildChart();
}
void EOrgChart::setSelectedKeys(const QVariantList &keys)
{
    if (m_selected == keys)
        return;
    m_selected = keys;
    QPointer<EOrgChart> guard(this);
    rebuildChart();
    if (guard)
        emit selectionChanged(m_selected);
}
void EOrgChart::setCollapsedKeys(const QVariantList &keys)
{
    m_collapsed = keys;
    rebuildChart();
}
void EOrgChart::setSelectionMode(const QString &mode)
{
    m_mode = mode;
}
void EOrgChart::setNodeFactory(std::function<QWidget *(const QVariantMap &, bool, QWidget *)> factory)
{
    m_factory = std::move(factory);
    rebuildChart();
}
bool EOrgChart::toggle(const QVariant &key)
{
    if (!isEnabled())
        return false;
    const bool collapsed = !hasKey(m_collapsed, key);
    if (collapsed)
        m_collapsed.append(key);
    else
        for (int index = m_collapsed.size() - 1; index >= 0; --index)
            if (hasKey({m_collapsed[index]}, key))
                m_collapsed.removeAt(index);
    QPointer<EOrgChart> guard(this);
    rebuildChart();
    if (guard)
        emit toggled(key, collapsed);
    return true;
}
bool EOrgChart::select(const QVariant &key)
{
    if (!isEnabled() || m_mode == "none")
        return false;
    QVariantMap entry;
    for (const auto &raw : m_chart.value("nodes").toList())
        if (hasKey({raw.toMap().value("key")}, key))
        {
            entry = raw.toMap();
            break;
        }
    const auto node = entry.value("node").toMap();
    if (entry.isEmpty() || isTruthy(node.value("disabled")))
        return false;
    auto selected = m_selected;
    if (m_mode == "single")
        selected = {key};
    else if (m_mode == "multiple" || m_mode == "checkbox")
    {
        QVariantList branch;
        int visited = 0;
        std::function<void(const QVariant &, const QString &)> visit;
        visit = [&](const QVariant &raw, const QString &path)
        {
            if (raw.userType() != QMetaType::QVariantMap || visited > 10000)
                return;
            ++visited;
            const auto candidate = raw.toMap();
            if (!isTruthy(candidate.value("disabled")))
                branch.append(candidate.value("key", path));
            const auto children = EPickerFormats::list(candidate.value("children"));
            for (int index = 0; index < children.size(); ++index)
                visit(children[index], path + "/" + QString::number(index));
        };
        if (m_mode == "checkbox")
            visit(node, entry.value("path").toString());
        else
            branch = {key};
        const bool remove = hasKey(selected, key);
        for (const auto &candidate : branch)
            if (remove)
            {
                for (int index = selected.size() - 1; index >= 0; --index)
                    if (hasKey({selected[index]}, candidate))
                        selected.removeAt(index);
            }
            else if (!hasKey(selected, candidate))
                selected.append(candidate);
    }
    else
        return false;
    m_selected = selected;
    QPointer<EOrgChart> guard(this);
    rebuildChart();
    if (!guard)
        return true;
    emit nodeClicked(node);
    if (guard)
        emit selectionChanged(m_selected);
    return true;
}
void EOrgChart::rebuildChart()
{
    QPointer<EOrgChart> guard(this);
    const auto previous = m_widgets;
    m_widgets.clear();
    for (const auto &widget : previous)
        if (widget)
        {
            widget->hide();
            if (!guard || !m_widgets.isEmpty())
                return;
            if (widget)
                widget->deleteLater();
        }
    struct Node
    {
        QVariantMap node;
        QVariant key;
        QString path;
        qreal width;
        int depth;
        QList<int> children;
    };
    QList<Node> entries;
    QVariantList keys;
    QString error;
    std::function<int(const QVariant &, const QString &, int)> measure;
    measure = [&](const QVariant &raw, const QString &path, int depth)
    {
        if (raw.userType() != QMetaType::QVariantMap || depth > 128)
        {
            error = "invalid-or-cyclic-model";
            return -1;
        }
        const auto node = raw.toMap();
        const auto key  = node.value("key", path);
        if (hasKey(keys, key))
        {
            error = "duplicate-key";
            return -1;
        }
        keys.append(key);
        const int current = entries.size();
        entries.append({node, key, path, qMax(qreal(1), m_nodeWidth), depth, {}});
        qreal width = 0;
        if (!hasKey(m_collapsed, key))
        {
            const auto children = EPickerFormats::list(node.value("children"));
            for (int index = 0; index < children.size(); ++index)
            {
                const int child = measure(children[index], path + "/" + QString::number(index), depth + 1);
                if (child < 0)
                    continue;
                if (!entries[current].children.isEmpty())
                    width += qMax(qreal(0), m_horizontalGap);
                entries[current].children.append(child);
                width += entries[child].width;
            }
        }
        entries[current].width = qMax(qMax(qreal(1), m_nodeWidth), width);
        return current;
    };
    QList<int> roots;
    const auto source = nodes();
    for (int index = 0; index < source.size(); ++index)
    {
        const int root = measure(source[index], QString::number(index), 0);
        if (root >= 0)
            roots.append(root);
    }
    QVariantList positions, lines;
    qreal height = 0;
    std::function<void(int, qreal, const QPointF &, bool)> place;
    place = [&](int index, qreal left, const QPointF &parent, bool child)
    {
        const auto entry = entries[index];
        const qreal x    = left + (entry.width - qMax(qreal(1), m_nodeWidth)) / 2;
        const qreal y    = entry.depth * (qMax(qreal(1), m_nodeHeight) + qMax(qreal(0), m_verticalGap));
        positions.append(
            QVariantMap{{"node", entry.node}, {"key", entry.key}, {"path", entry.path}, {"x", x}, {"y", y}});
        height = qMax(height, y + qMax(qreal(1), m_nodeHeight));
        if (child)
            lines.append(QVariantMap{
                {"x1", parent.x()}, {"y1", parent.y()}, {"x2", x + qMax(qreal(1), m_nodeWidth) / 2}, {"y2", y}});
        qreal offset = left;
        for (int next : entry.children)
        {
            place(next, offset, QPointF(x + qMax(qreal(1), m_nodeWidth) / 2, y + qMax(qreal(1), m_nodeHeight)), true);
            offset += entries[next].width + qMax(qreal(0), m_horizontalGap);
        }
    };
    qreal width = 0;
    for (int root : roots)
    {
        if (width > 0)
            width += qMax(qreal(0), m_horizontalGap);
        place(root, width, {}, false);
        width += entries[root].width;
    }
    if (!error.isEmpty())
    {
        positions.clear();
        lines.clear();
    }
    m_chart = {{"nodes", positions}, {"lines", lines}, {"width", width}, {"height", height}, {"error", error}};
    for (const auto &raw : positions)
    {
        const auto entry = raw.toMap(), node = entry.value("node").toMap();
        const auto key = entry.value("key");
        auto *button   = new OrgChartNode(hasKey(m_selected, key), viewport());
        button->setPlain(true);
        const auto label = node.value("label");
        const auto text  = node.value("text");
        button->setText((isTruthy(label) ? label : isTruthy(text) ? text : QVariant("")).toString());
        button->setEnabled(!isTruthy(node.value("disabled")));
        button->setStyleType(hasKey(m_selected, key) ? EStyle::Primary : EStyle::Default);
        button->setObjectName("orgChartNode");
        button->setProperty("nodeKey", key);
        button->setAccessibleName(button->text());
        connect(button, &EButton::clicked, this, [this, key] { select(key); });
        m_widgets.append(button);
        QPointer<QWidget> buttonGuard(button);
        const auto factory = m_factory;
        if (factory)
            try
            {
                auto *content = factory(node, hasKey(m_selected, key), button);
                if (!guard || !buttonGuard || !m_widgets.contains(button))
                    return;
                if (content)
                {
                    auto *layout = new QVBoxLayout(button);
                    layout->setContentsMargins(0, 0, 0, 0);
                    layout->addWidget(content);
                    if (!guard || !buttonGuard || !m_widgets.contains(button))
                        return;
                    button->setText({});
                }
            }
            catch (...)
            {
            }
        if (!guard || !buttonGuard || !m_widgets.contains(button))
            return;
        button->show();
        if (!guard || !buttonGuard || !m_widgets.contains(button))
            return;
        if (!EPickerFormats::list(node.value("children")).isEmpty())
        {
            auto *toggleButton = new OrgChartToggle(viewport());
            toggleButton->setEnabled(button->isEnabled());
            toggleButton->setIconSize(12);
            toggleButton->setIconSource(
                int(hasKey(m_collapsed, key) ? EIcons::IconType::PLUS : EIcons::IconType::MINUS));
            toggleButton->setCircle(true);
            toggleButton->setObjectName("orgChartToggle");
            toggleButton->setProperty("nodeIndex", m_widgets.size() - 1);
            connect(toggleButton, &EButton::clicked, this, [this, key] { toggle(key); });
            m_widgets.append(toggleButton);
            toggleButton->show();
            if (!guard)
                return;
        }
    }
    updateGeometries();
    if (!guard)
        return;
    positionNodes();
    if (!guard)
        return;
    updateGeometry();
    viewport()->update();
}
void EOrgChart::positionNodes()
{
    QPointer<EOrgChart> guard(this);
    const auto positions = m_chart.value("nodes").toList();
    const auto widgets   = m_widgets;
    const qreal scrollX =
        property("orgChartScrollX").isValid() ? property("orgChartScrollX").toReal() : horizontalScrollBar()->value();
    const qreal scrollY =
        property("orgChartScrollY").isValid() ? property("orgChartScrollY").toReal() : verticalScrollBar()->value();
    const qreal offset = qMax(qreal(12), (viewport()->width() - m_chart.value("width").toDouble()) / 2);
    int index          = 0;
    for (const auto &raw : positions)
    {
        const auto entry = raw.toMap();
        if (index >= widgets.size())
            break;
        const QRectF box(entry.value("x").toDouble() + offset - scrollX,
                         entry.value("y").toDouble() + 8 - scrollY,
                         qMax(qreal(1), m_nodeWidth),
                         qMax(qreal(1), m_nodeHeight));
        if (widgets[index])
            positionButton(widgets[index], box);
        if (!guard || widgets != m_widgets)
            return;
        ++index;
        if (index < widgets.size() && widgets[index] && widgets[index]->objectName() == "orgChartToggle")
        {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            const qreal center = (box.width() + (int(box.width()) % 2 ? 1 : 0)) / 2;
#else
            const qreal center = qRound(box.width() / 2.);
#endif
            positionButton(widgets[index], QRectF(box.x() + center - 12, box.y() + box.height() - 6, 24, 24));
            if (!guard || widgets != m_widgets)
                return;
            ++index;
        }
    }
    QList<QPointer<QScrollBar>> bars;
    for (auto *bar : viewport()->findChildren<QScrollBar *>(QString(), Qt::FindDirectChildrenOnly))
        bars.append(bar);
    for (auto orientation : {Qt::Horizontal, Qt::Vertical})
        for (const auto &bar : bars)
            if (bar && bar->orientation() == orientation)
            {
                bar->raise();
                if (!guard)
                    return;
            }
}
void EOrgChart::updateGeometries()
{
    horizontalScrollBar()->setSingleStep(24);
    verticalScrollBar()->setSingleStep(24);
    horizontalScrollBar()->setPageStep(viewport()->width());
    verticalScrollBar()->setPageStep(viewport()->height());
    horizontalScrollBar()->setRange(0, qMax(0, qCeil(m_chart.value("width").toDouble() + 24) - viewport()->width()));
    verticalScrollBar()->setRange(0, qMax(0, qCeil(m_chart.value("height").toDouble() + 32) - viewport()->height()));
    positionNodes();
}
void EOrgChart::resizeEvent(QResizeEvent *event)
{
    QAbstractScrollArea::resizeEvent(event);
    updateGeometries();
}
void EOrgChart::scrollContentsBy(int, int)
{
    QPointer<EOrgChart> guard(this);
    positionNodes();
    if (guard)
        viewport()->update();
}
void EOrgChart::paintEvent(QPaintEvent *)
{
    const QSize contentSize(qMax(viewport()->width(), qCeil(m_chart.value("width").toReal() + 24)),
                            qMax(viewport()->height(), qCeil(m_chart.value("height").toReal() + 32)));
    QImage canvas(contentSize * devicePixelRatioF(), QImage::Format_ARGB32_Premultiplied);
    canvas.setDevicePixelRatio(devicePixelRatioF());
    canvas.fill(Qt::transparent);
    QPainter painter(&canvas);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(EControlStyle::tokens().border, 1, Qt::SolidLine, Qt::FlatCap, Qt::MiterJoin));
    painter.translate(qMax(qreal(12), (viewport()->width() - m_chart.value("width").toDouble()) / 2), 8);
    for (const auto &raw : m_chart.value("lines").toList())
    {
        const auto line = raw.toMap();
        const qreal x1 = line.value("x1").toDouble(), x2 = line.value("x2").toDouble(),
                    y1 = line.value("y1").toDouble(), y2 = line.value("y2").toDouble(), middle = (y1 + y2) / 2;
        QPainterPath path;
        path.moveTo(x1, y1);
        path.lineTo(x1, middle);
        path.lineTo(x2, middle);
        path.lineTo(x2, y2);
        painter.drawPath(path);
    }
    painter.end();
    const qreal scrollX =
        property("orgChartScrollX").isValid() ? property("orgChartScrollX").toReal() : horizontalScrollBar()->value();
    const qreal scrollY =
        property("orgChartScrollY").isValid() ? property("orgChartScrollY").toReal() : verticalScrollBar()->value();
    QPainter destination(viewport());
    destination.setRenderHint(QPainter::SmoothPixmapTransform);
    destination.drawPixmap(QRectF(-scrollX, -scrollY, contentSize.width(), contentSize.height()),
                           QPixmap::fromImage(canvas),
                           QRectF(canvas.rect()));
}
void EOrgChart::keyPressEvent(QKeyEvent *event)
{
    const auto positions = m_chart.value("nodes").toList();
    if (positions.isEmpty())
    {
        event->ignore();
        return;
    }
    int index = 0;
    for (int current = 0; current < positions.size(); ++current)
        if (hasKey(m_selected, positions[current].toMap().value("key")))
        {
            index = current;
            break;
        }
    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_Up)
        index = qMax(0, index - 1);
    else if (event->key() == Qt::Key_Right || event->key() == Qt::Key_Down)
        index = qMin(int(positions.size()) - 1, index + 1);
    else if (event->key() == Qt::Key_Space)
    {
        toggle(positions[index].toMap().value("key"));
        event->accept();
        return;
    }
    else
    {
        QAbstractScrollArea::keyPressEvent(event);
        return;
    }
    select(positions[index].toMap().value("key"));
    event->accept();
}
}
