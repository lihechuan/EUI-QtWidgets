#pragma once

#include <QSet>
#include <QHash>
#include <QTimer>
#include <QDialog>
#include <QWidget>
#include <QPointer>
#include <QBitArray>
#include <QDateTime>
#include <QLineEdit>
#include <functional>
#include <QListWidget>
#include <QTreeWidget>
#include <QProgressBar>
#include <QTableWidget>
#include <QPlainTextEdit>
#include <QStackedWidget>
#include <QCalendarWidget>
#include <QPersistentModelIndex>

#include "../basic/EBasic.h"
#include "../layout/ELayout.h"
#include "../form/EFormControls.h"

class QGridLayout;
class QPropertyAnimation;
class QGraphicsBlurEffect;
class QGraphicsOpacityEffect;
class QParallelAnimationGroup;
class QNetworkReply;
class QNetworkAccessManager;

namespace EUI
{
using ETableTooltipFormatter = std::function<QString(const QVariantMap &)>;
class EEmpty;
class EAvatar;
class ELoading;
class EImageViewer;

class ETag : public EText
{
    Q_OBJECT
    Q_PROPERTY(bool hit READ hit WRITE setHit)
    Q_PROPERTY(bool round READ round WRITE setRound)
    Q_PROPERTY(QString effect READ effect WRITE setEffect)
    Q_PROPERTY(bool checked READ checked WRITE setChecked)
    Q_PROPERTY(bool closable READ closable WRITE setClosable)
    Q_PROPERTY(bool checkable READ checkable WRITE setCheckable)
    Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource)
    Q_PROPERTY(QString avatarSource READ avatarSource WRITE setAvatarSource)

public:
    explicit ETag(QWidget *parent = nullptr);

    bool hit() const;
    bool round() const;
    bool checked() const;
    bool closable() const;
    void setHit(bool hit);
    bool checkable() const;
    QString effect() const;
    int iconSource() const;
    void setSize(ESize size);
    void setRound(bool round);
    QString avatarSource() const;
    void setChecked(bool checked);
    void setIconSource(int source);
    void setClosable(bool closable);
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    void setCheckable(bool checkable);
    void setColor(const QColor &color);
    void setEffect(const QString &effect);
    void setAvatarSource(const QString &source);

signals:
    void closed();
    void clicked();
    void changed(bool checked);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    friend class EInputTag;

    QSizeF implicitSize() const;

    QColor m_color;
    EText *m_label;
    bool m_hit       = false;
    int m_iconSource = 0;
    bool m_round     = false;
    ETextButton *m_close;
    QString m_avatarSource;
    bool m_checked   = false;
    bool m_closable  = false;
    bool m_checkable = false;
    QPointer<EAvatar> m_avatar;
    ESize m_size     = ESize::Medium;
    EStyle m_style   = EStyle::Primary;
    QString m_effect = QStringLiteral("light");
};
class EBadge : public QWidget
{
    Q_OBJECT

public:
    ~EBadge() override;
    explicit EBadge(QWidget *parent = nullptr);

    void setDot(bool dot);
    bool badgeVisible() const;
    void setShowZero(bool show);
    QString displayValue() const;
    void setMaximum(int maximum);
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    void setBadgeHidden(bool hidden);
    void setContent(QWidget *content);
    void setColor(const QColor &color);
    void setBadgeWidget(QWidget *widget);
    void setValue(const QVariant &value);
    void setOffset(const QPointF &offset);

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    friend class EContainer;

    void refreshIndicator();
    void drawIndicator(QPainter &painter) const;
    void drawOverflow(QPainter &painter, QWidget *host) const;
    void replaceContent(QPointer<QWidget> &slot, QWidget *widget);

    QColor m_color;
    QPointF m_offset;
    QVariant m_value;
    bool m_dot    = false;
    int m_maximum = 99;
    QWidget *m_badgeHost;
    bool m_hidden = false;
    QSizeF m_indicatorSize;
    bool m_showZero = false;
    QPointF m_indicatorOffset;
    QPointer<QWidget> m_content;
    QPointer<QWidget> m_indicator;
    QPointer<QWidget> m_badgeWidget;
    EStyle m_style = EStyle::Danger;
    QGraphicsOpacityEffect *m_badgeOpacity;
};
class EChip : public ETag
{
    Q_OBJECT

public:
    explicit EChip(QWidget *parent = nullptr);

signals:
    void removed();
};
class ECard : public EContainer
{
    Q_OBJECT

public:
    explicit ECard(QWidget *parent = nullptr);

    QString shadow() const;
    QSize sizeHint() const override;
    void setTitle(const QString &title);
    void setFooter(const QString &footer);
    void setFooterWidget(QWidget *widget);
    void setHeader(const QString &header);
    void setHeaderWidget(QWidget *widget);
    void setShadow(const QString &shadow);
    void addWidget(QWidget *widget, int stretch = 0);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void refreshShadow();
    void refreshSections();

    QLabel *m_title;
    QLabel *m_footer;
    EContainer *m_body;
    QPointer<QWidget> m_footerWidget;
    QPointer<QWidget> m_headerWidget;
    QString m_shadow = QStringLiteral("never");
};
class EAvatar : public QLabel
{
    Q_OBJECT
    Q_PROPERTY(QString alt READ alt WRITE setAlt)
    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(QString source READ source WRITE setSource)
    Q_PROPERTY(QString srcset READ srcset WRITE setSrcset)
    Q_PROPERTY(QString effectiveSource READ effectiveSource)
    Q_PROPERTY(bool loaded READ loaded NOTIFY loadedChanged)
    Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)

public:
    enum FillMode
    {
        Stretch,
        PreserveAspectFit,
        PreserveAspectCrop
    };
    Q_ENUM(FillMode)

    explicit EAvatar(QWidget *parent = nullptr);

    QString alt() const;
    bool loaded() const;
    bool loading() const;
    QString text() const;
    QString shape() const;
    int avatarSize() const;
    int iconSource() const;
    QString source() const;
    QString srcset() const;
    FillMode fillMode() const;
    void setAvatarSize(int size);
    QColor backgroundColor() const;
    void setIconSource(int source);
    QString effectiveSource() const;
    void setAlt(const QString &alt);
    void setFillMode(FillMode mode);
    QSize sizeHint() const override;
    void setName(const QString &name);
    void setText(const QString &text);
    void setShape(const QString &shape);
    void setSource(const QString &source);
    void setSrcset(const QString &srcset);
    void setFallbackWidget(QWidget *widget);
    void setBackgroundColor(const QColor &color);

signals:
    void loadError();
    void contentChanged();
    void loadedChanged(bool loaded);
    void loadingChanged(bool loading);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void reload();
    void syncContents();
    QString sourceForDensity() const;

    QString m_alt;
    QString m_name;
    QPixmap m_image;
    int m_size = 40;
    QString m_source;
    QString m_srcset;
    QColor m_background;
    QString m_effective;
    int m_iconSource = 0;
    bool m_loading   = false;
    EText *m_label   = nullptr;
    QPointer<QWidget> m_fallback;
    QPointer<QNetworkReply> m_reply;
    QPointer<QWidget> m_fallbackLayer;
    FillMode m_fillMode              = PreserveAspectCrop;
    QNetworkAccessManager *m_network = nullptr;
    QString m_shape                  = QStringLiteral("circle");
};
class EAvatarGroup : public ESpace
{
    Q_OBJECT
    Q_PROPERTY(int count READ count)
    Q_PROPERTY(int collapsedCount READ collapsedCount)
    Q_PROPERTY(bool collapseAvatars READ collapseAvatars WRITE setCollapseAvatars)
    Q_PROPERTY(bool collapseAvatarsTooltip READ collapseAvatarsTooltip WRITE setCollapseAvatarsTooltip)

public:
    explicit EAvatarGroup(QWidget *parent = nullptr);

    int count() const;
    bool openCollapsed();
    void closeCollapsed();
    int collapsedCount() const;
    bool collapseAvatars() const;
    void setAvatarSize(int size);
    void setOverlap(int overlap);
    QSize sizeHint() const override;
    QList<EAvatar *> avatars() const;
    bool collapseAvatarsTooltip() const;
    void setShape(const QString &shape);
    void setCollapseAvatars(bool collapse);
    void setMaxCollapseAvatars(int maximum);
    void setNames(const QStringList &names);
    void setCollapseAvatarsTooltip(bool enabled);
    void addWidget(QWidget *widget, int stretch = 0);

protected:
    bool event(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void syncAvatars();
    void refreshPopup();
    void positionAvatars();
    void syncPopup(bool reposition = false);

    QTimer m_close;
    int m_maximum      = 3;
    int m_overlap      = 8;
    int m_avatarSize   = 40;
    bool m_tooltip     = false;
    bool m_collapse    = false;
    EAvatar *m_more    = nullptr;
    QFrame *m_popup    = nullptr;
    QString m_shape    = "circle";
    bool m_syncPending = false;
    QList<QPointer<EAvatar>> m_avatars;
};
class EPagination;
class EFormItem;
class ETable : public QTableWidget
{
    Q_OBJECT
    Q_PROPERTY(bool validating READ validating NOTIFY validatingChanged)
    Q_PROPERTY(int currentPage READ page WRITE setPage NOTIFY pageChanged)
    Q_PROPERTY(QVariantList rows READ rows WRITE setRows NOTIFY rowsChanged)
    Q_PROPERTY(bool loading READ loading WRITE setLoading NOTIFY loadingChanged)
    Q_PROPERTY(QVariantList selectionKeys READ selectionKeys WRITE setSelectionKeys NOTIFY selectionKeysChanged)

public:
    explicit ETable(QWidget *parent = nullptr);

    bool redo();
    bool undo();
    void clearSort();
    int page() const;
    void cancelEdit();
    bool commitEdit();
    void revertData();
    int total() const;
    void clearFilter();
    void resetSource();
    bool canRedo() const;
    bool canUndo() const;
    void clearValidate();
    bool loading() const;
    int pageSize() const;
    bool pasteCellArea();
    bool editable() const;
    int pageCount() const;
    bool setPage(int page);
    bool validating() const;
    void clearRowSelection();
    void setTotal(int total);
    QString emptyText() const;
    bool removeSelectedRows();
    QVariantList rows() const;
    bool toggleAllSelection();
    void setLazy(bool enabled);
    void setPageSize(int size);
    QVariantList sorts() const;
    QVariantMap filters() const;
    QVariantMap cellArea() const;
    void setStripe(bool enabled);
    void setLoading(bool loading);
    void setRowHeight(int height);
    QString tooltipEffect() const;
    QVariant currentRowKey() const;
    bool moveRow(int from, int to);
    QVariantMap saveLayout() const;
    void setEditable(bool editable);
    void setHistoryLimit(int count);
    void setMultiSort(bool enabled);
    QSize sizeHint() const override;
    QVariantList displayRows() const;
    QVariantMap getRecordset() const;
    void setHeaderHeight(int height);
    void setKeepSource(bool enabled);
    void setPagination(bool enabled);
    using QTableWidget::setRowHeight;
    void setShowFooter(bool visible);
    void setShowHeader(bool visible);
    void setTypingEdit(bool enabled);
    bool showOverflowTooltip() const;
    bool moveColumn(int from, int to);
    QVariantList selectedRows() const;
    void setShowSummary(bool visible);
    void setShowToolbar(bool visible);
    QString columnSettingsText() const;
    QVariantMap currentRowData() const;
    QVariantList processedRows() const;
    QVariantList selectionKeys() const;
    void setRowDraggable(bool enabled);
    void setRowKey(const QString &key);
    QVariantMap tooltipOptions() const;
    QVariantList visibleColumns() const;
    void setRangeSelection(bool enabled);
    void setVirtualColumns(bool enabled);
    bool toggleGroup(const QString &key);
    EPagination *paginationWidget() const;
    void setColumnDraggable(bool enabled);
    void setLayoutKey(const QString &key);
    bool setRadioRow(const QVariant &key);
    QVariantList validationErrors() const;
    QVariantList columnDefinitions() const;
    QString copyCellArea(bool cut = false);
    void setDefaultExpandAll(bool enabled);
    void setEmptyText(const QString &text);
    void setRows(const QVariantList &rows);
    void setSelectionReserve(bool enabled);
    void setShowOverflowTooltip(bool show);
    bool pasteCellArea(const QString &text);
    void setBorderMode(const QString &mode);
    bool setCurrentRow(const QVariant &key);
    void setKeyboardNavigation(bool enabled);
    void setShowColumnSettings(bool visible);
    bool setSorts(const QVariantList &sorts);
    void setSummaryText(const QString &text);
    bool removeRows(const QVariantList &keys);
    void setQueryForm(const QVariantMap &form);
    void setEditRules(const QVariantMap &rules);
    void setTreeProps(const QVariantMap &props);
    bool fillCellArea(const QVariantMap &source);
    void setFooterData(const QVariantList &rows);
    void setTooltipEffect(const QString &effect);
    bool toggleRowSelection(const QVariant &key);
    bool isRowSelected(const QVariant &key) const;
    void setEditConfig(const QVariantMap &config);
    void setGroupFields(const QStringList &fields);
    void setMergeCells(const QVariantList &merges);
    void setProxyConfig(const QVariantMap &config);
    void setColumnSettingsText(const QString &text);
    void setExpandRowKeys(const QVariantList &keys);
    void setSelectionKeys(const QVariantList &keys);
    bool resizeColumn(const QString &key, int width);
    bool restoreLayout(const QVariantMap &layout = {});
    void setTooltipOptions(const QVariantMap &options);
    void setMergeFooterCells(const QVariantList &merges);
    void setColumnDefinitions(const QVariantList &columns);
    bool validate(std::function<void(bool)> callback = {});
    bool setColumnVisible(const QString &key, bool visible);
    QString exportText(const QVariantMap &options = {}) const;
    bool insertRows(const QVariantList &rows, int position = 0);
    bool toggleRowExpansion(const QVariant &key, bool expanded);
    bool navigateCell(int rows, int columns, bool extend = false);
    void setFilter(const QString &key, const QVariantList &values);
    bool importData(const QUrl &url, const QVariantMap &options = {});
    bool importText(const QString &text, const QVariantMap &options = {});
    bool printData(const QUrl &url, const QVariantMap &options = {}) const;
    bool sort(const QString &property, const QString &order = "ascending");
    bool exportData(const QUrl &url, const QVariantMap &options = {}) const;
    void setColumns(const QStringList &keys, const QStringList &labels = {});
    bool updateKeyChildren(const QVariant &key, const QVariantList &children);
    void setColumnDelegate(const QString &key, QAbstractItemDelegate *delegate);
    void setRowSelectable(std::function<bool(const QVariantMap &, int)> method);
    void setRowStyle(std::function<QVariantMap(const QVariantMap &, int)> method);
    bool selectCell(int row, int column, bool extend = false, bool append = false);
    void setTooltipFormatter(std::function<QString(const QVariantMap &)> formatter);
    QVariantList findCells(const QString &query, const QVariantMap &options = {}) const;
    void setParser(const QString &key, std::function<QVariant(const QVariant &)> method);
    bool commitProxy(const QString &action = "query", const QVariantMap &parameters = {});
    void setExpandFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);
    bool toggleRowSelection(const QVariant &key, bool selected, bool ignoreSelectable = false);
    bool editCell(const QVariant &row, const QString &property, const QVariant &initialValue = {});
    void setSpanMethod(std::function<QSize(const QVariantMap &, const QVariantMap &, int, int)> method);
    bool replaceCells(const QString &query, const QString &replacement, const QVariantMap &options = {});
    void setFooterMethod(std::function<QVariantList(const QVariantList &, const QVariantList &)> method);
    void setSummaryMethod(std::function<QVariantList(const QVariantList &, const QVariantList &)> method);
    void setTooltipFormatter(const QString &column, std::function<QString(const QVariantMap &)> formatter);
    void setCellStyle(std::function<QVariantMap(const QVariantMap &, const QVariantMap &, int, int)> method);
    void setFilterMethod(const QString &key, std::function<bool(const QVariant &, const QVariantMap &)> method);
    void setSortMethod(const QString &key, std::function<int(const QVariantMap &, const QVariantMap &)> method);
    void setFormatter(const QString &key, std::function<QString(const QVariant &, const QVariantMap &, int)> method);
    bool setCellValue(const QVariant &row, const QString &property, const QVariant &value, bool validateValue = true);
    QVariant aggregate(const QString &property, const QString &method = "sum", const QVariantList &records = {}) const;
    QVariantList
    chartData(const QString &labelField, const QString &valueField, const QVariantList &records = {}) const;
    void
    setQuery(std::function<void(const QVariantMap &, std::function<void(const QVariant &, const QString &)>)> method);
    void setLoad(
        std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString &)>)> method);
    void setCellFactory(const QString &key,
                        std::function<QWidget *(const QVariantMap &, const QVariantMap &, QWidget *)> factory);
    void setProxyAction(const QString &action,
                        std::function<void(const QVariantMap &, std::function<void(bool, const QString &)>)> method);
    QVariantMap pivot(const QStringList &rowFields,
                      const QString &columnField,
                      const QString &valueField,
                      const QString &method = "sum") const;
    bool setCells(const QVariantList &changes,
                  std::function<void(bool)> callback = {},
                  const QString &action              = "edit",
                  bool validateValues                = true);
    void setCellValidator(
        const QString &key,
        std::function<void(const QVariant &, const QVariantMap &, std::function<void(const QString &)>)> method);

