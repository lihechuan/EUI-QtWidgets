#include <QMap>
#include <cmath>
#include <limits>
#include <QThread>
#include <QPainter>
#include <QMatrix4x4>
#include <QGraphicsEffect>
#include <QVariantAnimation>

#include "EEffects.h"
#include "../basic/EBasic.h"
#include "AnimationPresets.h"
#include "../../style/EWidgetPaintDevice.h"

namespace EUI
{
namespace
{
using namespace AnimationPresets;

}

class TransformEffect : public QGraphicsEffect
{
public:
    explicit TransformEffect(QObject *parent);

    void configure(const QTransform &transform, qreal opacity);

protected:
    void draw(QPainter *painter) override;
    QRectF boundingRectFor(const QRectF &source) const override;

private:
    qreal m_opacity = 1;
    QTransform m_transform;
};
TransformEffect::TransformEffect(QObject *parent) : QGraphicsEffect(parent)
{
}
void TransformEffect::configure(const QTransform &transform, qreal opacity)
{
    m_transform = transform;
    m_opacity   = opacity;
    updateBoundingRect();
    update();
}
QRectF TransformEffect::boundingRectFor(const QRectF &source) const
{
    // QWidget also queries with a rectangle in parent coordinates; the animation transform is local.
    QRectF area(QPointF(), source.size());
    if (auto *rectangle = qobject_cast<ERectangle *>(parent()))
        area = area.united(rectangle->overflowRect());
    else if (auto *widget = qobject_cast<QWidget *>(parent()))
        area = area.united(widget->childrenRect());
    const auto transformed = m_transform.mapRect(area).translated(source.topLeft());
    return source.united(transformed).adjusted(-1, -1, 1, 1);
}
void TransformEffect::draw(QPainter *painter)
{
    const qreal opacity = m_opacity;
    painter->save();
    painter->setWorldTransform(m_transform, true);
    // The animated item's scene graph transform stores its parent position in a float matrix.
    painter->setWorldTransform(QMatrix4x4(painter->worldTransform()).toTransform());
    painter->setRenderHint(QPainter::Antialiasing, m_transform.isRotating());
    if (auto *widget = qobject_cast<QWidget *>(parent()))
    {
        painter->setOpacity(opacity);
        // QPicture converts rectangles to paths, changing antialiased edges; forward primitives intact.
        EWidgetPaintDevice device(*painter);
        QPainter forwarded(&device);
        forwarded.setWorldTransform(painter->worldTransform());
        if (auto *rectangle = qobject_cast<ERectangle *>(widget))
            rectangle->renderOverflow(&forwarded);
        else
        {
            const QRect area = widget->rect().united(widget->childrenRect());
            widget->render(&forwarded, area.topLeft(), QRegion(area), QWidget::DrawChildren);
        }
        forwarded.end();
    }
    painter->restore();
}
class MotionController : public QVariantAnimation
{
public:
    ~MotionController() override;
    MotionController(QWidget *target, const Effect *effect, qreal distance);

