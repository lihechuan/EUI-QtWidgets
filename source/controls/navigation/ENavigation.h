#pragma once

#include <QHash>
#include <QMenu>
#include <QDialog>
#include <QMenuBar>
#include <QPointer>
#include <QToolBox>
#include <QLineEdit>
#include <QTabWidget>
#include <functional>
#include <QListWidget>
#include <QScrollArea>
#include <QKeySequence>
#include <QSharedPointer>
#include <QStackedWidget>
#include <QVariantAnimation>
#include <QPropertyAnimation>

#include "../basic/EBasic.h"
#include "../layout/ELayout.h"

namespace EUI
{
class EMenu : public QMenu
{
    Q_OBJECT
    Q_PROPERTY(int indent READ indent WRITE setIndent)
    Q_PROPERTY(int iconSize READ iconSize WRITE setIconSize)
    Q_PROPERTY(bool collapse READ collapse WRITE setCollapse)
    Q_PROPERTY(int itemHeight READ itemHeight WRITE setItemHeight)
    Q_PROPERTY(QString currentIndex READ currentIndex WRITE setCurrentIndex)
    Q_PROPERTY(QStringList openedIndexes READ openedIndexes WRITE setOpenedIndexes)
public:
    ~EMenu() override;
    explicit EMenu(QWidget *parent = nullptr);

    using QMenu::close;
    int indent() const;
    int duration() const;
    int iconSize() const;
    bool collapse() const;
    bool ellipsis() const;
    int itemHeight() const;
    int hideTimeout() const;
    bool inlineMode() const;
    bool persistent() const;
    int showTimeout() const;
    EStyle styleType() const;
    QColor textColor() const;
    QColor hoverColor() const;
    bool uniqueOpened() const;
    qreal popperOffset() const;
    QVariantList model() const;
    void setIconSize(int size);
    void setIndent(int indent);
    QString menuTrigger() const;
    QString currentIndex() const;
    QString popperEffect() const;
    QColor activeTextColor() const;
    QColor backgroundColor() const;
    void setDuration(int duration);
    void setEllipsisIcon(int icon);
    void setItemHeight(int height);
    QVariantList allEntries() const;
    bool collapseTransition() const;
    bool open(const QString &index);
    void setCollapse(bool collapse);
    void setEllipsis(bool ellipsis);
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    bool close(const QString &index);
    bool closeOnClickOutside() const;
    void setExpandOpenIcon(int icon);
    void setHideTimeout(int timeout);
    void setInlineMode(bool enabled);
    void setShowTimeout(int timeout);
    Qt::Orientation direction() const;
    QStringList openedIndexes() const;
    bool select(const QString &index);
    void setExpandCloseIcon(int icon);
    void setUniqueOpened(bool unique);
    bool toggle(const QString &index);
    void setCollapseOpenIcon(int icon);
    void setPopperOffset(qreal offset);
    void setCollapseCloseIcon(int icon);
    void setPersistent(bool persistent);
    QVariantList visibleEntries() const;
    void setTextColor(const QColor &color);
    void setCloseOnClickOutside(bool close);
    void setHoverColor(const QColor &color);
    void setItems(const QVariantList &items);
    void setModel(const QVariantList &model);
    bool isOpened(const QString &index) const;
    void setCurrentIndex(const QString &index);
    void setCollapseTransition(bool transition);
    void setMenuTrigger(const QString &trigger);
    void setPopperEffect(const QString &effect);
    void setActiveTextColor(const QColor &color);
    void setBackgroundColor(const QColor &color);
    void setDirection(Qt::Orientation direction);
    bool updateActiveIndex(const QString &index);
    QVariantMap findEntry(const QString &index) const;
    void setOpenedIndexes(const QStringList &indexes);
    void setItemWidget(const QString &index, QWidget *widget);
    void setCommandHandler(std::function<void(const QVariant &)> handler);

signals:
    void closed(const QString &index);
    void opened(const QString &index);
    void failed(const QString &message);
    void triggeredKey(const QVariant &key);
    void branchClosed(const QString &index, const QStringList &path);
    void branchOpened(const QString &index, const QStringList &path);
    void itemSelected(const QString &index, const QStringList &path, const QVariant &item);

protected:
    void changeEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    class State;

