#include <QList>
#include <cmath>
#include <QEvent>
#include <QImage>
#include <QTimer>
#include <QtMath>
#include <QPainter>
#include <algorithm>
#include <QMouseEvent>
#include <QApplication>
#include <QPainterPath>
#include <QElapsedTimer>
#include <QGraphicsEffect>
#include <QVariantAnimation>

#include "EEffects.h"
#include "../basic/EBasic.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
class ShadowEffect : public QGraphicsEffect
{
public:
    explicit ShadowEffect(QObject *parent);

    void refresh();
    bool empty() const;
    void add(EShadow *shadow);
    void remove(EShadow *shadow);

protected:
    void draw(QPainter *painter) override;
    QRectF boundingRectFor(const QRectF &source) const override;

private:
    EFloatButton *floatButton() const;

    QList<QPointer<EShadow>> m_shadows;
};
ShadowEffect::ShadowEffect(QObject *parent) : QGraphicsEffect(parent)
{
}
void ShadowEffect::refresh()
{
    updateBoundingRect();
    update();
}
bool ShadowEffect::empty() const
{
    return m_shadows.isEmpty();
}
EFloatButton *ShadowEffect::floatButton() const
{
    auto *owner = parent();
    if (!owner || typeid(*owner) != typeid(EFloatButton))
        return nullptr;
    auto *button = static_cast<EFloatButton *>(owner);
    return button->m_shadow && button->m_shadow->target() == button ? button : nullptr;
}
void ShadowEffect::add(EShadow *shadow)
{
    if (!m_shadows.contains(shadow))
        m_shadows.append(shadow);
    refresh();
}
void ShadowEffect::remove(EShadow *shadow)
{
    m_shadows.removeAll(shadow);
    refresh();
}
QRectF ShadowEffect::boundingRectFor(const QRectF &source) const
{
    int elevation = 0;
    for (const auto &shadow : m_shadows)
        if (shadow)
            elevation = qMax(elevation, shadow->elevation());
    const auto bounds = source.adjusted(-elevation, -elevation, elevation, elevation);
    if (const auto *button = floatButton())
        return bounds.united(button->overflowBounds().translated(source.topLeft()));
    return bounds;
}
void ShadowEffect::draw(QPainter *painter)
{
    const auto paintShadow = [&](const EShadow *shadow)
    {
        EControlStyle::drawShadow(*painter,
                                  sourceBoundingRect(Qt::LogicalCoordinates),
                                  shadow->radius(),
                                  shadow->elevation(),
                                  shadow->color(),
                                  shadow->target()->devicePixelRatioF());
    };
    auto *button            = floatButton();
    const auto buttonShadow = button ? button->m_shadow : QPointer<EShadow>();
    for (const auto &shadow : m_shadows)
        if (shadow && shadow->target() && shadow != buttonShadow)
            paintShadow(shadow);
    if (button)
    {
        // The built-in shadow sits between the button surface and its unclipped label.
        button->paintWithChildren(
            *painter,
            [&]
            {
                painter->save();
                const auto *icon = button->loading() ? button->loadingContent() : button->iconContent();
                if (icon && !icon->isHidden() && !icon->graphicsEffect() &&
                    (icon->testAttribute(Qt::WA_OpaquePaintEvent) ||
                     icon->autoFillBackground() && icon->palette().brush(icon->backgroundRole()).isOpaque()))
                {
                    // The software scene graph clips the shadow behind opaque content before sampling its texture.
                    const int elevation = buttonShadow->elevation();
                    const auto bounds   = button->rect().adjusted(-elevation, -elevation, elevation, elevation);
                    const auto mask     = icon->mask();
                    const auto opaque   = mask.isEmpty() ? QRegion(icon->geometry()) : mask.translated(icon->pos());
                    painter->setClipRegion(QRegion(bounds).subtracted(opaque), Qt::IntersectClip);
                }
                paintShadow(buttonShadow);
                painter->restore();
            });
        return;
    }
    bool nested  = false;
    auto *target = qobject_cast<QWidget *>(parent());
    for (auto *ancestor = target ? target->parentWidget() : nullptr; ancestor; ancestor = ancestor->parentWidget())
        if (ancestor->graphicsEffect() && ancestor->graphicsEffect()->isEnabled())
        {
            nested = true;
            break;
        }
    if (!nested)
        drawSource(painter);
    else
    {
        // Isolate child rendering so an ancestor effect's shared painter cannot apply its offset twice.
        QPoint offset;
        const auto contents = sourcePixmap(Qt::LogicalCoordinates, &offset, NoPad);
        painter->drawPixmap(offset, contents);
    }
}
namespace
{
class RippleSurface : public QWidget
{
public:
    explicit RippleSurface(QWidget *parent);

