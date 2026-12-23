#pragma once

#include <QSet>
#include <QDate>
#include <QWidget>
#include <QVariantList>
#include <QAbstractScrollArea>

namespace EUI
{
class EGantt : public QAbstractScrollArea
{
    Q_OBJECT

    Q_PROPERTY(int dayCount READ dayCount WRITE setDayCount)
    Q_PROPERTY(int dayWidth READ dayWidth WRITE setDayWidth)
    Q_PROPERTY(QVariantList tasks READ tasks WRITE setTasks)
    Q_PROPERTY(bool editable READ editable WRITE setEditable)
    Q_PROPERTY(int rowHeight READ rowHeight WRITE setRowHeight)
    Q_PROPERTY(QDate startDate READ startDate WRITE setStartDate)

public:
    explicit EGantt(QWidget *parent = nullptr);

    int dayCount() const;
    int dayWidth() const;
    bool editable() const;
    int rowHeight() const;
    QDate startDate() const;
    QVariantList rows() const;
    QVariantList tasks() const;
    void setDayCount(int value);
    void setDayWidth(int value);
    void setEditable(bool value);
    void setRowHeight(int value);
    QSize sizeHint() const override;
    bool toggle(const QVariant &id);
    void setStartDate(const QDate &date);
    void setTasks(const QVariantList &value);
    bool schedule(const QVariant &id, int start, int duration);

signals:
    void scheduleRejected(const QVariant &id);
    void taskChanged(const QVariantMap &task);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void updateRanges();
    QRect taskRect(int row) const;
    int indexOf(const QVariant &id) const;
    void scrollContentsBy(int dx, int dy) override;
    bool dependencyValid(const QVariantList &next, const QVariantMap &task) const;

    QDate m_date;
    int m_days     = 21;
    int m_delta    = 0;
    int m_origin   = 0;
    int m_active   = -1;
    int m_dayWidth = 36;
    QVariantList m_rows;
    int m_rowHeight = 38;
    QVariantList m_tasks;
    bool m_resize   = false;
    bool m_editable = true;
    QVariantList m_collapsed;
};

class EDiagram : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QVariantList edges READ edges)
    Q_PROPERTY(QVariantList nodes READ nodes)
    Q_PROPERTY(bool editable READ editable WRITE setEditable)

public:
    explicit EDiagram(QWidget *parent = nullptr);

    bool undo();
    qreal zoom() const;
    bool editable() const;
    bool removeSelected();
    QByteArray save() const;
    void setZoom(qreal value);
    QVariantList edges() const;
    QVariantList nodes() const;
    void setEditable(bool value);
    QVariantList selection() const;
    QSize sizeHint() const override;
    bool selectRect(const QRectF &rect);
    bool addNode(const QVariantMap &node);
    void setEdges(const QVariantList &value);
    void setNodes(const QVariantList &value);
    QVariantMap nodeFor(const QVariant &id) const;
    bool moveNode(const QVariant &id, qreal x, qreal y);
    bool connectNodes(const QVariant &from, const QVariant &to);
    bool commit(const QVariantList &nodes, const QVariantList &edges);

signals:
    void connected(const QVariant &from, const QVariant &to);
    void edited(const QVariantList &nodes, const QVariantList &edges);

protected:
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    int indexOf(const QVariant &id) const;
    QRectF nodeRect(const QVariantMap &node) const;

    QVariant m_link;
    QPointF m_origin;
    qreal m_zoom = 1;
    QPointF m_current;
    QVariant m_dragId;
    QPointF m_dragOrigin;
    QVariantList m_edges;
    QVariantList m_nodes;
    bool m_editable  = true;
    bool m_selecting = false;
    QVariantList m_selection;
    QList<QPair<QVariantList, QVariantList>> m_history;
};

class EMapView : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(qreal zoom READ zoom)
    Q_PROPERTY(qreal latitude READ latitude)
    Q_PROPERTY(qreal longitude READ longitude)
    Q_PROPERTY(QVariantList hiddenLayers READ hiddenLayers)
    Q_PROPERTY(QVariantList layers READ layers WRITE setLayers)
    Q_PROPERTY(QVariantList markers READ markers WRITE setMarkers)

public:
    explicit EMapView(QWidget *parent = nullptr);

    qreal zoom() const;
    qreal latitude() const;
    qreal longitude() const;
    QVariantList layers() const;
    QVariantList markers() const;
    QSize sizeHint() const override;
    QVariantList hiddenLayers() const;
    QVariantList visibleLayers() const;
    QVariantList visibleMarkers() const;
    void setLayers(const QVariantList &value);
    QPointF fromScreen(qreal x, qreal y) const;
    void setMarkers(const QVariantList &value);
    QPointF project(qreal longitude, qreal latitude) const;
    bool setLayerVisible(const QVariant &id, bool visible);
    QPointF toScreen(qreal longitude, qreal latitude) const;
    bool setView(qreal longitude, qreal latitude, qreal zoom);
    bool validCoordinate(qreal longitude, qreal latitude) const;

signals:
    void markerClicked(const QVariantMap &marker);
    void viewChanged(qreal longitude, qreal latitude, qreal zoom);

protected:
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    bool layerVisible(const QVariant &id) const;

    qreal m_zoom = 2;
    QPointF m_dragOrigin;
    qreal m_latitude = 0;
    QVariantList m_hidden;
    QVariantList m_layers;
    qreal m_longitude = 0;
    QVariantList m_markers;
    bool m_dragging = false;
};
}