    void arrange();
    void rebuild();
    void refreshStyle();
    bool changeOpened(const QStringList &next);
    void showBranch(const QString &index, QWidget *button);

    QSharedPointer<State> m_state;
};
class EDropdown : public EButton
{
    Q_OBJECT
    Q_PROPERTY(QString trigger READ trigger WRITE setTrigger)
    Q_PROPERTY(bool hideOnClick READ hideOnClick WRITE setHideOnClick)
    Q_PROPERTY(bool splitButton READ splitButton WRITE setSplitButton)
public:
    ~EDropdown() override;
    explicit EDropdown(QWidget *parent = nullptr);

    bool open();
    bool close();
    bool isOpen() const;
    int maxHeight() const;
    int menuWidth() const;
    QString effect() const;
    bool showArrow() const;
    int hideTimeout() const;
    bool persistent() const;
    int showTimeout() const;
    QString trigger() const;
    bool hideOnClick() const;
    EMenu *popupMenu() const;
    bool splitButton() const;
    QString placement() const;
    QVariantList model() const;
    QWidget *reference() const;
    void setMenuWidth(int width);
    void setShowArrow(bool show);
    void setMaxHeight(int height);
    void setHideOnClick(bool hide);
    QList<int> triggerKeys() const;
    void setSplitButton(bool split);
    QSize sizeHint() const override;
    void setHideTimeout(int timeout);
    void setShowTimeout(int timeout);
    void setPersistent(bool persistent);
    void setEffect(const QString &effect);
    void setReference(QWidget *reference);
    void setTrigger(const QString &trigger);
    void setItems(const QVariantList &items);
    void setModel(const QVariantList &model);
    void setPlacement(const QString &placement);
    void setTriggerKeys(const QList<int> &keys);
    bool openAt(const QPoint &point, QWidget *reference = nullptr);

signals:
    void selected(const QVariant &key);
    void visibleChangedByUser(bool visible);
    void command(const QVariant &value, const QVariant &item);

protected:
    void changeEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    class State;

    void arrange();
    void updateModel();
    bool showAt(const QPoint &global);

    QSharedPointer<State> m_state;
};
class EMenuBar : public QMenuBar
{
    Q_OBJECT
    Q_PROPERTY(int activeIndex READ activeIndex)
    Q_PROPERTY(QString currentIndex READ currentIndex)
public:
    ~EMenuBar() override;
    explicit EMenuBar(QWidget *parent = nullptr);

    bool close();
    bool open(int index);
    int activeIndex() const;
    bool move(int direction);
    QVariantList model() const;
    QString currentIndex() const;
    QSize sizeHint() const override;
    void setModel(const QVariantList &model);
    bool trigger(const QString &index, const QVariant &item);

signals:
    void command(const QString &index, const QVariant &item);

protected:
    void paintEvent(QPaintEvent *event) override;
    void changeEvent(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    class State;

    void refreshStyle();

    QSharedPointer<State> m_state;
};
class ETabs : public QTabWidget
{
    Q_OBJECT
    Q_PROPERTY(bool lazy READ lazy WRITE setLazy)
    Q_PROPERTY(bool addable READ addable WRITE setAddable)
    Q_PROPERTY(bool editable READ editable WRITE setEditable)
    Q_PROPERTY(QVariant currentName READ currentName NOTIFY tabChanged)
public:
    ~ETabs() override;
    explicit ETabs(QWidget *parent = nullptr);