signals:
    void rowsChanged();
    void pageChanged(int page);
    void selectionKeysChanged();
    void loadingChanged(bool loading);
    void rowReordered(int from, int to);
    void columnReordered(int from, int to);
    void validatingChanged(bool validating);
    void radioChange(const QVariantMap &row);
    void sortChange(const QVariantList &sorts);
    void queryCompleted(const QVariant &result);
    void filterChange(const QVariantMap &filters);
    void headerClicked(const QVariantMap &column);
    void selectAll(const QVariantList &selection);
    void headerContextMenu(const QVariantMap &column);
    void rowClicked(const QVariantMap &row, int index);
    void cellAreaChangedByUser(const QVariantMap &area);
    void selectionChange(const QVariantList &selection);
    void rowContextMenu(const QVariantMap &row, int index);
    void expandChange(const QVariantMap &row, bool expanded);
    void rowDoubleClicked(const QVariantMap &row, int index);
    void columnVisibilityChanged(const QString &key, bool visible);
    void edited(int row, const QString &key, const QVariant &value);
    void sortChanged(const QString &property, const QString &order);
    void validationFinished(bool valid, const QVariantList &errors);
    void dataChange(const QVariantList &rows, const QString &action);
    void editStarted(const QVariantMap &row, const QVariantMap &column);
    void operationFailed(const QString &action, const QString &message);
    void menuCommand(const QString &command, const QVariantMap &context);
    void currentChange(const QVariantMap &row, const QVariantMap &oldRow);
    void headerDragend(int newWidth, int oldWidth, const QVariantMap &column);
    void cellClicked(const QVariantMap &row, const QVariantMap &column, int index);
    void cellMouseLeft(const QVariantMap &row, const QVariantMap &column, int index);
    void cellContextMenu(const QVariantMap &row, const QVariantMap &column, int index);
    void editClosed(const QVariantMap &row, const QVariantMap &column, bool committed);
    void cellMouseEntered(const QVariantMap &row, const QVariantMap &column, int index);
    void cellDoubleClicked(const QVariantMap &row, const QVariantMap &column, int index);
    void cellValueChanged(const QVariantMap &row, const QVariantMap &column, const QVariant &value);

protected:
    void updateGeometries() override;
    void leaveEvent(QEvent *event) override;
    void changeEvent(QEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    bool viewportEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void startDrag(Qt::DropActions actions) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void render();
    void arrange();
    void rebuild();
    void syncToolbar();
    void materialize();
    void renderFooter();
    void createToolbar();
    bool clearCellArea();
    void syncSelection();
    void insertEmptyRow();
    void rebuildColumns();
    void hideCellTooltip();
    void syncFrozenColumns();
    int toolbarHeight() const;
    void scheduleMaterialize();
    void updateHeaderSelection();
    void record(const QString &action);
    bool loadRow(const QVariantMap &entry);
    void populateCell(int row, int column);
    void paintFooter(QPainter &painter) const;
    QVariantMap entry(const QVariant &key) const;
    bool selectable(const QVariantMap &entry) const;
    QVariantMap definition(const QString &key) const;
    QVariant keyForRow(const QVariantMap &row, int index) const;
    QString columnKey(const QVariantMap &column, int index = 0) const;
    bool canEdit(const QVariantMap &entry, const QVariantMap &column) const;
    void showCellTooltip(const QPoint &position, QTableView *view = nullptr);
    QVariant converted(const QVariantMap &column, const QVariant &value) const;
    void apply(const QVariantList &rows, const QString &action, bool history = true);
    void runValidation(const QVariantList &changes, std::function<void(bool)> callback);
    void validateNext(int index, quint64 revision, const QVariantList &changes, std::function<void(bool)> callback);
    bool changeRow(QVariantList &rows, const QVariantList &path, const QString &property, const QVariant &value) const;

    int m_page  = 1;
    int m_total = 0;
    QVariant m_radio;
    QString m_rowKey;
    QString m_sumText;
    QVariantMap m_area;
    QVariant m_current;
    int m_dragRow = -1;
    QWidget *m_toolbar;
    int m_hoverRow = -1;
    QString m_layoutKey;
    bool m_lazy    = false;
    int m_pageSize = 10;
    QVariantList m_rows;
    EPagination *m_pager;
    bool m_range    = false;
    int m_rowHeight = 44;
    QVariantList m_sorts;
    QVariantMap m_widths;
    QVariantMap m_editing;
    QVariantList m_errors;
    QVariantMap m_filters;
    QVariantList m_footer;
    QVariantList m_leaves;
    QVariantList m_merges;
    QVariantList m_source;
    int m_treeColumn = -1;
    int m_footerRows = 0;
    bool m_typing    = false;
    QVariantList m_allRows;
    QVariantList m_columns;
    QVariantList m_display;
    int m_hoverColumn  = -1;
    bool m_loading     = false;
    bool m_reserve     = false;
    quint64 m_revision = 0;
    QVariantMap m_editRules;
    bool m_editable    = false;
    int m_expandColumn = -1;
    QVariantList m_expanded;
    int m_headerHeight = 44;
    bool m_keyboard    = false;
    QVariantMap m_queryForm;
    QVariantMap m_treeProps;
    bool m_arranging = false;
    QVariantMap m_editConfig;
    bool m_expandAll = false;
    QTableView *m_frozenLeft;
    int m_historyLimit   = 100;
    bool m_largeMode     = false;
    quint64 m_loadSerial = 0;
    bool m_multiSort     = false;
    QVariantList m_processed;
    QVariantList m_selection;
    QStringList m_columnOrder;
    QTableView *m_frozenRight;
    QStringList m_groupFields;
    bool m_keepSource = false;
    bool m_pagination = false;
    QVariantMap m_proxyConfig;
    bool m_rebuilding = false;
    QList<QVariantMap> m_redo;
    bool m_showFooter = false;
    QList<QVariantMap> m_undo;
    bool m_validating = false;
    QSet<QString> m_loadedKeys;
    bool m_showSummary = false;
    bool m_showToolbar = false;
    QVariantList m_footerMerges;
    QVariantList m_headerGroups;
    QStringList m_hiddenColumns;
    quint64 m_queryRevision = 0;
    bool m_rowDraggable     = false;
    bool m_showSettings     = false;
    QPointer<EEmpty> m_emptyView;
    QSet<quint64> m_materialized;
    bool m_materializing  = false;
    bool m_virtualColumns = true;
    QVariantList m_selectionCache;
    QVariantList m_visibleColumns;
    bool m_columnDraggable = false;
    QPointer<QWidget> m_cellTooltip;
    QSet<QString> m_collapsedGroups;
    quint64 m_validationRevision = 0;
    bool m_materializePending    = false;
    QPointer<QWidget> m_tooltipAnchor;
    QHash<QString, quint64> m_pendingLoads;
    QList<QPointer<EFormItem>> m_validationItems;
    std::function<bool(const QVariantMap &, int)> m_selectable;
    std::function<QVariantMap(const QVariantMap &, int)> m_rowStyle;
    QHash<QString, std::function<QVariant(const QVariant &)>> m_parsers;
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_expandFactory;
    QMap<QString, std::function<QString(const QVariantMap &)>> m_tooltipFormatters;
    std::function<QSize(const QVariantMap &, const QVariantMap &, int, int)> m_spanMethod;
    std::function<QVariantList(const QVariantList &, const QVariantList &)> m_footerMethod;
    std::function<QVariantList(const QVariantList &, const QVariantList &)> m_summaryMethod;
    std::function<QVariantMap(const QVariantMap &, const QVariantMap &, int, int)> m_cellStyle;
    QHash<QString, std::function<bool(const QVariant &, const QVariantMap &)>> m_filterMethods;
    QHash<QString, std::function<int(const QVariantMap &, const QVariantMap &)>> m_sortMethods;
    QHash<QString, std::function<QString(const QVariant &, const QVariantMap &, int)>> m_formatters;
    std::function<void(const QVariantMap &, std::function<void(const QVariant &, const QString &)>)> m_query;
    std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString &)>)> m_load;
    QHash<QString, std::function<QWidget *(const QVariantMap &, const QVariantMap &, QWidget *)>> m_cellFactories;
    QHash<QString, std::function<void(const QVariantMap &, std::function<void(bool, const QString &)>)>> m_proxyActions;
    QHash<QString, std::function<void(const QVariant &, const QVariantMap &, std::function<void(const QString &)>)>>
        m_validators;
};
class ETree : public QTreeWidget
{
    Q_OBJECT
    Q_PROPERTY(bool lazy READ lazy WRITE setLazy)
    Q_PROPERTY(QVariantList nodes READ nodes WRITE setNodes NOTIFY nodesChanged)
    Q_PROPERTY(QString currentKey READ currentKey WRITE setCurrentKey NOTIFY currentKeyChanged)
    Q_PROPERTY(QVariantList checkedKeys READ checkedKeys WRITE setCheckedKeys NOTIFY checkedKeysChanged)
    Q_PROPERTY(QVariantList expandedKeys READ expandedKeys WRITE setExpandedKeys NOTIFY expandedKeysChanged)

public:
    explicit ETree(QWidget *parent = nullptr);

