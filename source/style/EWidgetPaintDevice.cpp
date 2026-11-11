#include <QPainter>
#include <QPainterPath>

#include "EWidgetPaintDevice.h"

namespace EUI
{
EWidgetPaintDevice::EWidgetPaintDevice(QPainter &destination) : QPaintEngine(AllFeatures), m_destination(destination)
{
}
QPaintEngine *EWidgetPaintDevice::paintEngine() const
{
    return const_cast<EWidgetPaintDevice *>(this);
}
int EWidgetPaintDevice::metric(PaintDeviceMetric metric) const
{
    const auto *device = m_destination.device();
    switch (metric)
    {
    case PdmWidth:
        return device->width();
    case PdmHeight:
        return device->height();
    case PdmWidthMM:
        return device->widthMM();
    case PdmHeightMM:
        return device->heightMM();
    case PdmNumColors:
        return device->colorCount();
    case PdmDepth:
        return device->depth();
    case PdmDpiX:
        return device->logicalDpiX();
    case PdmDpiY:
        return device->logicalDpiY();
    case PdmPhysicalDpiX:
        return device->physicalDpiX();
    case PdmPhysicalDpiY:
        return device->physicalDpiY();
    case PdmDevicePixelRatio:
        return qRound(device->devicePixelRatioF());
    case PdmDevicePixelRatioScaled:
        return qRound(device->devicePixelRatioF() * devicePixelRatioFScale());
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    case PdmDevicePixelRatioF_EncodedA:
    case PdmDevicePixelRatioF_EncodedB:
        return encodeMetricF(metric, device->devicePixelRatioF());
#endif
    default:
        return QPaintDevice::metric(metric);
    }
}
bool EWidgetPaintDevice::begin(QPaintDevice *)
{
    m_destination.save();
    setActive(true);
    return true;
}
bool EWidgetPaintDevice::end()
{
    m_destination.restore();
    setActive(false);
    return true;
}
QPaintEngine::Type EWidgetPaintDevice::type() const
{
    return User;
}
QPaintEngine *EWidgetPaintDevice::destinationEngine()
{
    auto *engine = m_destination.paintEngine();
    engine->syncState();
    return engine;
}
void EWidgetPaintDevice::updateState(const QPaintEngineState &paintState)
{
    m_destination.restore();
    m_destination.save();
    // The source engine transform includes DPR; the destination painter applies its device scale separately.
    const qreal dpr  = qMax(qreal(1), devicePixelRatioF());
    const auto local = paintState.transform() * QTransform::fromScale(1 / dpr, 1 / dpr);
    m_destination.setWorldTransform(local);
    m_destination.setPen(paintState.pen());
    m_destination.setBrush(paintState.brush());
    m_destination.setBrushOrigin(paintState.brushOrigin());
    m_destination.setFont(paintState.font());
    m_destination.setBackground(paintState.backgroundBrush());
    m_destination.setBackgroundMode(paintState.backgroundMode());
    m_destination.setCompositionMode(paintState.compositionMode());
    m_destination.setRenderHints(paintState.renderHints());
    m_destination.setOpacity(m_destination.opacity() * paintState.opacity());
    if (paintState.painter()->hasClipping())
        m_destination.setClipPath(paintState.painter()->clipPath(), Qt::IntersectClip);
}
void EWidgetPaintDevice::drawRects(const QRect *rects, int count)
{
    for (int i = 0; i < count; ++i)
        drawRectangle(QRectF(rects[i]));
}
void EWidgetPaintDevice::drawRects(const QRectF *rects, int count)
{
    for (int i = 0; i < count; ++i)
        drawRectangle(rects[i]);
}
void EWidgetPaintDevice::drawRectangle(const QRectF &rect)
{
    m_destination.save();
    if (m_destination.pen().style() == Qt::NoPen)
    {
        // Software scene graph nodes clip their aligned logical bounds before applying DPR.
        const auto transform = m_destination.worldTransform();
        const auto bounds    = transform.mapRect(rect).toAlignedRect();
        m_destination.resetTransform();
        m_destination.setClipRegion(QRegion(bounds), Qt::IntersectClip);
        m_destination.setWorldTransform(transform);
    }
    destinationEngine()->drawRects(&rect, 1);
    m_destination.restore();
}
void EWidgetPaintDevice::drawPath(const QPainterPath &path)
{
    destinationEngine()->drawPath(path);
}
void EWidgetPaintDevice::drawPixmap(const QRectF &rect, const QPixmap &pixmap, const QRectF &source)
{
    destinationEngine()->drawPixmap(rect, pixmap, source);
}
void EWidgetPaintDevice::drawEllipse(const QRect &rect)
{
    destinationEngine()->drawEllipse(QRectF(rect));
}
void EWidgetPaintDevice::drawEllipse(const QRectF &rect)
{
    destinationEngine()->drawEllipse(rect);
}
void EWidgetPaintDevice::drawLines(const QLine *lines, int count)
{
    destinationEngine()->drawLines(lines, count);
}
void EWidgetPaintDevice::drawLines(const QLineF *lines, int count)
{
    destinationEngine()->drawLines(lines, count);
}
void EWidgetPaintDevice::drawPoints(const QPoint *points, int count)
{
    destinationEngine()->drawPoints(points, count);
}
void EWidgetPaintDevice::drawPoints(const QPointF *points, int count)
{
    destinationEngine()->drawPoints(points, count);
}
void EWidgetPaintDevice::drawTextItem(const QPointF &point, const QTextItem &item)
{
    destinationEngine()->drawTextItem(point, item);
}
void EWidgetPaintDevice::drawPolygon(const QPoint *points, int count, PolygonDrawMode mode)
{
    destinationEngine()->drawPolygon(points, count, mode);
}
void EWidgetPaintDevice::drawPolygon(const QPointF *points, int count, PolygonDrawMode mode)
{
    destinationEngine()->drawPolygon(points, count, mode);
}
void EWidgetPaintDevice::drawTiledPixmap(const QRectF &rect, const QPixmap &pixmap, const QPointF &origin)
{
    destinationEngine()->drawTiledPixmap(rect, pixmap, origin);
}
void EWidgetPaintDevice::drawImage(const QRectF &rect,
                                   const QImage &image,
                                   const QRectF &source,
                                   Qt::ImageConversionFlags flags)
{
    destinationEngine()->drawImage(rect, image, source, flags);
}
}
