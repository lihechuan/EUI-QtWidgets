#pragma once

#include <QColor>
#include <QFrame>
#include <QLabel>
#include <QTimer>
#include <QLayout>
#include <QPointer>
#include <QToolBar>
#include <QVariant>
#include <QGroupBox>
#include <QSplitter>
#include <QBoxLayout>
#include <functional>
#include <QGridLayout>
#include <QScrollArea>
#include <QSharedPointer>

namespace EUI
{
class ETextButton;
enum class ESize;
class EFloatButton;
class EContainer : public QFrame
{
    Q_OBJECT
public:
    explicit EContainer(QWidget *parent = nullptr);

    void setSpacing(int spacing);
    QBoxLayout *contentLayout() const;
    void addWidget(QWidget *widget, int stretch = 0);
    void setOrientation(Qt::Orientation orientation);

protected:
    EContainer(QBoxLayout *layout, QWidget *parent);

    void paintEvent(QPaintEvent *event) override;

private:
    QBoxLayout *m_layout;
};

class ESpace : public EContainer
{
    Q_OBJECT
public:
    explicit ESpace(QWidget *parent = nullptr);

    bool fill() const;
    bool wrap() const;
    void setSize(int size);
    QString spacer() const;
    qreal fillRatio() const;
    void setFill(bool fill);
    void setWrap(bool wrap);
    int verticalGap() const;
    void setFillRatio(qreal ratio);
    Qt::Alignment alignment() const;
    void setSize(const QSize &size);
    QSize sizeHint() const override;
    void setSpacer(const QString &spacer);
    void setAlignment(Qt::Alignment alignment);

protected:
    bool event(QEvent *event) override;

private:
    void refreshLayout();

    QString m_spacer;
    bool m_wrap       = true;
    bool m_fill       = false;
    int m_verticalGap = -1;
    qreal m_fillRatio = 100;
    QPointer<QWidget> m_spacerLayer;
    Qt::Alignment m_alignment = Qt::AlignCenter;
};

class EFlex : public EContainer
{
    Q_OBJECT
public:
    explicit EFlex(QWidget *parent = nullptr);

    QSize gap() const;
    bool wrap() const;
    bool reverse() const;
    void setGap(int gap);
    QString align() const;
    QString justify() const;
    void setWrap(bool wrap);
    QString alignContent() const;
    void setGap(const QSize &gap);
    void setReverse(bool reverse);
    QSize sizeHint() const override;
    void setAlign(const QString &align);
    void setJustify(const QString &justify);
    void setAlignContent(const QString &align);

private:
    void refreshLayout();

    bool m_wrap            = false;
    bool m_reverse         = false;
    int m_verticalGap      = 12;
    QString m_align        = QStringLiteral("stretch");
    QString m_justify      = QStringLiteral("start");
    QString m_alignContent = QStringLiteral("start");
};

class EFlexItem : public EContainer
{
    Q_OBJECT
public:
    explicit EFlexItem(QWidget *parent = nullptr);

    int order() const;
    qreal grow() const;
    qreal basis() const;
    qreal shrink() const;
    qreal maxSize() const;
    qreal minSize() const;
    void setGrow(qreal grow);
    void setOrder(int order);
    QString alignSelf() const;
    void setBasis(qreal basis);
    void setMaxSize(qreal size);
    void setMinSize(qreal size);
    void setShrink(qreal shrink);
    void setAlignSelf(const QString &align);

private:
    void refreshLayout();

    int m_order         = 0;
    qreal m_grow        = 0;
    qreal m_basis       = -1;
    qreal m_shrink      = 1;
    qreal m_minSize     = 0;
    qreal m_maxSize     = QWIDGETSIZE_MAX;
    QString m_alignSelf = QStringLiteral("auto");
};

class EFloatButtonGroup : public ESpace
{
    Q_OBJECT

    Q_PROPERTY(bool arc READ arc WRITE setArc)
    Q_PROPERTY(int arcRadius READ arcRadius WRITE setArcRadius)
    Q_PROPERTY(qreal spanAngle READ spanAngle WRITE setSpanAngle)
    Q_PROPERTY(qreal startAngle READ startAngle WRITE setStartAngle)

public:
    ~EFloatButtonGroup() override;
    explicit EFloatButtonGroup(QWidget *parent = nullptr);

    bool arc() const;
    bool isOpen() const;
    void setGap(int gap);
    int arcRadius() const;
    QString shape() const;
    void setOpen(bool open);
    qreal spanAngle() const;
    QString trigger() const;
    qreal startAngle() const;
    QString placement() const;
    void setArc(bool enabled);
    void setButtonSize(int size);
    void setArcRadius(int radius);
    void setIconSource(int source);
    void setSpanAngle(qreal angle);
    void setStartAngle(qreal angle);
    QSize sizeHint() const override;
    void setCloseIconSource(int source);
    void setShape(const QString &shape);
    void setTrigger(const QString &trigger);
    void setPlacement(const QString &placement);
    void addWidget(QWidget *widget, int stretch = 0);

signals:
    void changed(bool opened);

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void refresh();
    void arrangeArc();
    bool menuMode() const;