    bool lazy() const;
    bool requestAdd();
    bool addable() const;
    bool stretch() const;
    QString type() const;
    bool editable() const;
    bool select(int index);
    void setLazy(bool lazy);
    bool closeTab(int index);
    void setSize(ESize size);
    ESize controlSize() const;
    QVariantList model() const;
    QWidget *activePane() const;
    int navigationWidth() const;
    QVariant currentName() const;
    void setAddable(bool addable);
    void setStretch(bool stretch);
    bool moveTab(int from, int to);
    QSize sizeHint() const override;
    void setClosable(bool closable);
    void setCurrentIndex(int index);
    void setEditable(bool editable);
    QWidget *paneAt(int index) const;
    void setType(const QString &type);
    void setNavigationWidth(int width);
    bool selectName(const QVariant &name);
    void setModel(const QVariantList &model);
    void setTabPosition(const QString &position);
    bool selectAdjacent(int index, int direction);
    void setLabelWidget(int index, QWidget *widget);
    void setTabPosition(QTabWidget::TabPosition position);
    void setPaneFactory(int index, std::function<QWidget *(QWidget *)> factory);
    void setBeforeLeave(std::function<bool(const QVariant &, const QVariant &)> handler);
    void
    setAsyncBeforeLeave(std::function<void(const QVariant &, const QVariant &, std::function<void(bool)>)> handler);

signals:
    void tabAddRequested();
    void tabMoved(int from, int to);
    void selectionRejected(int index);
    void tabChanged(const QVariant &name);
    void tabClosed(int index, const QVariant &item);
    void tabClicked(int index, const QVariant &item);
    void edited(const QVariant &name, const QString &action);

protected:
    bool event(QEvent *event) override;
    void tabRemoved(int index) override;
    void tabInserted(int index) override;
    void changeEvent(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    class Pane;

    void refreshStyle();
    void placeAddButton();
    void normalizeSelection();
    void ensurePane(int index);
    bool commitSelection(int index, quint64 revision);

    int m_current         = -1;
    bool m_lazy           = false;
    bool m_addable        = false;
    quint64 m_revision    = 0;
    bool m_stretch        = false;
    bool m_editable       = false;
    bool m_committing     = false;
    bool m_rebuilding     = false;
    int m_navigationWidth = 140;
    ETextButton *m_add    = nullptr;
    ESize m_size          = ESize::Medium;
    QList<QSharedPointer<Pane>> m_panes;
    QString m_type = QStringLiteral("line");
    std::function<bool(const QVariant &, const QVariant &)> m_beforeLeave;
    std::function<void(const QVariant &, const QVariant &, std::function<void(bool)>)> m_asyncBeforeLeave;
};
class ESteps : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int active READ current WRITE setActive NOTIFY changed)

public:
    explicit ESteps(QWidget *parent = nullptr);

    void advance();
    int current() const;
    bool simple() const;
    bool select(int index);
    void setActive(int active);
    void setSimple(bool simple);
    bool setCurrent(int current);
    QSize sizeHint() const override;
    void setAlignCenter(bool center);
    void setClickable(bool clickable);
    QString statusAt(int index) const;
    void setSpace(const QVariant &space);
    bool hasHeightForWidth() const override;
    void setSteps(const QStringList &steps);
    void setModel(const QVariantList &model);
    void setFinishStatus(const QString &status);
    int heightForWidth(int width) const override;
    void setDirection(Qt::Orientation direction);
    void setProcessStatus(const QString &status);
    void setIconWidget(int index, QWidget *widget);
    void setTitleWidget(int index, QWidget *widget);
    void setDescriptionWidget(int index, QWidget *widget);

signals:
    void changed(int current);
    void stepClicked(int index, const QVariant &item);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void refresh();
    bool vertical() const;
    void positionMarkers();
    qreal resolvedSpace(int width, int height) const;
    QList<QRectF> stepRects(int width, int height) const;
    void replaceSlot(QHash<int, QPointer<QWidget>> &widgets, int index, QWidget *widget);