    bool lazy() const;
    QString nodeKey() const;
    QString emptyText() const;
    bool checkStrictly() const;
    QString currentKey() const;
    QVariantList nodes() const;
    void setLazy(bool enabled);
    void setItemHeight(int height);
    QSize sizeHint() const override;
    QVariantMap currentNode() const;
    void setAccordion(bool enabled);
    void setDraggable(bool enabled);
    QVariantList checkedKeys() const;
    bool remove(const QVariant &key);
    bool select(const QVariant &key);
    bool toggle(const QVariant &key);
    QVariantList expandedKeys() const;
    void filter(const QString &value);
    void setCheckable(bool checkable);
    void setShowCheckbox(bool visible);
    bool clickNode(const QVariant &key);
    void setCheckStrictly(bool enabled);
    QVariantList halfCheckedKeys() const;
    void setNodeKey(const QString &role);
    void setAutoExpandParent(bool enabled);
    void setCheckOnClickLeaf(bool enabled);
    void setCheckOnClickNode(bool enabled);
    void setDefaultExpandAll(bool enabled);
    void setEmptyText(const QString &text);
    void setHighlightCurrent(bool enabled);
    void setExpandOnClickNode(bool enabled);
    void setProps(const QVariantMap &props);
    QVariantList getHalfCheckedNodes() const;
    void setNodes(const QVariantList &nodes);
    bool isChecked(const QVariant &key) const;
    bool isLoading(const QVariant &key) const;
    bool isExpanded(const QVariant &key) const;
    bool isHalfChecked(const QVariant &key) const;
    void setCheckedKeys(const QVariantList &keys);
    QVariantMap getNode(const QVariant &key) const;
    void setExpandedKeys(const QVariantList &keys);
    bool loadNode(const QVariant &key = QVariant());
    bool setCheckedNodes(const QVariantList &nodes);
    bool setExpanded(const QVariant &key, bool expanded);
    void setNodeDelegate(QAbstractItemDelegate *delegate);
    QVariantList getCheckedKeys(bool leafOnly = false) const;
    bool setCheckedKeys(const QVariantList &keys, bool leafOnly);
    bool setCurrentKey(const QString &key, bool expandParents = true);
    void setAllowDrag(std::function<bool(const QVariantMap &)> method);
    bool insertAfter(const QVariantMap &node, const QVariant &reference);
    bool insertBefore(const QVariantMap &node, const QVariant &reference);
    bool setChecked(const QVariant &key, bool checked, bool deep = false);
    bool setCurrentNode(const QVariantMap &node, bool expandParents = true);
    bool updateKeyChildren(const QVariant &key, const QVariantList &children);
    bool append(const QVariantMap &node, const QVariant &parentKey = QVariant());
    bool moveNode(const QVariant &key, const QVariant &target, const QString &position);
    bool canDrop(const QVariant &key, const QVariant &target, const QString &position) const;
    QVariantList getCheckedNodes(bool leafOnly = false, bool includeHalfChecked = false) const;
    void setFilterNodeMethod(std::function<bool(const QString &, const QVariantMap &)> method);
    void setNodeOption(const QString &name, std::function<QVariant(const QVariantMap &)> method);
    void setAllowDrop(std::function<bool(const QVariantMap &, const QVariantMap &, const QString &)> method);
    void setLoad(
        std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString &)>)> method);

signals:
    void nodesChanged();
    void checkedKeysChanged();
    void expandedKeysChanged();
    void currentKeyChanged(const QString &key);
    void nodeDragStarted(const QVariantMap &node);
    void nodeExpanded(const QString &key, bool expanded);
    void loadFailed(const QVariantMap &node, const QString &error);
    void nodeSelected(const QVariantMap &node, const QString &key);
    void checked(const QVariantMap &node, const QVariantMap &state);
    void currentChanged(const QVariantMap &node, const QString &key);
    void nodeDragLeft(const QVariantMap &node, const QVariantMap &target);
    void nodeDragOver(const QVariantMap &node, const QVariantMap &target);
    void nodeDragEntered(const QVariantMap &node, const QVariantMap &target);
    void checkChanged(const QVariantMap &node, bool checked, bool halfChecked);
    void nodeContextMenu(const QVariantMap &node, const QPoint &globalPosition);
    void nodeDropped(const QVariantMap &node, const QVariantMap &target, const QString &position);
    void nodeDragEnded(const QVariantMap &node, const QVariantMap &target, const QString &position);

protected:
    void dropEvent(QDropEvent *event) override;
    bool viewportEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void startDrag(Qt::DropActions actions) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragLeaveEvent(QDragLeaveEvent *event) override;
    void drawBranches(QPainter *painter, const QRect &rect, const QModelIndex &index) const override;

private:
    void rebuild();
    void syncExpanded();
    void refreshChecks();
    void refreshFilter();
    int visibleRowCount(int limit) const;
    void checksEdited(QTreeWidgetItem *item);
    QTreeWidgetItem *find(const QVariant &key) const;
    QString dropPosition(const QPoint &position) const;
    void expansionEdited(QTreeWidgetItem *item, bool expanded);
    bool changeModel(const QVariant &key, const QString &operation, const QVariant &data);
    QVariant nodeOption(const QVariantMap &node, const QString &name, const QString &fallback) const;

    QString m_filter;
    QString m_current;
    QString m_dragKey;
    bool m_lazy = false;
    QVariantMap m_props;
    QString m_dragTarget;
    QVariantList m_nodes;
    int m_itemHeight = 34;
    QString m_nativeCheck;
    bool m_strict = false;
    QVariantList m_checked;
    QSet<QString> m_loaded;
    QVariantList m_expanded;
    bool m_highlight = true;
    bool m_accordion     = false;
    bool m_autoExpand    = true;
    bool m_checkable     = false;
    bool m_draggable     = false;
    bool m_expandAll     = false;
    bool m_leafCheck     = false;
    quint64 m_loadSerial = 0;
    QString m_nodeKey    = "id";
    bool m_clickCheck    = false;
    bool m_rebuilding    = false;
    bool m_rootLoaded    = false;
    bool m_clickExpand   = false;
    bool m_pressedCheck  = false;
    QPointer<EEmpty> m_emptyView;
    QPersistentModelIndex m_pressedIndex;
    QHash<QString, quint64> m_pendingLoads;
    QHash<QString, QTreeWidgetItem *> m_items;
    std::function<bool(const QVariantMap &)> m_allowDrag;
    QHash<QString, std::function<QVariant(const QVariantMap &)>> m_options;
    std::function<bool(const QString &, const QVariantMap &)> m_filterMethod;
    std::function<bool(const QVariantMap &, const QVariantMap &, const QString &)> m_allowDrop;
    std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString &)>)> m_load;
};
class EList : public QListWidget
{
    Q_OBJECT
    Q_PROPERTY(bool loading READ loading WRITE setLoading)
    Q_PROPERTY(QString errorString READ errorString NOTIFY errorChanged)
    Q_PROPERTY(int currentPage READ page WRITE setPage NOTIFY pageChanged)
    Q_PROPERTY(QVariantList items READ modelData WRITE setModelData NOTIFY itemsChanged)

public:
    ~EList() override;
    explicit EList(QWidget *parent = nullptr);

    int page() const;
    int columns() const;
    bool sticky() const;
    bool loading() const;
    int pageSize() const;
    int pageCount() const;
    bool setPage(int page);
    bool virtualized() const;
    bool scrollTo(double top);
    void setPageSize(int size);
    using QListWidget::scrollTo;
    QString errorString() const;
    void setSplit(bool enabled);
    void setOverscan(int pixels);
    void setSticky(bool enabled);
    void setLoading(bool loading);
    void setVirtual(bool enabled);
    QVariantList modelData() const;
    void setBordered(bool enabled);
    void setItemHeight(int height);
    void setIndexOffset(int offset);
    QSize sizeHint() const override;
    void setPagination(bool enabled);
    QVariantList visibleRows() const;
    void setGroup(const QString &role);
    void setRowKey(const QString &role);
    EPagination *paginationWidget() const;
    void setFooterWidget(QWidget *widget);
    void setGrid(const QVariantMap &grid);
    void setHeaderWidget(QWidget *widget);
    void setTextRole(const QString &role);
    void setEmptyText(const QString &text);
    void setFooterText(const QString &text);
    void setHeaderText(const QString &text);
    void setItems(const QStringList &items);
    bool scrollTo(const QVariantMap &options);
    void setModelData(const QVariantList &items);
    void setGroupMethod(std::function<QVariant(const QVariant &)> method);
    void setKeyMethod(std::function<QVariant(const QVariant &, int)> method);
    void setItemFactory(std::function<QWidget *(const QVariant &, int, QWidget *)> factory);
    void setGroupTitleMethod(std::function<QString(const QVariant &, const QVariantList &)> method);
    void setGroupHeaderFactory(std::function<QWidget *(const QVariant &, const QString &, QWidget *)> factory);

signals:
    void errorChanged();
    void itemsChanged();
    void pageChanged(int page);
    void itemActivated(const QVariant &item, int sourceIndex);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void arrange();
    void rebuild();
    void refreshStyle();
    void refreshSticky();
    void refreshRowSizes();
    void refreshItemWidgets();
    void scheduleItemWidgets();
    void setSlot(QPointer<QWidget> &slot, QWidget *widget);

    int m_page = 1;
    QString m_error;
    QString m_group;
    int m_offset  = 0;
    int m_columns = 1;
    QVariantMap m_grid;
    QString m_emptyText;
    int m_pageSize = 10;
    QVariantList m_rows;
    bool m_split = true;
    QVariantList m_model;
    int m_overscan = 120;
    EPagination *m_pager;
    int m_itemHeight = 44;
    bool m_sticky    = false;
    QLabel *m_stickyLabel;
    bool m_virtual     = true;
    bool m_loading     = false;
    quint64 m_revision = 0;
    bool m_bordered    = false;
    QString m_rowKey   = "key";
    bool m_pagination  = false;
    bool m_rebuilding  = false;
    QPointer<QWidget> m_footer;
    QPointer<QWidget> m_header;
    QString m_textRole = "label";
    QPointer<QWidget> m_emptyView;
    bool m_widgetsPending = false;
    QPointer<QWidget> m_footerText;
    QPointer<QWidget> m_headerText;
    bool m_updatingWidgets = false;
    QPointer<QWidget> m_loadingView;
    QHash<int, QPointer<QWidget>> m_itemWidgets;
    std::function<QVariant(const QVariant &)> m_groupMethod;
    std::function<QVariant(const QVariant &, int)> m_keyMethod;
    std::function<QWidget *(const QVariant &, int, QWidget *)> m_factory;
    std::function<QString(const QVariant &, const QVariantList &)> m_titleMethod;
    std::function<QWidget *(const QVariant &, const QString &, QWidget *)> m_groupFactory;
};
class EListy : public EList
{
    Q_OBJECT

public:
    explicit EListy(QWidget *parent = nullptr);
};
class EListItem : public ECard
{
    Q_OBJECT
    Q_PROPERTY(bool split READ split WRITE setSplit)
    Q_PROPERTY(QString extra READ extra WRITE setExtra)
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(int itemIndex READ itemIndex WRITE setItemIndex)
    Q_PROPERTY(QVariant itemData READ itemData WRITE setItemData)
    Q_PROPERTY(QString description READ description WRITE setDescription)

public:
    explicit EListItem(QWidget *parent = nullptr);

    bool split() const;
    QString extra() const;
    int itemIndex() const;
    QString title() const;
    QVariant itemData() const;
    void setSplit(bool split);
    QString description() const;
    void setItemIndex(int index);
    void addAction(QWidget *action);
    QSize sizeHint() const override;
    void setExtra(const QString &extra);
    void setTitle(const QString &title);
    void setItemData(const QVariant &data);
    void setAvatarText(const QString &text);
    void setAvatarSource(const QString &source);
    void setDescription(const QString &description);
    void setActionsFactory(std::function<QWidget *(const QVariant &, int, QWidget *)> factory);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    friend class EContainer;

    void refreshStyle();
    void refreshLayout();
    void refreshActions();
    QSize actionSize() const;
    void refreshActionContext();
    int rowHeight(int width) const;
    int textWidth(int width) const;
    void drawOverflow(QPainter &painter, QWidget *host) const;

    QVariant m_data;
    int m_index = -1;
    ESpace *m_actions;
    EAvatar *m_avatar;
    EText *m_extraText;
    EText *m_titleText;
    bool m_split = true;
    QString m_avatarText;
    EText *m_description;
    QString m_avatarSource;
    quint64 m_revision = 0;
    bool m_titleBound = true;
    bool m_avatarBound = true;
    bool m_positioning = false;
    bool m_descriptionBound = true;
    QWidget *m_separator = nullptr;
    QPointer<QWidget> m_actionContent;
    std::function<QWidget *(const QVariant &, int, QWidget *)> m_actionsFactory;
};
class EEmpty : public QWidget
{
    Q_OBJECT

public:
    explicit EEmpty(QWidget *parent = nullptr);

    QString description() const;
    void setImageSize(int size);
    void addAction(QWidget *action);
    QSize sizeHint() const override;
    void setText(const QString &text);
    void setImage(const QString &source);
    void setImageWidget(QWidget *widget);
    void setDescription(const QString &text);
    void setDescriptionWidget(QWidget *widget);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void refreshStyle();

    int m_imageSize = 88;
    QBoxLayout *m_actions;
    QVBoxLayout *m_column;
    QString m_descriptionText;
    QPointer<QWidget> m_image;
    QPointer<QWidget> m_description;
};
class EResult : public QWidget
{
    Q_OBJECT

public:
    explicit EResult(QWidget *parent = nullptr);

    void addAction(QWidget *action);
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    void setIconWidget(QWidget *widget);
    void setTitle(const QString &title);
    void setTitleWidget(QWidget *widget);
    void setSubTitle(const QString &text);
    void setSubTitleWidget(QWidget *widget);
    void setResult(const QString &title, const QString &description, bool success = true);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void refreshStyle();

    QBoxLayout *m_actions;
    QVBoxLayout *m_column;
    QPointer<QWidget> m_icon;
    QPointer<QWidget> m_title;
    QPointer<QWidget> m_description;
    EStyle m_style = EStyle::Success;
};
class EStatusView : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(QWidget *activeView READ activeView)
    Q_PROPERTY(QString emptyText READ emptyText WRITE setEmptyText)
    Q_PROPERTY(QString errorText READ errorText WRITE setErrorText)
    Q_PROPERTY(QString retryText READ retryText WRITE setRetryText)
    Q_PROPERTY(QString stateName READ stateName WRITE setStateName)
    Q_PROPERTY(QString errorTitle READ errorTitle WRITE setErrorTitle)

public:
    enum State
    {
        Content,
        Loading,
        Empty,
        Error
    };

    explicit EStatusView(QWidget *parent = nullptr);

    State state() const;
    QString emptyText() const;
    QString errorText() const;
    QString retryText() const;
    QString stateName() const;
    QString errorTitle() const;
    QWidget *activeView() const;
    QSize sizeHint() const override;
    void setContent(QWidget *content);
    void setEmptyText(const QString &text);
    void setErrorText(const QString &text);
    void setRetryText(const QString &text);
    void setErrorTitle(const QString &text);
    void setStateName(const QString &state);
    void setState(State state, const QString &message = {});
