#include <cmath>
#include <QEvent>
#include <QtMath>
#include <QPainter>
#include <algorithm>
#include <QPainterPath>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
QSize progressTextSize(QWidget *widget)
{
    const auto hint = widget->sizeHint();
    return hint.isValid() ? hint.expandedTo(widget->minimumSize()) : widget->size();
}
EStyle progressStyle(EStyle style, const QString &status)
{
    return status == "success"     ? EStyle::Success
           : status == "warning"   ? EStyle::Warning
           : status == "exception" ? EStyle::Danger
                                   : style;
}
void layoutProgressText(QWidget *widget, const QSize &size, bool inside, bool showText, const QString &label)
{
    if (!widget)
        return;
    auto font = EControlStyle::font(1);
    font.setPixelSize(13);
    const auto hint = progressTextSize(widget);
    const qreal track =
        qMax(qreal(0), size.width() - (inside || !showText ? 0 : EControlStyle::textSizeF(label, font).width() + 12));
    widget->setGeometry(inside ? 0 : qRound(track) + 12,
                        qRound(size.height() / 2.) - qRound(hint.height() / 2.),
                        hint.width(),
                        hint.height());
}
QColor progressColor(const QColor &color,
                     const QVariantList &stops,
                     const std::function<QColor(qreal)> &function,
                     qreal percent)
{
    if (function)
        try
        {
            return function(percent);
        }
        catch (...)
        {
            return {};
        }
    if (stops.isEmpty())
        return color;
    auto sorted = stops;
    for (int index = sorted.size() - 1; index >= 0; --index)
    {
        bool valid            = false;
        const qreal threshold = sorted[index].toMap().value("percentage").toDouble(&valid);
        if (!valid || !std::isfinite(threshold))
            sorted.removeAt(index);
    }
    if (sorted.isEmpty())
        return {};
    std::stable_sort(sorted.begin(),
                     sorted.end(),
                     [](const QVariant &a, const QVariant &b)
                     { return a.toMap().value("percentage").toDouble() < b.toMap().value("percentage").toDouble(); });
    auto selected = sorted.last().toMap();
    for (const auto &raw : sorted)
        if (percent <= raw.toMap().value("percentage").toDouble())
        {
            selected = raw.toMap();
            break;
        }
    return QColor(selected.value("color").toString());
}
}
EProgress::EProgress(QWidget *parent) : QProgressBar(parent)
{
    setRange(0, 100);
    QProgressBar::setValue(0);
    setTextVisible(false);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_timer.setInterval(16);
    m_animation.setDuration(200);
    m_animation.setEasingCurve(QEasingCurve::OutQuad);
    connect(this,
            &QProgressBar::valueChanged,
            this,
            [this]
            {
                if (m_settingReal)
                    return;
                m_realMode = false;
                valueUpdated();
            });
    connect(&m_animation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_visualValue = value.toReal();
                update();
            });
    connect(&m_timer,
            &QTimer::timeout,
            this,
            [this]
            {
                m_phase = std::fmod(m_phase + qreal(m_timer.interval()) / m_duration, 1.);
                update();
            });
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
}
qreal EProgress::progress() const
{
    return m_realMode ? m_number
           : maximum() == minimum()
               ? 0
               : qBound(qreal(0), (qreal(value()) - minimum()) / (qreal(maximum()) - minimum()), qreal(1));
}
qreal EProgress::percentage() const
{
    return progress() * 100;
}
bool EProgress::striped() const
{
    return m_striped;
}
bool EProgress::stripedFlow() const
{
    return m_flow;
}
bool EProgress::indeterminate() const
{
    return m_indeterminate;
}
QString EProgress::displayText() const
{
    if (m_format)
        try
        {
            return m_format(percentage());
        }
        catch (...)
        {
        }
    return m_realMode ? QString::number(qRound(percentage())) + "%" : text();
}
void EProgress::setValue(int value)
{
    if (value < minimum() || value > maximum())
        return;
    const qreal previous     = progress();
    const bool nativeChanged = value != QProgressBar::value();
    m_realMode               = false;
    QProgressBar::setValue(value);
    if (!nativeChanged && previous != progress())
        valueUpdated();
}
void EProgress::setProgress(qreal value)
{
    m_number      = std::isfinite(value) ? qBound(qreal(0), value, qreal(1)) : 0;
    m_realMode    = true;
    m_settingReal = true;
    QProgressBar::setValue(qRound(minimum() + (qreal(maximum()) - minimum()) * m_number));
    m_settingReal = false;
    valueUpdated();
}
void EProgress::setPercentage(qreal value)
{
    setProgress(value / 100);
}
void EProgress::setDuration(int duration)
{
    m_duration = qMax(100, duration);
}
void EProgress::valueUpdated()
{
    layoutProgressText(m_textWidget, size(), m_textInside, isTextVisible(), displayText());
    if (isVisible() && isEnabled() && !m_indeterminate)
    {
        m_animation.stop();
        m_animation.setStartValue(m_visualValue);
        m_animation.setEndValue(progress());
        m_animation.start();
    }
    else
    {
        m_animation.stop();
        m_visualValue = progress();
        update();
    }
    updateGeometry();
    emit progressChanged(progress());
}
void EProgress::setStrokeWidth(int width)
{
    m_strokeWidth = qMax(0, width);
    updateGeometry();
    update();
}
void EProgress::setTextInside(bool inside)
{
    m_textInside = inside;
    layoutProgressText(m_textWidget, size(), m_textInside, isTextVisible(), displayText());
    updateGeometry();
    update();
}
void EProgress::setColor(const QColor &color)
{
    m_color = color;
    m_colorStops.clear();
    m_colorFunction = {};
    update();
}
void EProgress::setColorStops(const QVariantList &stops)
{
    m_color         = QColor();
    m_colorStops    = stops;
    m_colorFunction = {};
    update();
}
void EProgress::setColorFunction(std::function<QColor(qreal)> color)
{
    m_color = QColor();
    m_colorStops.clear();
    m_colorFunction = std::move(color);
    update();
}
void EProgress::setStyleType(EStyle style)
{
    m_style = style;
    update();
}
void EProgress::setStatus(const QString &status)
{
    m_status = status;
    update();
}
void EProgress::setStriped(bool value)
{
    m_striped = value;
    refreshAnimation();
    update();
}
void EProgress::setStripedFlow(bool value)
{
    m_flow = value;
    refreshAnimation();
    update();
}
void EProgress::setIndeterminate(bool value)
{
    m_indeterminate = value;
    refreshAnimation();
    update();
}
void EProgress::setStrokeLinecap(const QString &cap)
{
    m_round = cap == "round";
    update();
}
void EProgress::setFormat(std::function<QString(qreal)> format)
{
    m_format = std::move(format);
    layoutProgressText(m_textWidget, size(), m_textInside, isTextVisible(), displayText());
    updateGeometry();
    update();
}
void EProgress::setTextWidget(QWidget *widget)
{
    if (m_textWidget == widget)
        return;
    delete m_textWidget;
    m_textWidget = widget;
    if (widget)
    {
        widget->setParent(this);
        widget->show();
    }
    layoutProgressText(m_textWidget, size(), m_textInside, isTextVisible(), displayText());
    updateGeometry();
    update();
}
QSize EProgress::sizeHint() const
{
    return QSize(240, m_textInside && isTextVisible() ? qMax(20, m_strokeWidth) : m_strokeWidth);
}
QSize EProgress::minimumSizeHint() const
{
    return QSize(0, sizeHint().height());
}
void EProgress::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (host == this || !isVisibleTo(host) || (!isTextVisible() && !m_textWidget))
        return;
    auto *child = static_cast<const QWidget *>(this);
    while (child->parentWidget() != host)
    {
        child = child->parentWidget();
        if (!qobject_cast<const EContainer *>(child) && !qobject_cast<const EDescriptions *>(child))
            return;
    }
    auto labelFont = EControlStyle::font(1);
    labelFont.setPixelSize(13);
    const auto label  = displayText();
    const auto size   = EControlStyle::textSizeF(label, labelFont);
    const qreal track = qMax(qreal(0), width() - (m_textInside || !isTextVisible() ? 0 : size.width() + 12));
    const auto origin = mapTo(host, QPoint());
    if (m_textWidget)
    {
        if (m_textWidget->isHidden())
            return;
        const auto hint = progressTextSize(m_textWidget);
        const QRect customRect(
            origin + QPoint(m_textInside ? 0 : qRound(track) + 12, qRound(height() / 2.) - qRound(hint.height() / 2.)),
            hint);
        painter.save();
        painter.setClipRegion(
            QRegion(customRect).subtracted(QRegion(QRect(child->mapTo(host, QPoint()), child->size()))),
            Qt::IntersectClip);
        QPixmap image(hint * m_textWidget->devicePixelRatioF());
        image.setDevicePixelRatio(m_textWidget->devicePixelRatioF());
        image.fill(Qt::transparent);
        m_textWidget->render(&image, QPoint(), QRegion(), QWidget::DrawChildren);
        painter.drawPixmap(customRect.topLeft(), image);
        painter.restore();
        return;
    }
    const QRectF labelRect(origin.x() + (m_textInside ? 0 : track + 12),
                           origin.y() + qRound(height() / 2.) - qRound(qMax(qreal(height()), size.height()) / 2.),
                           m_textInside ? track : size.width(),
                           qMax(qreal(height()), size.height()));
    painter.save();
    painter.setClipRegion(
        QRegion(labelRect.toAlignedRect()).subtracted(QRegion(QRect(child->mapTo(host, QPoint()), child->size()))),
        Qt::IntersectClip);
    painter.setFont(labelFont);
    painter.setPen(m_textInside ? EControlStyle::tokens().textPrimary : EControlStyle::tokens().textRegular);
    EControlStyle::drawText(
        painter, labelRect, Qt::AlignVCenter | (m_textInside ? Qt::AlignHCenter : Qt::AlignLeft), label);
    painter.restore();
}
void EProgress::refreshAnimation()
{
    if (isVisible() && isEnabled() && (m_indeterminate || m_striped && m_flow))
    {
        if (!m_timer.isActive())
            m_phase = 0;
        m_timer.start();
    }
    else
        m_timer.stop();
}
bool EProgress::event(QEvent *event)
{
    if (event->type() == QEvent::Show || event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest)
        layoutProgressText(m_textWidget, size(), m_textInside, isTextVisible(), displayText());
    const bool result = QProgressBar::event(event);
    if (event->type() == QEvent::Show || event->type() == QEvent::Hide || event->type() == QEvent::EnabledChange)
    {
        refreshAnimation();
        if (!isVisible() || !isEnabled())
        {
            m_animation.stop();
            m_visualValue = progress();
        }
    }
    return result;
}
void EProgress::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    QFont labelFont = EControlStyle::font(1);
    labelFont.setPixelSize(13);
    painter.setFont(labelFont);
    const auto tokens      = EControlStyle::tokens();
    const QString label    = displayText();
    const auto labelSize   = EControlStyle::textSizeF(label, labelFont);
    const qreal labelWidth = labelSize.width();
    const bool show        = isTextVisible();
    const qreal trackWidth = qMax(qreal(0), width() - (show && !m_textInside ? labelWidth + 12 : 0));
    const QColor inverse   = ETheme::instance()->dark() ? Qt::white : QColor("#141414");
    const QColor track     = EControlStyle::mix(inverse, ETheme::instance()->background(), .9);
    const qreal radius     = m_round ? height() / 2. : 0;
    const auto drawSurface = [&](const QRectF &box, const QColor &color)
    {
        if (!m_textWidget || m_textWidget->isHidden() || !isTextVisible() || m_textInside)
        {
            EControlStyle::drawSurface(painter, box, radius, color);
            return;
        }
        // Opaque custom children change QWidget's system clip, so keep the rounded layers independent.
        const qreal dpr   = devicePixelRatioF();
        const auto origin = painter.deviceTransform().map(box.topLeft());
        QPointF offset(origin.x() - qFloor(origin.x()), origin.y() - qFloor(origin.y()));
        QImage surface(
            QSize(qCeil(qCeil(box.width()) * dpr + offset.x()), qCeil(qCeil(box.height()) * dpr + offset.y())),
            QImage::Format_ARGB32_Premultiplied);
        surface.setDevicePixelRatio(dpr);
        surface.fill(Qt::transparent);
        offset /= dpr;
        QPainter isolated(&surface);
        isolated.translate(offset);
        EControlStyle::drawSurface(isolated, QRectF(QPointF(), box.size()), radius, color);
        isolated.end();
        painter.save();
        painter.setRenderHint(QPainter::Antialiasing, false);
        painter.drawImage(box.topLeft() - offset, surface);
        painter.restore();
    };
    painter.save();
    painter.setClipRect(QRect(0, 0, qRound(trackWidth), height()), Qt::IntersectClip);
    drawSurface(QRectF(0, 0, trackWidth, height()), track);
    const auto fill = EControlStyle::colors(int(progressStyle(m_style, m_status)),
                                            false,
                                            false,
                                            false,
                                            false,
                                            isEnabled(),
                                            progressColor(m_color, m_colorStops, m_colorFunction, percentage()))
                          .background;
    const qreal stripePhase = m_flow ? m_phase : 0;
    const QSizeF stripeSize(trackWidth * (m_indeterminate ? .25 : m_visualValue), height());
    const bool stripesDirty = m_stripeSize != stripeSize || m_stripePhase != stripePhase;
    for (int index = 0; index < (m_indeterminate ? 2 : 1); ++index)
    {
        const QRectF box(m_indeterminate ? (m_phase - index) * trackWidth : 0,
                         0,
                         trackWidth * (m_indeterminate ? .25 : m_visualValue),
                         height());
        painter.save();
        painter.setClipRect(QRect(qRound(box.x()), 0, qRound(box.width()), height()), Qt::IntersectClip);
        drawSurface(box, fill);
        if (m_striped && box.width() > 0 && height() > 0)
        {
            auto &stripes        = m_stripeCanvas[index];
            const auto imageSize = QSize(qRound(box.width()), height()) * devicePixelRatioF();
            const bool resized   = stripes.size() != imageSize || stripes.devicePixelRatioF() != devicePixelRatioF();
            if (resized)
            {
                stripes = QImage(imageSize, QImage::Format_ARGB32_Premultiplied);
                stripes.setDevicePixelRatio(devicePixelRatioF());
                stripes.fill(Qt::transparent);
            }
            if (stripesDirty || resized)
            {
                QPainter texture(&stripes);
                texture.setRenderHint(QPainter::Antialiasing);
                texture.setCompositionMode(QPainter::CompositionMode_Clear);
                // Context2D::reset() and the QML paint handler each clear the retained texture.
                texture.fillRect(QRectF(QPointF(), box.size()), Qt::white);
                texture.fillRect(QRectF(QPointF(), box.size()), Qt::white);
                texture.setCompositionMode(QPainter::CompositionMode_SourceOver);
                texture.setPen(Qt::NoPen);
                texture.setBrush(QColor(255, 255, 255, 51));
                const qreal spacing = qMax(12, height() * 2), offset = stripePhase * spacing;
                for (qreal x = -spacing + offset; x < box.width() + spacing; x += spacing)
                {
                    QPainterPath stripe;
                    stripe.moveTo(x, 0);
                    stripe.lineTo(x + spacing / 2, 0);
                    stripe.lineTo(x + spacing / 2 - height(), height());
                    stripe.lineTo(x - height(), height());
                    stripe.closeSubpath();
                    texture.drawPath(stripe);
                }
            }
            painter.save();
            painter.setRenderHint(QPainter::Antialiasing, false);
            painter.setRenderHint(QPainter::SmoothPixmapTransform);
            painter.drawPixmap(box, QPixmap::fromImage(stripes), QRectF(stripes.rect()));
            painter.restore();
        }
        painter.restore();
    }
    m_stripeSize  = stripeSize;
    m_stripePhase = stripePhase;
    painter.restore();
    if (isTextVisible() && !m_textWidget)
    {
        painter.setPen(m_textInside ? tokens.textPrimary : tokens.textRegular);
        EControlStyle::drawText(painter,
                                QRectF(m_textInside ? 0 : trackWidth + 12,
                                       qRound(height() / 2.) - qRound(qMax(qreal(height()), labelSize.height()) / 2.),
                                       m_textInside ? trackWidth : labelWidth,
                                       qMax(qreal(height()), labelSize.height())),
                                Qt::AlignVCenter | (m_textInside ? Qt::AlignHCenter : Qt::AlignLeft) | Qt::TextDontClip,
                                label);
    }
}
ECircleProgress::ECircleProgress(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_timer.setInterval(16);
    connect(&m_timer,
            &QTimer::timeout,
            this,
            [this]
            {
                if (isVisible() && isEnabled())
                {
                    m_phase = std::fmod(m_phase + qreal(m_timer.interval()) / m_duration, 1.);
                    requestCanvasPaint();
                }
            });
    connect(ETheme::instance(), &ETheme::changed, this, &ECircleProgress::requestCanvasPaint);
}
qreal ECircleProgress::value() const
{
    return m_value;
}
qreal ECircleProgress::percentage() const
{
    return m_value * 100;
}
QSize ECircleProgress::sizeHint() const
{
    return QSize(126, 126);
}
void ECircleProgress::setValue(qreal value)
{
    value = qIsFinite(value) ? qBound(qreal(0), value, qreal(1)) : 0;
    if (m_value == value)
        return;
    m_value = value;
    requestCanvasPaint();
    emit valueChanged(value);
}
void ECircleProgress::setPercentage(qreal percentage)
{
    setValue(percentage / 100);
}
void ECircleProgress::setDuration(int duration)
{
    m_duration = qMax(100, duration);
}
void ECircleProgress::setShowText(bool visible)
{
    m_showText = visible;
    update();
}
void ECircleProgress::setDashboard(bool dashboard)
{
    m_dashboard = dashboard;
    requestCanvasPaint();
}
void ECircleProgress::setClockwise(bool clockwise)
{
    m_clockwise = clockwise;
    requestCanvasPaint();
}
void ECircleProgress::setStartAngle(qreal degrees)
{
    if (qIsFinite(degrees))
    {
        m_startAngle = degrees;
        requestCanvasPaint();
    }
}
void ECircleProgress::setStrokeWidth(qreal width)
{
    if (qIsFinite(width))
    {
        m_strokeWidth = qMax(qreal(0), width);
        requestCanvasPaint();
    }
}
void ECircleProgress::setStyleType(EStyle style)
{
    m_style = style;
    requestCanvasPaint();
}
void ECircleProgress::setColor(const QColor &color)
{
    m_color = color;
    m_colorStops.clear();
    m_colorFunction = {};
    requestCanvasPaint();
}
void ECircleProgress::setShowBackground(bool visible)
{
    m_showBackground = visible;
    requestCanvasPaint();
}
void ECircleProgress::setIndeterminate(bool indeterminate)
{
    m_indeterminate = indeterminate;
    if (indeterminate && isVisible() && isEnabled())
    {
        if (!m_timer.isActive())
            m_phase = 0;
        m_timer.start();
    }
    else
        m_timer.stop();
    requestCanvasPaint();
}
void ECircleProgress::setStatus(const QString &status)
{
    m_status = status;
    requestCanvasPaint();
}

