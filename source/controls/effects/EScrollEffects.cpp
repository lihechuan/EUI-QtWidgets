#include <cmath>
#include <QEvent>
#include <QtMath>
#include <QPainter>
#include <QScrollBar>
#include <QResizeEvent>
#include <QGraphicsEffect>

#include "EEffects.h"
#include "../data/EData.h"

namespace EUI
{
namespace
{
class ParallaxOffsetEffect : public QGraphicsEffect
{
public:
    explicit ParallaxOffsetEffect(QObject *parent);

    void configure(qreal offset, qreal height);

protected:
    void draw(QPainter *painter) override;
    QRectF boundingRectFor(const QRectF &rect) const override;

private:
    qreal m_height = 0;
    qreal m_offset = 0;
};
ParallaxOffsetEffect::ParallaxOffsetEffect(QObject *parent) : QGraphicsEffect(parent)
{
}
void ParallaxOffsetEffect::configure(qreal offset, qreal height)
{
    if (m_offset == offset && m_height == height)
        return;
    m_offset = offset;
    m_height = height;
    updateBoundingRect();
    update();
}
void ParallaxOffsetEffect::draw(QPainter *painter)
{
    painter->save();
    // Nested effects reset the system clip; retain it as a painter clip while rendering the translated source.
    painter->setClipRect(sourceBoundingRect(), Qt::IntersectClip);
    painter->translate(0, m_offset);
    if (auto *layer = qobject_cast<QWidget *>(parent()))
    {
        if (auto *background = layer->findChild<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
        {
            const auto transform = painter->worldTransform();
            // The software scene graph maps an integer logical clip before applying the device scale.
            const auto region =
                transform.map(QRegion(QRect(background->pos(), QSize(background->width(), qRound(m_height)))));
            painter->setWorldTransform(QTransform());
            painter->setClipRegion(region, Qt::IntersectClip);
            painter->setWorldTransform(transform);
        }
        layer->render(painter, QPoint(), QRegion(), QWidget::DrawChildren);
    }
    painter->restore();
}
QRectF ParallaxOffsetEffect::boundingRectFor(const QRectF &rect) const
{
    return rect.translated(0, m_offset);
}
}
class EParallaxView::State
{
public:
    struct Layer
    {
        qreal factor;
        QPoint origin;
        QPointer<QWidget> widget;
    };
    qreal speed = .35;
    QList<Layer> layers;
    quint64 revision = 0;
    QPointer<QWidget> background;
    QPointer<QWidget> backgroundLayer;
    QPointer<ParallaxOffsetEffect> backgroundEffect;
};
EParallaxView::EParallaxView(QWidget *parent) : EScrollbar(parent), m_state(new State)
{
    setMinimumSize(0, 0);
    resize(400, 300);
    connect(verticalScrollBar(), &QScrollBar::valueChanged, this, [this] { refreshLayers(); });
    connect(verticalScrollBar(), &QScrollBar::rangeChanged, this, [this] { refreshLayers(); });
}
EParallaxView::~EParallaxView()
{
}
qreal EParallaxView::speed() const
{
    return m_state->speed;
}
QWidget *EParallaxView::backgroundWidget() const
{
    return m_state->background;
}
QSize EParallaxView::sizeHint() const
{
    return QSize(400, 300);
}
void EParallaxView::setSpeed(qreal value)
{
    if (std::isfinite(value))
    {
        m_state->speed = value;
        refreshLayers();
    }
}
void EParallaxView::setBackgroundWidget(QWidget *value)
{
    const auto state = m_state;
    if (backgroundWidget() == value || (value && (value == this || value == viewport() || value == widget() ||
                                                  value == state->backgroundLayer || value->isAncestorOf(this))))
        return;
    const QPointer<EParallaxView> guard(this);
    const QPointer<QWidget> next(value);
    const auto previous      = state->background;
    const auto previousLayer = state->backgroundLayer;
    state->background        = value;
    state->backgroundLayer   = nullptr;
    state->backgroundEffect  = nullptr;
    if (previousLayer)
        previousLayer->deleteLater();
    if (previous)
        previous->deleteLater();
    if (previousLayer)
        previousLayer->hide();
    if (!guard || state->background != next || state->backgroundLayer)
        return;
    if (next)
    {
        const QPointer<QWidget> layer = new QWidget(viewport());
        layer->setAttribute(Qt::WA_NoSystemBackground);
        layer->setObjectName(QStringLiteral("parallaxBackgroundLayer"));
        state->backgroundLayer  = layer;
        state->backgroundEffect = new ParallaxOffsetEffect(layer);
        layer->setGraphicsEffect(state->backgroundEffect);
        next->setParent(layer);
        if (!guard || !next || state->background != next || state->backgroundLayer != layer)
            return;
        next->show();
        if (!guard || !next || state->background != next || state->backgroundLayer != layer)
            return;
        layer->show();
        if (!guard || !layer || state->backgroundLayer != layer)
            return;
        layer->lower();
    }
    if (guard)
        refreshLayers();
}
void EParallaxView::addLayer(QWidget *value, double factor)
{
    if (!value || !std::isfinite(factor))
        return;
    for (auto &layer : m_state->layers)
        if (layer.widget == value)
        {
            layer.factor = factor;
            refreshLayers();
            return;
        }
    m_state->layers.append({factor, value->pos(), value});
    refreshLayers();
}
void EParallaxView::refreshLayers()
{
    const auto state = m_state;
    const QPointer<EParallaxView> guard(this);
    const quint64 revision = ++state->revision;
    const int scroll       = verticalScrollBar()->value();
    for (int index = state->layers.size() - 1; index >= 0; --index)
        if (!state->layers[index].widget)
            state->layers.removeAt(index);
    const auto layers = state->layers;
    for (int index = layers.size() - 1; index >= 0; --index)
    {
        const auto &layer = layers[index];
        if (!layer.widget)
            continue;
        layer.widget->move(layer.origin +
                           QPoint(0, qRound(qBound(qreal(-16777215), scroll * (1 - layer.factor), qreal(16777215)))));
        if (!guard || state->revision != revision)
            return;
    }
    const auto background = state->background;
    const auto layer      = state->backgroundLayer;
    const auto effect     = state->backgroundEffect;
    if (background && layer && effect)
    {
        if (widget())
            widget()->setAutoFillBackground(false);
        const qreal extra = qMax(0, verticalScrollBar()->maximum()) * speed();
        const qreal top   = qBound(qreal(-16777215), -scroll * speed(), qreal(16777215));
        const int rounded = qFloor(top);
        const int width = viewport()->width(), height = viewport()->height();
        const qreal backgroundHeight = qBound(qreal(0), height + extra, qreal(16777215));
        layer->setGeometry(0, -1, width, height + 2);
        if (!guard || state->revision != revision || !background || !layer || !effect)
            return;
        background->setGeometry(0, rounded + 1, width, qCeil(backgroundHeight));
        if (!guard || state->revision != revision || !background || !layer || !effect)
            return;
        effect->configure(top - rounded, backgroundHeight);
        layer->lower();
    }
}
void EParallaxView::resizeEvent(QResizeEvent *value)
{
    const QPointer<EParallaxView> guard(this);
    EScrollbar::resizeEvent(value);
    if (guard)
        refreshLayers();
}
class EAnimateOnScroll::State
{
public:
    bool once       = false;
    int duration    = 300;
    qreal distance  = 24;
    bool enabled    = true;
    bool played     = false;
    bool destroying = false;
    QPointer<QWidget> target;
    QPointer<QWidget> viewport;
    QPointer<EDeferred> observer;
    QString enterEffect = "fadeIn";
    QString leaveEffect = "fadeOut";
};
EAnimateOnScroll::EAnimateOnScroll(QObject *parent) : QObject(parent), m_state(new State)
{
}
EAnimateOnScroll::~EAnimateOnScroll()
{
    m_state->destroying = true;
    const auto observer = m_state->observer;
    m_state->observer   = nullptr;
    if (target())
        target()->removeEventFilter(this);
    delete observer.data();
}
bool EAnimateOnScroll::once() const
{
    return m_state->once;
}
int EAnimateOnScroll::duration() const
{
    return m_state->duration;
}
qreal EAnimateOnScroll::distance() const
{
    return m_state->distance;
}
bool EAnimateOnScroll::enabled() const
{
    return m_state->enabled;
}
bool EAnimateOnScroll::inViewport() const
{
    return m_state->observer && m_state->observer->inViewport();
}
QWidget *EAnimateOnScroll::target() const
{
    return m_state->target;
}
QWidget *EAnimateOnScroll::viewport() const
{
    return m_state->viewport;
}
QString EAnimateOnScroll::enterEffect() const
{
    return m_state->enterEffect;
}
QString EAnimateOnScroll::leaveEffect() const
{
    return m_state->leaveEffect;
}
void EAnimateOnScroll::setOnce(bool value)
{
    m_state->once = value;
}
void EAnimateOnScroll::setDuration(int value)
{
    m_state->duration = value;
}
void EAnimateOnScroll::setDistance(qreal value)
{
    m_state->distance = value;
}
void EAnimateOnScroll::setEnabled(bool value)
{
    m_state->enabled = value;
}
void EAnimateOnScroll::setEnterEffect(const QString &value)
{
    m_state->enterEffect = value;
}
void EAnimateOnScroll::setLeaveEffect(const QString &value)
{
    m_state->leaveEffect = value;
}
void EAnimateOnScroll::setTarget(QWidget *value)
{
    const auto state = m_state;
    if (state->destroying || target() == value)
        return;
    const QPointer<EAnimateOnScroll> guard(this);
    const QPointer<QWidget> next(value);
    if (target())
        target()->removeEventFilter(this);
    const auto previousObserver = state->observer;
    state->observer             = nullptr;
    state->target               = value;
    delete previousObserver.data();
    if (!guard || state->destroying || state->target != next || state->observer)
        return;
    if (next)
    {
        next->installEventFilter(this);
        const QPointer<EDeferred> observer = new EDeferred(next);
        if (!guard || state->target != next || state->observer)
        {
            delete observer.data();
            return;
        }
        state->observer = observer;
        observer->setObjectName(QStringLiteral("euiAnimationObserver"));
        observer->setAttribute(Qt::WA_TransparentForMouseEvents);
        observer->setOnce(false);
        connect(observer, &EDeferred::entered, this, [this] { animate(true); });
        connect(observer, &EDeferred::exited, this, [this] { animate(false); });
    }
    refreshObserver();
}
void EAnimateOnScroll::setViewport(QWidget *value)
{
    m_state->viewport = value;
    refreshObserver();
}
void EAnimateOnScroll::attach(QWidget *value, QScrollArea *area, const QString &effect)
{
    if (!value || !area)
        return;
    setEnterEffect(effect);
    setViewport(area->viewport());
    setTarget(value);
}
void EAnimateOnScroll::refreshObserver()
{
    const auto state    = m_state;
    const auto observer = state->observer;
    const auto target   = state->target;
    const QPointer<EAnimateOnScroll> guard(this);
    if (!observer || !target)
        return;
    observer->setViewport(viewport());
    if (!guard || !observer || !target || state->observer != observer)
        return;
    observer->setGeometry(target->rect());
    if (!guard || !observer || !target || state->observer != observer)
        return;
    observer->setVisible(target->isVisible());
}
bool EAnimateOnScroll::animate(bool inside)
{
    if (!enabled() || !target() || (once() && m_state->played))
        return false;
    if (inside)
        m_state->played = true;
    const auto effect = inside ? enterEffect() : leaveEffect();
    QPointer<EAnimateOnScroll> guard(this);
    if (inside)
        emit entered();
    else
        emit exited();
    if (!guard || !target() || effect.isEmpty())
        return false;
    return EAnimation::play(target(), effect, QVariantMap{{"duration", duration()}, {"distance", distance()}}) !=
           nullptr;
}
bool EAnimateOnScroll::eventFilter(QObject *watched, QEvent *value)
{
    if (watched == target() &&
        (value->type() == QEvent::Resize || value->type() == QEvent::Show || value->type() == QEvent::Hide))
        refreshObserver();
    return false;
}
}
