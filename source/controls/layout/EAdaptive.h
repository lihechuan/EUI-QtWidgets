#pragma once

#include <QLabel>
#include <QTimer>
#include <QPointer>
#include <QDateTime>
#include <functional>
#include <QKeySequence>
#include <QProgressBar>
#include <QVariantList>
#include <QElapsedTimer>

#include "../basic/EBasic.h"

class QBoxLayout;
class QToolButton;

namespace EUI
{
class EOverflowList : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(int maxVisible READ maxVisible WRITE setMaxVisible)
    Q_PROPERTY(int visibleCount READ visibleCount NOTIFY overflowChanged)
    Q_PROPERTY(bool collapseStart READ collapseStart WRITE setCollapseStart)
    Q_PROPERTY(QVariantList items READ items WRITE setItems NOTIFY itemsChanged)

public:
    explicit EOverflowList(QWidget *parent = nullptr);

    int maxVisible() const;
    int visibleCount() const;
    bool collapseStart() const;
    QVariantList items() const;
    void setMaxVisible(int count);
    QSize sizeHint() const override;
    QVariantList hiddenItems() const;
    void setCollapseStart(bool start);
    QToolButton *overflowButton() const;
    void setItems(const QVariantList &items);
    void setItemFactory(std::function<QWidget *(const QVariant &, int)> factory);

signals:
    void itemsChanged();
    void overflowChanged();
    void overflowClicked(const QVariantList &items);

protected:
    void rebuild();
    void resizeEvent(QResizeEvent *event) override;

private:
    void fit();

    int m_shown = 0;
    int m_limit = -1;
    QToolButton *m_more;
    QVariantList m_items;
    bool m_start = false;
    QList<QWidget *> m_widgets;
    std::function<QWidget *(const QVariant &, int)> m_factory;
};

class ETagGroup : public EOverflowList
{
    Q_OBJECT

    Q_PROPERTY(bool closable READ closable WRITE setClosable)

public:
    explicit ETagGroup(QWidget *parent = nullptr);

    bool closable() const;
    bool remove(int index);
    void setClosable(bool enabled);
    void setStyleType(EStyle style);

signals:
    void removed(int index, const QVariant &item);

private:
    bool m_closable = false;
    EStyle m_style  = EStyle::Default;
};

class EDragMove : public QFrame
{
    Q_OBJECT

    Q_PROPERTY(bool bounded READ bounded WRITE setBounded)
    Q_PROPERTY(QWidget *handle READ handle WRITE setHandle)

public:
    explicit EDragMove(QWidget *parent = nullptr);

    bool bounded() const;
    QWidget *handle() const;
    void setBounded(bool enabled);
    bool moveTo(int left, int top);
    void setHandle(QWidget *target);
    void setAxes(Qt::Orientations axes);

signals:
    void moved(const QPoint &position);
    void dragFinished(const QPoint &position);

protected:
    bool eventFilter(QObject *target, QEvent *event) override;

private:
    QPoint m_offset;
    bool m_bounded  = true;
    bool m_dragging = false;
    QPointer<QWidget> m_handle;
    Qt::Orientations m_axes = Qt::Horizontal | Qt::Vertical;
};

class EResizeBox : public QFrame
{
    Q_OBJECT

public:
    explicit EResizeBox(QWidget *parent = nullptr);

    void setHandleSize(int size);
    void setEdges(Qt::Edges edges);
    bool resizeTo(int width, int height);

signals:
    void resizeFinished(const QSize &size);

protected:
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    Qt::Edges hit(const QPoint &point) const;

    QRect m_rect;
    QPoint m_origin;
    Qt::Edges m_active;
    int m_handleSize  = 6;
    Qt::Edges m_edges = Qt::TopEdge | Qt::BottomEdge | Qt::LeftEdge | Qt::RightEdge;
};

class ELoadingBar : public QProgressBar
{
    Q_OBJECT

    Q_PROPERTY(bool failed READ failed)
    Q_PROPERTY(int pendingCount READ pendingCount)

public:
    explicit ELoadingBar(QWidget *parent = nullptr);

    bool fail();
    void reset();
    void start();
    bool failed() const;
    int pendingCount() const;
    bool finish(bool success = true);

private:
    QTimer m_hide;
    int m_pending = 0;
    bool m_failed = false;
};

class EMarquee : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(qreal speed READ speed WRITE setSpeed)
    Q_PROPERTY(bool paused READ paused WRITE setPaused)

public:
    explicit EMarquee(QWidget *parent = nullptr);

    bool paused() const;
    qreal speed() const;
    bool running() const;
    QString text() const;
    bool overflowing() const;
    void setPaused(bool value);
    void setSpeed(qreal speed);
    QSize sizeHint() const override;
    void setText(const QString &text);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void refresh();

    QString m_text;
    QTimer m_timer;
    qreal m_offset = 0;
    qreal m_speed  = 50;
    bool m_paused  = false;
    QElapsedTimer m_elapsed;
};

class ERelativeTime : public QLabel
{
    Q_OBJECT

    Q_PROPERTY(QDateTime timestamp READ timestamp WRITE setTimestamp)

public:
    explicit ERelativeTime(QWidget *parent = nullptr);

    QDateTime timestamp() const;
    void setAbsoluteDays(int days);
    void setTimestamp(const QDateTime &value);
    QString display(const QDateTime &value, const QDateTime &now) const;

private:
    void refresh();

    QDateTime m_timestamp;
    int m_absoluteDays = 7;
};

class EKbd : public QLabel
{
    Q_OBJECT

    Q_PROPERTY(QKeySequence sequence READ sequence WRITE setSequence)

public:
    explicit EKbd(QWidget *parent = nullptr);

    QKeySequence sequence() const;
    void setSequence(const QKeySequence &sequence);

private:
    QKeySequence m_sequence;
};
}