    int m_gap = 8;
    int m_iconSource;
    QString m_trigger;
    bool m_arc = false;
    QTimer m_hoverClose;
    bool m_open      = false;
    int m_arcRadius  = 96;
    int m_buttonSize = 48;
    int m_closeIconSource;
    EFloatButton *m_button;
    qreal m_spanAngle = 90;
    QPointer<ESpace> m_menu;
    qreal m_startAngle = -180;
    QList<QPointer<QWidget>> m_actions;
    QString m_shape     = QStringLiteral("circle");
    QString m_placement = QStringLiteral("top");
};

class ESplitterPanel : public EContainer
{
    Q_OBJECT
public:
    explicit ESplitterPanel(QWidget *parent = nullptr);

    bool collapsed() const;
    bool resizable() const;
    bool collapsible() const;
    QVariant panelSize() const;
    QVariant maximumExtent() const;
    QVariant minimumExtent() const;
    QSize sizeHint() const override;
    void setCollapsed(bool collapsed);
    void setResizable(bool resizable);
    void setCollapsible(bool collapsible);
    void setPanelSize(const QVariant &size);
    void setMaximumExtent(const QVariant &size);
    void setMinimumExtent(const QVariant &size);

signals:
    void sizeUpdated(qreal size);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    friend class ESplitter;

    void applyConstraints(int extent, Qt::Orientation orientation);
    int preferredExtent(int extent, Qt::Orientation orientation) const;

    QVariant m_size;
    QVariant m_maximum;
    QVariant m_minimum;
    QVariant m_preferred;
    int m_restoreSize      = 0;
    bool m_resizable       = true;
    bool m_collapsed       = false;
    bool m_collapsible     = false;
    Qt::Orientation m_axis = Qt::Horizontal;
};

class ESplitter : public QSplitter
{
    Q_OBJECT
public:
    explicit ESplitter(QWidget *parent = nullptr);

    QList<int> sizes() const;
    void setSizes(const QList<int> &sizes);
    bool resizePanels(int index, qreal delta);
    void setOrientation(Qt::Orientation orientation);
    bool
    collapsePanel(int index, const QVariant &collapsed = QVariant(), const QString &side = QStringLiteral("start"));

signals:
    void resized(int index, const QList<int> &sizes);
    void resizeEnd(int index, const QList<int> &sizes);
    void resizeStart(int index, const QList<int> &sizes);
    void collapsed(int index, const QString &side, const QList<int> &sizes);

protected:
    bool event(QEvent *event) override;
    QSplitterHandle *createHandle() override;
    void showEvent(QShowEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    friend class ESplitterPanel;
    friend class SplitterHandle;

    void endResize();
    void refreshPanels();
    void beginResize(int index);
    bool usesPanelLayout() const;
    void updateResize(qreal delta);

    QTimer m_finishTimer;
    int m_resizeIndex    = -1;
    int m_activeHandle   = -1;
    int m_finishedIndex  = -1;
    qreal m_pendingDelta = 0;
    QList<int> m_initialSizes;
    bool m_refreshing     = false;
    bool m_refreshPending = false;
    QList<QPair<int, QString>> m_collapseEvents;
};

class EScrollbar : public QScrollArea
{
    Q_OBJECT
    Q_PROPERTY(qreal distance READ distance WRITE setDistance)
public:
    explicit EScrollbar(QWidget *parent = nullptr);

    int scrollTop() const;
    qreal distance() const;
    int scrollLeft() const;
    void setMaskSize(int size);
    void setAlways(bool always);
    void setEdgeMask(bool enabled);
    void setWidget(QWidget *widget);
    void setScrollTop(int position);
    QSize sizeHint() const override;
    void setDistance(qreal distance);
    void setScrollLeft(int position);

signals:
    void endReached(const QString &direction);
    void scrolled(qreal scrollTop, qreal scrollLeft);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void notifyScroll();

    int m_edges = 0;
    QWidget *m_edgeMask;
    qreal m_distance = 0;
};

class EFieldset : public QGroupBox
{
    Q_OBJECT
public:
    explicit EFieldset(QWidget *parent = nullptr);

    bool toggle();
    bool collapsed() const;
    QSize sizeHint() const override;
    void setContent(QWidget *widget);
    void setCollapsed(bool collapsed);
    void setTitle(const QString &title);
    void setToggleable(bool toggleable);
    QSize minimumSizeHint() const override;

protected:
    void changeEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void refresh();

