#include <cmath>
#include <QPainter>
#include <QPicture>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QApplication>
#include <QPropertyAnimation>
#include <QGraphicsBlurEffect>
#include <QGraphicsOpacityEffect>
#include <QParallelAnimationGroup>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class CarouselViewport : public QWidget
{
public:
    explicit CarouselViewport(QWidget *parent);

    QPoint anchor;
    bool armed     = false;
    int startIndex = -1;
    bool dragging  = false;
    QList<QPoint> positions;
};
CarouselViewport::CarouselViewport(QWidget *parent) : QWidget(parent)
{
}
class CarouselBlurEffect : public QGraphicsBlurEffect
{
public:
    explicit CarouselBlurEffect(ECarousel *carousel);

    QRectF boundingRectFor(const QRectF &rect) const override;

protected:
    void draw(QPainter *painter) override;

private:
    ECarousel *m_carousel;
};
CarouselBlurEffect::CarouselBlurEffect(ECarousel *carousel) : QGraphicsBlurEffect(carousel), m_carousel(carousel)
{
    setBlurRadius(0);
}
QRectF CarouselBlurEffect::boundingRectFor(const QRectF &rect) const
{
    return rect;
}
void CarouselBlurEffect::draw(QPainter *painter)
{
    if (blurRadius() <= .001)
    {
        drawSource(painter);
        return;
    }
    QPoint offset;
    const auto source   = sourcePixmap(Qt::LogicalCoordinates, &offset, NoPad);
    const qreal ratio   = source.devicePixelRatio();
    auto image          = source.toImage().convertToFormat(QImage::Format_ARGB32_Premultiplied);
    QRect bounds        = image.rect();
    const bool vertical = m_carousel->direction() == "vertical";
    if (!vertical && m_carousel->type() == "card")
    {
        const int width = qRound(m_carousel->width() * .7 * ratio);
        bounds.setLeft((image.width() - width) / 2);
        bounds.setWidth(width);
        image = image.copy(bounds);
    }
    if (image.isNull())
        return;
    QImage result(image.size(), QImage::Format_ARGB32_Premultiplied);
    result.setDevicePixelRatio(ratio);
    const int extent = vertical ? image.height() : image.width();
    const qreal step = extent * .016 * blurRadius();
    // SwipeView 的 layer.smooth 默认为 false；纹理边界使用 clamp-to-edge。
    for (int y = 0; y < image.height(); ++y)
    {
        auto *output = reinterpret_cast<QRgb *>(result.scanLine(y));
        for (int x = 0; x < image.width(); ++x)
        {
            qreal channels[4] = {};
            for (int tap = -2; tap <= 2; ++tap)
            {
                const qreal weight     = tap == 0 ? .4 : qAbs(tap) == 1 ? .2 : .1;
                const qreal coordinate = qBound(0., (vertical ? y : x) + tap * step, double(extent - 1));
                const int sample       = qRound(coordinate);
                const QRgb color =
                    reinterpret_cast<const QRgb *>(image.constScanLine(vertical ? sample : y))[vertical ? x : sample];
                for (int channel = 0; channel < 4; ++channel)
                    channels[channel] += weight * ((color >> (channel * 8)) & 255);
            }
            output[x] = qRgba(qRound(channels[2]), qRound(channels[1]), qRound(channels[0]), qRound(channels[3]));
        }
    }
    painter->drawImage(QPointF(offset) + QPointF(bounds.topLeft()) / ratio, result);
}
class CarouselMotion : public QPropertyAnimation
{
public:
    CarouselMotion(QWidget *slide, const QRect &target, qreal start, qreal velocity, bool vertical);