    int m_current = 0;
    QVariantList m_model;
    QVariant m_space   = 0;
    bool m_simple      = false;
    bool m_clickable   = false;
    bool m_alignCenter = false;
    QList<QPushButton *> m_markers;
    QHash<int, QPointer<QWidget>> m_icons;
    QHash<int, QPointer<QWidget>> m_titles;
    QHash<int, QPointer<QWidget>> m_descriptions;
    Qt::Orientation m_direction = Qt::Horizontal;
    QString m_finishStatus      = QStringLiteral("finish");
    QString m_processStatus     = QStringLiteral("process");
};
class EBreadcrumb : public ESpace
{
    Q_OBJECT

public:
    explicit EBreadcrumb(QWidget *parent = nullptr);

    bool clickableLast() const;
    void setSeparatorIcon(int icon);
    QSize sizeHint() const override;
    void setClickableLast(bool clickable);
    void setItems(const QStringList &items);
    void setModel(const QVariantList &model);
    void setSeparator(const QString &separator);
    void setItemWidget(int index, QWidget *widget);

signals:
    void selected(int index);
    void clicked(int index, const QVariant &item);

protected:
    bool event(QEvent *event) override;
    void changeEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void rebuild();
    void arrange();

    QVariantList m_model;
    int m_separatorIcon  = 0;
    bool m_clickableLast = false;
    QString m_separator  = QStringLiteral("/");
    QHash<int, QPointer<QWidget>> m_customItems;
};
class EPageHeader : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString content READ content WRITE setContent)
    Q_PROPERTY(bool showBack READ showBack WRITE setShowBack)
    Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource)
public:
    explicit EPageHeader(QWidget *parent = nullptr);

    bool showBack() const;
    QString title() const;
    int iconSource() const;
    QString content() const;
    void setIconSource(int icon);
    void setShowBack(bool visible);
    QSize sizeHint() const override;
    void setBodyWidget(QWidget *widget);
    void setIconWidget(QWidget *widget);
    void setTitle(const QString &title);
    void setExtraWidget(QWidget *widget);
    void setTitleWidget(QWidget *widget);
    void setContentWidget(QWidget *widget);
    void setContent(const QString &content);
    void setBreadcrumbWidget(QWidget *widget);
    void setSubtitle(const QString &subtitle);

signals:
    void back();

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void arrange();
    void refreshStyle();
    void replaceSlot(EContainer *host, QWidget *widget);

    EText *m_title;
    EText *m_content;
    EContainer *m_body;
    ETextButton *m_back;
    EContainer *m_extra;
    QFrame *m_separator;
    EContainer *m_iconSlot;
    EContainer *m_titleSlot;
    EContainer *m_breadcrumb;
    EContainer *m_contentSlot;
};
class ESidebar : public QListWidget
{
    Q_OBJECT
    Q_PROPERTY(bool open READ isOpen WRITE setOpen NOTIFY openChanged)
    Q_PROPERTY(QString currentIndex READ currentIndex WRITE setCurrentIndex)
    Q_PROPERTY(bool collapsed READ collapsed WRITE setCollapsed NOTIFY collapsedChanged)
public:
    ~ESidebar() override;
    explicit ESidebar(QWidget *parent = nullptr);