    void setColor(const QColor &color);
    void pulse(const QPointF &point, int duration, const QColor &color);

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QColor m_color;
    QPointF m_position;
    qreal m_progress = 0;
    QVariantAnimation m_animation;
};
RippleSurface::RippleSurface(QWidget *parent) : QWidget(parent), m_animation(this)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_NoSystemBackground);
    setObjectName(QStringLiteral("euiRippleSurface"));
    connect(&m_animation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_progress = value.toReal();
                update();
            });
    connect(&m_animation, &QVariantAnimation::finished, this, &QWidget::hide);
    hide();
}
void RippleSurface::pulse(const QPointF &point, int duration, const QColor &color)
{
    m_animation.stop();
    const qreal radius = std::hypot(parentWidget()->width(), parentWidget()->height());
    m_position         = point - QPointF(radius, radius);
    m_color            = color;
    setGeometry(parentWidget()->rect());
    raise();
    show();
    m_animation.setDuration(duration);
    m_animation.setStartValue(0.);
    m_animation.setEndValue(1.);
    m_animation.start();
}
void RippleSurface::setColor(const QColor &color)
{
    m_color = color;
    update();
}
void RippleSurface::paintEvent(QPaintEvent *)
{
    if (m_progress <= 0 || m_progress >= 1)
        return;
    QPainter painter(this);
    const qreal radius = std::hypot(width(), height());
    painter.translate(m_position + QPointF(radius, radius));
    painter.scale(m_progress, m_progress);
    painter.translate(-radius, -radius);
    painter.setOpacity(.25 * (1 - m_progress));
    EControlStyle::drawSurface(painter, QRectF(0, 0, radius * 2, radius * 2), radius, m_color);
}
}
class EShadow::State
{
public:
    QColor color;
    qreal radius    = 4;
    int elevation   = 8;
    bool destroying = false;
    QPointer<QWidget> target;
    QPointer<ShadowEffect> effect;
};
EShadow::EShadow(QObject *parent) : QObject(parent), m_state(new State)
{
    connect(ETheme::instance(), &ETheme::changed, this, &EShadow::refresh);
}
EShadow::~EShadow()
{
    m_state->destroying = true;
    attach(nullptr);
}
qreal EShadow::radius() const
{
    return m_state->radius;
}
QColor EShadow::color() const
{
    return m_state->color.isValid() ? m_state->color : QColor(ETheme::instance()->dark() ? "#141414" : "#6c6e72");
}
int EShadow::elevation() const
{
    return m_state->elevation;
}
QWidget *EShadow::target() const
{
    return m_state->target;
}
void EShadow::setRadius(qreal value)
{
    m_state->radius = qIsFinite(value) ? qMax(qreal(0), value) : 0;
    refresh();
}
void EShadow::setColor(const QColor &value)
{
    m_state->color = value;
    refresh();
}
void EShadow::setElevation(int value)
{
    m_state->elevation = qBound(0, value, 32);
    refresh();
}
void EShadow::attach(QWidget *value)
{
    const auto state = m_state;
    if (state->destroying && value)
        return;
    if (target() == value && (!value || (state->effect && value->graphicsEffect() == state->effect)))
        return;

    const QPointer<EShadow> guard(this);
    const QPointer<QWidget> next(value);
    const auto previous       = state->effect;
    const auto previousTarget = state->target;
    state->effect             = nullptr;
    state->target             = value;
    if (previous)
    {
        previous->remove(this);
        if (previous->empty() && previousTarget && previousTarget->graphicsEffect() == previous)
            previousTarget->setGraphicsEffect(nullptr);
    }
    if (!guard || state->target != value || state->effect)
        return;
    if (value)
    {
        QPointer<ShadowEffect> effect = dynamic_cast<ShadowEffect *>(value->graphicsEffect());
        if (!effect)
            effect = new ShadowEffect(value);
        state->effect = effect;
        effect->add(this);
        value->setGraphicsEffect(effect);
        if (!guard || state->target != value || state->effect != effect)
        {
            if (effect && next && next->graphicsEffect() == effect && effect->empty())
                next->setGraphicsEffect(nullptr);
            return;
        }
    }
    refresh();
}
void EShadow::refresh()
{
    if (m_state->effect)
        m_state->effect->refresh();
}
void EShadow::drawOverflow(QPainter &painter, QWidget *host) const
{
    const auto *widget = target();
    if (!widget || !widget->isVisibleTo(host) || !m_state->effect || widget->graphicsEffect() != m_state->effect ||
        !m_state->effect->isEnabled())
        return;
    auto *child = widget;
    while (child->parentWidget() != host && qobject_cast<const EContainer *>(child->parentWidget()) &&
           !qobject_cast<const EClip *>(child->parentWidget()))
        child = child->parentWidget();
    if (child == widget || child->parentWidget() != host)
        return;
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    EControlStyle::drawShadow(painter,
                              QRectF(widget->mapTo(host, QPoint()), widget->size()),
                              radius(),
                              elevation(),
                              color(),
                              widget->devicePixelRatioF());
    painter.restore();
}
class BeamSurface : public QWidget
{
public:
    explicit BeamSurface(EBorderBeam *owner, QWidget *parent);

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QPointer<EBorderBeam> m_owner;
};
BeamSurface::BeamSurface(EBorderBeam *owner, QWidget *parent) : QWidget(parent), m_owner(owner)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_NoSystemBackground);
    setObjectName(QStringLiteral("borderBeamCanvas"));
}
void BeamSurface::paintEvent(QPaintEvent *)
{
    if (!m_owner || size().isEmpty())
        return;
    const qreal expansion = m_owner->outset();
    const QSizeF canvasSize(m_owner->width() + expansion * 2, m_owner->height() + expansion * 2);
    const QPointF origin = m_owner->parentWidget() == parentWidget() ? QPointF(m_owner->pos()) : QPointF();
    const QRectF area(origin - QPointF(expansion, expansion) - QPointF(pos()), canvasSize);
    // Canvas rounds its logical buffer first, then paints at the window DPR without stretching the paths.
    QImage image(canvasSize.toSize() * devicePixelRatioF(), QImage::Format_ARGB32_Premultiplied);
    if (image.isNull())
        return;
    image.setDevicePixelRatio(devicePixelRatioF());
    image.fill(Qt::transparent);
    QPainter contents(&image);
    m_owner->paintBeam(contents, QRectF(QPointF(), canvasSize));
    contents.end();
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawPixmap(area, QPixmap::fromImage(image), image.rect());
}
class EBorderBeam::State
{
public:
    QTimer timer;
    int count = 1;
    QVariant color;
    qreal phase    = 0;
    qreal outset   = 0;
    qreal radius   = 8;
    qreal size     = 100;
    qreal duration = 6;
    QElapsedTimer clock;
    qreal lineWidth    = 2;
    bool running       = true;
    bool destroying    = false;
    bool reducedMotion = false;
    QPointer<BeamSurface> surface;
};
EBorderBeam::EBorderBeam(QWidget *parent) : EContainer(parent), m_state(new State)
{
    m_state->timer.setInterval(16);
    connect(&m_state->timer,
            &QTimer::timeout,
            this,
            [this]
            {
                const auto elapsed = m_state->clock.restart();
                m_state->phase =
                    std::fmod(m_state->phase + elapsed / qMax(qreal(1), std::floor(duration() * 1000)), 1.);
                if (m_state->surface)
                    m_state->surface->update();
            });
    connect(ETheme::instance(), &ETheme::changed, this, &EBorderBeam::refresh);
    refresh();
}
EBorderBeam::~EBorderBeam()
{
    const auto state  = m_state;
    state->destroying = true;
    state->timer.stop();
    const auto surface = state->surface;
    state->surface     = nullptr;
    delete surface.data();
}
int EBorderBeam::count() const
{
    return m_state->count;
}
qreal EBorderBeam::beamSize() const
{
    return m_state->size;
}
qreal EBorderBeam::phase() const
{
    return m_state->phase;
}
qreal EBorderBeam::radius() const
{
    return m_state->radius;
}
qreal EBorderBeam::outset() const
{
    return m_state->outset;
}
bool EBorderBeam::running() const
{
    return m_state->running;
}
qreal EBorderBeam::duration() const
{
    return m_state->duration;
}
qreal EBorderBeam::lineWidth() const
{
    return m_state->lineWidth;
}
QVariant EBorderBeam::color() const
{
    return m_state->color.isValid() ? m_state->color : QVariant(ETheme::instance()->primary());
}
bool EBorderBeam::reducedMotion() const
{
    return m_state->reducedMotion;
}
QSize EBorderBeam::sizeHint() const
{
    if (layout() && layout()->count())
        return EContainer::sizeHint();
    QRect bounds;
    for (auto *child : findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
        if (child != m_state->surface && !child->isWindow())
            bounds = bounds.united(child->geometry());
    return bounds.size();
}
void EBorderBeam::setCount(int value)
{
    m_state->count = qBound(1, value, 64);
    refresh();
}
void EBorderBeam::setSize(qreal value)
{
    m_state->size = qIsFinite(value) ? qMax(qreal(0), value) : 100;
    refresh();
}
void EBorderBeam::setPhase(qreal value)
{
    if (!qIsFinite(value))
        return;
    m_state->phase = value - std::floor(value);
    refresh();
}
void EBorderBeam::setRadius(qreal value)
{
    m_state->radius = qIsFinite(value) ? qMax(qreal(0), value) : 0;
    refresh();
}
void EBorderBeam::setOutset(qreal value)
{
    m_state->outset = qIsFinite(value) ? qBound(qreal(0), value, qreal(10000)) : 0;
    refresh();
}
void EBorderBeam::setRunning(bool value)
{
    m_state->running = value;
    refresh();
}
void EBorderBeam::setDuration(qreal value)
{
    m_state->duration = qIsFinite(value) ? qMax(.001, value) : 6;
    refresh();
}
void EBorderBeam::setLineWidth(qreal value)
{
    m_state->lineWidth = qIsFinite(value) ? qMax(qreal(0), value) : 2;
    refresh();
}
void EBorderBeam::setColor(const QVariant &value)
{
    m_state->color = value;
    refresh();
}
void EBorderBeam::setReducedMotion(bool value)
{
    m_state->reducedMotion = value;
    refresh();
}
void EBorderBeam::refresh()
{
    const auto state = m_state;
    if (!state || state->destroying)
        return;
    const QPointer<EBorderBeam> guard(this);
    QWidget *host = parentWidget() ? parentWidget() : this;
    if (!state->surface || state->surface->parentWidget() != host)
    {
        const auto previous = state->surface;
        state->surface      = nullptr;
        delete previous.data();
        if (!guard || state->destroying || state->surface)
            return;
        host           = parentWidget() ? parentWidget() : this;
        state->surface = new BeamSurface(this, host);
    }
    const int expansion = qCeil(outset());
    const auto origin   = host == this ? QPoint() : pos();
    state->surface->setGeometry(
        QRect(origin - QPoint(expansion, expansion), QWidget::size() + QSize(expansion * 2, expansion * 2)));
    state->surface->setVisible(isVisible() && isEnabled() && !reducedMotion());
    QWidget *next = nullptr;
    bool found    = false;
    for (auto *object : host->children())
        if (auto *sibling = qobject_cast<QWidget *>(object))
        {
            if (sibling == this)
                found = true;
            else if (found && sibling != state->surface && !sibling->isWindow())
            {
                next = sibling;
                break;
            }
        }
    if (next)
        state->surface->stackUnder(next);
    else
        state->surface->raise();
    state->surface->update();
    if (running() && isVisible() && isEnabled() && !reducedMotion() && width() > 0 && height() > 0)
    {
        if (!state->timer.isActive())
        {
            state->phase = 0;
            state->clock.start();
            state->timer.start();
        }
    }
    else
        state->timer.stop();
}
bool EBorderBeam::event(QEvent *value)
{
    const auto type = value->type();
    const QPointer<EBorderBeam> guard(this);
    const bool handled = EContainer::event(value);
    if (guard && m_state &&
        (type == QEvent::Show || type == QEvent::Hide || type == QEvent::Move || type == QEvent::Resize ||
         type == QEvent::EnabledChange || type == QEvent::ParentChange || type == QEvent::ZOrderChange))
        refresh();
    return handled;
}
void EBorderBeam::paintBeam(QPainter &painter, const QRectF &area)
{
    if (!isEnabled() || reducedMotion() || lineWidth() <= 0 || beamSize() <= 0)
        return;
    const qreal stroke = lineWidth();
    const QRectF box(area.topLeft() + QPointF(stroke / 2, stroke / 2),
                     QSizeF(qMax(qreal(0), area.width() - stroke), qMax(qreal(0), area.height() - stroke)));
    const qreal corner     = qBound(qreal(0), radius(), qMin(box.width(), box.height()) / 2);
    const qreal horizontal = box.width() - corner * 2, vertical = box.height() - corner * 2, arc = M_PI * corner / 2;
    const qreal perimeter = 2 * (horizontal + vertical) + 4 * arc;
    if (perimeter <= 0)
        return;
    auto pointAt = [&](qreal distance)
    {
        qreal offset          = std::fmod(std::fmod(distance, perimeter) + perimeter, perimeter);
        const qreal lengths[] = {horizontal, arc, vertical, arc, horizontal, arc, vertical, arc};
        int segment           = 0;
        while (segment < 7 && offset > lengths[segment])
        {
            offset -= lengths[segment];
            ++segment;
        }
        QPointF point;
        if (segment == 0)
            point = {corner + offset, 0};
        else if (segment == 2)
            point = {box.width(), corner + offset};
        else if (segment == 4)
            point = {box.width() - corner - offset, box.height()};
        else if (segment == 6)
            point = {0, box.height() - corner - offset};
        else
        {
            const qreal angle = (segment - 3) * M_PI / 4 + (corner > 0 ? offset / corner : 0);
            const qreal x     = segment < 4 ? box.width() - corner : corner,
                        y     = segment == 1 || segment == 7 ? corner : box.height() - corner;
            point             = {x + std::cos(angle) * corner, y + std::sin(angle) * corner};
        }
        return point + box.topLeft();
    };
    QList<QPair<qreal, QColor>> stops;
    if (color().userType() == QMetaType::QVariantList)
    {
        for (const auto &entry : color().toList())
        {
            const auto map = entry.toMap();
            if (!map.contains("percent"))
                continue;
            const auto percent = map.value("percent");
            bool ok            = !percent.isValid() || percent.isNull() ||
                      (percent.userType() == QMetaType::QString && percent.toString().trimmed().isEmpty());
            const qreal offset = ok ? 0 : percent.toDouble(&ok);
            const QColor tint(map.value("color").toString().trimmed());
            if (ok && qIsFinite(offset) && tint.isValid())
                stops.append({qBound(qreal(0), offset / 100, qreal(1)), tint});
        }
        std::stable_sort(stops.begin(),
                         stops.end(),
                         [](const QPair<qreal, QColor> &a, const QPair<qreal, QColor> &b)
                         { return a.first < b.first; });
    }
    else
    {
        const QColor tint = color().value<QColor>();
        if (tint.isValid())
            stops.append({1, tint});
        else if (QColor(color().toString().trimmed()).isValid())
            stops.append({1, QColor(color().toString().trimmed())});
    }
    if (stops.isEmpty())
        stops.append({1, ETheme::instance()->primary()});
    auto colorAt = [&](qreal value)
    {
        if (value <= stops.first().first)
            return stops.first().second;
        for (int n = 1; n < stops.size(); ++n)
        {
            if (value > stops[n].first)
                continue;
            const auto a = stops[n - 1], b = stops[n];
            const qreal t = (value - a.first) / qMax(qreal(.0001), b.first - a.first);
            return QColor::fromRgbF(a.second.redF() + (b.second.redF() - a.second.redF()) * t,
                                    a.second.greenF() + (b.second.greenF() - a.second.greenF()) * t,
                                    a.second.blueF() + (b.second.blueF() - a.second.blueF()) * t,
                                    a.second.alphaF() + (b.second.alphaF() - a.second.alphaF()) * t);
        }
        return stops.last().second;
    };
    painter.setRenderHint(QPainter::Antialiasing);
    const qreal length = qMin(perimeter, beamSize());
    const int segments = qBound(1, qCeil(length / 2), 256);
    for (int beam = 0; beam < count(); ++beam)
    {
        const qreal head = (phase() + qreal(beam) / count()) * perimeter;
        for (int index = 0; index < segments; ++index)
        {
            const qreal ratio = qreal(index + 1) / segments;
            auto tint         = colorAt(ratio);
            tint.setAlphaF(tint.alphaF() * ratio * ratio);
            painter.setPen(QPen(tint, stroke, Qt::SolidLine, Qt::RoundCap));
            painter.drawLine(pointAt(head - length + length * index / segments),
                             pointAt(head - length + length * ratio));
        }
    }
}
class ERipple::State
{
public:
    QColor color;
    int duration = 450;
    bool enabled = true;
    bool pressed = false;
    QPointF pressPosition;
    QPointer<QWidget> target;
    QPointer<QWidget> pressReceiver;
    QPointer<RippleSurface> surface;
};
ERipple::ERipple(QObject *parent) : QObject(parent), m_state(new State)
{
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this]
            {
                if (m_state->surface)
                    m_state->surface->setColor(color());
            });
    if (qApp)
        qApp->installEventFilter(this);
}
ERipple::~ERipple()
{
    delete m_state->surface.data();
}
bool ERipple::enabled() const
{
    return m_state->enabled;
}
int ERipple::duration() const
{
    return m_state->duration;
}
QColor ERipple::color() const
{
    return m_state->color.isValid() ? m_state->color : ETheme::instance()->primary();
}
QWidget *ERipple::target() const
{
    return m_state->target;
}
void ERipple::setEnabled(bool value)
{
    m_state->enabled = value;
}
void ERipple::setDuration(int value)
{
    m_state->duration = value < 0 ? 1 : value;
}
void ERipple::setColor(const QColor &value)
{
    m_state->color = value;
    if (m_state->surface)
        m_state->surface->setColor(color());
}
void ERipple::attach(QWidget *value)
{
    if ((target() == value && (!value || m_state->surface)) ||
        (value && m_state->surface && (value == m_state->surface || m_state->surface->isAncestorOf(value))))
        return;

    if (qApp)
        qApp->installEventFilter(this);
    m_state->pressed = false;
    m_state->target  = value;
    if (value)
    {
        if (!m_state->surface)
            m_state->surface = new RippleSurface(value);
        else
        {
            const bool visible = !m_state->surface->isHidden();
            m_state->surface->setParent(value);
            m_state->surface->setGeometry(value->rect());
            m_state->surface->setVisible(visible);
        }
    }
    else
    {
        const QPointer<RippleSurface> previous = m_state->surface;
        m_state->surface                       = nullptr;
        if (previous)
            previous->setParent(nullptr);
        delete previous.data();
    }
}
bool ERipple::pulse(qreal x, qreal y)
{
    if (!enabled() || !target() || !m_state->surface || !qIsFinite(x) || !qIsFinite(y))
        return false;
    m_state->surface->pulse(QPointF(x, y), duration(), color());
    emit triggered(x, y);
    return true;
}
bool ERipple::eventFilter(QObject *watched, QEvent *event)
{
    QPointer<QWidget> receiver = qobject_cast<QWidget *>(watched);
    if (!target() || !receiver || (receiver != target() && !target()->isAncestorOf(receiver)))
        return false;
    if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonDblClick ||
        event->type() == QEvent::MouseMove || event->type() == QEvent::MouseButtonRelease)
    {
        auto *mouse       = static_cast<QMouseEvent *>(event);
        const auto global = QPointF(receiver->mapToGlobal(QPoint())) + mouse->localPos();
        if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonDblClick)
        {
            if (m_state->pressed && m_state->pressReceiver && receiver->isAncestorOf(m_state->pressReceiver))
                return false;
            m_state->pressed       = enabled() && target()->isEnabled() && mouse->button() == Qt::LeftButton;
            m_state->pressPosition = global;
            m_state->pressReceiver = receiver;
        }
        else if (receiver == m_state->pressReceiver)
        {
            const auto delta     = global - m_state->pressPosition;
            const qreal distance = qMax(qAbs(delta.x()), qAbs(delta.y()));
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
            if (distance >= QApplication::startDragDistance())
#else
            if (distance > QApplication::startDragDistance())
#endif
                m_state->pressed = false;
            if (event->type() == QEvent::MouseButtonRelease)
            {
                const bool tapped = m_state->pressed && target()->isEnabled() && mouse->button() == Qt::LeftButton;
                m_state->pressed  = false;
                if (tapped)
                {
                    const auto point = global - QPointF(target()->mapToGlobal(QPoint()));
                    if (point.x() >= 0 && point.y() >= 0 && point.x() < target()->width() &&
                        point.y() < target()->height())
                        pulse(point.x(), point.y());
                }
            }
        }
    }
    else if (receiver == target() && event->type() == QEvent::Resize && m_state->surface)
        m_state->surface->setGeometry(target()->rect());
    return !receiver;
}
}
