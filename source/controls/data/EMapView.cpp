#include <cmath>
#include <QtMath>
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QPainterPath>

#include "EVisualPlanning.h"
#include "../../style/ETheme.h"

namespace EUI
{
namespace
{
constexpr qreal LatitudeLimit = 85.05112878;

qreal world(qreal zoom)
{
    return 256 * std::pow(2., zoom);
}
bool coordinate(const QVariant &value, qreal &out)
{
    bool ok = false;
    out     = value.toDouble(&ok);
    return ok && value.userType() != QMetaType::Bool && value.userType() != QMetaType::QString && qIsFinite(out);
}

template <typename Visitor>
void visitGeometry(const QVariantMap &data, const Visitor &visit, const QVariantMap &properties = {}, int depth = 0)
{
    if (depth > 32 || data.isEmpty())
        return;
    if (data.value("features").userType() == QMetaType::QVariantList)
    {
        const auto features = data.value("features").toList();
        for (const auto &feature : features)
            visitGeometry(feature.toMap(), visit, {}, depth + 1);
    }
    else if (data.contains("geometry"))
        visitGeometry(data.value("geometry").toMap(), visit, data.value("properties").toMap(), depth + 1);
    else if (data.value("type") == "GeometryCollection")
    {
        const auto geometries = data.value("geometries").toList();
        for (const auto &geometry : geometries)
            visitGeometry(geometry.toMap(), visit, properties, depth + 1);
    }
    else if (data.value("coordinates").userType() == QMetaType::QVariantList)
        visit(data, properties);
}
}
EMapView::EMapView(QWidget *parent) : QWidget(parent)
{
    setCursor(Qt::OpenHandCursor);
    connect(ETheme::instance(), &ETheme::changed, this, qOverload<>(&QWidget::update));
}
QSize EMapView::sizeHint() const
{
    return QSize(560, 300);
}
qreal EMapView::latitude() const
{
    return m_latitude;
}
qreal EMapView::longitude() const
{
    return m_longitude;
}
qreal EMapView::zoom() const
{
    return m_zoom;
}
QVariantList EMapView::layers() const
{
    return m_layers;
}
QVariantList EMapView::markers() const
{
    return m_markers;
}
QVariantList EMapView::hiddenLayers() const
{
    return m_hidden;
}
void EMapView::setMarkers(const QVariantList &markers)
{
    m_markers = markers;
    update();
}
void EMapView::setLayers(const QVariantList &layers)
{
    m_layers = layers;
    m_hidden.clear();
    update();
}
bool EMapView::layerVisible(const QVariant &id) const
{
    if (!id.isValid())
        return true;
    if (m_hidden.contains(id))
        return false;
    for (const auto &entry : m_layers)
    {
        const auto layer = entry.toMap();
        if (layer.value("id") == id)
            return layer.value("visible", true).toBool();
    }
    return true;
}
QVariantList EMapView::visibleLayers() const
{
    QVariantList result;
    for (const auto &entry : m_layers)
    {
        const auto layer = entry.toMap();
        if (!layer.isEmpty() && layer.value("visible", true).toBool() && !m_hidden.contains(layer.value("id")))
            result.append(entry);
    }
    return result;
}
QVariantList EMapView::visibleMarkers() const
{
    QVariantList result;
    const auto layers = visibleLayers();
    for (const auto &value : layers)
    {
        const auto layer = value.toMap();
        visitGeometry(layer.value("data", layer).toMap(),
                      [&](const QVariantMap &shape, const QVariantMap &props)
                      {
                          const auto type = shape.value("type").toString();
                          if (type != "Point" && type != "MultiPoint")
                              return;
                          const auto coordinates = shape.value("coordinates");
                          const auto points      = type == "Point" ? QVariantList{coordinates} : coordinates.toList();
                          for (const auto &point : points)
                          {
                              const auto pair = point.toList();
                              qreal lon = 0, lat = 0;
                              if (!coordinate(pair.value(0), lon) || !coordinate(pair.value(1), lat) ||
                                  !validCoordinate(lon, lat))
                                  continue;
                              QVariantMap marker{{"longitude", lon},
                                                 {"latitude", lat},
                                                 {"layer", layer.value("id")},
                                                 {"properties", props},
                                                 {"label", props.value("label", props.value("name"))}};
                              const auto color = props.value("color", layer.value("color", layer.value("stroke")));
                              if (color.isValid())
                                  marker.insert("color", color);
                              result.append(marker);
                          }
                      });
    }
    for (const auto &entry : m_markers)
    {
        const auto marker = entry.toMap();
        qreal lon = 0, lat = 0;
        if (coordinate(marker.value("longitude"), lon) && coordinate(marker.value("latitude"), lat) &&
            validCoordinate(lon, lat) && layerVisible(marker.value("layer")))
            result.append(entry);
    }
    return result;
}
bool EMapView::validCoordinate(qreal lon, qreal lat) const
{
    return qIsFinite(lon) && qIsFinite(lat) && qAbs(lon) <= 180 && qAbs(lat) <= 90;
}
QPointF EMapView::project(qreal lon, qreal lat) const
{
    const auto rad  = qDegreesToRadians(qBound(-LatitudeLimit, lat, LatitudeLimit));
    const auto size = world(m_zoom);
    return QPointF((lon + 180) / 360 * size, (1 - std::asinh(std::tan(rad)) / M_PI) * size / 2);
}
QPointF EMapView::toScreen(qreal lon, qreal lat) const
{
    const auto delta = project(lon, lat) - project(m_longitude, m_latitude);
    const auto size  = world(m_zoom);
    return QPointF(width() / 2. + delta.x() - std::round(delta.x() / size) * size, height() / 2. + delta.y());
}
QPointF EMapView::fromScreen(qreal x, qreal y) const
{
    const auto center = project(m_longitude, m_latitude);
    const auto size   = world(m_zoom);
    const qreal u     = (center.x() + x - width() / 2.) / size;
    const qreal v     = qBound(0., (center.y() + y - height() / 2.) / size, 1.);
    return QPointF((u - std::floor(u)) * 360 - 180, qRadiansToDegrees(std::atan(std::sinh(M_PI * (1 - 2 * v)))));
}
bool EMapView::setView(qreal lon, qreal lat, qreal zoom)
{
    if (!isEnabled() || !validCoordinate(lon, lat) || !qIsFinite(zoom) || zoom < 0 || zoom > 22)
        return false;
    m_longitude = lon;
    m_latitude  = qBound(-LatitudeLimit, lat, LatitudeLimit);
    m_zoom      = zoom;
    update();
    emit viewChanged(lon, m_latitude, zoom);
    return true;
}
bool EMapView::setLayerVisible(const QVariant &id, bool visible)
{
    for (int i = 0; i < m_layers.size(); ++i)
    {
        auto layer = m_layers.at(i).toMap();
        if (!id.isValid() || layer.value("id") != id)
            continue;
        m_hidden.removeAll(id);
        if (!visible)
            m_hidden.append(id);
        if (visible && !layer.value("visible", true).toBool())
        {
            layer["visible"] = true;
            m_layers[i]      = layer;
        }
        update();
        return true;
    }
    return false;
}
void EMapView::paintEvent(QPaintEvent *)
{
    const auto *theme = ETheme::instance();
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(theme->dark() ? "#182735" : "#e4f1fa"));
    const auto layers = visibleLayers();
    for (const auto &value : layers)
    {
        const auto layer  = value.toMap();
        const auto stroke = layer.value("stroke", layer.value("color", theme->primary())).value<QColor>();
        QColor fill       = layer.value("fill").value<QColor>();
        if (!fill.isValid())
        {
            fill = stroke;
            fill.setAlpha(55);
        }
        painter.setPen(QPen(stroke, qBound(1., layer.value("width", 2).toDouble(), 30.)));
        visitGeometry(layer.value("data", layer).toMap(),
                      [&](const QVariantMap &shape, const QVariantMap &)
                      {
                          const auto type = shape.value("type").toString();
                          if (type == "Point" || type == "MultiPoint")
                              return;
                          const auto coords = shape.value("coordinates").toList();
                          QPainterPath path;
                          const auto trace = [&](const QVariantList &points, bool close)
                          {
                              bool start = true;
                              QPointF before;
                              for (const auto &entry : points)
                              {
                                  const auto pair = entry.toList();
                                  qreal lon = 0, lat = 0;
                                  if (!coordinate(pair.value(0), lon) || !coordinate(pair.value(1), lat) ||
                                      !validCoordinate(lon, lat))
                                      continue;
                                  auto point = toScreen(lon, lat);
                                  if (start)
                                      path.moveTo(point);
                                  else
                                  {
                                      const qreal size = world(m_zoom);
                                      point.rx() -= std::round((point.x() - before.x()) / size) * size;
                                      path.lineTo(point);
                                  }
                                  start  = false;
                                  before = point;
                              }
                              if (close && !start)
                                  path.closeSubpath();
                          };
                          if (type == "LineString")
                              trace(coords, false);
                          else if (type == "Polygon" || type == "MultiLineString")
                          {
                              for (const auto &part : coords)
                                  trace(part.toList(), type == "Polygon");
                          }
                          else if (type == "MultiPolygon")
                          {
                              for (const auto &poly : coords)
                                  for (const auto &ring : poly.toList())
                                      trace(ring.toList(), true);
                          }
                          painter.setBrush(type.endsWith("LineString") ? QBrush(Qt::NoBrush) : QBrush(fill));
                          painter.drawPath(path);
                      });
    }
    const auto markers = visibleMarkers();
    for (const auto &value : markers)
    {
        const auto marker   = value.toMap();
        const auto position = toScreen(marker.value("longitude").toDouble(), marker.value("latitude").toDouble());
        painter.setBrush(marker.value("color", theme->primary()).value<QColor>());
        painter.setPen(QPen(Qt::white, 2));
        painter.drawEllipse(position, 6, 6);
        painter.setPen(theme->text());
        painter.drawText(position + QPointF(10, 4), marker.value("label").toString());
    }
}
void EMapView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;
    m_dragOrigin    = event->pos();
    const auto list = visibleMarkers();
    for (int i = list.size() - 1; i >= 0; --i)
    {
        const auto marker = list.at(i).toMap();
        const auto pos    = toScreen(marker.value("longitude").toDouble(), marker.value("latitude").toDouble());
        if (QLineF(pos, m_dragOrigin).length() <= 9)
        {
            emit markerClicked(marker);
            return;
        }
    }
    m_dragging = true;
    setCursor(Qt::ClosedHandCursor);
}
void EMapView::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_dragging)
        return;
    const auto delta  = QPointF(event->pos()) - m_dragOrigin;
    m_dragOrigin      = event->pos();
    const auto center = fromScreen(width() / 2. - delta.x(), height() / 2. - delta.y());
    setView(center.x(), center.y(), m_zoom);
}
void EMapView::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;
    if (m_dragging && m_dragOrigin != event->pos())
        mouseMoveEvent(event);
    m_dragging = false;
    setCursor(Qt::OpenHandCursor);
}
void EMapView::wheelEvent(QWheelEvent *event)
{
    const auto pos   = event->position();
    const auto next  = qBound(0., m_zoom + event->angleDelta().y() / 120., 22.);
    const auto ratio = std::pow(2., m_zoom - next);
    const auto center =
        fromScreen(pos.x() + (width() / 2. - pos.x()) * ratio, pos.y() + (height() / 2. - pos.y()) * ratio);
    setView(center.x(), center.y(), next);
}
}