    bool toggle();
    bool isOpen() const;
    EMenu *menu() const;
    QString mode() const;
    bool overlay() const;
    QString side() const;
    bool iconMode() const;
    QString title() const;
    bool collapsed() const;
    QWidget *panel() const;
    bool responsive() const;
    void setOpen(bool open);
    QString variant() const;
    bool openOnHover() const;
    bool overlayMode() const;
    qreal breakpoint() const;
    int expandedWidth() const;
    bool closeOnSelect() const;
    int collapsedWidth() const;
    QVariantList model() const;
    QString currentIndex() const;
    void setOverlay(bool overlay);
    QWidget *overlayWidget() const;
    void setOpenOnHover(bool hover);
    QSize sizeHint() const override;
    void setExpandedWidth(int width);
    void setCloseOnSelect(bool close);
    void setCollapsed(bool collapsed);
    void setCollapsedWidth(int width);
    void setMode(const QString &mode);
    void setSide(const QString &side);
    void setResponsive(bool responsive);
    void setTitle(const QString &title);
    void setBreakpoint(qreal breakpoint);
    void setFooterWidget(QWidget *widget);
    void setHeaderWidget(QWidget *widget);
    QSize minimumSizeHint() const override;
    void setContentWidget(QWidget *widget);
    void setVariant(const QString &variant);
    void setItems(const QVariantList &items);
    void setModel(const QVariantList &model);
    void setCurrentIndex(const QString &index);

signals:
    void openChanged(bool open);
    void selected(const QVariant &key);
    void collapsedChanged(bool collapsed);
    void itemSelected(const QString &index, const QVariant &item);

protected:
    bool event(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    class State;

    void refresh();
    void syncOwner();
    void replaceSlot(QWidget *host, QWidget *widget);

    QSharedPointer<State> m_state;
};
class EDock : public ESpace
{
    Q_OBJECT
    Q_PROPERTY(int iconSize READ iconSize WRITE setIconSize)
    Q_PROPERTY(int itemSize READ itemSize WRITE setItemSize)
    Q_PROPERTY(QString placement READ placement WRITE setPlacement)
    Q_PROPERTY(qreal magnification READ magnification WRITE setMagnification)
public:
    explicit EDock(QWidget *parent = nullptr);

    int iconSize() const;
    int itemSize() const;
    bool trigger(int index);
    QString placement() const;
    QVariantList model() const;
    void setIconSize(int size);
    void setItemSize(int size);
    qreal magnification() const;
    QSize sizeHint() const override;
    bool hasHeightForWidth() const override;
    void setItems(const QStringList &items);
    void setModel(const QVariantList &model);
    void setMagnification(qreal magnification);
    void setPlacement(const QString &placement);

signals:
    void selected(int index);
    void command(const QVariant &command, const QVariant &item);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void arrange();
    void rebuild();
    bool vertical() const;

    int m_iconSize = 24;
    int m_itemSize = 48;
    QVariantList m_model;
    qreal m_magnification = 1.35;
    QList<ETextButton *> m_actions;
    QString m_placement = QStringLiteral("bottom");
};
class EMegaMenu : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(int activeIndex READ activeIndex)
    Q_PROPERTY(bool vertical READ vertical WRITE setVertical)
    Q_PROPERTY(int columnWidth READ columnWidth WRITE setColumnWidth)
public:
    ~EMegaMenu() override;
    explicit EMegaMenu(QWidget *parent = nullptr);

    bool close();
    bool open(int index);
    bool vertical() const;
    int activeIndex() const;
    int columnWidth() const;
    QVariantList model() const;
    QVariantList groups() const;
    QWidget *popupWidget() const;
    void setColumnWidth(int width);
    void setVertical(bool vertical);
    bool trigger(const QVariant &item);
    void setModel(const QVariantList &model);
    void setGroups(const QVariantList &groups);
    void setCommandHandler(std::function<void(const QVariant &)> handler);

signals:
    void selected(const QVariant &key);
    void failed(const QString &message);
    void command(const QVariant &value, const QVariant &item);

protected:
    void changeEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    class State;

    void rebuild();
    void rebuildPopup();
    void refreshStyle();

    QSharedPointer<State> m_state;
};
class EAnchor : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(qreal bound READ bound WRITE setBound)
    Q_PROPERTY(bool marker READ marker WRITE setMarker)
    Q_PROPERTY(qreal offset READ offset WRITE setOffset)
    Q_PROPERTY(int duration READ duration WRITE setDuration)
    Q_PROPERTY(int currentIndex READ currentIndex NOTIFY currentIndexChanged)