void ECircleProgress::setStrokeLinecap(const QString &cap)
{
    m_cap = cap == "butt" ? Qt::FlatCap : cap == "square" ? Qt::SquareCap : Qt::RoundCap;
    requestCanvasPaint();
}
void ECircleProgress::setFormat(std::function<QString(qreal)> format)
{
    m_format = std::move(format);
    update();
}
void ECircleProgress::paintEvent(QPaintEvent *)
{
    const qreal stroke = qBound(qreal(0), m_strokeWidth, qreal(qMin(width(), height())));
    const qreal radius = qMax(qreal(0), qMin(width(), height()) / 2. - stroke / 2.);
    const QRectF box(width() / 2. - radius, height() / 2. - radius, radius * 2, radius * 2);
    const qreal start     = m_dashboard ? (m_clockwise ? 135 : 45) : m_startAngle;
    const qreal total     = (m_dashboard ? 270 : 360) * (m_clockwise ? 1 : -1);
    const auto canvasSize = size() * devicePixelRatioF();
    if (m_canvas.size() != canvasSize || m_canvas.devicePixelRatioF() != devicePixelRatioF())
    {
        m_canvas = QImage(canvasSize, QImage::Format_ARGB32_Premultiplied);
        m_canvas.setDevicePixelRatio(devicePixelRatioF());
        m_canvas.fill(Qt::transparent);
        m_canvasDirty = true;
    }
    if (m_canvasDirty)
    {
        QPainter painter(&m_canvas);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setCompositionMode(QPainter::CompositionMode_Clear);
        // Context2D::reset() and the QML paint handler each clear the retained texture.
        painter.fillRect(QRectF(rect()), Qt::white);
        painter.fillRect(QRectF(rect()), Qt::white);
        painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
        const auto drawArc = [&](qreal angle, qreal sweep, const QColor &color)
        {
            // Canvas stores float degree endpoints and uses a positive span for full circles.
            const float first = -angle;
            const float last  = -angle - sweep;
            const qreal span  = qAbs(sweep) >= 360 ? 360 : qreal(last) - first;
            QPainterPath path;
            path.arcMoveTo(box, first);
            path.arcTo(box, first, span);
            // Canvas ignores a zero lineWidth and retains its default width of one.
            painter.setPen(QPen(color, stroke > 0 ? stroke : 1, Qt::SolidLine, m_cap));
            painter.drawPath(path);
        };
        if (radius > 0)
        {
            if (m_showBackground)
                drawArc(start,
                        total,
                        EControlStyle::mix(ETheme::instance()->dark() ? QColor("#ffffff") : QColor("#141414"),
                                           ETheme::instance()->background(),
                                           .9));
            const qreal amount = m_indeterminate ? .25 : m_value;
            if (amount > 0 && stroke > 0)
                drawArc(start + (m_indeterminate ? m_phase * 360 : 0),
                        total * amount,
                        EControlStyle::colors(int(progressStyle(m_style, m_status)),
                                              false,
                                              false,
                                              false,
                                              false,
                                              isEnabled(),
                                              progressColor(m_color, m_colorStops, m_colorFunction, percentage()))
                            .background);
        }
        m_canvasDirty = false;
    }
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawPixmap(QRectF(rect()), QPixmap::fromImage(m_canvas), QRectF(m_canvas.rect()));
    if (m_showText && !m_textWidget)
    {
        QFont textFont = EControlStyle::font(1);
        textFont.setPixelSize(18);
        painter.setFont(textFont);
        painter.setPen(EControlStyle::tokens().textPrimary);
        EControlStyle::drawCenteredText(painter, rect(), displayText());
    }
}
QString ECircleProgress::displayText() const
{
    if (m_format)
        try
        {
            return m_format(percentage());
        }
        catch (...)
        {
        }
    return QString::number(qRound(percentage())) + "%";
}
void ECircleProgress::setColorStops(const QVariantList &stops)
{
    m_color         = QColor();
    m_colorStops    = stops;
    m_colorFunction = {};
    requestCanvasPaint();
}
void ECircleProgress::setColorFunction(std::function<QColor(qreal)> color)
{
    m_color = QColor();
    m_colorStops.clear();
    m_colorFunction = std::move(color);
    requestCanvasPaint();
}
void ECircleProgress::setTextWidget(QWidget *widget)
{
    if (m_textWidget == widget)
        return;
    delete m_textWidget;
    m_textWidget = widget;
    if (widget)
    {
        widget->setParent(this);
        widget->show();
        const auto hint = progressTextSize(widget);
        widget->setGeometry((width() - hint.width()) / 2, (height() - hint.height()) / 2, hint.width(), hint.height());
    }
    update();
}
void ECircleProgress::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    requestCanvasPaint();
    if (m_textWidget)
    {
        const auto hint = progressTextSize(m_textWidget);
        m_textWidget->setGeometry(
            (width() - hint.width()) / 2, (height() - hint.height()) / 2, hint.width(), hint.height());
    }
}
bool ECircleProgress::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (event->type() == QEvent::Show || event->type() == QEvent::Hide || event->type() == QEvent::EnabledChange)
    {
        if (m_indeterminate && isVisible() && isEnabled())
        {
            if (!m_timer.isActive())
            {
                m_phase = 0;
                requestCanvasPaint();
            }
            m_timer.start();
        }
        else
            m_timer.stop();
        if (event->type() == QEvent::EnabledChange)
            requestCanvasPaint();
    }
    return result;
}
void ECircleProgress::requestCanvasPaint()
{
    m_canvasDirty = true;
    update();
}
}