signals:
    void retry();

protected:
    bool event(QEvent *event) override;

private:
    friend class EContainer;

    void refresh();
    void drawOverflow(QPainter &painter, QWidget *host) const;

    EEmpty *m_empty;
    EResult *m_error;
    EButton *m_retry;
    QString m_emptyText;
    QString m_errorText;
    ELoading *m_spinner;
    QString m_errorTitle;
    EText *m_loadingText;
    QWidget *m_normalView;
    QWidget *m_loadingView;
    State m_state      = Content;
    bool m_customEmpty = false;
    bool m_customRetry = false;
    QPointer<QWidget> m_content;
    bool m_customLoading    = false;
    bool m_customErrorTitle = false;
    QString m_stateName     = QStringLiteral("normal");
};
class EProgress : public QProgressBar
{
    Q_OBJECT
    Q_PROPERTY(QString displayText READ displayText)
    Q_PROPERTY(bool striped READ striped WRITE setStriped)
    Q_PROPERTY(qreal percentage READ percentage WRITE setPercentage)
    Q_PROPERTY(bool stripedFlow READ stripedFlow WRITE setStripedFlow)
    Q_PROPERTY(bool indeterminate READ indeterminate WRITE setIndeterminate)
    Q_PROPERTY(qreal progress READ progress WRITE setProgress NOTIFY progressChanged)

public:
    explicit EProgress(QWidget *parent = nullptr);

    using QProgressBar::setFormat;

    bool striped() const;
    qreal progress() const;
    qreal percentage() const;
    void setValue(int value);
    bool stripedFlow() const;
    bool indeterminate() const;
    QString displayText() const;
    void setProgress(qreal value);
    void setStriped(bool striped);
    void setDuration(int duration);
    void setStripedFlow(bool flow);
    void setStrokeWidth(int width);
    void setPercentage(qreal value);
    void setStyleType(EStyle style);
    void setTextInside(bool inside);
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    void setColor(const QColor &color);
    void setTextWidget(QWidget *widget);
    void setStatus(const QString &status);
    void setIndeterminate(bool indeterminate);
    void setStrokeLinecap(const QString &cap);
    void setColorStops(const QVariantList &stops);
    void setFormat(std::function<QString(qreal)> format);
    void drawOverflow(QPainter &painter, QWidget *host) const;
    void setColorFunction(std::function<QColor(qreal)> color);

signals:
    void progressChanged(qreal progress);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void valueUpdated();
    void refreshAnimation();

    QColor m_color;
    QTimer m_timer;
    QString m_status;
    qreal m_phase        = 0;
    qreal m_number       = 0;
    bool m_flow          = false;
    bool m_round         = true;
    QSizeF m_stripeSize;
    int m_duration       = 3000;
    int m_strokeWidth    = 6;
    bool m_striped       = false;
    bool m_realMode      = false;
    qreal m_visualValue  = 0;
    QImage m_stripeCanvas[2];
    qreal m_stripePhase  = -1;
    QVariantList m_colorStops;
    bool m_textInside    = false;
    bool m_settingReal   = false;
    bool m_indeterminate = false;
    QVariantAnimation m_animation;
    QPointer<QWidget> m_textWidget;
    EStyle m_style       = EStyle::Primary;
    std::function<QString(qreal)> m_format;
    std::function<QColor(qreal)> m_colorFunction;
};
class ECircleProgress : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal percentage READ percentage WRITE setPercentage)
    Q_PROPERTY(qreal value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit ECircleProgress(QWidget *parent = nullptr);

    qreal value() const;
    qreal percentage() const;
    void setValue(qreal value);
    QString displayText() const;
    void setDuration(int duration);
    void setShowText(bool visible);
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    void setStrokeWidth(qreal width);
    void setClockwise(bool clockwise);
    void setDashboard(bool dashboard);
    void setStartAngle(qreal degrees);
    void setColor(const QColor &color);
    void setTextWidget(QWidget *widget);
    void setPercentage(qreal percentage);
    void setShowBackground(bool visible);
    void setStatus(const QString &status);
    void setIndeterminate(bool indeterminate);
    void setStrokeLinecap(const QString &cap);
    void setColorStops(const QVariantList &stops);
    void setFormat(std::function<QString(qreal)> format);
    void setColorFunction(std::function<QColor(qreal)> color);

signals:
    void valueChanged(qreal value);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void requestCanvasPaint();

    QColor m_color;
    QTimer m_timer;
    QImage m_canvas;
    QString m_status;
    qreal m_phase         = 0;
    qreal m_value         = 0;
    int m_duration        = 3000;
    bool m_clockwise      = true;
    bool m_showText       = false;
    qreal m_startAngle    = 90;
    qreal m_strokeWidth   = 6;
    bool m_dashboard      = false;
    bool m_canvasDirty    = true;
    QVariantList m_colorStops;
    bool m_indeterminate  = false;
    bool m_showBackground = true;
    QPointer<QWidget> m_textWidget;
    EStyle m_style        = EStyle::Primary;
    Qt::PenCapStyle m_cap = Qt::RoundCap;
    std::function<QString(qreal)> m_format;
    std::function<QColor(qreal)> m_colorFunction;
};
class ESkeletonItem : public QWidget
{
    Q_OBJECT

public:
    explicit ESkeletonItem(QWidget *parent = nullptr);

    QSize sizeHint() const override;
    void setAnimated(bool animated);
    void setVariant(const QString &variant);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void refreshAnimation();

    bool m_animated   = false;
    QVariantAnimation m_animation;
    QString m_variant = QStringLiteral("text");
};
class ESkeleton : public QWidget
{
    Q_OBJECT

public:
    explicit ESkeleton(QWidget *parent = nullptr);

    bool loading() const;
    void setRows(int rows);
    void setCount(int count);
    bool displayedLoading() const;
    void setLoading(bool loading);
    QSize sizeHint() const override;
    void setAnimated(bool animated);
    void setContent(QWidget *content);
    void setTemplate(std::function<QWidget *(int, QWidget *)> factory);
    void setThrottle(int leading, int trailing, bool initialValue = true);

signals:
    void displayedLoadingChanged(bool loading);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void refreshContent();
    void scheduleLoading();
    void updateDisplayedLoading();

    QTimer m_delay;
    int m_rows      = 3;
    int m_count     = 1;
    int m_leading   = 0;
    int m_trailing  = 0;
    bool m_loading  = true;
    bool m_animated = false;
    QPointer<QWidget> m_content;
    QVariantAnimation m_animation;
    bool m_displayedLoading    = true;
    quint64 m_templateRevision = 0;
    bool m_creatingTemplate    = false;
    bool m_throttleInitialized = false;
    QList<QPointer<QWidget>> m_templates;
    std::function<QWidget *(int, QWidget *)> m_factory;
};
class EStatistic : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(bool animating READ animating)
    Q_PROPERTY(qreal displayNumber READ displayNumber)
    Q_PROPERTY(int duration READ duration WRITE setDuration)
    Q_PROPERTY(bool animated READ animated WRITE setAnimated)
    Q_PROPERTY(qreal startValue READ startValue WRITE setStartValue)

public:
    explicit EStatistic(QWidget *parent = nullptr);

    void stop();
    void tick();
    void restart();
    int duration() const;
    bool animated() const;
    bool animating() const;
    QVariant value() const;
    qreal remaining() const;
    qreal startValue() const;
    qreal displayNumber() const;
    QString displayValue() const;
    void setAnimated(bool enabled);
    void setDuration(int duration);
    void setStartValue(qreal start);
    QSize sizeHint() const override;
    void setPrecision(int precision);
    void setCountdown(bool countdown);
    void setTitle(const QString &title);
    void setTitleWidget(QWidget *widget);
    void setValue(const QVariant &value);
    void setFormat(const QString &format);
    void setPrefix(const QString &prefix);
    void setPrefixWidget(QWidget *widget);
    void setSuffix(const QString &suffix);
    void setSuffixWidget(QWidget *widget);
    void setSeparators(const QString &group, const QString &decimal);
    void setFormatter(std::function<QString(const QVariant &)> formatter);

signals:
    void finished();
    void changed(qreal remaining);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void refreshTimer();
    void refreshLayout();
    QString formatCountdown() const;
    void replaceContent(QPointer<QWidget> &slot, QWidget *widget);

    EText *m_label;
    QTimer m_timer;
    QString m_title;
    qint64 m_now = 0;
    QString m_prefix;
    QString m_suffix;
    int m_precision = 0;
    EText *m_valueLabel;
    int m_duration     = 600;
    QVariant m_value   = 0;
    quint64 m_revision = 0;
    qreal m_startValue = 0;
    bool m_animated    = false;
    bool m_finished    = false;
    bool m_countdown   = false;
    QVariantAnimation m_animation;
    QPointer<QWidget> m_titleWidget;
    QPointer<QWidget> m_prefixWidget;
    QPointer<QWidget> m_suffixWidget;
    QString m_format           = QStringLiteral("HH:mm:ss");
    QString m_groupSeparator   = QStringLiteral(",");
    QString m_decimalSeparator = QStringLiteral(".");
    std::function<QString(const QVariant &)> m_formatter;
};
class ECountdown : public EStatistic
{
    Q_OBJECT

public:
    explicit ECountdown(QWidget *parent = nullptr);

    void setDeadline(const QDateTime &deadline);

signals:
    void finish();
};
class EPagination : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int page READ page WRITE setPage NOTIFY pageChanged)
    Q_PROPERTY(int pageCount READ pageCount NOTIFY pageCountChanged)
    Q_PROPERTY(QString pageLayout READ pageLayout WRITE setPageLayout)
    Q_PROPERTY(int total READ total WRITE setTotal NOTIFY totalChanged)
    Q_PROPERTY(int currentPage READ page WRITE setPage NOTIFY pageChanged)
    Q_PROPERTY(int pageSize READ pageSize WRITE setPageSize NOTIFY pageSizeChanged)

public:
    explicit EPagination(QWidget *parent = nullptr);

    bool next();
    bool previous();
    int page() const;
    int total() const;
    int pageSize() const;
    int pageCount() const;
    int pagerCount() const;
    bool setPage(int page);
    bool showTotal() const;
    void setSize(ESize size);
    void setTotal(int total);
    QString pageLayout() const;
    QList<int> pageSizes() const;
    bool buttonBackground() const;
    int explicitPageCount() const;
    bool hideOnSinglePage() const;
    void setPagerCount(int count);
    void setPageSize(int pageSize);
    void setShowTotal(bool visible);
    QSize sizeHint() const override;
    QList<int> visiblePages() const;
    void setExplicitPageCount(int count);
    void setCustomWidget(QWidget *widget);
    void setNextText(const QString &text);
    void setPrevText(const QString &text);
    void setButtonBackground(bool enabled);
    void setHideOnSinglePage(bool enabled);
    void setPageLayout(const QString &layout);
    void setPageSizes(const QList<int> &sizes);

signals:
    void nextClicked(int page);
    void pageChanged(int page);
    void currentChange(int page);
    void totalChanged(int total);
    void sizeChange(int pageSize);
    void previousClicked(int page);
    void pageCountChanged(int count);
    void pageSizeChanged(int pageSize);
    void changed(int page, int pageSize);

protected:
    bool event(QEvent *event) override;

private:
    void refresh();
    void normalizePage(int oldCount);

    int m_page  = 1;
    int m_total = 0;
    QString m_nextText;
    QString m_prevText;
    QHBoxLayout *m_row;
    int m_pageSize   = 10;
    int m_pagerCount = 7;
    QLabel *m_totalLabel;
    int m_explicitCount = 0;
    bool m_showTotal    = true;
    bool m_background   = true;
    bool m_hideSingle   = false;
    bool m_refreshing   = false;
    QPointer<QWidget> m_sizes;
    QPointer<QWidget> m_custom;
    QPointer<QWidget> m_jumper;
    bool m_hiddenByCount = false;
    ESize m_size         = ESize::Medium;
    QString m_layout     = "total, prev, pager, next";
};
class ECalendar : public EDatePickerPanel
{
    Q_OBJECT
    Q_PROPERTY(QDate selectedDay READ selectedDay)
    Q_PROPERTY(int displayedMonths READ displayedMonths)
    Q_PROPERTY(QVariantList range READ range WRITE setRange)
    Q_PROPERTY(QVariantList validatedRange READ validatedRange)
    Q_PROPERTY(QString controllerType READ controllerType WRITE setControllerType)

public:
    explicit ECalendar(QWidget *parent = nullptr);

    QDate selectedDay() const;
    QVariantList range() const;
    int displayedMonths() const;
    QString controllerType() const;
    bool pickDay(const QDate &date);
    QSize sizeHint() const override;
    QVariantList validatedRange() const;
    void setHeaderWidget(QWidget *widget);
    bool selectDate(const QVariant &value);
    void setMaximumDate(const QDate &date);
    void setMinimumDate(const QDate &date);
    void setRange(const QVariantList &range);
    bool selectDate(const QDate &date) override;
    void setControllerType(const QString &type);
    void markDate(const QDate &date, const QColor &color);
    void setDisabledDate(std::function<bool(const QDate &)> disabled);
    void setFormatter(std::function<QString(int, const QString &)> formatter);
    void setDateCellFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);

signals:
    void dateSelected(const QString &value);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    void paintCell(QPainter *painter, const QRect &rect, QDate date) const override;
#else
    void paintCell(QPainter *painter, const QRect &rect, const QDate &date) const override;
#endif

