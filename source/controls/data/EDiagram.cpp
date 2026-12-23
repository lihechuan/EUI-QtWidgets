#include <cmath>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QPainterPath>
#include <QJsonDocument>

#include "EVisualPlanning.h"
#include "../../style/ETheme.h"

namespace EUI
{
namespace
{
constexpr int GridSize = 12;

int locate(const QVariantList &nodes, const QVariant &id)
{
    for (int i = 0; i < nodes.size(); ++i)
        if (QJsonValue::fromVariant(nodes.at(i).toMap().value("id")) == QJsonValue::fromVariant(id))
            return i;
    return -1;
}
bool validGraph(const QVariantList &nodes, const QVariantList &edges)
{
    QVariantList checked;
    for (const auto &entry : nodes)
    {
        const auto node = entry.toMap();
        const auto id   = node.value("id");
        if (id.isNull() || id.toString().isEmpty() || locate(checked, id) >= 0)
            return false;
        for (const auto *key : {"x", "y"})
        {
            bool ok      = false;
            const auto n = node.value(key).toDouble(&ok);
            if (!ok || !qIsFinite(n) || qAbs(n) > 1.e7)
                return false;
        }
        checked.append(entry);
    }
    QSet<QPair<int, int>> seen;
    for (const auto &entry : edges)
    {
        const auto edge = entry.toMap();
        const auto a    = locate(nodes, edge.value("from"));
        const auto b    = locate(nodes, edge.value("to"));
        const auto key  = qMakePair(a, b);
        if (a < 0 || b < 0 || a == b || seen.contains(key))
            return false;
        seen.insert(key);
    }
    return true;
}
QPointF snap(qreal x, qreal y)
{
    return QPointF(qRound(qMax(0., x) / GridSize) * GridSize, qRound(qMax(0., y) / GridSize) * GridSize);
}
void drawLink(QPainter &painter, const QPointF &from, const QPointF &to)
{
    const auto distance = qMax(24., qAbs(to.x() - from.x()) / 2);
    QPainterPath path(from);
    path.cubicTo(from + QPointF(distance, 0), to - QPointF(distance, 0), to);
    painter.drawPath(path);
    painter.drawLine(to - QPointF(7, 4), to);
    painter.drawLine(to - QPointF(7, -4), to);
}
}

EDiagram::EDiagram(QWidget *parent) : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    connect(ETheme::instance(), &ETheme::changed, this, qOverload<>(&QWidget::update));
}
QSize EDiagram::sizeHint() const
{
    return QSize(600, 300);
}
bool EDiagram::editable() const
{
    return m_editable;
}
QVariantList EDiagram::edges() const
{
    return m_edges;
}
QVariantList EDiagram::nodes() const
{
    return m_nodes;
}
QVariantList EDiagram::selection() const
{
    return m_selection;
}
qreal EDiagram::zoom() const
{
    return m_zoom;
}
void EDiagram::setZoom(qreal value)
{
    if (qIsFinite(value))
    {
        m_zoom = qBound(.2, value, 4.);
        update();
    }
}
void EDiagram::setEditable(bool value)
{
    m_editable = value;
    m_link.clear();
    m_dragId.clear();
    m_selecting = false;
    update();
}
void EDiagram::setNodes(const QVariantList &nodes)
{
    if (!validGraph(nodes, {}))
        return;
    QVariantList edges;
    for (const auto &entry : m_edges)
    {
        const auto edge = entry.toMap();
        if (locate(nodes, edge.value("from")) >= 0 && locate(nodes, edge.value("to")) >= 0)
            edges.append(entry);
    }
    m_nodes = nodes;
    m_edges = edges;
    m_history.clear();
    m_selection.clear();
    setEditable(m_editable);
}
void EDiagram::setEdges(const QVariantList &edges)
{
    if (!validGraph(m_nodes, edges))
        return;
    m_edges = edges;
    m_history.clear();
    update();
}
QByteArray EDiagram::save() const
{
    return QJsonDocument::fromVariant(QVariantMap{{"nodes", m_nodes}, {"edges", m_edges}})
        .toJson(QJsonDocument::Compact);
}
int EDiagram::indexOf(const QVariant &id) const
{
    return locate(m_nodes, id);
}
QVariantMap EDiagram::nodeFor(const QVariant &id) const
{
    return m_nodes.value(indexOf(id)).toMap();
}
bool EDiagram::commit(const QVariantList &nodes, const QVariantList &edges)
{
    if (!m_editable || !isEnabled() || !validGraph(nodes, edges))
        return false;
    if (m_history.size() >= 100)
        m_history.removeFirst();
    m_history.append(qMakePair(m_nodes, m_edges));
    m_nodes = nodes;
    m_edges = edges;
    m_selection.clear();
    update();
    emit edited(m_nodes, m_edges);
    return true;
}
bool EDiagram::undo()
{
    if (!m_editable || !isEnabled() || m_history.isEmpty())
        return false;
    const auto previous = m_history.takeLast();
    m_nodes             = previous.first;
    m_edges             = previous.second;
    m_selection.clear();
    setEditable(m_editable);
    emit edited(m_nodes, m_edges);
    return true;
}
bool EDiagram::addNode(const QVariantMap &node)
{
    auto nodes = m_nodes;
    nodes.append(node);
    return commit(nodes, m_edges);
}
bool EDiagram::connectNodes(const QVariant &from, const QVariant &to)
{
    auto edges = m_edges;
    edges.append(QVariantMap{{"from", from}, {"to", to}});
    if (!commit(m_nodes, edges))
        return false;
    emit connected(from, to);
    return true;
}
bool EDiagram::moveNode(const QVariant &id, qreal x, qreal y)
{
    const int index = indexOf(id);
    auto node       = m_nodes.value(index).toMap();
    if (index < 0 || node.value("locked").toBool() || !qIsFinite(x) || !qIsFinite(y) || qAbs(x) > 1.e7 ||
        qAbs(y) > 1.e7)
        return false;
    const auto point = snap(x, y);
    node["x"]        = point.x();
    node["y"]        = point.y();
    auto nodes       = m_nodes;
    nodes[index]     = node;
    return commit(nodes, m_edges);
}
bool EDiagram::selectRect(const QRectF &rect)
{
    m_selection.clear();
    for (const auto &entry : m_nodes)
    {
        const auto node = entry.toMap();
        if (nodeRect(node).intersects(rect.normalized()))
            m_selection.append(node.value("id"));
    }
    update();
    return !m_selection.isEmpty();
}
bool EDiagram::removeSelected()
{
    if (m_selection.isEmpty())
        return false;
    QVariantList nodes, edges;
    for (const auto &entry : m_nodes)
    {
        const auto node = entry.toMap();
        if (!m_selection.contains(node.value("id")) || node.value("locked").toBool())
            nodes.append(entry);
    }
    if (nodes.size() == m_nodes.size())
        return false;
    for (const auto &entry : m_edges)
    {
        const auto edge = entry.toMap();
        if (locate(nodes, edge.value("from")) >= 0 && locate(nodes, edge.value("to")) >= 0)
            edges.append(entry);
    }
    return commit(nodes, edges);
}
QRectF EDiagram::nodeRect(const QVariantMap &node) const
{
    QPointF position(node.value("x").toDouble(), node.value("y").toDouble());
    if (m_dragId.isValid() && m_dragId == node.value("id"))
    {
        const auto next = m_dragOrigin + m_current - m_origin;
        position        = snap(next.x(), next.y());
    }
    return QRectF(position, QSizeF(110, 44));
}
void EDiagram::paintEvent(QPaintEvent *)
{
    auto *theme = ETheme::instance();
    QPainter painter(this);
    painter.fillRect(rect(), theme->surface());
    painter.setRenderHint(QPainter::Antialiasing);
    painter.scale(m_zoom, m_zoom);
    painter.setPen(QPen(theme->border(), 1.5));
    const int distance = m_zoom < .65 ? GridSize * 3 : GridSize;
    for (int x = 0; x < width() / m_zoom; x += distance)
        for (int y = 0; y < height() / m_zoom; y += distance)
            painter.drawPoint(x, y);
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(theme->primary(), 1.8));
    for (const auto &entry : m_edges)
    {
        const auto edge = entry.toMap();
        const auto a    = nodeRect(nodeFor(edge.value("from")));
        const auto b    = nodeRect(nodeFor(edge.value("to")));
        drawLink(painter, QPointF(a.right(), a.center().y()), QPointF(b.left(), b.center().y()));
    }
    if (m_link.isValid())
    {
        const auto a = nodeRect(nodeFor(m_link));
        drawLink(painter, QPointF(a.right(), a.center().y()), m_current);
    }
    for (const auto &entry : m_nodes)
    {
        const auto node     = entry.toMap();
        const auto area     = nodeRect(node);
        const auto id       = node.value("id");
        const bool selected = m_selection.contains(id);
        painter.setPen(QPen(selected ? theme->primary() : theme->border(), selected ? 2 : 1));
        painter.setBrush(theme->background());
        painter.drawRoundedRect(area, 8, 8);
        painter.setPen(theme->text());
        painter.drawText(
            area,
            Qt::AlignCenter,
            fontMetrics().elidedText(node.value("label", node.value("title", id)).toString(), Qt::ElideRight, 92));
        painter.setPen(QPen(theme->primary(), 1.5));
        painter.setBrush(theme->surface());
        painter.drawEllipse(QPointF(area.left(), area.center().y()), 4, 4);
        painter.setBrush(theme->primary());
        painter.drawEllipse(QPointF(area.right(), area.center().y()), 4, 4);
    }
    if (m_selecting)
    {
        QColor fill = theme->primary();
        fill.setAlpha(32);
        painter.setPen(QPen(theme->primary(), 1, Qt::DashLine));
        painter.setBrush(fill);
        painter.drawRect(QRectF(m_origin, m_current).normalized());
    }
}
void EDiagram::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;
    setFocus();
    m_current = m_origin = QPointF(event->pos()) / m_zoom;
    m_selection.clear();
    for (int i = m_nodes.size() - 1; i >= 0; --i)
    {
        const auto node = m_nodes.at(i).toMap();
        const auto area = nodeRect(node);
        if (!area.adjusted(-6, 0, 6, 0).contains(m_origin))
            continue;
        const auto id = node.value("id");
        m_selection.append(id);
        if (m_editable && QLineF(m_origin, QPointF(area.right(), area.center().y())).length() <= 9)
            m_link = id;
        else if (m_editable && !node.value("locked").toBool())
        {
            m_dragId     = id;
            m_dragOrigin = area.topLeft();
        }
        update();
        return;
    }
    m_selecting = true;
    update();
}
void EDiagram::mouseMoveEvent(QMouseEvent *event)
{
    m_current = QPointF(event->pos()) / m_zoom;
    update();
}
void EDiagram::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;
    m_current            = QPointF(event->pos()) / m_zoom;
    const auto from      = m_link;
    const auto id        = m_dragId;
    const bool selecting = m_selecting;
    m_dragId.clear();
    m_link.clear();
    m_selecting = false;
    update();
    if (selecting)
        selectRect(QRectF(m_origin, m_current));
    else if (from.isValid())
    {
        for (const auto &entry : m_nodes)
        {
            const auto node = entry.toMap();
            if (nodeRect(node).adjusted(-8, 0, 0, 0).contains(m_current))
            {
                connectNodes(from, node.value("id"));
                return;
            }
        }
    }
    else if (id.isValid() && QLineF(m_current, m_origin).length() > 2)
    {
        const auto point = m_dragOrigin + m_current - m_origin;
        moveNode(id, point.x(), point.y());
    }
}
void EDiagram::keyPressEvent(QKeyEvent *event)
{
    if (event->matches(QKeySequence::Undo))
        undo();
    else if (event->key() == Qt::Key_Delete)
        removeSelected();
    else
        QWidget::keyPressEvent(event);
}
void EDiagram::wheelEvent(QWheelEvent *event)
{
    setZoom(zoom() * std::pow(1.12, event->angleDelta().y() / 120.));
}
}
