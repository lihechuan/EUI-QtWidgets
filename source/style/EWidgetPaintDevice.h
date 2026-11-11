#pragma once

#include <QPaintDevice>
#include <QPaintEngine>

namespace EUI
{
class EWidgetPaintDevice : public QPaintDevice, private QPaintEngine
{
public:
    explicit EWidgetPaintDevice(QPainter &destination);

    QPaintEngine *paintEngine() const override;

protected:
    int metric(PaintDeviceMetric metric) const override;

private:
    bool end() override;
    Type type() const override;
    QPaintEngine *destinationEngine();
    void drawRectangle(const QRectF &rect);
    bool begin(QPaintDevice *device) override;
    void drawEllipse(const QRect &rect) override;
    void drawEllipse(const QRectF &rect) override;
    void drawPath(const QPainterPath &path) override;
    void drawLines(const QLine *lines, int count) override;
    void drawRects(const QRect *rects, int count) override;
    void drawLines(const QLineF *lines, int count) override;
    void drawRects(const QRectF *rects, int count) override;
    void drawPoints(const QPoint *points, int count) override;
    void drawPoints(const QPointF *points, int count) override;
    void updateState(const QPaintEngineState &paintState) override;
    void drawTextItem(const QPointF &point, const QTextItem &item) override;
    void drawPolygon(const QPoint *points, int count, PolygonDrawMode mode) override;
    void drawPolygon(const QPointF *points, int count, PolygonDrawMode mode) override;
    void drawPixmap(const QRectF &rect, const QPixmap &pixmap, const QRectF &source) override;
    void drawTiledPixmap(const QRectF &rect, const QPixmap &pixmap, const QPointF &origin) override;
    void
    drawImage(const QRectF &rect, const QImage &image, const QRectF &source, Qt::ImageConversionFlags flags) override;

    QPainter &m_destination;
};
}