    void restore();

protected:
    void updateCurrentValue(const QVariant &value) override;

private:
    qreal m_distance;
    const Effect *m_effect;
    QPointer<QWidget> m_target;
    QPointer<TransformEffect> m_render;
};
namespace
{
QMap<QWidget *, QPointer<MotionController>> active;
qreal bounceScale(qreal progress)
{
    if (progress < 0.55)
        return 0.3 + 0.82 * progress / 0.55;
    if (progress < 0.75)
        return 1.12 - 0.2 * (progress - 0.55) / 0.2;
    if (progress < 0.9)
        return 0.92 + 0.12 * (progress - 0.75) / 0.15;
    return 1.04 - 0.04 * (progress - 0.9) / 0.1;
}

qreal bounceOffset(qreal progress)
{
    if (progress < 0.55)
        return 1 - 1.16 * progress / 0.55;
    if (progress < 0.75)
        return -0.16 + 0.24 * (progress - 0.55) / 0.2;
    return 0.08 * (1 - progress) / 0.25;
}

bool readNumber(const QVariantMap &options, const QString &name, qreal fallback, qreal maximum, qreal &result)
{
    result = fallback;
    if (!options.contains(name))
        return true;
    const QVariant value = options.value(name);
    switch (value.userType())
    {
    case QMetaType::Int:
    case QMetaType::UInt:
    case QMetaType::Float:
    case QMetaType::Double:
    case QMetaType::LongLong:
    case QMetaType::ULongLong:
        result = value.toDouble();
        return std::isfinite(result) && result >= 0 && result <= maximum;
    default:
        return false;
    }
}
}
MotionController::MotionController(QWidget *target, const Effect *effect, qreal distance)
    : QVariantAnimation(target), m_distance(distance), m_effect(effect), m_target(target),
      m_render(new TransformEffect(target))
{
    target->setGraphicsEffect(m_render);
    setStartValue(0.);
    setEndValue(1.);
    connect(this,
            &QAbstractAnimation::finished,
            this,
            [this]
            {
                if (!m_render)
                    return;
                const QPointer<MotionController> guard(this);
                const auto target  = m_target;
                const bool exiting = m_effect->phase == Phase::Out;
                m_render->configure(QTransform(), m_effect->phase == Phase::Out ? 0 : 1);
                if (guard && !exiting)
                {
                    if (active.value(target) == this)
                        active.remove(target);
                    restore();
                    if (guard)
                        deleteLater();
                }
            });
    connect(this,
            &QAbstractAnimation::stateChanged,
            this,
            [this](QAbstractAnimation::State state, QAbstractAnimation::State old)
            {
                if (state == QAbstractAnimation::Stopped && old != QAbstractAnimation::Stopped &&
                    currentTime() < duration())
                {
                    const QPointer<MotionController> guard(this);
                    if (active.value(m_target) == this)
                        active.remove(m_target);
                    restore();
                    if (guard)
                        deleteLater();
                }
            });
    connect(target,
            &QObject::destroyed,
            this,
            [target, this]
            {
                if (active.value(target) == this)
                    active.remove(target);
            });
}
MotionController::~MotionController()
{
    disconnect(this, nullptr, this, nullptr);
    if (active.value(m_target) == this)
        active.remove(m_target);
    stop();
    restore();
}
void MotionController::restore()
{
    const auto target = m_target;
    const auto render = m_render;
    m_render          = nullptr;
    if (target && render && target->graphicsEffect() == render)
    {
        // A destroyed callback may delete the target; do not leave the dying effect in its child list.
        render->setParent(nullptr);
        delete render.data();
        if (target && !target->graphicsEffect())
            if (auto *rectangle = qobject_cast<ERectangle *>(target.data()))
                rectangle->refreshOverflow();
    }
}
void MotionController::updateCurrentValue(const QVariant &value)
{
    if (!m_target || !m_render)
        return;
    const qreal progress = value.toReal();
    QMatrix4x4 matrix;
    const qreal pi        = 3.141592653589793;
    const qreal alpha     = qBound(qreal(0), progress, qreal(1));
    const bool exiting    = m_effect->phase == Phase::Out;
    const qreal remaining = exiting ? progress : 1 - progress;
    const QPointF direction(m_effect->x, m_effect->y);
    QPointF offset;
    QPointF origin(m_target->width() / 2., m_target->height() / 2.);
    qreal skew    = 0;
    qreal angle   = 0;
    qreal scaleX  = 1;
    qreal scaleY  = 1;
    qreal opacity = exiting ? 1 - alpha : alpha;
    switch (m_effect->motion)
    {
    case Motion::Fade:
        offset = direction * m_distance * remaining * remaining;
        break;
    case Motion::Slide:
        offset = direction * m_distance * remaining;
        break;
    case Motion::Scale:
        scaleX = scaleY = 1 - 0.15 * remaining;
        break;
    case Motion::Zoom:
        scaleX = scaleY = 1 - 0.7 * remaining;
        offset          = direction * m_distance * remaining * remaining;
        break;
    case Motion::Rotate:
        angle = (direction.isNull() ? (exiting ? 90 : -90) : 90 * m_effect->x * m_effect->y) * remaining;
        if (!direction.isNull())
            origin = QPointF(m_effect->x < 0 ? 0 : m_target->width(), m_effect->y < 0 ? 0 : m_target->height());
        break;
    case Motion::Bounce:
        if (m_effect->phase == Phase::Attention)
            offset.setY(-m_distance * std::abs(std::sin(3 * pi * alpha)) * (1 - alpha));
        else if (direction.isNull())
            scaleX = scaleY = bounceScale(exiting ? 1 - alpha : alpha);
        else
            offset = direction * m_distance * bounceOffset(exiting ? 1 - alpha : alpha);
        break;
    case Motion::Flip:
        angle = m_effect->phase == Phase::Attention ? 360 * progress : 90 * remaining;
        break;
    case Motion::Shake:
        offset = direction * m_distance * std::sin(6 * pi * alpha) * (1 - alpha);
        break;
    case Motion::Pulse:
        scaleX = scaleY = 1 + 0.08 * std::sin(pi * alpha);
        break;
    case Motion::Swing:
        origin.setY(0);
        angle = 18 * std::sin(3 * pi * alpha) * (1 - alpha);
        break;
    case Motion::Tada:
        scaleX = scaleY = 1 + 0.1 * std::sin(pi * alpha);
        angle           = 8 * std::sin(10 * pi * alpha) * std::sin(pi * alpha);
        break;
    case Motion::Wobble:
        angle = 10 * std::sin(5 * pi * alpha) * (1 - alpha);
        offset.setX(m_distance * std::sin(5 * pi * alpha) * (1 - alpha));
        break;
    case Motion::Jello:
        skew = 12 * std::sin(6 * pi * alpha) * (1 - alpha);
        break;
    case Motion::RubberBand:
        scaleX = 1 + 0.3 * std::sin(4 * pi * alpha) * (1 - alpha);
        scaleY = 1 / scaleX;
        break;
    case Motion::Flash:
        opacity = 0.25 + 0.75 * std::abs(std::cos(3 * pi * alpha));
        break;
    case Motion::HeartBeat:
        scaleX = scaleY = 1 + 0.16 * std::pow(std::sin(2 * pi * alpha), 2) * (1 - alpha);
        break;
    case Motion::HeadShake:
        angle = 8 * std::sin(4 * pi * alpha) * (1 - alpha);
        offset.setX(m_distance * std::sin(4 * pi * alpha) * (1 - alpha));
        break;
    case Motion::Spin:
        angle = 360 * progress;
        break;
    case Motion::Roll:
        angle  = 120 * m_effect->x * remaining;
        offset = direction * m_distance * remaining;
        break;
    case Motion::LightSpeed:
        skew   = 20 * m_effect->x * remaining;
        offset = direction * m_distance * remaining;
        break;
    }
    matrix.setToIdentity();
    matrix.translate(offset.x(), offset.y());
    matrix.translate(origin.x(), origin.y());
    if (m_effect->motion == Motion::Flip)
        matrix.rotate(angle, m_effect->x, m_effect->y, 0);
    else
        matrix.rotate(angle, 0, 0, 1);
    matrix.scale(scaleX, scaleY);
    QMatrix4x4 shear;
    shear(0, 1) = std::tan(skew * pi / 180);
    if (m_effect->motion == Motion::Jello)
        shear(1, 0) = -shear(0, 1) / 2;
    matrix *= shear;
    matrix.translate(-origin.x(), -origin.y());

    const bool changesOpacity = m_effect->phase != Phase::Attention || m_effect->motion == Motion::Flash;
    m_render->configure(matrix.toTransform(), changesOpacity ? opacity : 1);
}
EAnimation::EAnimation(QObject *parent) : QObject(parent)
{
}
QStringList EAnimation::effects()
{
    QStringList names;
    for (const auto &effect : AnimationPresets::effects)
        names.append(QLatin1String(effect.name));
    return names;
}
void EAnimation::stop(QWidget *target)
{
    const auto controller = active.take(target);
    if (controller)
    {
        controller->stop();
        if (controller)
            controller->restore();
        if (controller)
            controller->deleteLater();
    }
}
QAbstractAnimation *EAnimation::play(QWidget *target, const QString &effect, int duration)
{
    return play(target, effect, QVariantMap{{"duration", duration}});
}
QAbstractAnimation *EAnimation::play(QWidget *target, const QString &effect, const QVariantMap &options)
{
    const Effect *preset = nullptr;
    for (const auto &entry : AnimationPresets::effects)
        if (effect == QLatin1String(entry.name))
            preset = &entry;
    if (!target || !preset || target->thread() != QThread::currentThread())
        return nullptr;
    for (auto it = options.cbegin(); it != options.cend(); ++it)
        if (it.key() != "duration" && it.key() != "distance" && it.key() != "easing")
            return nullptr;
    qreal duration = 0, distance = 0, easing = 0;
    const auto defaultEasing = preset->phase == Phase::Attention || preset->motion == Motion::Bounce
                                   ? QEasingCurve::Linear
                                   : QEasingCurve::OutCubic;
    if (!readNumber(options, "duration", 300, std::numeric_limits<int>::max(), duration) ||
        !readNumber(options, "distance", 24, 1000000, distance) ||
        !readNumber(options, "easing", defaultEasing, QEasingCurve::OutInBounce, easing) ||
        std::floor(duration) != duration || std::floor(easing) != easing)
        return nullptr;
    const QPointer<QWidget> guard(target);
    stop(target);
    if (guard)
        if (auto *rectangle = qobject_cast<ERectangle *>(target))
            rectangle->releaseOverflow();
    // QWidget supports one graphics effect; preserve a caller-owned effect instead of replacing it.
    if (!guard || target->graphicsEffect())
        return nullptr;
    const QPointer<MotionController> controller = new MotionController(target, preset, distance);
    controller->setDuration(int(duration));
    controller->setEasingCurve(QEasingCurve(QEasingCurve::Type(int(easing))));
    active[target] = controller;
    controller->start();
    return controller.data();
}
}
