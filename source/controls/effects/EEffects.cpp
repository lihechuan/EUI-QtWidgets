#include <QEvent>
#include <QTimer>
#include <QtMath>
#include <QPainter>
#include <QPainterPath>
#include <QGraphicsEffect>
#include <QCoreApplication>
#include <QAccessibleWidget>
#include <QGraphicsDropShadowEffect>

#include "EEffects.h"
#include "../basic/EBasic.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class ClipEffect : public QGraphicsEffect
{
public:
    explicit ClipEffect(EClip *owner);

protected:
    void draw(QPainter *painter) override;

private:
    QPointer<EClip> m_owner;
};
ClipEffect::ClipEffect(EClip *owner) : QGraphicsEffect(owner), m_owner(owner)
{
}
void ClipEffect::draw(QPainter *painter)
{
    if (!m_owner || m_owner->size().isEmpty())
        return;
    const QSize size = m_owner->size();
    const QRect rect(QPoint(), size);
    const qreal scale = qMin(qreal(1), qreal(512) / qMax(size.width(), size.height()));
    const QSize captureSize(qMax(1, qRound(size.width() * scale)), qMax(1, qRound(size.height() * scale)));
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const qreal ratio = m_owner->devicePixelRatioF();
#else
    const qreal ratio = 1;
#endif
    QImage snapshot(captureSize * ratio, QImage::Format_ARGB32_Premultiplied);
    snapshot.setDevicePixelRatio(ratio);
    snapshot.fill(Qt::transparent);
    QPainter capture(&snapshot);
    // Qt Quick's software projection truncates physical dimensions; keep the same capture mapping.
    capture.scale(qreal(snapshot.width()) / qMax(1, int(size.width() * ratio)),
                  qreal(snapshot.height()) / qMax(1, int(size.height() * ratio)));
    drawSource(&capture);
    capture.end();
    QImage image(captureSize, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter sampling(&image);
    sampling.drawImage(image.rect(), snapshot);
    sampling.end();
    QPixmap texture(size * m_owner->devicePixelRatioF());
    texture.fill(Qt::transparent);
    QPainter contents(&texture);
    contents.scale(qreal(texture.width()) / size.width(), qreal(texture.height()) / size.height());
    contents.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    QPainterPath path;
    path.addRoundedRect(rect, m_owner->radius(), m_owner->radius());
    contents.setClipPath(path);
    contents.drawImage(rect, image);
    contents.end();
    EControlStyle::drawPaintedTexture(*painter, rect, texture);
}
class DividerContentOffset : public QGraphicsEffect
{
public:
    explicit DividerContentOffset(QObject *parent) : QGraphicsEffect(parent) {}
    void setOffset(const QPointF &offset)
    {
        if (m_offset == offset)
            return;
        m_offset = offset;
        updateBoundingRect();
        update();
    }

protected:
    void draw(QPainter *painter) override
    {
        QPoint offset;
        const auto source = sourcePixmap(Qt::LogicalCoordinates, &offset, NoPad);
        painter->drawPixmap(sourceBoundingRect(Qt::LogicalCoordinates).translated(m_offset), source, source.rect());
    }
    QRectF boundingRectFor(const QRectF &rect) const override { return rect.translated(m_offset); }

private:
    QPointF m_offset;
};
}
void EShadow::apply(QWidget *target, int radius, const QColor &color)
{
    if (!target)
        return;
    auto *effect = new QGraphicsDropShadowEffect(target);
    effect->setBlurRadius(qBound(0, radius, 128));
    effect->setColor(color);
    effect->setOffset(0, 4);
    target->setGraphicsEffect(effect);
}
EClip::EClip(QWidget *parent) : EContainer(parent)
{
    setAttribute(Qt::WA_NoSystemBackground);
    refreshClip();
}
qreal EClip::radius() const
{
    return m_radius;
}
QSize EClip::sizeHint() const
{
    return QSize(0, 0);
}
void EClip::setRadius(qreal radius)
{
    m_radius = qIsFinite(radius) ? qMax(qreal(0), radius) : 0;
    refreshClip();
}
void EClip::refreshClip()
{
    if (graphicsEffect() && graphicsEffect() == m_clipEffect)
    {
        clearMask();
        m_clipEffect->update();
        return;
    }
    if (!graphicsEffect())
    {
        auto *effect = new ClipEffect(this);
        m_clipEffect = effect;
        connect(effect, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &EClip::refreshClip); });
        clearMask();
        setGraphicsEffect(effect);
        return;
    }
    if (m_radius <= 0)
    {
        clearMask();
        return;
    }
    QPainterPath path;
    path.addRoundedRect(rect(), m_radius, m_radius);
    setMask(QRegion(path.toFillPolygon().toPolygon()));
}
void EClip::resizeEvent(QResizeEvent *event)
{
    const QPointer<EClip> guard(this);
    EContainer::resizeEvent(event);
    if (guard)
        refreshClip();
}
EDivider::EDivider(QWidget *parent) : QFrame(parent), m_label(new EText(this)), m_lines(new QWidget(this))
{
    QAccessible::registerAccessibleInterface(new QAccessibleWidget(this, QAccessible::Separator));
    m_lines->setObjectName(QStringLiteral("dividerLines"));
    m_lines->setAttribute(Qt::WA_NoSystemBackground);
    m_lines->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_lines->installEventFilter(this);
    setFont(EControlStyle::font(1));
    m_label->setObjectName(QStringLiteral("dividerLabel"));
    m_label->setLineClamp(1);
    m_label->setWordWrap(false);
    m_label->setTruncated(true);
    m_label->setAttribute(Qt::WA_TransparentForMouseEvents);
    setVertical(false);
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this]
            {
                if (refreshContent())
                    update();
            });
}
void EDivider::setVertical(bool vertical)
{
    m_vertical = vertical;
    if (!refreshContent())
        return;
    setSizePolicy(vertical ? QSizePolicy::Fixed : QSizePolicy::Expanding, QSizePolicy::Fixed);
    updateGeometry();
    update();
}
void EDivider::setText(const QString &text)
{
    m_text = text;
    setAccessibleName(text);
    m_label->setText(!Qt::mightBeRichText(text) && text.contains('\n') ? text.section('\n', 0, 0) + QChar(0x2026)
                                                                       : text);
    if (!refreshContent())
        return;
    updateGeometry();
    update();
}
void EDivider::setLineWidth(qreal width)
{
    if (qIsFinite(width))
    {
        m_lineWidth = qMax(qreal(0), width);
        updateGeometry();
        update();
    }
}
void EDivider::setVerticalHeight(int height)
{
    m_verticalHeight = qMax(0, height);
    updateGeometry();
    update();
}
void EDivider::setContentSpacing(int spacing)
{
    m_contentSpacing = qMax(0, spacing);
    if (!refreshContent())
        return;
    updateGeometry();
    update();
}
void EDivider::setContentPosition(Qt::Alignment position)
{
    m_position = position;
    if (!refreshContent())
        return;
    update();
}
void EDivider::setColor(const QColor &color)
{
    m_color = color;
    update();
}
void EDivider::setTextColor(const QColor &color)
{
    m_textColor = color;
    if (!refreshContent())
        return;
    update();
}
void EDivider::setBorderStyle(const QString &style)
{
    m_borderStyle = style;
    if (!refreshContent())
        return;
    update();
}
QWidget *EDivider::contentWidget() const
{
    return m_content;
}
void EDivider::setContentWidget(QWidget *widget)
{
    if (widget == this || widget == m_label || widget == m_lines || widget == m_contentLayer ||
        widget && widget->isAncestorOf(this) || widget == m_content)
        return;
    const QPointer<EDivider> guard(this);
    const QPointer<QWidget> previous(m_content);
    const QPointer<QWidget> replacement(widget);
    m_content = widget;
    if (widget)
    {
        if (!m_contentLayer)
        {
            m_contentLayer = new QWidget(this);
            m_contentLayer->setObjectName(QStringLiteral("dividerContent"));
            m_contentLayer->installEventFilter(this);
            m_contentLayer->setGraphicsEffect(new DividerContentOffset(m_contentLayer));
        }
        connect(widget,
                &QObject::destroyed,
                this,
                [this]
                {
                    QTimer::singleShot(0,
                                       this,
                                       [this]
                                       {
                                           if (!refreshContent())
                                               return;
                                           updateGeometry();
                                           update();
                                       });
                });
        widget->setParent(m_contentLayer);
    }
    if (previous)
        previous->setParent(nullptr);
    if (!guard)
        return;
    if (previous)
        previous->deleteLater();
    if (!refreshContent())
        return;
    if (!guard || m_content != replacement)
        return;
    updateGeometry();
    update();
}
bool EDivider::refreshContent()
{
    const QPointer<EDivider> guard(this);
    const QPointer<QWidget> content(m_content);
    m_label->setFont(font());
    m_label->setColor(m_textColor.isValid() ? m_textColor : QColor(ETheme::instance()->dark() ? "#ffffff" : "#141414"));
    EText measure(m_text);
    measure.setFont(font());
    const auto natural = QSize(measure.sizeHint().width(), m_label->minimumSizeHint().height());
    auto custom        = content ? content->sizeHint() : QSize(0, 0);
    if (!guard)
        return false;
    if (content != m_content)
        return true;
    if (content)
        custom = custom.expandedTo(content->minimumSize()).expandedTo(QSize(0, 0));
    const int available  = qMax(0, width() - 2 * m_contentSpacing);
    const int labelWidth = qMin(qMax(natural.width(), custom.width()), available);
    const qreal left     = m_position & Qt::AlignLeft    ? 0
                           : m_position & Qt::AlignRight ? qMax(0, width() - labelWidth)
                                                         : qMax(qreal(0), (width() - labelWidth) / 2.);
    m_label->setGeometry(
        qRound(left), qRound(height() / 2.) - qRound(natural.height() / 2.), labelWidth, natural.height());
    if (!guard)
        return false;
    m_label->setProperty("euiTextOffsetX", left - qRound(left));
    m_label->setVisible(!m_vertical && !m_content && !m_text.isEmpty());
    if (!guard)
        return false;
    if (m_contentLayer)
        m_contentLayer->setVisible(m_content && !m_vertical);
    if (!guard)
        return false;
    if (content && content == m_content)
    {
        content->setVisible(!m_vertical);
        if (!guard || !content || content != m_content)
            return !guard.isNull();
        const QSize extent(m_vertical ? 0 : qMin(custom.width(), available), custom.height());
        m_contentLayer->setGeometry(
            qRound(left), qRound(height() / 2.) - qRound(custom.height() / 2.), extent.width(), extent.height());
        if (!guard || !content || content != m_content)
            return !guard.isNull();
        static_cast<DividerContentOffset *>(m_contentLayer->graphicsEffect())
            ->setOffset(QPointF(left - qRound(left), 0));
        content->setGeometry(QRect(QPoint(), extent));
    }
    if (!guard)
        return false;
    if (m_contentLayer)
        m_contentLayer->lower();
    m_lines->setGeometry(rect());
    if (m_borderStyle == "solid")
        m_lines->raise();
    else
        m_lines->stackUnder(m_label);
    m_lines->update();
    return !guard.isNull();
}
bool EDivider::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_lines && event->type() == QEvent::Paint)
    {
        QPainter painter(m_lines);
        paintDivider(painter);
        return true;
    }
    if (watched == m_contentLayer && event->type() == QEvent::LayoutRequest)
        QCoreApplication::postEvent(this, new QEvent(QEvent::LayoutRequest));
    return QFrame::eventFilter(watched, event);
}
bool EDivider::event(QEvent *event)
{
    const QPointer<EDivider> guard(this);
    const bool result = QFrame::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::LayoutRequest)
    {
        if (!refreshContent())
            return result;
        updateGeometry();
        update();
    }
    return result;
}
void EDivider::changeEvent(QEvent *event)
{
    const QPointer<EDivider> guard(this);
    QFrame::changeEvent(event);
    if (!guard)
        return;
    if (event->type() == QEvent::FontChange)
    {
        if (!refreshContent())
            return;
        updateGeometry();
    }
}
void EDivider::resizeEvent(QResizeEvent *event)
{
    const QPointer<EDivider> guard(this);
    QFrame::resizeEvent(event);
    if (guard)
        refreshContent();
}
QSize EDivider::sizeHint() const
{
    EText measure(m_text);
    measure.setFont(font());
    auto label = measure.sizeHint();
    label.setHeight(m_label->minimumSizeHint().height());
    const auto metrics = label.expandedTo(
        m_content ? m_content->sizeHint().expandedTo(m_content->minimumSize()).expandedTo(QSize(0, 0)) : QSize(0, 0));
    const bool content = !m_vertical && (m_content || !m_text.isEmpty());
    return m_vertical ? QSize(qCeil(m_lineWidth), m_verticalHeight)
                      : QSize(qMax(100, content ? metrics.width() + 2 * m_contentSpacing : 0),
                              qMax(qCeil(m_lineWidth), content ? metrics.height() : 0));
}
void EDivider::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    for (auto *text : findChildren<EText *>())
        EControlStyle::drawTextOverflow(painter, text, this);
}
void EDivider::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (!isVisibleTo(host))
        return;
    auto *child = static_cast<const QWidget *>(this);
    while (child->parentWidget() != host)
    {
        child = child->parentWidget();
        if (!qobject_cast<const EContainer *>(child))
            return;
    }
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    painter.translate(mapTo(host, QPoint()));
    paintDivider(painter);
    painter.restore();
}
void EDivider::paintDivider(QPainter &painter) const
{
    const QColor color  = m_color.isValid() ? m_color : EControlStyle::tokens().border;
    const bool content  = !m_vertical && (m_content || !m_text.isEmpty());
    const int textWidth = m_label->width();
    const qreal left    = m_position & Qt::AlignLeft    ? 0
                          : m_position & Qt::AlignRight ? qMax(0, width() - textWidth)
                                                        : qMax(qreal(0), (width() - textWidth) / 2.);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    const qreal half = (m_lineWidth + int(m_lineWidth) % 2) / 2;
#else
    const qreal half = qRound(m_lineWidth / 2.);
#endif
    if (m_borderStyle == "solid")
    {
        if (m_vertical)
            EControlStyle::drawSurface(
                painter, QRectF(qRound(width() / 2.) - half, 0, m_lineWidth, height()), 0, color);
        else if (!content)
            EControlStyle::drawSurface(
                painter, QRectF(0, qRound(height() / 2.) - half, width(), m_lineWidth), 0, color);
        else
        {
            EControlStyle::drawSurface(
                painter,
                QRectF(0, qRound(height() / 2.) - half, qMax(qreal(0), left - m_contentSpacing), m_lineWidth),
                0,
                color);
            const qreal right = qMin(qreal(width()), left + textWidth + m_contentSpacing);
            EControlStyle::drawSurface(
                painter, QRectF(right, qRound(height() / 2.) - half, width() - right, m_lineWidth), 0, color);
        }
    }
    else if (m_borderStyle != "none" && m_borderStyle != "hidden" && m_lineWidth > 0)
    {
        QImage canvas(size() * devicePixelRatioF(), QImage::Format_ARGB32_Premultiplied);
        canvas.setDevicePixelRatio(devicePixelRatioF());
        canvas.fill(Qt::transparent);
        QPainter lines(&canvas);
        lines.setRenderHint(QPainter::Antialiasing);
        const bool shaded      = QStringList{"groove", "ridge", "inset", "outset"}.contains(m_borderStyle);
        const qreal stroke     = m_borderStyle == "double" ? m_lineWidth / 3 : shaded ? m_lineWidth / 2 : m_lineWidth;
        QVector<qreal> offsets = m_borderStyle == "double" ? QVector<qreal>{-m_lineWidth / 3, m_lineWidth / 3}
                                 : shaded                  ? QVector<qreal>{-m_lineWidth / 4, m_lineWidth / 4}
                                                           : QVector<qreal>{0};
        for (int index = 0; index < offsets.size(); ++index)
        {
            const bool sunken = m_borderStyle == "inset" || m_borderStyle == "groove" && index == 0 ||
                                m_borderStyle == "ridge" && index == 1;
            QPen pen(shaded ? sunken ? color.darker(150) : color.lighter(150) : color, stroke);
            pen.setCapStyle(Qt::FlatCap);
            if (m_borderStyle == "dashed")
                pen.setDashPattern({m_lineWidth * 5, m_lineWidth * 3});
            if (m_borderStyle == "dotted")
                pen.setDashPattern({m_lineWidth, m_lineWidth * 2});
            lines.setPen(pen);
            const qreal offset = offsets[index];
            QPainterPath path;
            if (m_vertical)
            {
                path.moveTo(width() / 2. + offset, 0);
                path.lineTo(width() / 2. + offset, height());
            }
            else
            {
                path.moveTo(0, height() / 2. + offset);
                path.lineTo(content ? qMax(qreal(0), left - m_contentSpacing) : width(), height() / 2. + offset);
                if (content)
                {
                    path.moveTo(left + textWidth + m_contentSpacing, height() / 2. + offset);
                    path.lineTo(width(), height() / 2. + offset);
                }
            }
            lines.drawPath(path);
        }
        lines.end();
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        painter.drawPixmap(rect(), QPixmap::fromImage(canvas));
    }
}
}