private:
    void arrangeCalendar();
    void refreshCalendar();
    void refreshDateCells();
    QDate displayMonth(int index) const;
    void drawDate(QPainter *painter, const QRect &rect, const QDate &date, int month) const;

    QVariantList m_range;
    QVariantList m_validated;
    bool m_refreshing = false;
    ESelect *m_year   = nullptr;
    QSet<QDate> m_allowedDates;
    QPointer<QWidget> m_header;
    EText *m_heading = nullptr;
    ESelect *m_month = nullptr;
    QMap<QDate, QColor> m_marks;
    quint64 m_calendarRevision = 0;
    ESpace *m_controller       = nullptr;
    QVector<QPointer<QWidget>> m_cells;
    QString m_controllerType = "button";
    QVector<QVariantMap> m_cellContexts;
    QWidget *m_originalHeader = nullptr;
    QCalendarWidget *m_second = nullptr;
    std::function<bool(const QDate &)> m_calendarDisabled;
    std::function<QString(int, const QString &)> m_formatter;
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_dateFactory;
};
class EDescriptions : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int columns READ columns WRITE setColumns)
    Q_PROPERTY(QVariantList model READ model WRITE setModel)
    Q_PROPERTY(QVariantMap columnMetrics READ measureColumns)
    Q_PROPERTY(bool bordered READ bordered WRITE setBordered)
    Q_PROPERTY(QString direction READ direction WRITE setDirection)
    Q_PROPERTY(qreal labelWidth READ labelWidth WRITE setLabelWidth)

public:
    explicit EDescriptions(QWidget *parent = nullptr);

    int columns() const;
    bool bordered() const;
    qreal labelWidth() const;
    void setSize(ESize size);
    QString direction() const;
    QVariantList model() const;
    void setColumns(int columns);
    void setBordered(bool bordered);
    void setLabelWidth(qreal width);
    QSize sizeHint() const override;
    QVariantMap measureColumns() const;
    void setExtra(const QString &extra);
    void setTitle(const QString &title);
    void setExtraWidget(QWidget *widget);
    void setTitleWidget(QWidget *widget);
    QSize minimumSizeHint() const override;
    void setItems(const QVariantMap &items);
    void setModel(const QVariantList &model);
    void setDirection(const QString &direction);
    qreal cellWidth(int index, qreal availableWidth, qreal spacing) const;
    void setLabelFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);
    void setValueFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);

protected:
    bool event(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    friend class EContainer;

    void rebuild();
    void updateColumns();
    void refreshHeading();
    void drawOverflow(QPainter &painter, QWidget *host) const;
    void replaceHeading(QPointer<QWidget> &slot, QWidget *widget);

    QString m_extra;
    QString m_title;
    int m_columns = 3;
    bool m_border = true;
    QVariantList m_model;
    quint64 m_revision    = 0;
    QFrame *m_body        = nullptr;
    qreal m_labelWidth    = 112;
    int m_previousColumns = 0;
    bool m_rebuilding     = false;
    EText *m_extraText    = nullptr;
    QWidget *m_heading    = nullptr;
    ESize m_size          = ESize::Medium;
    EText *m_titleText    = nullptr;
    QGridLayout *m_grid   = nullptr;
    QVBoxLayout *m_column = nullptr;
    QPointer<QWidget> m_customExtra;
    QPointer<QWidget> m_customTitle;
    QList<QPointer<QWidget>> m_cells;
    QString m_direction = "horizontal";
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_labelFactory;
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_valueFactory;
};
class ESegmented : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QVariant currentValue READ currentValue)
    Q_PROPERTY(int currentIndex READ currentIndex WRITE setCurrentIndex)

public:
    explicit ESegmented(QWidget *parent = nullptr);

    bool block() const;
    QString value() const;
    bool select(int index);
    int currentIndex() const;
    void setSize(ESize size);
    void setBlock(bool block);
    QVariant currentItem() const;
    QVariant currentValue() const;
    bool moveSelection(int offset);
    void setCurrentIndex(int index);
    QSize sizeHint() const override;
    void setValue(const QString &value);
    bool selectValue(const QVariant &value);
    void setProps(const QVariantMap &props);
    void setModel(const QVariantList &model);
    void setOptions(const QStringList &options);
    void setDirection(Qt::Orientation direction);
    void setOptionFactory(std::function<QWidget *(const QVariant &, bool, QWidget *)> factory);

signals:
    void changed(const QString &value);
    void selected(const QVariant &value, int index);

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void rebuild();
    void positionOptions();
    bool itemDisabled(int index) const;
    QString itemLabel(int index) const;
    QVariant itemValue(int index) const;

    QVariantMap m_props;
    bool m_block = false;
    EContainer *m_labels;
    QVariantList m_model;
    int m_currentIndex   = 0;
    quint64 m_revision   = 0;
    qreal m_contentWidth = 0;
    bool m_rebuilding    = false;
    ESize m_size         = ESize::Medium;
    QList<QPointer<QWidget>> m_options;
    Qt::Orientation m_direction = Qt::Horizontal;
    std::function<QWidget *(const QVariant &, bool, QWidget *)> m_optionFactory;
};
class ECollapse : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(bool accordion READ accordion WRITE setAccordion)
    Q_PROPERTY(QStringList activeNames READ activeNames WRITE setActiveNames)

public:
    explicit ECollapse(QWidget *parent = nullptr);

    bool accordion() const;
    QStringList activeNames() const;
    QSize sizeHint() const override;
    QStringList pendingNames() const;
    bool toggle(const QString &name);
    void setAccordion(bool accordion);
    void setModel(const QVariantList &model);
    bool isExpanded(const QString &name) const;
    void setActiveNames(const QStringList &names);
    void setExpandIconPosition(const QString &position);
    void setBeforeCollapse(std::function<bool(const QString &, bool)> guard);
    void addPanel(const QString &title, QWidget *content, bool expanded = false);
    void setTitleFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);
    void setContentFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);
    void setIconFactory(std::function<QWidget *(const QVariantMap &, bool, QWidget *)> factory);
    void setBeforeCollapseAsync(std::function<void(const QString &, bool, std::function<void(bool)>)> guard);

signals:
    void changed(const QStringList &names);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void rebuild();
    void resizeBodies();
    void refreshPanels();
    void normalizeActiveNames();
    bool applyToggle(const QString &name);
    int indexOf(const QString &name) const;

    QVariantList m_model;
    quint64 m_revision = 0;
    bool m_accordion   = false;
    QStringList m_activeNames;
    bool m_rebuilding = false;
    QStringList m_pendingNames;
    quint64 m_buildRevision = 0;
    QHash<int, QPointer<QWidget>> m_icons;
    QHash<int, QPointer<QWidget>> m_titles;
    QHash<QString, QPointer<QWidget>> m_contents;
    QHash<int, QPointer<QWidget>> m_factoryContents;
    QString m_iconPosition = QStringLiteral("right");
    std::function<bool(const QString &, bool)> m_guard;
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_titleFactory;
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_contentFactory;
    std::function<QWidget *(const QVariantMap &, bool, QWidget *)> m_iconFactory;
    std::function<void(const QString &, bool, std::function<void(bool)>)> m_asyncGuard;
};
class ETimeline : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString mode READ mode WRITE setMode)
    Q_PROPERTY(bool reverse READ reverse WRITE setReverse)

public:
    explicit ETimeline(QWidget *parent = nullptr);

    QString mode() const;
    bool reverse() const;
    void setReverse(bool reverse);
    QSize sizeHint() const override;
    void setMode(const QString &mode);
    QVariantList displayEvents() const;
    bool hasHeightForWidth() const override;
    void setItems(const QStringList &items);
    void setModel(const QVariantList &model);
    int heightForWidth(int width) const override;
    void setDotFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);
    void setContentFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    friend class EContainer;

    void positionItems();
    int itemHeight(int index, int width) const;
    void paintTimeline(QPainter &painter) const;
    void rebuild(bool dots = true, bool contents = true);
    void drawOverflow(QPainter &painter, QWidget *host) const;

    QVariantList m_model;
    bool m_reverse     = false;
    quint64 m_revision = 0;
    bool m_rebuilding  = false;
    QList<QPointer<QWidget>> m_dots;
    QList<QPointer<QWidget>> m_contents;
    QString m_mode = QStringLiteral("start");
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_dotFactory;
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_contentFactory;
};
class EOrderList : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(QVariantList model READ model WRITE setModel)
    Q_PROPERTY(QVariantList values READ values WRITE setValues NOTIFY selectionChanged)

public:
    explicit EOrderList(QWidget *parent = nullptr);

    EListbox *view() const;
    QStringList items() const;
    QVariantList model() const;
    bool move(int from, int to);
    QVariantList values() const;
    bool moveItem(int from, int to);
    QSize sizeHint() const override;
    void setFilterable(bool enabled);
    void setLabelKey(const QString &role);
    void setValueKey(const QString &role);
    void setFilterText(const QString &text);
    void setItems(const QStringList &items);
    void setModel(const QVariantList &model);
    void setValues(const QVariantList &values);
    bool moveSelected(const QString &direction);

signals:
    void changed(const QStringList &items);
    void modelChanged(const QVariantList &model);
    void selectionChanged(const QVariantList &values);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    friend class EContainer;
    void notifyReorder();
    void positionContent();
    void drawOverflow(QPainter &painter, QWidget *host) const;

    EListbox *m_list;
    bool m_notifying   = false;
    QString m_valueKey = "value";
    QList<QPointer<EButton>> m_buttons;
};
class ETerminal : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(bool busy READ busy)
    Q_PROPERTY(QVariantList entries READ entries)
    Q_PROPERTY(QString prompt READ prompt WRITE setPrompt)
    Q_PROPERTY(QString welcome READ welcome WRITE setWelcome)
    Q_PROPERTY(int historyLimit READ historyLimit WRITE setHistoryLimit)

public:
    explicit ETerminal(QWidget *parent = nullptr);

    void clear();
    bool busy() const;
    QString prompt() const;
    QString welcome() const;
    int historyLimit() const;
    QLineEdit *input() const;
    bool historyAt(int delta);
    QStringList history() const;
    QVariantList entries() const;
    void setHistoryLimit(int limit);
    QSize sizeHint() const override;
    void append(const QString &text);
    bool execute(const QString &command);
    void setPrompt(const QString &prompt);
    void setWelcome(const QString &welcome);
    void write(const QString &text, bool error = false);
    void setCommandHandler(std::function<QVariant(const QString &)> handler);
    void
    setAsyncCommandHandler(std::function<void(const QString &, std::function<void(const QString &, bool)>)> handler);

signals:
    void command(const QString &command);
    void submitted(const QString &command);
    void completed(const QString &command, const QString &output, bool error);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void trimEntries();
    void refreshStyle();
    void renderEntries();
    void positionContent();

    QWidget *m_rule;
    int m_cursor             = 0;
    int m_limit              = 200;
    QLineEdit *m_input;
    bool m_busy              = false;
    EScrollbar *m_output;
    EText *m_promptLabel;
    QStringList m_history;
    QWidget *m_outputBody;
    EText *m_welcomeLabel;
    QVariantList m_entries;
    QString m_prompt         = "$";
    int m_pendingIndex       = -1;
    quint64 m_generation     = 0;
    quint64 m_renderRevision = 0;
    QList<QPointer<EText>> m_lines;
    std::function<QVariant(const QString &)> m_handler;
    std::function<void(const QString &, std::function<void(const QString &, bool)>)> m_asyncHandler;
};
class ECodeView : public QPlainTextEdit
{
    Q_OBJECT
    Q_PROPERTY(int lineCount READ lineCount)
    Q_PROPERTY(QString code READ code WRITE setCode)
    Q_PROPERTY(QString selectedText READ selectedText)
    Q_PROPERTY(bool showCopy READ showCopy WRITE setShowCopy)
    Q_PROPERTY(bool highlight READ highlight WRITE setHighlight)
    Q_PROPERTY(QString language READ language WRITE setLanguage)
    Q_PROPERTY(qreal lineHeight READ lineHeight WRITE setLineHeight)
    Q_PROPERTY(QVariantMap syntaxColors READ syntaxColors WRITE setSyntaxColors)
    Q_PROPERTY(bool showLineNumbers READ showLineNumbers WRITE setShowLineNumbers)
    Q_PROPERTY(QColor backgroundColor READ backgroundColor WRITE setBackgroundColor)

public:
    explicit ECodeView(QWidget *parent = nullptr);