public:
    ~EAnchor() override;
    explicit EAnchor(QWidget *parent = nullptr);

    qreal bound() const;
    bool marker() const;
    int duration() const;
    qreal offset() const;
    QString type() const;
    void updateCurrent();
    int currentIndex() const;
    bool scrollTo(int index);
    QVariantList items() const;
    void setBound(qreal bound);
    void setMarker(bool marker);
    QScrollArea *target() const;
    bool selectScrollTop() const;
    void setOffset(qreal offset);
    void setDuration(int duration);
    QSize sizeHint() const override;
    void setType(const QString &type);
    bool scrollTo(const QString &href);
    void setTarget(QScrollArea *target);
    void setSelectScrollTop(bool select);
    QSize minimumSizeHint() const override;
    void setModel(const QVariantList &model);
    void setDirection(Qt::Orientation direction);
    void setItemWidget(int index, QWidget *widget);
    void addAnchor(const QString &label, QWidget *target, QScrollArea *area);

signals:
    void currentIndexChanged(int index);
    void changed(int index, const QVariant &item);
    void clicked(int index, const QVariant &item);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void rebuild();
    void refreshMarkers();
    void setCurrent(int index);

    qreal m_bound  = 1;
    int m_current  = -1;
    int m_duration = 0;
    qreal m_offset = 0;
    EContainer *m_links;
    QVariantList m_items;
    bool m_marker = true;
    QVariantAnimation m_scroll;
    QList<ETextButton *> m_buttons;
    bool m_selectScrollTop = false;
    QPointer<QScrollArea> m_target;
    QList<QPointer<QWidget>> m_targets;
    Qt::Orientation m_direction = Qt::Vertical;
    QString m_type              = QStringLiteral("default");
    QHash<int, QPointer<QWidget>> m_customItems;
};
class EBacktop : public EButton
{
    Q_OBJECT
    Q_PROPERTY(int duration READ duration WRITE setDuration)
    Q_PROPERTY(qreal visibilityHeight READ visibilityHeight WRITE setVisibilityHeight)

public:
    ~EBacktop() override;
    explicit EBacktop(QWidget *parent = nullptr);

    bool scrollToTop();
    int duration() const;
    void setDuration(int duration);
    qreal visibilityHeight() const;
    void setTarget(QScrollArea *area);
    void setVisibilityHeight(qreal height);

private:
    void refreshVisibility();

    int m_duration = 250;
    QVariantAnimation m_scroll;
    QPointer<QScrollArea> m_target;
    qreal m_visibilityHeight = 200;
};
class EAffix : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(bool fixed READ fixed NOTIFY changed)
    Q_PROPERTY(qreal offset READ offset WRITE setOffset)
    Q_PROPERTY(bool teleported READ teleported WRITE setTeleported)
public:
    ~EAffix() override;
    explicit EAffix(QWidget *parent = nullptr);

    void updateRoot();
    bool fixed() const;
    qreal offset() const;
    bool teleported() const;
    Qt::Edge position() const;
    QScrollArea *target() const;
    void setOffset(qreal offset);
    QSize sizeHint() const override;
    void setAppendTo(QWidget *parent);
    void setPosition(Qt::Edge position);
    void setTarget(QScrollArea *target);
    void setTeleported(bool teleported);
    void attach(QScrollArea *area, int top = 0);
    void addWidget(QWidget *widget, int stretch = 0);

signals:
    void changed(bool fixed);
    void scrolled(int top, bool fixed);

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void watchAppendTo();
    void updatePosition();

    qreal m_offset    = 0;
    bool m_fixed      = false;
    bool m_updating   = false;
    bool m_teleported = false;
    QPointer<EContainer> m_host;
    QPointer<QWidget> m_appendTo;
    QPointer<QScrollArea> m_target;
    Qt::Edge m_position = Qt::TopEdge;
    QMetaObject::Connection m_targetDestroyed;
    QMetaObject::Connection m_appendToDestroyed;
};
class EWizard : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(bool busy READ busy)
    Q_PROPERTY(bool complete READ complete)
    Q_PROPERTY(bool lazy READ lazy WRITE setLazy)
    Q_PROPERTY(int currentIndex READ current WRITE setCurrent NOTIFY changed)