    qreal position() const;
    qreal velocity() const;

protected:
    QVariant interpolated(const QVariant &from, const QVariant &to, qreal progress) const override;

private:
    qreal m_speed;
    qreal m_start;
    bool m_vertical;
    qreal m_distance;
    qreal m_duration;
    qreal m_peakTime;
    qreal m_acceleration;
};
CarouselMotion::CarouselMotion(QWidget *slide, const QRect &target, qreal start, qreal velocity, bool vertical)
    : QPropertyAnimation(slide, "geometry"), m_speed(velocity), m_start(start), m_vertical(vertical),
      m_distance((vertical ? target.y() : target.x()) - start), m_duration(qMin(.25, qAbs(m_distance) / 400.)),
      m_peakTime(0), m_acceleration(0)
{
    const qreal distance = qAbs(m_distance);
    const qreal time     = m_duration;
    const qreal speed    = m_distance < 0 ? -m_speed : m_speed;
    if (time > 0)
    {
        // 与 SwipeView 的平滑定位一致：保留初速，等幅加减速后在目标处静止。
        const qreal remaining = 2 * distance - speed * time;
        m_acceleration        = (remaining + std::hypot(remaining, speed * time)) / (time * time);
        m_peakTime            = .5 * time - .5 * speed / m_acceleration;
    }
    setDuration(int(std::ceil(time * 1000)));
    setStartValue(slide->geometry());
    setEndValue(target);
}
qreal CarouselMotion::velocity() const
{
    const qreal time = currentTime() / 1000.;
    if (time >= m_duration)
        return 0;
    const qreal sign  = m_distance < 0 ? -1 : 1;
    const qreal speed = sign * m_speed;
    return sign *
           (time < m_peakTime ? speed + time * m_acceleration : speed + (2 * m_peakTime - time) * m_acceleration);
}
qreal CarouselMotion::position() const
{
    const qreal time = currentTime() / 1000.;
    if (time >= m_duration)
        return m_start + m_distance;
    const qreal sign         = m_distance < 0 ? -1 : 1;
    const qreal speed        = sign * m_speed;
    const qreal peak         = speed + m_acceleration * m_peakTime;
    const qreal displacement = time < m_peakTime ? .5 * m_acceleration * time * time + speed * time
                                                 : .5 * m_acceleration * m_peakTime * m_peakTime + speed * m_peakTime +
                                                       peak * (time - m_peakTime) -
                                                       .5 * m_acceleration * (time - m_peakTime) * (time - m_peakTime);
    return m_start + sign * displacement;
}
QVariant CarouselMotion::interpolated(const QVariant &, const QVariant &to, qreal) const
{
    auto result = to.toRect();
    if (m_vertical)
        result.moveTop(qRound(position()));
    else
        result.moveLeft(qRound(position()));
    return result;
}
class CarouselCardEffect : public QGraphicsOpacityEffect
{
public:
    explicit CarouselCardEffect(QObject *parent);