    bool copy();
    void resetScroll();
    QString code() const;
    int lineCount() const;
    bool showCopy() const;
    bool highlight() const;
    QString language() const;
    qreal lineHeight() const;
    qreal contentHeight() const;
    void setShowCopy(bool show);
    QString selectedText() const;
    bool showLineNumbers() const;
    QColor backgroundColor() const;
    QSize sizeHint() const override;
    void setLineHeight(qreal height);
    QVariantMap syntaxColors() const;
    void setCode(const QString &code);
    void setHighlight(bool highlight);
    void setShowLineNumbers(bool show);
    void setLanguage(const QString &language);
    void setBackgroundColor(const QColor &color);
    void setSyntaxColors(const QVariantMap &colors);

signals:
    void copied(const QString &text);

protected:
    void changeEvent(QEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void scrollContentsBy(int dx, int dy) override;
    void focusOutEvent(QFocusEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    friend class EContainer;

    void paintGutter();
    void refreshStyle();
    void refreshGutter();
    void drawOverflow(QPainter &painter, QWidget *host) const;
    void updateSelection(const QPoint &position, bool keepAnchor, bool word = false);

    QString m_code;
    QWidget *m_gutter;
    ETextButton *m_copy;
    bool m_highlight   = true;
    qreal m_lineHeight = 22;
    QColor m_backgroundColor;
    int m_codeGeneration = 0;
    bool m_selecting     = false;
    bool m_lineNumbers   = true;
    bool m_refreshing    = false;
    QString m_language   = "qml";
    bool m_settingCode   = false;
    QVariantMap m_syntaxColors;
    bool m_syntaxColorsSet      = false;
    bool m_scrollRefreshPending = false;
};
class EImage : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool lazy READ lazy WRITE setLazy)
    Q_PROPERTY(int previewIndex READ previewIndex)
    Q_PROPERTY(bool downloadBusy READ downloadBusy)
    Q_PROPERTY(double previewScale READ previewScale)
    Q_PROPERTY(bool previewVisible READ previewVisible)
    Q_PROPERTY(QString source READ source WRITE setSource)
    Q_PROPERTY(bool preview READ preview WRITE setPreview)
    Q_PROPERTY(double previewRotation READ previewRotation)
    Q_PROPERTY(int status READ status NOTIFY statusChanged)
    Q_PROPERTY(int fillMode READ fillMode WRITE setFillMode)
    Q_PROPERTY(bool infinite READ infinite WRITE setInfinite)
    Q_PROPERTY(QStringList previewSources READ previewSources)
    Q_PROPERTY(double maxScale READ maxScale WRITE setMaxScale)
    Q_PROPERTY(double minScale READ minScale WRITE setMinScale)
    Q_PROPERTY(double zoomRate READ zoomRate WRITE setZoomRate)
    Q_PROPERTY(int initialIndex READ initialIndex WRITE setInitialIndex)
    Q_PROPERTY(bool showProgress READ showProgress WRITE setShowProgress)
    Q_PROPERTY(bool allowDownload READ allowDownload WRITE setAllowDownload)
    Q_PROPERTY(bool showThumbnails READ showThumbnails WRITE setShowThumbnails)
    Q_PROPERTY(bool hideOnClickModal READ hideOnClickModal WRITE setHideOnClickModal)
    Q_PROPERTY(QString errorText READ errorText WRITE setErrorText NOTIFY errorTextChanged)
    Q_PROPERTY(bool closeOnPressEscape READ closeOnPressEscape WRITE setCloseOnPressEscape)

public:
    enum Status
    {
        Null,
        Ready,
        Loading,
        Error
    };
    Q_ENUM(Status)
    enum FillMode
    {
        Stretch,
        PreserveAspectFit,
        PreserveAspectCrop,
        Tile,
        TileVertically,
        TileHorizontally,
        Pad
    };
    Q_ENUM(FillMode)

    explicit EImage(QWidget *parent = nullptr);

    void loadNow();
    bool lazy() const;
    int status() const;
    void closePreview();
    void resetPreview();
    int fillMode() const;
    QImage image() const;
    bool preview() const;
    bool infinite() const;
    QString source() const;
    EImageViewer *viewer();
    double maxScale() const;
    double minScale() const;
    void setLazy(bool lazy);
    double zoomRate() const;
    int initialIndex() const;
    int previewIndex() const;
    bool downloadBusy() const;
    QString errorText() const;
    bool showProgress() const;
    bool allowDownload() const;
    void setFillMode(int mode);
    double previewScale() const;
    bool previewVisible() const;
    bool showThumbnails() const;
    bool hideOnClickModal() const;
    bool setActiveItem(int index);
    void setPreview(bool preview);
    void setZoomRate(double rate);
    double previewRotation() const;
    void setMaxScale(double scale);
    void setMinScale(double scale);
    bool closeOnPressEscape() const;
    void setInfinite(bool infinite);
    void setInitialIndex(int index);
    void setShowProgress(bool show);
    QSize sizeHint() const override;
    bool zoomPreview(double factor);
    bool openPreview(int index = -1);
    bool showPreview(int index = -1);
    void setAllowDownload(bool allow);
    void setShowThumbnails(bool show);
    QStringList previewSources() const;
    void setImage(const QImage &image);
    bool previewFlippedVertical() const;
    void setHideOnClickModal(bool hide);
    void setErrorWidget(QWidget *widget);
    bool previewFlippedHorizontal() const;
    bool rotatePreview(double angle = 90);
    bool setSource(const QString &source);
    void setViewerWidget(QWidget *widget);
    void setCloseOnPressEscape(bool close);
    void setErrorText(const QString &text);
    void setToolbarWidget(QWidget *widget);
    bool flipPreview(bool vertical = false);
    void setPlaceholderWidget(QWidget *widget);
    void setPreviewSrcList(const QStringList &sources);
    bool downloadPreview(const QString &destination = QString());

signals:
    void loaded();
    void clicked();
    void loadError();
    void previewShown();
    void previewClosed();
    void errorTextChanged();
    void statusChanged(int status);
    void previewSwitched(int index);
    void previewRotated(double angle);
    void downloaded(const QUrl &destination);
    void downloadFailed(const QString &message);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    void reload();
    void syncStatus();
    void checkVisibility();
    void finishLoad(quint64 revision, const QImage &image);
    void replaceContent(QPointer<QWidget> &slot, QWidget *widget);

    QImage m_image;
    QPixmap m_pixmap;
    QString m_source;
    QString m_errorText;
    bool m_lazy  = false;
    int m_status = Null;
    QStringList m_sources;
    bool m_preview     = false;
    quint64 m_revision = 0;
    bool m_started     = false;
    EText *m_label     = nullptr;
    QTimer m_visibilityTimer;
    ELoading *m_spinner = nullptr;
    QPointer<QWidget> m_errorWidget;
    QPointer<QWidget> m_placeholder;
    QPointer<QNetworkReply> m_reply;
    QPointer<EImageViewer> m_viewer;
    int m_fillMode                   = PreserveAspectFit;
    QNetworkAccessManager *m_network = nullptr;
};
class EImageViewer : public QDialog
{
    Q_OBJECT
    Q_PROPERTY(double scale READ scale NOTIFY transformed)
    Q_PROPERTY(bool infinite READ infinite WRITE setInfinite)
    Q_PROPERTY(double maxScale READ maxScale WRITE setMaxScale)
    Q_PROPERTY(double minScale READ minScale WRITE setMinScale)
    Q_PROPERTY(double zoomRate READ zoomRate WRITE setZoomRate)
    Q_PROPERTY(double rotation READ rotation NOTIFY transformed)
    Q_PROPERTY(QStringList urlList READ urlList WRITE setUrlList)
    Q_PROPERTY(int initialIndex READ initialIndex WRITE setInitialIndex)
    Q_PROPERTY(bool showProgress READ showProgress WRITE setShowProgress)
    Q_PROPERTY(bool allowDownload READ allowDownload WRITE setAllowDownload)
    Q_PROPERTY(bool downloadBusy READ downloadBusy NOTIFY downloadBusyChanged)
    Q_PROPERTY(bool showThumbnails READ showThumbnails WRITE setShowThumbnails)
    Q_PROPERTY(bool hideOnClickModal READ hideOnClickModal WRITE setHideOnClickModal)
    Q_PROPERTY(bool closeOnPressEscape READ closeOnPressEscape WRITE setCloseOnPressEscape)
    Q_PROPERTY(int currentIndex READ currentIndex WRITE setActiveItem NOTIFY previewSwitched)

public:
    explicit EImageViewer(QWidget *parent = nullptr);

    void zoomIn();
    void zoomOut();
    void resetPreview();
    double scale() const;
    EImage *image() const;
    bool infinite() const;
    double maxScale() const;
    double minScale() const;
    double rotation() const;
    double zoomRate() const;
    int currentIndex() const;
    int initialIndex() const;
    bool downloadBusy() const;
    bool showProgress() const;
    bool allowDownload() const;
    bool showThumbnails() const;
    QStringList urlList() const;
    bool flippedVertical() const;
    bool hideOnClickModal() const;
    bool setActiveItem(int index);
    void setZoomRate(double rate);
    bool flippedHorizontal() const;
    void setMaxScale(double scale);
    void setMinScale(double scale);
    bool closeOnPressEscape() const;
    void setInfinite(bool infinite);
    void setInitialIndex(int index);
    void setShowProgress(bool show);
    QSize sizeHint() const override;
    bool zoomPreview(double factor);
    bool openPreview(int index = -1);
    void setAllowDownload(bool allow);
    void setShowThumbnails(bool show);
    void setHideOnClickModal(bool hide);
    bool rotatePreview(double angle = 90);
    bool setSource(const QString &source);
    void setViewerWidget(QWidget *widget);
    void setCloseOnPressEscape(bool close);
    void setToolbarWidget(QWidget *widget);
    bool flipPreview(bool vertical = false);
    void setUrlList(const QStringList &sources);
    bool downloadPreview(const QString &destination = QString());

signals:
    void transformed();
    void previewShown();
    void previewClosed();
    void previewSwitched(int index);
    void previewRotated(double angle);
    void downloadBusyChanged(bool busy);
    void downloaded(const QUrl &destination);
    void downloadFailed(const QString &message);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void refresh();
    void layoutViewer();
    void refreshThumbnails();
    void replaceContent(QPointer<QWidget> &slot, QWidget *widget);
    bool completeDownload(const QString &destination, const QByteArray &bytes, const QString &error);

    QPointF m_pan;
    EImage *m_image;
    EButton *m_next;
    EButton *m_close;
    QWidget *m_canvas;
    int m_current = 0;
    EText *m_progress;
    QFrame *m_toolbar;
    QPoint m_dragStart;
    double m_scale = 1;
    EButton *m_download;
    EButton *m_previous;
    ESpace *m_thumbnails;
    double m_maxScale = 7;
    double m_rotation = 0;
    QStringList m_sources;
    bool m_infinite    = true;
    int m_initialIndex = 0;
    double m_minScale  = .2;
    bool m_dragging    = false;
    double m_zoomRate  = 1.2;
    QWidget *m_area    = nullptr;
    QPointer<QWidget> m_owner;
    bool m_showProgress     = true;
    bool m_allowDownload    = true;
    bool m_downloadBusy     = false;
    bool m_showThumbnails   = false;
    bool m_flippedVertical  = false;
    bool m_hideOnClickModal = true;
    QScrollArea *m_thumbnailScroll;
    bool m_closeOnPressEscape = true;
    QPointer<QWidget> m_customViewer;
    bool m_flippedHorizontal = false;
    QPointer<QWidget> m_customToolbar;
    QPointer<QWidget> m_previousFocus;
};
class ECompare : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool hover READ hover WRITE setHover)
    Q_PROPERTY(bool vertical READ vertical WRITE setVertical)
    Q_PROPERTY(double value READ value WRITE setValue NOTIFY moved)
    Q_PROPERTY(QString afterSource READ afterSource WRITE setAfterSource)
    Q_PROPERTY(QString beforeSource READ beforeSource WRITE setBeforeSource)

public:
    explicit ECompare(QWidget *parent = nullptr);

    bool hover() const;
    double value() const;
    bool vertical() const;
    void setHover(bool hover);
    QString afterSource() const;
    bool setValue(double value);
    QString beforeSource() const;
    void setVertical(bool vertical);
    QSize sizeHint() const override;
    void setAfterWidget(QWidget *widget);
    void setBeforeWidget(QWidget *widget);
    void setHandleWidget(QWidget *widget);
    void setAfterSource(const QString &source);
    void setBeforeSource(const QString &source);
    void setImages(const QImage &before, const QImage &after);

signals:
    void moved(double value);

protected:
    bool event(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    friend class EContainer;
    friend class CompareOverlay;

    void arrange();
    void refreshOverlay();
    void moveTo(const QPoint &point);
    void paintOverlay(QPainter &painter) const;
    void drawOverflow(QPainter &painter, QWidget *host) const;
    void replaceContent(QPointer<QWidget> &slot, QWidget *widget, QWidget *parent);

    QWidget *m_overlay;
    double m_value = 50;
    EImage *m_afterImage;
    bool m_hover = false;
    QWidget *m_afterLayer;
    EImage *m_beforeImage;
    QWidget *m_beforeLayer;
    bool m_vertical = false;
    QWidget *m_beforeImageLayer;
    QPointer<QWidget> m_afterWidget;
    QPointer<QWidget> m_beforeWidget;
    QPointer<QWidget> m_handleWidget;
};
class ECarousel : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(int count READ count)
    Q_PROPERTY(bool loop READ loop WRITE setLoop)
    Q_PROPERTY(QString type READ type WRITE setType)
    Q_PROPERTY(QString arrow READ arrow WRITE setArrow)
    Q_PROPERTY(int interval READ interval WRITE setInterval)
    Q_PROPERTY(QVariantList model READ model WRITE setModel)
    Q_PROPERTY(bool autoplay READ autoplay WRITE setAutoplay)
    Q_PROPERTY(QString trigger READ trigger WRITE setTrigger)
    Q_PROPERTY(double cardScale READ cardScale WRITE setCardScale)
    Q_PROPERTY(QString direction READ direction WRITE setDirection)
    Q_PROPERTY(bool motionBlur READ motionBlur WRITE setMotionBlur)
    Q_PROPERTY(bool interactive READ interactive WRITE setInteractive)
    Q_PROPERTY(int initialIndex READ initialIndex WRITE setInitialIndex)
    Q_PROPERTY(bool pauseOnHover READ pauseOnHover WRITE setPauseOnHover)
    Q_PROPERTY(int currentIndex READ index WRITE setCurrentIndex NOTIFY changed)
    Q_PROPERTY(QString indicatorPosition READ indicatorPosition WRITE setIndicatorPosition)

public:
    ~ECarousel() override;
    explicit ECarousel(QWidget *parent = nullptr);

    bool next();
    bool previous();
    int count() const;
    int index() const;
    bool loop() const;
    int interval() const;
    QString type() const;
    QString arrow() const;
    bool autoplay() const;
    bool motionBlur() const;
    void setLoop(bool loop);
    QString trigger() const;
    double cardScale() const;
    int initialIndex() const;
    bool interactive() const;
    void setIndex(int index);
    QString direction() const;
    bool pauseOnHover() const;
    QVariantList model() const;
    void addSlide(QWidget *slide);
    void setMotionBlur(bool blur);
    void setAutoplay(bool autoplay);
    void setCardScale(double scale);
    bool setCurrentIndex(int index);
    void setInitialIndex(int index);
    QSize sizeHint() const override;
    void setPauseOnHover(bool pause);
    QString indicatorPosition() const;
    void setType(const QString &type);
    void setInterval(int milliseconds);
    void setArrow(const QString &arrow);
    void setInteractive(bool interactive);
    void setTrigger(const QString &trigger);
    void setModel(const QVariantList &model);
    bool setActiveItem(const QVariant &value);
    void setDirection(const QString &direction);
    void setIndicatorPosition(const QString &position);
    void setSlideFactory(std::function<QWidget *(const QVariant &, int, QWidget *)> factory);