    ETextButton *m_toggle;
    bool m_collapsed  = false;
    bool m_toggleable = false;
    QMargins m_expandedMargins;
    QPointer<QWidget> m_overflow;
};

class ERow : public QWidget
{
    Q_OBJECT
public:
    explicit ERow(QWidget *parent = nullptr);

    QString justify() const;
    int viewportWidth() const;
    int verticalGutter() const;
    Qt::Alignment align() const;
    int horizontalGutter() const;
    void setSpacing(int spacing);
    void setAlign(Qt::Alignment align);
    void setJustify(const QString &justify);
    void setViewportWidth(int viewportWidth);
    void addWidget(QWidget *widget, int span = 8);
    void setGutter(int horizontal, int vertical = -1);

private:
    void refreshLayout();

    QLayout *m_layout;
    int m_verticalGutter   = 0;
    int m_viewportWidth    = -1;
    int m_horizontalGutter = 0;
    Qt::Alignment m_align  = Qt::AlignTop;
    QString m_justify      = QStringLiteral("start");
};

class EStaggeredLayout : public QLayout
{
public:
    ~EStaggeredLayout() override;
    explicit EStaggeredLayout(QWidget *parent = nullptr);

    int count() const override;
    void setColumns(int columns);
    void setSpacing(int spacing);
    void setColumnWidth(int width);
    QSize sizeHint() const override;
    QSize minimumSize() const override;
    bool hasHeightForWidth() const override;
    QLayoutItem *takeAt(int index) override;
    void addItem(QLayoutItem *item) override;
    int heightForWidth(int width) const override;
    void setGeometry(const QRect &rect) override;
    QLayoutItem *itemAt(int index) const override;

private:
    int arrange(const QRect &rect, bool apply) const;

    int m_columns     = 0;
    int m_columnWidth = 180;
    QList<QLayoutItem *> m_items;
};

class EToolBar : public QToolBar
{
    Q_OBJECT
public:
    ~EToolBar() override;
    explicit EToolBar(QWidget *parent = nullptr);

    bool showText() const;
    QVariantList model() const;
    ESize controlSize() const;
    int visibleCount() const;
    void setSize(ESize size);
    bool trigger(int index);
    Qt::Alignment alignment() const;
    QSize sizeHint() const override;
    void setShowText(bool show);
    void setModel(const QVariantList &model);
    bool moveFocus(int index, int direction);
    void setAlignment(Qt::Alignment alignment);
    void setCommandHandler(std::function<void(const QVariant &)> handler);

signals:
    void failed(const QString &message);
    void command(const QVariant &value, const QVariant &item);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    class State;

    void refresh();

    QSharedPointer<State> m_state;
};

class EAppBar : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(bool showClose READ showClose WRITE setShowClose)
    Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource)
    Q_PROPERTY(QColor textColor READ textColor WRITE setTextColor)
    Q_PROPERTY(bool showMaximize READ showMaximize WRITE setShowMaximize)
    Q_PROPERTY(bool showMinimize READ showMinimize WRITE setShowMinimize)
    Q_PROPERTY(QColor backgroundColor READ backgroundColor WRITE setBackgroundColor)

public:
    explicit EAppBar(QWidget *parent = nullptr);

    QString title() const;
    int iconSource() const;
    bool showClose() const;
    QColor textColor() const;
    bool showMaximize() const;
    bool showMinimize() const;
    QColor backgroundColor() const;
    void setIconSource(int source);
    QColor buttonHoverColor() const;
    void setShowClose(bool visible);
    QSize sizeHint() const override;
    QBoxLayout *actionsLayout() const;
    QColor buttonPressedColor() const;
    void setShowMaximize(bool visible);
    void setShowMinimize(bool visible);
    void setTitle(const QString &title);
    void addActionWidget(QWidget *widget);
    void setTextColor(const QColor &color);
    void setBackgroundColor(const QColor &color);

signals:
    void closeRequested();

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void updateLayout();
    void updateWindow();
    void refreshButtons();
    void toggleMaximized();

    QString m_title;
    QWidget *m_actions;
    QColor m_textColor;
    QPoint m_dragOffset;
    ETextButton *m_close;
    int m_iconSource = 0;
    bool m_dragging  = false;
    ETextButton *m_maximize;
    ETextButton *m_minimize;
    QColor m_backgroundColor;
    QPointer<QWidget> m_host;
    QPointer<QWidget> m_overflow;
};

class EFocusTrap : public EContainer
{
    Q_OBJECT
public:
    explicit EFocusTrap(QWidget *parent = nullptr);

    bool active() const;
    void setActive(bool active);
    QSize sizeHint() const override;
    bool focusNext(bool reverse = false);

protected:
    bool event(QEvent *event) override;
    bool focusNextPrevChild(bool next) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    bool m_active = true;
};
}