    void setScale(qreal scale);

protected:
    void draw(QPainter *painter) override;

private:
    qreal m_scale = .83;
};
CarouselCardEffect::CarouselCardEffect(QObject *parent) : QGraphicsOpacityEffect(parent)
{
    setOpacity(.6);
}
void CarouselCardEffect::setScale(qreal scale)
{
    if (m_scale == scale)
        return;
    m_scale = scale;
    update();
}
void CarouselCardEffect::draw(QPainter *painter)
{
    // 保留绘制指令，避免先栅格化再缩放和合成引入布局及舍入差异。
    QPicture picture;
    QPainter sourcePainter(&picture);
    drawSource(&sourcePainter);
    sourcePainter.end();
    const QRectF source = sourceBoundingRect();
    painter->save();
    painter->translate(source.center());
    painter->scale(m_scale, m_scale);
    painter->translate(-source.center());
    painter->setOpacity(opacity());
    painter->drawPicture(0, 0, picture);
    painter->restore();
}
class CarouselIndicator : public EButton
{
public:
    explicit CarouselIndicator(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};
CarouselIndicator::CarouselIndicator(QWidget *parent) : EButton(parent)
{
    setProperty("euiCustomButtonPainting", true);
    auto labelFont = EControlStyle::font(int(ESize::Small));
    labelFont.setPixelSize(12);
    setFont(labelFont);
}
void CarouselIndicator::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const bool active = styleType() == EStyle::Primary;
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(painter, rect(), 3, active ? ETheme::instance()->primary() : tokens.textDisabled);
    painter.setPen(active ? QColor(Qt::white) : tokens.textPrimary);
    EControlStyle::drawCenteredText(painter, rect(), text());
}
}
ECarousel::ECarousel(QWidget *parent) : EContainer(parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    m_view = new CarouselViewport(this);
    m_blur = new CarouselBlurEffect(this);
    m_blur->setEnabled(false);
    // An idle effect can re-enter the backing-store painter when a child effect scrolls into view.
    connect(m_blur, &QGraphicsBlurEffect::blurRadiusChanged, this,
            [this](qreal radius) { m_blur->setEnabled(m_motionBlur && radius > .001); });
    m_view->setGraphicsEffect(m_blur);
    m_empty = new EEmpty(m_view);
    m_empty->setImageSize(48);
    m_indicators = new ESpace(this);
    m_indicators->contentLayout()->setContentsMargins(6, 6, 6, 6);
    m_indicators->setSpacing(6);
    m_next     = new EButton(EConfigProvider::textFor(this, "NextGlyph"), this);
    m_previous = new EButton(EConfigProvider::textFor(this, "PreviousGlyph"), this);
    m_next->setAccessibleName(EConfigProvider::textFor(this, "Next"));
    m_previous->setAccessibleName(EConfigProvider::textFor(this, "Previous"));
    m_blurPulse = new QPropertyAnimation(this);
    m_blurPulse->setPropertyName("blurRadius");
    m_blurPulse->setTargetObject(m_blur);
    m_blurPulse->setDuration(300);
    m_blurPulse->setStartValue(0);
    m_blurPulse->setKeyValueAt(.2, 1);
    m_blurPulse->setEndValue(0);
    m_motion = new QParallelAnimationGroup(this);
    connect(m_next, &EButton::clicked, this, &ECarousel::next);
    connect(m_previous, &EButton::clicked, this, &ECarousel::previous);
    connect(&m_timer, &QTimer::timeout, this, &ECarousel::next);
    connect(ETheme::instance(), &ETheme::changed, this, [this] { refreshIndicators(); });
    m_view->installEventFilter(this);
    setFocusPolicy(Qt::StrongFocus);
    setAttribute(Qt::WA_Hover);
    refreshIndicators();
}
ECarousel::~ECarousel()
{
    m_motion->stop();
    for (const auto &slide : m_slides)
        if (slide)
            disconnect(slide, nullptr, this, nullptr);
}
int ECarousel::count() const
{
    return m_slides.size();
}
int ECarousel::index() const
{
    return m_index;
}
int ECarousel::interval() const
{
    return m_interval;
}
int ECarousel::initialIndex() const
{
    return m_initialIndex;
}
bool ECarousel::loop() const
{
    return m_loop;
}
bool ECarousel::autoplay() const
{
    return m_autoplay;
}
bool ECarousel::interactive() const
{
    return m_interactive;
}
bool ECarousel::motionBlur() const
{
    return m_motionBlur;
}
bool ECarousel::pauseOnHover() const
{
    return m_pauseOnHover;
}
double ECarousel::cardScale() const
{
    return m_cardScale;
}
QString ECarousel::type() const
{
    return m_type;
}
QString ECarousel::arrow() const
{
    return m_arrow;
}
QString ECarousel::trigger() const
{
    return m_trigger;
}
QString ECarousel::direction() const
{
    return m_direction;
}
QString ECarousel::indicatorPosition() const
{
    return m_indicatorPosition;
}
QVariantList ECarousel::model() const
{
    return m_model;
}
QSize ECarousel::sizeHint() const
{
    return QSize(480, 260);
}
void ECarousel::syncTimer()
{
    if (m_autoplay && isEnabled() && isVisible() && count() > 1 && (!m_pauseOnHover || !m_hovered))
        m_timer.start(qMax(100, m_interval));
    else
        m_timer.stop();
}
void ECarousel::setLoop(bool loop)
{
    m_loop = loop;
}
void ECarousel::setAutoplay(bool autoplay)
{
    m_autoplay = autoplay;
    syncTimer();
}
void ECarousel::setInterval(int milliseconds)
{
    m_interval = qMax(100, milliseconds);
    if (milliseconds <= 0)
        m_autoplay = false;
    syncTimer();
}
void ECarousel::setInitialIndex(int index)
{
    m_initialIndex = qMax(0, index);
    setCurrentIndex(m_initialIndex);
}
void ECarousel::setInteractive(bool interactive)
{
    m_interactive = interactive;
    if (!interactive && m_pressed)
    {
        m_pressed                                         = false;
        static_cast<CarouselViewport *>(m_view)->dragging = false;
        arrange(true, m_index);
    }
}
void ECarousel::setMotionBlur(bool blur)
{
    m_motionBlur = blur;
    if (!blur)
    {
        m_blurPulse->stop();
        if (m_blur)
            m_blur->setBlurRadius(0);
    }
}
void ECarousel::setPauseOnHover(bool pause)
{
    m_pauseOnHover = pause;
    syncTimer();
}
void ECarousel::setCardScale(double scale)
{
    if (std::isfinite(scale))
    {
        m_cardScale = qBound(.1, scale, 1.);
        arrange();
    }
}
void ECarousel::setType(const QString &type)
{
    if (type == "default" || type == "card")
    {
        m_type = type;
        arrange();
    }
}
void ECarousel::setArrow(const QString &arrow)
{
    if (arrow == "always" || arrow == "never" || arrow == "hover")
    {
        m_arrow            = arrow;
        const bool visible = count() > 1 && m_arrow != "never" && (m_arrow != "hover" || m_hovered);
        m_previous->setVisible(visible);
        m_next->setVisible(visible);
    }
}
void ECarousel::setTrigger(const QString &trigger)
{
    if (trigger == "click" || trigger == "hover")
        m_trigger = trigger;
}
void ECarousel::setDirection(const QString &direction)
{
    if (direction == "horizontal" || direction == "vertical")
    {
        m_direction = direction;
        arrange();
    }
}
void ECarousel::setIndicatorPosition(const QString &position)
{
    if (position == "inside" || position == "outside" || position == "none")
    {
        m_indicatorPosition = position;
        arrange();
    }
}
bool ECarousel::next()
{
    return setCurrentIndex(m_index + 1);
}
bool ECarousel::previous()
{
    return setCurrentIndex(m_index - 1);
}
void ECarousel::setIndex(int index)
{
    setCurrentIndex(index);
}
bool ECarousel::setCurrentIndex(int index)
{
    if (!isEnabled() || count() == 0)
        return false;
    index = m_loop ? (index % count() + count()) % count() : qBound(0, index, count() - 1);
    if (m_index == index)
        return false;
    const int previous = m_index;
    m_index            = index;
    refreshIndicators(false);
    arrange(true, previous);
    if (m_motionBlur && m_blur)
    {
        m_blurPulse->stop();
        m_blurPulse->setStartValue(m_blur->blurRadius());
        m_blurPulse->start();
    }
    QPointer<ECarousel> guard(this);
    emit changed(index);
    if (guard)
        emit indexChanged(index, previous);
    return true;
}
bool ECarousel::setActiveItem(const QVariant &value)
{
    if (value.userType() == QMetaType::QString)
    {
        for (int index = 0; index < m_model.size(); ++index)
            if (m_model[index].toMap().value("name").toString() == value.toString())
                return setCurrentIndex(index);
        return false;
    }
    bool valid         = false;
    const double index = value.toDouble(&valid);
    if (!valid || !std::isfinite(index))
        return false;
    if (m_loop && count())
        return setCurrentIndex(int(std::fmod(std::floor(index), count())));
    return setCurrentIndex(int(qBound(0., std::floor(index), double(qMax(0, count() - 1)))));
}
void ECarousel::addSlide(QWidget *slide)
{
    if (!slide || slide == this || slide->isAncestorOf(this) || m_slides.contains(slide))
        return;
    slide->setParent(m_view);
    slide->installEventFilter(this);
    m_slides.append(slide);
    if (m_index < 0)
        m_index = 0;
    connect(slide,
            &QObject::destroyed,
            this,
            [this, slide]
            {
                const int previous = m_index;
                for (int index = m_slides.size() - 1; index >= 0; --index)
                    if (!m_slides[index] || m_slides[index].data() == slide)
                        m_slides.removeAt(index);
                m_index = qMin(m_index, count() - 1);
                refreshIndicators();
                syncTimer();
                if (m_index != previous)
                {
                    const int index = m_index;
                    QPointer<ECarousel> guard(this);
                    emit changed(index);
                    if (guard)
                        emit indexChanged(index, previous);
                }
            });
    refreshIndicators();
    syncTimer();
}
void ECarousel::setModel(const QVariantList &model)
{
    m_model = model;
    ++m_revision;
    rebuild();
}
void ECarousel::setSlideFactory(std::function<QWidget *(const QVariant &, int, QWidget *)> factory)
{
    m_factory = std::move(factory);
    ++m_revision;
    rebuild();
}
void ECarousel::rebuild()
{
    if (m_rebuilding)
        return;
    m_rebuilding = true;
    m_pressed    = false;
    m_motion->stop();
    const int previous = m_index;
    const auto old     = m_slides;
    m_slides.clear();
    m_index = -1;
    for (const auto &slide : old)
    {
        if (slide)
        {
            disconnect(slide, nullptr, this, nullptr);
            slide->hide();
            slide->deleteLater();
        }
    }
    const auto model    = m_model;
    const auto factory  = m_factory;
    const auto revision = m_revision;
    QPointer<ECarousel> guard(this);
    for (int index = 0; index < model.size(); ++index)
    {
        QWidget *slide = nullptr;
        try
        {
            slide = factory ? factory(model[index], index, m_view) : nullptr;
        }
        catch (...)
        {
        }
        if (!guard)
            return;
        if (m_revision != revision)
        {
            if (slide && slide != this && !slide->isAncestorOf(this))
                slide->deleteLater();
            m_rebuilding = false;
            QTimer::singleShot(0, this, &ECarousel::rebuild);
            return;
        }
        if (!slide || slide == this || slide->isAncestorOf(this))
        {
            auto *image    = new EImage(m_view);
            const auto row = model[index].toMap();
            image->setFillMode(EImage::PreserveAspectCrop);
            image->setSource(model[index].userType() == QMetaType::QString ? model[index].toString()
                                                                           : row.value("source").toString());
            slide = image;
        }
        addSlide(slide);
    }
    m_index      = count() ? qBound(0, m_initialIndex, count() - 1) : -1;
    m_rebuilding = false;
    refreshIndicators();
    syncTimer();
    if (m_index != previous)
    {
        const int index = m_index;
        emit changed(index);
        if (guard)
            emit indexChanged(index, previous);
    }
}
void ECarousel::refreshIndicators(bool layout)
{
    auto *indicatorLayout = m_indicators->contentLayout();
    bool restoreFocus     = false;
    while (indicatorLayout->count() > count())
    {
        auto *item = indicatorLayout->takeAt(indicatorLayout->count() - 1);
        if (auto *widget = item->widget())
        {
            restoreFocus = restoreFocus || widget->hasFocus();
            widget->setObjectName(QString());
            widget->hide();
            widget->deleteLater();
        }
        delete item;
    }
    bool labels = false;
    for (const auto &row : m_model)
        labels = labels || !row.toMap().value("label").toString().isEmpty();
    for (int index = 0; index < count(); ++index)
    {
        auto *indicator = index < indicatorLayout->count()
                              ? qobject_cast<EButton *>(indicatorLayout->itemAt(index)->widget())
                              : nullptr;
        if (!indicator)
        {
            indicator = new CarouselIndicator(m_indicators);
            indicator->setObjectName("carouselIndicator");
            indicator->setProperty("slideIndex", index);
            indicator->setAccessibleName(tr("Slide %1").arg(index + 1));
            indicator->installEventFilter(this);
            m_indicators->addWidget(indicator);
            connect(indicator, &EButton::clicked, this, [this, index] { setCurrentIndex(index); });
        }
        const auto label = m_model.value(index).toMap().value("label").toString();
        indicator->setText(labels ? label.isEmpty() ? QString::number(index + 1) : label : QString());
        indicator->setStyleType(index == m_index ? EStyle::Primary : EStyle::Info);
        indicator->setFixedSize(labels ? EControlStyle::textSize(indicator->text(), indicator->font()).width() + 16
                                : index == m_index ? 18
                                                   : 6,
                                labels ? 24 : 6);
        indicator->show();
    }
    if (layout)
        arrange();
    if (restoreFocus && m_index >= 0 && m_index < indicatorLayout->count())
        indicatorLayout->itemAt(m_index)->widget()->setFocus(Qt::OtherFocusReason);
}
void ECarousel::arrange(bool animate, int previous)
{
    m_pressed      = false;
    bool hasMotion = false;
    qreal speed    = 0;
    qreal position = 0;
    if (animate && previous >= 0 && previous < count())
        for (int index = 0; index < m_motion->animationCount(); ++index)
            if (auto *motion = dynamic_cast<CarouselMotion *>(m_motion->animationAt(index)))
                if (motion->targetObject() == m_slides[previous])
                {
                    hasMotion = true;
                    speed     = motion->velocity();
                    position  = motion->position();
                }
    m_motion->stop();
    m_motion->clear();
    const bool vertical = m_direction == "vertical";
    const bool card     = m_type == "card";
    const int height    = qMax(0, this->height() - (m_indicatorPosition == "outside" ? 32 : 0));
    m_view->setGeometry(0, (this->height() - height) / 2, width(), height);
    m_empty->setVisible(count() == 0);
    m_empty->resize(m_empty->sizeHint());
    m_empty->move((width() - m_empty->width()) / 2, (height - m_empty->height()) / 2);
    const int slideWidth = card && !vertical ? qRound(width() * .7) : width();
    const QRect current((width() - slideWidth) / 2, 0, slideWidth, height);
    QPointF offset;
    if (animate && previous >= 0 && previous < count() && m_slides[previous])
        offset = m_slides[previous]->pos() - current.topLeft() -
                 QPoint(vertical ? 0 : previous * slideWidth, vertical ? previous * height : 0);
    if (hasMotion)
    {
        if (vertical)
            offset.setY(position - previous * height);
        else
            offset.setX(position - current.x() - previous * slideWidth);
    }
    for (int index = 0; index < count(); ++index)
    {
        auto *slide = m_slides[index].data();
        if (!slide)
            continue;
        const int delta    = index - m_index;
        const bool visible = index == m_index || card && qAbs(delta) == 1 || animate && qAbs(delta) <= 1;
        slide->setVisible(visible);
        QRect target  = current.translated(vertical ? 0 : delta * slideWidth, vertical ? delta * height : 0);
        auto *opacity = qobject_cast<QGraphicsOpacityEffect *>(slide->graphicsEffect());
        if (card && delta != 0)
        {
            if (!opacity && !slide->graphicsEffect())
            {
                opacity = new CarouselCardEffect(slide);
                slide->setGraphicsEffect(opacity);
            }
            if (opacity)
            {
                opacity->setEnabled(true);
                opacity->setOpacity(.6);
                if (auto *effect = dynamic_cast<CarouselCardEffect *>(opacity))
                    effect->setScale(m_cardScale);
            }
        }
        else if (opacity)
            slide->graphicsEffect()->setEnabled(false);
        if (card && delta != 0 && !dynamic_cast<CarouselCardEffect *>(slide->graphicsEffect()))
        {
            const QSize scaled(qRound(slideWidth * m_cardScale), qRound(height * m_cardScale));
            target = QRect(QPoint(target.center().x() - scaled.width() / 2, target.center().y() - scaled.height() / 2),
                           scaled);
        }
        if (animate && visible && previous >= 0)
        {
            const QPointF start =
                current.topLeft() + offset + QPoint(vertical ? 0 : index * slideWidth, vertical ? index * height : 0);
            auto *motion = new CarouselMotion(slide, target, vertical ? start.y() : start.x(), speed, vertical);
            m_motion->addAnimation(motion);
        }
        else
            slide->setGeometry(target);
    }
    if (m_index >= 0 && m_index < count() && m_slides[m_index])
        m_slides[m_index]->raise();
    m_motion->start();
    const bool arrows = count() > 1 && m_arrow != "never" && (m_arrow != "hover" || m_hovered);
    m_previous->setVisible(arrows);
    m_next->setVisible(arrows);
    m_previous->setGeometry(12, (this->height() - 32) / 2, 32, 32);
    m_next->setGeometry(width() - 44, (this->height() - 32) / 2, 32, 32);
    m_previous->raise();
    m_next->raise();
    m_indicators->setVisible(count() > 1 && m_indicatorPosition != "none");
    m_indicators->adjustSize();
    m_indicators->move((width() - m_indicators->width()) / 2, this->height() - m_indicators->height());
    m_indicators->raise();
}
bool ECarousel::event(QEvent *event)
{
    const bool result = EContainer::event(event);
    if (event->type() == QEvent::Enter || event->type() == QEvent::Leave)
    {
        m_hovered          = event->type() == QEvent::Enter;
        const bool visible = count() > 1 && m_arrow != "never" && (m_arrow != "hover" || m_hovered);
        m_previous->setVisible(visible);
        m_next->setVisible(visible);
        syncTimer();
    }
    else if (event->type() == QEvent::Resize)
        arrange();
    else if (event->type() == QEvent::LocaleChange)
    {
        m_next->setText(EConfigProvider::textFor(this, "NextGlyph"));
        m_previous->setText(EConfigProvider::textFor(this, "PreviousGlyph"));
        m_next->setAccessibleName(EConfigProvider::textFor(this, "Next"));
        m_previous->setAccessibleName(EConfigProvider::textFor(this, "Previous"));
    }
    else if (event->type() == QEvent::Show || event->type() == QEvent::Hide || event->type() == QEvent::EnabledChange)
        syncTimer();
    return result;
}
bool ECarousel::eventFilter(QObject *watched, QEvent *event)
{
    if (watched->objectName() == "carouselIndicator" && event->type() == QEvent::Enter && m_trigger == "hover")
    {
        setCurrentIndex(watched->property("slideIndex").toInt());
        return false;
    }
    if (!m_interactive || !isEnabled())
        return EContainer::eventFilter(watched, event);
    const int watchedIndex = m_slides.indexOf(qobject_cast<QWidget *>(watched));
    if (watched != m_view && watchedIndex < 0)
        return EContainer::eventFilter(watched, event);
    auto *viewport = static_cast<CarouselViewport *>(m_view);
    if (event->type() == QEvent::MouseButtonPress)
    {
        const auto *mouse = static_cast<QMouseEvent *>(event);
        if (mouse->button() != Qt::LeftButton)
            return EContainer::eventFilter(watched, event);
        m_pressed            = mouse->button() == Qt::LeftButton;
        m_press              = mouse->globalPos();
        viewport->armed      = false;
        viewport->dragging   = false;
        viewport->startIndex = m_index;
        viewport->positions.clear();
        for (const auto &slide : m_slides)
            viewport->positions.append(slide ? slide->pos() : QPoint());
    }
    else if (event->type() == QEvent::MouseMove && m_pressed)
    {
        const auto *mouse   = static_cast<QMouseEvent *>(event);
        const QPoint delta  = mouse->globalPos() - m_press;
        const bool vertical = m_direction == "vertical";
        const int distance  = vertical ? delta.y() : delta.x();
        if (!viewport->armed)
        {
            viewport->armed = qAbs(distance) > QApplication::startDragDistance();
            return viewport->armed;
        }
        if (!viewport->dragging)
        {
            m_motion->stop();
            m_motion->clear();
            viewport->anchor   = mouse->globalPos();
            viewport->dragging = true;
            viewport->positions.clear();
            for (const auto &slide : m_slides)
                viewport->positions.append(slide ? slide->pos() : QPoint());
        }
        if (viewport->positions.size() != count() || count() == 0)
            return false;
        const int extent   = vertical ? m_view->height() : m_type == "card" ? qRound(width() * .7) : width();
        const int origin   = vertical ? 0 : (width() - extent) / 2;
        const int first    = vertical ? viewport->positions.first().y() : viewport->positions.first().x();
        const QPoint shift = mouse->globalPos() - viewport->anchor;
        const int movement =
            qBound(origin - (count() - 1) * extent - first, vertical ? shift.y() : shift.x(), origin - first);
        const int previous = m_index;
        if (extent > 0)
            m_index = qBound(0, int(std::ceil((origin - first - movement) / double(extent) - .5)), count() - 1);
        if (previous != m_index)
        {
            refreshIndicators(false);
            if (m_motionBlur && m_blur)
            {
                m_blurPulse->stop();
                m_blurPulse->setStartValue(m_blur->blurRadius());
                m_blurPulse->start();
            }
        }
        for (int index = 0; index < count(); ++index)
            if (m_slides[index])
            {
                m_slides[index]->move(viewport->positions[index] +
                                      (vertical ? QPoint(0, movement) : QPoint(movement, 0)));
                m_slides[index]->setVisible(qAbs(index - m_index) <= 1);
                if (m_type == "card")
                {
                    auto *opacity = qobject_cast<QGraphicsOpacityEffect *>(m_slides[index]->graphicsEffect());
                    if (!opacity && !m_slides[index]->graphicsEffect() && index != m_index)
                    {
                        opacity = new CarouselCardEffect(m_slides[index]);
                        m_slides[index]->setGraphicsEffect(opacity);
                    }
                    if (opacity)
                    {
                        opacity->setEnabled(index != m_index);
                        if (auto *effect = dynamic_cast<CarouselCardEffect *>(opacity))
                            effect->setScale(m_cardScale);
                    }
                }
            }
        if (previous != m_index)
        {
            const int index = m_index;
            const QPointer<ECarousel> guard(this);
            emit changed(index);
            if (guard)
                emit indexChanged(index, previous);
        }
        return true;
    }
    else if (event->type() == QEvent::MouseButtonRelease && m_pressed &&
             static_cast<QMouseEvent *>(event)->button() == Qt::LeftButton)
    {
        m_pressed = false;
        if (viewport->dragging && count() > 0)
        {
            viewport->dragging     = false;
            const bool vertical    = m_direction == "vertical";
            const int extent       = vertical ? m_view->height() : m_type == "card" ? qRound(width() * .7) : width();
            const QPoint movement  = m_slides.first()->pos() - viewport->positions.first();
            const int displacement = vertical ? movement.y() : movement.x();
            const int target       = qAbs(displacement) > 30 && qAbs(displacement) < extent / 2.
                                         ? qBound(0, viewport->startIndex + (displacement < 0 ? 1 : -1), count() - 1)
                                         : m_index;
            if (!setCurrentIndex(target))
                arrange(true, m_index);
            return true;
        }
        const auto index = m_slides.indexOf(qobject_cast<QWidget *>(watched));
        if (m_type == "card" && index >= 0 && index != m_index)
            setCurrentIndex(index);
    }
    return EContainer::eventFilter(watched, event);
}
void ECarousel::keyPressEvent(QKeyEvent *event)
{
    if (m_interactive && (event->key() == Qt::Key_Left || event->key() == Qt::Key_Up))
        previous();
    else if (m_interactive && (event->key() == Qt::Key_Right || event->key() == Qt::Key_Down))
        next();
    else
        EContainer::keyPressEvent(event);
}
}