signals:
    void changed(int index);
    void indexChanged(int index, int previous);

protected:
    bool event(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void rebuild();
    void syncTimer();
    void refreshIndicators(bool layout = true);
    void arrange(bool animate = false, int previous = -1);

    QPoint m_press;
    QTimer m_timer;
    EEmpty *m_empty;
    EButton *m_next;
    QWidget *m_view;
    int m_index = -1;
    bool m_loop = true;
    EButton *m_previous;
    ESpace *m_indicators;
    QVariantList m_model;
    int m_interval      = 3000;
    bool m_autoplay     = true;
    bool m_hovered      = false;
    int m_initialIndex  = 0;
    bool m_pressed      = false;
    quint64 m_revision  = 0;
    double m_cardScale  = .83;
    bool m_interactive  = true;
    bool m_motionBlur   = false;
    bool m_rebuilding   = false;
    QString m_arrow     = "always";
    bool m_pauseOnHover = true;
    QString m_type      = "default";
    QPointer<QGraphicsBlurEffect> m_blur;
    QString m_trigger = "click";
    QPropertyAnimation *m_blurPulse;
    QParallelAnimationGroup *m_motion;
    QList<QPointer<QWidget>> m_slides;
    QString m_direction         = "horizontal";
    QString m_indicatorPosition = "inside";
    std::function<QWidget *(const QVariant &, int, QWidget *)> m_factory;
};
class EChart : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int type READ type WRITE setType NOTIFY changed)
    Q_PROPERTY(int chartType READ type WRITE setType NOTIFY changed)
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY changed)
    Q_PROPERTY(QVariantList model READ model WRITE setModel NOTIFY changed)
    Q_PROPERTY(QColor gridColor READ gridColor WRITE setGridColor NOTIFY changed)
    Q_PROPERTY(QColor textColor READ textColor WRITE setTextColor NOTIFY changed)

public:
    enum Type
    {
        Line,
        Bar,
        Area
    };
    Q_ENUM(Type)

    explicit EChart(QWidget *parent = nullptr);

    Type type() const;
    QColor color() const;
    void setType(int type);
    void setType(Type type);
    QColor gridColor() const;
    QColor textColor() const;
    QVariantList model() const;
    QSize sizeHint() const override;
    void setColor(const QColor &color);
    void setGridColor(const QColor &color);
    void setTextColor(const QColor &color);
    void setModel(const QVariantList &points);

signals:
    void changed();
    void pointClicked(int index, const QVariant &value);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    void updatePoints();
    void refreshColors();
    void paint(QPainter *painter);

    QColor m_color;
    QColor m_gridColor;
    QColor m_textColor;
    Type m_type         = Line;
    qreal m_maximum     = 1;
    qreal m_minimum     = 0;
    QVariantList m_model;
    bool m_colorSet     = false;
    QVector<QString> m_labels;
    QVector<QPointF> m_values;
    bool m_gridColorSet = false;
    bool m_textColorSet = false;
};
class EQRCode : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool valid READ valid NOTIFY changed)
    Q_PROPERTY(int modules READ modules NOTIFY changed)
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY changed)
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY changed)
    Q_PROPERTY(int quietZone READ quietZone WRITE setQuietZone NOTIFY changed)
    Q_PROPERTY(int errorCorrection READ errorCorrection WRITE setErrorCorrection NOTIFY changed)
    Q_PROPERTY(QColor backgroundColor READ backgroundColor WRITE setBackgroundColor NOTIFY changed)

public:
    explicit EQRCode(QWidget *parent = nullptr);

    bool valid() const;
    int modules() const;
    QColor color() const;
    QString text() const;
    int quietZone() const;
    int errorCorrection() const;
    QColor backgroundColor() const;
    QSize sizeHint() const override;
    void setQuietZone(int quietZone);
    bool moduleAt(int x, int y) const;
    bool setText(const QString &text);
    QImage image(int size = 256) const;
    void setColor(const QColor &color);
    void setErrorCorrection(int correction);
    void setBackgroundColor(const QColor &color);

signals:
    void changed();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void encode();
    void paint(QPainter *painter, const QRectF &area) const;

    QString m_text;
    int m_modules = 0;
    QBitArray m_matrix;
    int m_quietZone          = 4;
    int m_correction         = 1;
    QColor m_color           = Qt::black;
    QColor m_backgroundColor = Qt::white;
};
class EOrgChart : public ETree
{
    Q_OBJECT
    Q_PROPERTY(QString errorString READ errorString)
    Q_PROPERTY(QVariant model READ model WRITE setModel)
    Q_PROPERTY(qreal nodeWidth READ nodeWidth WRITE setNodeWidth)
    Q_PROPERTY(qreal nodeHeight READ nodeHeight WRITE setNodeHeight)
    Q_PROPERTY(qreal verticalGap READ verticalGap WRITE setVerticalGap)
    Q_PROPERTY(qreal horizontalGap READ horizontalGap WRITE setHorizontalGap)
    Q_PROPERTY(QString selectionMode READ selectionMode WRITE setSelectionMode)
    Q_PROPERTY(QVariantList collapsedKeys READ collapsedKeys WRITE setCollapsedKeys)
    Q_PROPERTY(QVariantList selectedKeys READ selectedKeys WRITE setSelectedKeys NOTIFY selectionChanged)

public:
    explicit EOrgChart(QWidget *parent = nullptr);

    QVariant model() const;
    qreal nodeWidth() const;
    qreal nodeHeight() const;
    qreal verticalGap() const;
    QString errorString() const;
    qreal horizontalGap() const;
    QString selectionMode() const;
    void setNodeWidth(qreal width);
    void setVerticalGap(qreal gap);
    QVariantMap chartLayout() const;
    QSize sizeHint() const override;
    bool select(const QVariant &key);
    bool toggle(const QVariant &key);
    void setHorizontalGap(qreal gap);
    void setNodeHeight(qreal height);
    QVariantList selectedKeys() const;
    QVariantList collapsedKeys() const;
    void setModel(const QVariant &model);
    void setSelectionMode(const QString &mode);
    void setSelectedKeys(const QVariantList &keys);
    void setCollapsedKeys(const QVariantList &keys);
    void setNodeFactory(std::function<QWidget *(const QVariantMap &, bool, QWidget *)> factory);

signals:
    void nodeClicked(const QVariantMap &node);
    void selectionChanged(const QVariantList &keys);
    void toggled(const QVariant &key, bool collapsed);

protected:
    void updateGeometries() override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void scrollContentsBy(int dx, int dy) override;

private:
    void rebuildChart();
    void positionNodes();

    QVariantMap m_chart;
    qreal m_nodeHeight    = 56;
    qreal m_nodeWidth     = 150;
    QVariantList m_selected;
    QVariantList m_collapsed;
    qreal m_verticalGap   = 48;
    QString m_mode        = "single";
    qreal m_horizontalGap = 20;
    bool m_settingModel   = false;
    QVariant m_model      = QVariantList{};
    QList<QPointer<QWidget>> m_widgets;
    std::function<QWidget *(const QVariantMap &, bool, QWidget *)> m_factory;
};
class EMeterGroup : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal total READ total)
    Q_PROPERTY(QVariantList items READ items)
    Q_PROPERTY(int barSize READ barSize WRITE setBarSize)
    Q_PROPERTY(qreal maximum READ maximum WRITE setMaximum)
    Q_PROPERTY(int diameter READ diameter WRITE setDiameter)
    Q_PROPERTY(bool circular READ circular WRITE setCircular)
    Q_PROPERTY(bool vertical READ vertical WRITE setVertical)
    Q_PROPERTY(QVariantList values READ values WRITE setValues)
    Q_PROPERTY(bool labelsOnTop READ labelsOnTop WRITE setLabelsOnTop)

public:
    explicit EMeterGroup(QWidget *parent = nullptr);

    int barSize() const;
    qreal total() const;
    int diameter() const;
    bool circular() const;
    qreal maximum() const;
    bool vertical() const;
    bool labelsOnTop() const;
    void setBarSize(int size);
    QVariantList items() const;
    QVariantList values() const;
    void setDiameter(int diameter);
    void setMaximum(qreal maximum);
    void setCircular(bool circular);
    void setLabelsOnTop(bool onTop);
    void setVertical(bool vertical);
    QSize sizeHint() const override;
    qreal fractionAt(int index) const;
    bool setValues(const QVariantList &values);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    friend class EContainer;

    void refresh();
    int legendHeight(int width) const;
    void drawContents(QPainter &painter) const;
    void drawOverflow(QPainter &painter, QWidget *host) const;
    void drawLegend(QPainter &painter, const QRect &rect) const;

    int m_barSize      = 12;
    int m_diameter     = 160;
    QVariantList m_items;
    qreal m_maximum    = 100;
    QVariantList m_values;
    bool m_circular    = false;
    bool m_vertical    = false;
    bool m_labelsOnTop = false;
};
class EInplace : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QWidget *item READ item)
    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(bool active READ active WRITE setActive)
    Q_PROPERTY(bool closable READ closable WRITE setClosable)

public:
    explicit EInplace(QWidget *parent = nullptr);

    bool open();
    bool close();
    bool active() const;
    QString text() const;
    bool closable() const;
    QWidget *item() const;
    void setActive(bool active);
    void setClosable(bool closable);
    QSize sizeHint() const override;
    void setText(const QString &text);
    void setDisplayWidget(QWidget *widget);
    void setEditorFactory(std::function<QWidget *(QWidget *)> factory);

signals:
    void closed();
    void opened();
    void accepted(const QString &text);

protected:
    bool event(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    friend class EContainer;

    void refresh();
    bool createEditor();
    bool activateEditor();
    void drawOverflow(QPainter &painter, QWidget *host) const;

    QString m_text;
    ETextButton *m_close;
    bool m_active   = false;
    bool m_closable = true;
    ETextButton *m_display;
    quint64 m_revision = 0;
    bool m_creating    = false;
    QPointer<QWidget> m_editor;
    QPointer<QWidget> m_customDisplay;
    std::function<QWidget *(QWidget *)> m_factory;
};
class EDeferred : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(QWidget *item READ item)
    Q_PROPERTY(Status status READ status)
    Q_PROPERTY(bool inViewport READ inViewport)
    Q_PROPERTY(bool once READ once WRITE setOnce)
    Q_PROPERTY(qreal margin READ margin WRITE setMargin)
    Q_PROPERTY(bool activated READ activated WRITE setActivated)
    Q_PROPERTY(QWidget *viewport READ viewport WRITE setViewport)
    Q_PROPERTY(bool asynchronous READ asynchronous WRITE setAsynchronous)
    Q_PROPERTY(int placeholderHeight READ placeholderHeight WRITE setPlaceholderHeight)

public:
    enum Status
    {
        Null,
        Ready,
        Loading,
        Error
    };
    Q_ENUM(Status)

    explicit EDeferred(QWidget *parent = nullptr);

    void reset();
    bool once() const;
    bool loaded() const;
    qreal margin() const;
    QWidget *item() const;
    Status status() const;
    bool activated() const;
    bool inViewport() const;
    void setOnce(bool once);
    void updateActivation();
    bool asynchronous() const;
    QWidget *viewport() const;
    void setMargin(qreal margin);
    int placeholderHeight() const;
    QSize sizeHint() const override;
    void setActivated(bool activated);
    void setViewport(QWidget *viewport);
    void setPlaceholderHeight(int height);
    void setAsynchronous(bool asynchronous);
    void setFactory(std::function<QWidget *()> factory);

signals:
    void exited();
    void entered();
    void contentLoaded();
    void statusChanged(Status status);

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    friend class EContainer;

    void createContent();
    void scheduleCheck();
    void watchAncestors();
    void positionContent();
    void setStatus(Status status);
    void drawOverflow(QPainter &painter, QWidget *host) const;

    qreal m_margin       = 0;
    bool m_once          = true;
    bool m_async         = false;
    bool m_active        = false;
    bool m_inside        = false;
    bool m_pending       = false;
    Status m_status      = Null;
    int m_placeholder    = 120;
    quint64 m_generation = 0;
    QPointer<QWidget> m_item;
    QPointer<QWidget> m_viewport;
    QList<QPointer<QWidget>> m_watched;
    std::function<QWidget *()> m_factory;
};
class EInfiniteScroll : public EScrollbar
{
    Q_OBJECT
    Q_PROPERTY(bool nearEnd READ nearEnd)
    Q_PROPERTY(int delay READ delay WRITE setDelay)
    Q_PROPERTY(bool loading READ loading WRITE setLoading)
    Q_PROPERTY(int distance READ distance WRITE setDistance)
    Q_PROPERTY(QVariantList model READ model WRITE setModel)
    Q_PROPERTY(bool finished READ finished WRITE setFinished)
    Q_PROPERTY(bool immediate READ immediate WRITE setImmediate)

public:
    explicit EInfiniteScroll(QWidget *parent = nullptr);

    bool checkLoad();
    int delay() const;
    int distance() const;
    bool loading() const;
    bool nearEnd() const;
    bool finished() const;
    bool immediate() const;
    void setDelay(int delay);
    QVariantList model() const;
    void setLoading(bool loading);
    void setDistance(int distance);
    void setFinished(bool finished);
    QSize sizeHint() const override;
    void setImmediate(bool immediate);
    void finishLoad(bool done = false);
    void setModel(const QVariantList &model);
    void appendItems(const QVariantList &items);
    void setItemFactory(std::function<QWidget *(const QVariant &, int, QWidget *)> factory);

signals:
    void loadMore();

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void rebuild();
    void queueCheck();
    void refreshFooter();