public:
    explicit EWizard(QWidget *parent = nullptr);

    bool next();
    void reset();
    void cancel();
    bool finish();
    bool previous();
    bool busy() const;
    bool lazy() const;
    int current() const;
    bool hasNext() const;
    bool complete() const;
    void setLazy(bool lazy);
    bool hasPrevious() const;
    bool navigate(int index);
    bool setCurrent(int index);
    QWidget *currentPage() const;
    void setAllowJump(bool allow);
    QSize sizeHint() const override;
    void setShowCancel(bool visible);
    void setNextText(const QString &text);
    void setFinishText(const QString &text);
    void setModel(const QVariantList &model);
    void setPreviousText(const QString &text);
    void setPageDisabled(int index, bool disabled);
    void addPage(const QString &title, QWidget *page);
    void setValidator(std::function<bool(int)> validator);
    void setBeforeLeave(std::function<bool(int, int)> handler);
    void addPageFactory(const QString &title, std::function<QWidget *(QWidget *)> factory);
    void setAsyncBeforeLeave(std::function<void(int, int, std::function<void(bool)>)> handler);

signals:
    void canceled();
    void finished();
    void completed();
    void changed(int index);
    void navigationRejected(int index, const QString &reason);

protected:
    void changeEvent(QEvent *event) override;

private:
    void refresh();
    void ensurePage(int index);
    int adjacent(int index, int direction) const;
    bool commit(int index, quint64 revision, bool allowed);

    EButton *m_next;
    ESteps *m_steps;
    EButton *m_cancel;
    int m_current = -1;
    bool m_lazy   = true;
    QString m_nextText;
    bool m_busy = false;
    EButton *m_previous;
    QString m_finishText;
    QVariantList m_model;
    QString m_previousText;
    quint64 m_revision = 0;
    bool m_complete    = false;
    QStackedWidget *m_stack;
    bool m_allowJump = false;
    QHash<int, QPointer<QWidget>> m_contents;
    std::function<bool(int, int)> m_beforeLeave;
    QHash<int, std::function<QWidget *(QWidget *)>> m_factories;
    std::function<void(int, int, std::function<void(bool)>)> m_asyncBeforeLeave;
};
class ECommandPalette : public QDialog
{
    Q_OBJECT
    Q_PROPERTY(QString query READ query WRITE setQuery)
    Q_PROPERTY(int visibleRows READ visibleRows WRITE setVisibleRows)
    Q_PROPERTY(int currentIndex READ currentIndex WRITE setCurrentIndex)
    Q_PROPERTY(bool closeOnTrigger READ closeOnTrigger WRITE setCloseOnTrigger)
public:
    ~ECommandPalette() override;
    explicit ECommandPalette(QWidget *parent = nullptr);

    QString query() const;
    void resetSelection();
    bool trigger(int index);
    int visibleRows() const;
    int currentIndex() const;
    bool closeOnTrigger() const;
    void setVisibleRows(int rows);
    QKeySequence shortcut() const;
    QLineEdit *searchInput() const;
    void setCurrentIndex(int index);
    bool moveSelection(int direction);
    QVariantList filteredItems() const;
    void setCloseOnTrigger(bool close);
    void setQuery(const QString &query);
    void setModel(const QVariantList &commands);
    void setPlaceholderText(const QString &text);
    void setCommands(const QVariantList &commands);
    void setShortcut(const QKeySequence &shortcut);
    void setCommandHandler(std::function<void(const QVariant &)> handler);

signals:
    void selected(const QVariant &key);
    void failed(const QString &message);
    void command(const QVariant &value, const QVariant &item);

protected:
    void changeEvent(QEvent *event) override;
    void hideEvent(QHideEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void filter();
    void arrange();
    void refreshStyle();

    QLabel *m_empty;
    QListWidget *m_list;
    QLineEdit *m_search;
    EScrollbar *m_scroll;
    int m_visibleRows = 8;
    QVariantList m_commands;
    QVariantList m_filtered;
    QPointer<QWidget> m_overlay;
    bool m_closeOnTrigger = true;
    QPointer<QObject> m_shortcut;
    QHash<int, QPointer<QObject>> m_actions;
    std::function<void(const QVariant &)> m_handler;
};
}