    QPoint m_press;
    int m_delay          = 200;
    QTimer m_throttle;
    QPoint m_lastPoint;
    int m_distance       = 48;
    int m_dragStage      = 0;
    int m_dragOrigin     = 0;
    QVariantList m_model;
    quint64 m_dragTime   = 0;
    qint64 m_lastLoad    = -1;
    bool m_loading       = false;
    bool m_pending       = false;
    bool m_pressed       = false;
    bool m_finished      = false;
    bool m_immediate     = true;
    int m_pressPosition  = 0;
    QPointer<EText> m_footer;
    quint64 m_generation = 0;
    bool m_interacted    = false;
    QList<qreal> m_velocities;
    QPropertyAnimation *m_flick;
    std::function<QWidget *(const QVariant &, int, QWidget *)> m_factory;
};
class ETour : public QDialog
{
    Q_OBJECT
    Q_PROPERTY(QVariant step READ stepData NOTIFY stepChanged)
    Q_PROPERTY(QWidget *target READ target NOTIFY targetChanged)
    Q_PROPERTY(bool mask READ mask WRITE setMask NOTIFY maskChanged)
    Q_PROPERTY(int stepCount READ stepCount NOTIFY stepCountChanged)
    Q_PROPERTY(bool finalStep READ finalStep NOTIFY finalStepChanged)
    Q_PROPERTY(qreal gapOffset READ gapOffset NOTIFY gapOffsetChanged)
    Q_PROPERTY(qreal gapRadius READ gapRadius NOTIFY gapRadiusChanged)
    Q_PROPERTY(QVariantMap gap READ gap WRITE setGap NOTIFY gapChanged)
    Q_PROPERTY(QRectF highlight READ highlight NOTIFY highlightChanged)
    Q_PROPERTY(QString type READ type WRITE setType NOTIFY typeChanged)
    Q_PROPERTY(QVariantList steps READ steps WRITE setSteps NOTIFY stepsChanged)
    Q_PROPERTY(QPointF cardPosition READ cardPosition NOTIFY cardPositionChanged)
    Q_PROPERTY(bool effectiveMask READ effectiveMask NOTIFY effectiveMaskChanged)
    Q_PROPERTY(QString effectiveType READ effectiveType NOTIFY effectiveTypeChanged)
    Q_PROPERTY(QPointF targetPosition READ targetPosition NOTIFY targetPositionChanged)
    Q_PROPERTY(bool showArrow READ showArrow WRITE setShowArrow NOTIFY showArrowChanged)
    Q_PROPERTY(bool showClose READ showClose WRITE setShowClose NOTIFY showCloseChanged)
    Q_PROPERTY(QColor maskColor READ maskColor WRITE setMaskColor NOTIFY maskColorChanged)
    Q_PROPERTY(int currentStep READ current WRITE setCurrentStep NOTIFY currentStepChanged)
    Q_PROPERTY(QVariant nextButtonProps READ nextButtonProps NOTIFY nextButtonPropsChanged)
    Q_PROPERTY(QString placement READ placement WRITE setPlacement NOTIFY placementChanged)
    Q_PROPERTY(QString effectivePlacement READ effectivePlacement NOTIFY effectivePlacementChanged)
    Q_PROPERTY(QVariant previousButtonProps READ previousButtonProps NOTIFY previousButtonPropsChanged)
    Q_PROPERTY(bool scrollIntoView READ scrollIntoView WRITE setScrollIntoView NOTIFY scrollIntoViewChanged)
    Q_PROPERTY(QVariant effectiveScrollOptions READ effectiveScrollOptions NOTIFY effectiveScrollOptionsChanged)
    Q_PROPERTY(bool closeOnPressEscape READ closeOnPressEscape WRITE setCloseOnPressEscape
               NOTIFY closeOnPressEscapeChanged)
    Q_PROPERTY(bool targetAreaClickable READ targetAreaClickable WRITE setTargetAreaClickable
               NOTIFY targetAreaClickableChanged)
    Q_PROPERTY(QVariantMap scrollIntoViewOptions READ scrollIntoViewOptions WRITE setScrollIntoViewOptions
               NOTIFY scrollIntoViewOptionsChanged)

public:
    ~ETour() override;
    explicit ETour(QWidget *parent = nullptr);

    bool next();
    bool start();
    bool previous();
    bool mask() const;
    int current() const;
    bool goTo(int index);
    QString type() const;
    int stepCount() const;
    bool finalStep() const;
    bool showArrow() const;
    bool showClose() const;
    QVariantMap gap() const;
    qreal gapOffset() const;
    qreal gapRadius() const;
    void setMask(bool mask);
    QWidget *target() const;
    QRectF highlight() const;
    QColor maskColor() const;
    QString placement() const;
    QVariant stepData() const;
    bool effectiveMask() const;
    QVariantList steps() const;
    QRect highlightRect() const;
    bool scrollIntoView() const;
    QPointF cardPosition() const;
    QString effectiveType() const;
    void setCurrentStep(int index);
    QPointF targetPosition() const;
    bool closeOnPressEscape() const;
    void setShowArrow(bool visible);
    void setShowClose(bool visible);
    QVariant nextButtonProps() const;
    bool targetAreaClickable() const;
    void setType(const QString &type);
    QString effectivePlacement() const;
    void setGap(const QVariantMap &gap);
    QVariant previousButtonProps() const;
    void setScrollIntoView(bool enabled);
    void setMaskColor(const QColor &color);
    QVariant effectiveScrollOptions() const;
    void setCloseOnPressEscape(bool enabled);
    void setSteps(const QVariantList &steps);
    QVariantMap scrollIntoViewOptions() const;
    void setTargetAreaClickable(bool enabled);
    void setPlacement(const QString &placement);
    void setScrollIntoViewOptions(const QVariantMap &options);
    void setTargetResolver(std::function<QWidget *(const QVariantMap &)> resolver);
    void addStep(QWidget *target, const QString &title, const QString &description);
    void setIndicatorsFactory(std::function<QWidget *(int, int, QWidget *)> factory);
    void setHeaderFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);
    void setDescriptionFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);

signals:
    void finished();
    void gapChanged();
    void maskChanged();
    void stepChanged();
    void typeChanged();
    void stepsChanged();
    void targetChanged();
    void changed(int index);
    void finalStepChanged();
    void gapOffsetChanged();
    void gapRadiusChanged();
    void highlightChanged();
    void maskColorChanged();
    void placementChanged();
    void showArrowChanged();
    void showCloseChanged();
    void stepCountChanged();
    void currentStepChanged();
    void cardPositionChanged();
    void effectiveMaskChanged();
    void effectiveTypeChanged();
    void scrollIntoViewChanged();
    void targetPositionChanged();
    void nextButtonPropsChanged();
    void closeOnPressEscapeChanged();
    void effectivePlacementChanged();
    void previousButtonPropsChanged();
    void targetAreaClickableChanged();
    void scrollIntoViewOptionsChanged();
    void effectiveScrollOptionsChanged();

protected:
    void reject() override;
    void hideEvent(QHideEvent *event) override;
    void closeEvent(QCloseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void arrange();
    void refresh();
    void revealTarget();
    void notifyChanges();
    void stopAnimations();
    void scheduleArrange();
    QVariantMap step() const;
    QWidget *resolveTarget() const;
    bool effectiveFlag(const QString &name, bool fallback) const;
    void revealAncestor(QWidget *ancestor, const QVariantMap &options, int revision);

    EText *m_count;
    EText *m_title;
    QString m_type;
    QWidget *m_card;
    EButton *m_next;
    EButton *m_close;
    QFrame *m_buttons;
    QVariantMap m_gap;
    QRect m_highlight;
    int m_current = -1;
    bool m_mask   = true;
    QColor m_maskColor;
    bool m_arrow = true;
    EButton *m_previous;
    EText *m_description;
    bool m_escape = true;
    bool m_scroll = true;
    QVariantList m_steps;
    bool m_clickable     = false;
    int m_scrollRevision = 0;
    QPointer<QWidget> m_owner;
    bool m_refreshing   = false;
    bool m_closeVisible = true;
    QPointer<QWidget> m_target;
    QVariantMap m_scrollOptions;
    bool m_arrangePending = false;
    bool m_refreshPending = false;
    QPointer<QWidget> m_headerSlot;
    QPointer<QWidget> m_indicatorSlot;
    QList<QPointer<QWidget>> m_targets;
    QPointer<QWidget> m_descriptionSlot;
    QString m_placement = QStringLiteral("bottom");
    QList<QPointer<QPropertyAnimation>> m_animations;
    std::function<QWidget *(const QVariantMap &)> m_resolver;
    std::function<QWidget *(int, int, QWidget *)> m_indicatorsFactory;
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_headerFactory;
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_descriptionFactory;
};
class ETaskBoard : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString errorString READ errorString)
    Q_PROPERTY(bool readOnly READ readOnly WRITE setReadOnly)
    Q_PROPERTY(bool draggable READ draggable WRITE setDraggable)
    Q_PROPERTY(QString keyField READ keyField WRITE setKeyField)
    Q_PROPERTY(bool filterable READ filterable WRITE setFilterable)
    Q_PROPERTY(int columnWidth READ columnWidth WRITE setColumnWidth)
    Q_PROPERTY(QString filterText READ filterText WRITE setFilterText)
    Q_PROPERTY(QString titleField READ titleField WRITE setTitleField)
    Q_PROPERTY(QString statusField READ statusField WRITE setStatusField)

public:
    explicit ETaskBoard(QWidget *parent = nullptr);

    bool readOnly() const;
    bool draggable() const;
    int columnWidth() const;
    bool filterable() const;
    QString keyField() const;
    QString filterText() const;
    QVariantList tasks() const;
    QString titleField() const;
    QString errorString() const;
    QString statusField() const;
    QVariantList columns() const;
    void setColumnWidth(int width);
    void setReadOnly(bool readOnly);
    QSize sizeHint() const override;
    void setDraggable(bool draggable);
    void setFilterable(bool filterable);
    void setFilter(const QString &filter);
    void setKeyField(const QString &field);
    bool setTasks(const QVariantList &tasks);
    void setTitleField(const QString &field);
    void setFilterText(const QString &filter);
    void setStatusField(const QString &field);
    bool setColumns(const QVariantList &columns);
    QVariantList tasksFor(const QVariant &status) const;
    bool moveTask(const QVariant &key, const QVariant &status, int position = -1);
    void setCardFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);
    void setBeforeMove(std::function<bool(const QVariantMap &, const QVariant &, int)> handler);

signals:
    void changed(const QVariantList &tasks);
    void taskClicked(const QVariantMap &task);
    void taskMoved(const QVariantMap &task, const QVariant &from, const QVariant &to, int position);

private:
    void rebuild();
    bool validate(const QVariantList &columns, const QVariantList &tasks);

    QString m_error;
    QString m_filter;
    EInput *m_search;
    EScrollbar *m_scroll;
    QVariantList m_tasks;
    QVariantList m_columns;
    quint64 m_revision    = 0;
    int m_columnWidth     = 260;
    bool m_draggable      = true;
    bool m_readOnly       = false;
    bool m_filterable     = false;
    bool m_rebuilding     = false;
    QString m_keyField    = "key";
    QString m_titleField  = "title";
    QString m_statusField = "status";
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_cardFactory;
    std::function<bool(const QVariantMap &, const QVariant &, int)> m_beforeMove;
};
class EScheduler : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(QString errorString READ errorString)
    Q_PROPERTY(bool readOnly READ readOnly WRITE setReadOnly)
    Q_PROPERTY(bool draggable READ draggable WRITE setDraggable)
    Q_PROPERTY(QDate date READ date WRITE setDate NOTIFY dateChanged)
    Q_PROPERTY(QString view READ view WRITE setView NOTIFY viewChanged)
    Q_PROPERTY(QVariantList events READ events WRITE setEvents NOTIFY changed)
    Q_PROPERTY(int firstDayOfWeek READ firstDayOfWeek WRITE setFirstDayOfWeek)

public:
    explicit EScheduler(QWidget *parent = nullptr);

    QDate date() const;
    QString view() const;
    bool readOnly() const;
    bool draggable() const;
    bool navigate(int delta);
    int firstDayOfWeek() const;
    QString errorString() const;
    QVariantList events() const;
    void setDate(const QDate &date);
    void setFirstDayOfWeek(int day);
    void setReadOnly(bool readOnly);
    QSize sizeHint() const override;
    QList<QDate> visibleDays() const;
    void setDraggable(bool draggable);
    void setView(const QString &view);
    bool setEvents(const QVariantList &events);
    QVariantList eventsFor(const QDate &day) const;
    bool dropEvent(const QVariant &key, const QDate &day);
    bool moveEvent(const QVariant &key, const QDateTime &start);
    bool resizeEvent(const QVariant &key, const QDateTime &end);
    void setEventFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory);

signals:
    void dateChanged(const QDate &date);
    void slotClicked(const QDate &date);
    void viewChanged(const QString &view);
    void changed(const QVariantList &events);
    void eventClicked(const QVariantMap &event);
    void eventMoved(const QVariantMap &event, const QDateTime &oldStart);

protected:
    void changeEvent(QEvent *event) override;

private:
    void rebuild();

    EText *m_title;
    QString m_error;
    QWidget *m_grid;
    ESpace *m_toolbar;
    int m_firstDay = 1;
    QVariantList m_events;
    bool m_draggable = true;
    bool m_readOnly  = false;
    QString m_view   = "month";
    QDate m_date     = QDate::currentDate();
    std::function<QWidget *(const QVariantMap &, QWidget *)> m_factory;
};
}

Q_DECLARE_METATYPE(EUI::ETableTooltipFormatter)
