#include <cmath>
#include <QTimer>
#include <QPainter>
#include <stdexcept>
#include <QJsonValue>
#include <QScrollBar>
#include <QApplication>
#include <QResizeEvent>
#include <QScopedPointer>
#include <QSignalBlocker>
#include <QStyledItemDelegate>
#include <QPersistentModelIndex>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../feedback/EFeedback.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
bool sameListKey(const QVariant &left, const QVariant &right)
{
    const auto numeric = [](const QVariant &value)
    {
        const int type = value.userType();
        return type == QMetaType::Int || type == QMetaType::UInt || type == QMetaType::LongLong ||
               type == QMetaType::ULongLong || type == QMetaType::Double || type == QMetaType::Float;
    };
    return (left.userType() == right.userType() || numeric(left) && numeric(right)) && left == right;
}
QString listString(const QVariant &value)
{
    if (value.userType() == QMetaType::QString)
        return value.toString();
    if (value.isNull())
        return "null";
    if (value.userType() == QMetaType::QVariantMap)
        return "[object Object]";
    if (value.userType() == QMetaType::QStringList || value.userType() == QMetaType::QVariantList)
    {
        QStringList parts;
        for (const auto &entry : value.toList())
            parts.append(entry.isNull() ? QString() : listString(entry));
        return parts.join(',');
    }
    return value.toString();
}
double listNumber(const QVariant &value)
{
    if (value.isNull())
        return 0;
    if (value.userType() == QMetaType::QVariantList || value.userType() == QMetaType::QStringList)
        return listNumber(listString(value));
    if (value.userType() != QMetaType::QString)
    {
        bool valid          = false;
        const double number = value.toDouble(&valid);
        return valid ? number : qQNaN();
    }
    const auto text = value.toString().trimmed();
    if (text.isEmpty())
        return 0;
    bool valid          = false;
    const double number = text.startsWith("0x", Qt::CaseInsensitive)   ? text.mid(2).toULongLong(&valid, 16)
                          : text.startsWith("0b", Qt::CaseInsensitive) ? text.mid(2).toULongLong(&valid, 2)
                          : text.startsWith("0o", Qt::CaseInsensitive) ? text.mid(2).toULongLong(&valid, 8)
                                                                       : text.toDouble(&valid);
    return valid ? number : qQNaN();
}
class ListSurface : public QWidget
{
public:
    explicit ListSurface(EList *owner) : QWidget(owner), m_owner(owner)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        if (qobject_cast<EListy *>(m_owner))
            return;
        QPainter painter(this);
        const auto tokens = EControlStyle::tokens();
        EControlStyle::drawSurface(painter,
                                   rect(),
                                   4,
                                   tokens.surface,
                                   m_owner->property("euiListBordered").toBool() ? tokens.border : QColor());
    }

private:
    EList *m_owner;
};
class ListDelegate : public QStyledItemDelegate
{
public:
    explicit ListDelegate(QObject *parent) : QStyledItemDelegate(parent) {}
    void paint(QPainter *, const QStyleOptionViewItem &, const QModelIndex &) const override {}
};
}
EList::EList(QWidget *parent)
    : QListWidget(parent), m_pager(new EPagination(this)), m_stickyLabel(new EText(viewport()))
{
    setMinimumSize(0, 0);
    setFrameShape(QFrame::NoFrame);
    setSelectionMode(QAbstractItemView::NoSelection);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    EControlStyle::installScrollHandles(this);
    viewport()->setAutoFillBackground(false);
    viewport()->setBackgroundRole(QPalette::Window);
    m_itemHeight = 0;
    auto *empty  = new EEmpty(this);
    m_emptyView  = empty;
    empty->hide();
    auto *loading = new ELoading(this);
    m_loadingView = loading;
    loading->hide();
    auto *surface = new ListSurface(this);
    surface->setObjectName("euiListSurface");
    surface->lower();
    setItemDelegate(new ListDelegate(this));
    setProperty("euiListSplit", true);
    setResizeMode(QListView::Adjust);
    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    setLayoutMode(QListView::Batched);
    setBatchSize(100);
    m_pager->setPageLayout("prev, pager, next");
    m_pager->hide();
    m_stickyLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_stickyLabel->setMargin(10);
    auto stickyFont = m_stickyLabel->font();
    stickyFont.setBold(true);
    m_stickyLabel->setFont(stickyFont);
    m_stickyLabel->setAutoFillBackground(true);
    m_stickyLabel->hide();
    connect(m_pager, &EPagination::currentChange, this, [this](int page) { setPage(page); });
    connect(this,
            &QListWidget::itemClicked,
            this,
            [this](QListWidgetItem *item)
            {
                if (item && !item->data(Qt::UserRole + 5).toBool() && item->flags().testFlag(Qt::ItemIsEnabled))
                    emit itemActivated(item->data(Qt::UserRole), item->data(Qt::UserRole + 2).toInt());
            });
    connect(verticalScrollBar(), &QScrollBar::valueChanged, this, &EList::refreshSticky);
    for (auto *bar : {verticalScrollBar(), horizontalScrollBar()})
    {
        connect(bar, &QScrollBar::valueChanged, this, &EList::scheduleItemWidgets);
        connect(bar, &QScrollBar::rangeChanged, this, &EList::scheduleItemWidgets);
    }
    connect(model(), &QAbstractItemModel::modelReset, this, [this] { m_itemWidgets.clear(); });
    connect(ETheme::instance(), &ETheme::changed, this, &EList::refreshStyle);
    refreshStyle();
}
QSize EList::sizeHint() const
{
    return qobject_cast<const EListy *>(this) ? QSize(320, 260) : QSize(360, 320);
}
void EList::refreshStyle()
{
    const bool listy  = qobject_cast<const EListy *>(this);
    const auto tokens = EControlStyle::tokens();
    setProperty("euiListBordered", m_bordered);
    setStyleSheet("QListWidget{background:transparent;border:0;}QListWidget::item{padding:0;margin:0;border:0;min-"
                  "height:0;min-width:0;}");
    auto palette = viewport()->palette();
    palette.setColor(QPalette::Base, listy ? QColor(Qt::transparent) : tokens.surface);
    viewport()->setPalette(palette);
    auto headerPalette = m_stickyLabel->palette();
    headerPalette.setColor(QPalette::Window, tokens.surface);
    m_stickyLabel->setPalette(headerPalette);
    arrange();
}
EList::~EList()
{
    for (auto *child : findChildren<QObject *>())
        disconnect(child, nullptr, this, nullptr);
}
int EList::page() const
{
    return m_page;
}
int EList::pageSize() const
{
    return m_pageSize;
}
int EList::pageCount() const
{
    return qMax(1, int(m_model.size() / m_pageSize + (m_model.size() % m_pageSize != 0)));
}
int EList::columns() const
{
    return m_columns;
}
bool EList::loading() const
{
    return m_loading;
}
bool EList::virtualized() const
{
    return m_virtual;
}
bool EList::sticky() const
{
    return m_sticky;
}
QString EList::errorString() const
{
    return m_error;
}
QVariantList EList::modelData() const
{
    return m_model;
}
QVariantList EList::visibleRows() const
{
    return m_rows;
}
EPagination *EList::paginationWidget() const
{
    return m_pager;
}
void EList::setItems(const QStringList &items)
{
    QVariantList model;
    for (const auto &item : items)
        model.append(item);
    setModelData(model);
}
void EList::setModelData(const QVariantList &items)
{
    QPointer<EList> guard(this);
    const int previous = m_page;
    m_model            = items;
    m_page             = qBound(1, m_page, pageCount());
    rebuild();
    if (!guard)
        return;
    emit itemsChanged();
    if (guard && previous != m_page)
        emit pageChanged(m_page);
}
void EList::setTextRole(const QString &role)
{
    m_textRole = role;
    rebuild();
}
void EList::setRowKey(const QString &role)
{
    m_rowKey = role;
    rebuild();
}
void EList::setGroup(const QString &role)
{
    m_group       = role;
    m_groupMethod = {};
    rebuild();
}
void EList::setGroupMethod(std::function<QVariant(const QVariant &)> method)
{
    m_groupMethod = std::move(method);
    rebuild();
}
void EList::setKeyMethod(std::function<QVariant(const QVariant &, int)> method)
{
    m_keyMethod = std::move(method);
    rebuild();
}
void EList::setGroupTitleMethod(std::function<QString(const QVariant &, const QVariantList &)> method)
{
    m_titleMethod = std::move(method);
    rebuild();
}
void EList::setItemFactory(std::function<QWidget *(const QVariant &, int, QWidget *)> factory)
{
    m_factory = std::move(factory);
    rebuild();
}
void EList::setGroupHeaderFactory(std::function<QWidget *(const QVariant &, const QString &, QWidget *)> factory)
{
    m_groupFactory = std::move(factory);
    rebuild();
}
void EList::setSplit(bool enabled)
{
    m_split = enabled;
    setProperty("euiListSplit", enabled);
    rebuild();
}
void EList::setBordered(bool enabled)
{
    m_bordered = enabled;
    refreshStyle();
}
void EList::setLoading(bool loading)
{
    m_loading = loading;
    arrange();
}
void EList::setEmptyText(const QString &text)
{
    m_emptyText = text;
    static_cast<EEmpty *>(m_emptyView.data())->setDescription(text);
    arrange();
}
void EList::setSticky(bool enabled)
{
    m_sticky = enabled;
    refreshSticky();
}
void EList::setVirtual(bool enabled)
{
    QPointer<EList> guard(this);
    m_virtual = enabled;
    setLayoutMode(QListView::SinglePass);
    doItemsLayout();
    if (guard)
        scheduleItemWidgets();
}
void EList::setOverscan(int pixels)
{
    m_overscan = qMax(0, pixels);
    setBatchSize(qMax(100, m_overscan / (m_itemHeight > 0 ? m_itemHeight : 36)));
    scheduleItemWidgets();
}
void EList::setIndexOffset(int offset)
{
    m_offset = offset;
    rebuild();
}
void EList::setItemHeight(int height)
{
    m_itemHeight = qMax(1, height);
    rebuild();
}
void EList::setGrid(const QVariantMap &grid)
{
    QPointer<EList> guard(this);
    m_grid = grid;
    arrange();
    if (guard)
        rebuild();
}
void EList::setPageSize(int size)
{
    size = qMax(1, size);
    if (size == m_pageSize)
        return;
    QPointer<EList> guard(this);
    const int previous = m_page;
    m_pageSize         = size;
    m_page             = qBound(1, m_page, pageCount());
    rebuild();
    if (guard && previous != m_page)
        emit pageChanged(m_page);
}
void EList::setPagination(bool enabled)
{
    m_pagination = enabled;
    rebuild();
}
bool EList::setPage(int page)
{
    if (!isEnabled() || page < 1 || page > pageCount())
        return false;
    if (page == m_page)
        return true;
    QPointer<EList> guard(this);
    m_page = page;
    rebuild();
    if (!guard || m_page != page)
        return true;
    verticalScrollBar()->setValue(0);
    if (guard && m_page == page)
        emit pageChanged(page);
    return true;
}
void EList::setSlot(QPointer<QWidget> &slot, QWidget *widget)
{
    if (slot == widget)
        return;
    if (widget && (widget == this || widget->isAncestorOf(this) || widget == viewport() ||
                   viewport()->isAncestorOf(widget) || widget == m_pager || widget == m_emptyView ||
                   widget == m_loadingView || widget == m_header || widget == m_footer || widget == m_headerText ||
                   widget == m_footerText || widget->objectName() == "euiListSurface"))
        return;
    QPointer<EList> guard(this);
    const QPointer<QWidget> replacement(widget);
    const auto previous = slot;
    slot                = replacement;
    if (replacement)
    {
        replacement->setParent(this);
        if (!guard || !replacement || slot != replacement)
            return;
        replacement->installEventFilter(this);
        connect(replacement, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &EList::arrange); });
    }
    if (previous)
    {
        previous->removeEventFilter(this);
        previous->hide();
        if (!guard || slot != replacement)
            return;
        if (previous && previous->property("euiListTextSlot").toBool())
            previous->deleteLater();
        else if (previous)
            previous->setParent(nullptr);
        if (!guard || slot != replacement)
            return;
    }
    arrange();
}
void EList::setHeaderWidget(QWidget *widget)
{
    setSlot(m_header, widget);
}
void EList::setFooterWidget(QWidget *widget)
{
    setSlot(m_footer, widget);
}
void EList::setHeaderText(const QString &text)
{
    if (text.isEmpty())
    {
        setSlot(m_headerText, nullptr);
        return;
    }
    auto *label = new EText(text);
    label->setMargin(12);
    label->setProperty("euiListTextSlot", true);
    setSlot(m_headerText, label);
}
void EList::setFooterText(const QString &text)
{
    if (text.isEmpty())
    {
        setSlot(m_footerText, nullptr);
        return;
    }
    auto *label = new EText(text);
    label->setMargin(12);
    label->setProperty("euiListTextSlot", true);
    setSlot(m_footerText, label);
}
void EList::rebuild()
{
    const auto revision = ++m_revision;
    if (m_rebuilding)
        return;
    QPointer<EList> guard(this);
    const auto stale = [&]
    {
        if (!guard)
            return true;
        if (revision == m_revision)
            return false;
        m_rebuilding = false;
        QTimer::singleShot(0, this, &EList::rebuild);
        return true;
    };
    m_rebuilding = true;
    setLayoutMode(QListView::SinglePass);
    m_itemWidgets.clear();
    clear();
    if (stale())
        return;
    setUniformItemSizes(false);
    m_rows.clear();
    QString error;
    try
    {
        struct Bucket
        {
            QVariant key;
            QVariantList entries;
        };
        QList<Bucket> buckets;
        const auto model       = m_model;
        const auto keyMethod   = m_keyMethod;
        const auto groupMethod = m_groupMethod;
        const auto titleMethod = m_titleMethod;
        const int start        = m_pagination ? (m_page - 1) * m_pageSize : 0;
        const int end          = m_pagination ? qMin(int(m_model.size()), start + m_pageSize) : int(m_model.size());
        for (int index = start; index < end; ++index)
        {
            const auto raw   = model[index];
            const auto map   = raw.toMap();
            const int source = index + m_offset;
            const auto key   = keyMethod ? keyMethod(raw, source) : map.value(m_rowKey, source);
            if (stale())
                return;
            QVariantMap row{{"item", raw},
                            {"sourceIndex", source},
                            {"key", key},
                            {"groupId", QString()},
                            {"groupKey", QVariant()},
                            {"groupTitle", QString()}};
            if (m_groupMethod || !m_group.isEmpty())
            {
                const auto group = groupMethod ? groupMethod(raw) : map.value(m_group);
                if (stale())
                    return;
                if (!group.isValid())
                    throw std::runtime_error("group.key must resolve a group key");
                int position = -1;
                for (int bucket = 0; bucket < buckets.size(); ++bucket)
                    if (sameListKey(buckets[bucket].key, group))
                    {
                        position = bucket;
                        break;
                    }
                if (position < 0)
                {
                    position = buckets.size();
                    buckets.append({group, {}});
                }
                buckets[position].entries.append(row);
            }
            else
                m_rows.append(row);
        }
        int groupIndex = 0;
        for (const auto &bucket : buckets)
        {
            QVariantList items;
            for (const auto &raw : bucket.entries)
                items.append(raw.toMap().value("item"));
            const QString title = titleMethod ? titleMethod(bucket.key, items) : listString(bucket.key);
            if (stale())
                return;
            for (const auto &raw : bucket.entries)
            {
                auto row          = raw.toMap();
                row["groupId"]    = QString::number(groupIndex);
                row["groupKey"]   = bucket.key;
                row["groupTitle"] = title;
                m_rows.append(row);
            }
            ++groupIndex;
        }
        QVariant lastGroup;
        bool first = true;
        for (const auto &raw : m_rows)
        {
            const auto row  = raw.toMap();
            const auto item = row.value("item");
            const auto map  = item.toMap();
            if (!row.value("groupId").toString().isEmpty() &&
                (first || lastGroup.userType() != row.value("groupKey").userType() ||
                 lastGroup != row.value("groupKey")))
            {
                lastGroup    = row.value("groupKey");
                first        = false;
                auto *header = new QListWidgetItem(row.value("groupTitle").toString());
                header->setFlags(Qt::ItemIsEnabled);
                header->setData(Qt::UserRole + 3, lastGroup);
                header->setData(Qt::UserRole + 4, row.value("groupTitle"));
                header->setData(Qt::UserRole + 5, true);
                header->setSizeHint(QSize(0, 36));
                QFont font = header->font();
                font.setBold(true);
                header->setFont(font);
                addItem(header);
            }
            const auto title        = QJsonValue::fromVariant(map.value("title"));
            const bool titleVisible = title.isString()   ? !title.toString().isEmpty()
                                      : title.isBool()   ? title.toBool()
                                      : title.isDouble() ? title.toDouble() != 0
                                                         : title.isArray() || title.isObject();
            const bool object = item.userType() == QMetaType::QVariantMap || item.userType() == QMetaType::QVariantList;
            QString text      = map.contains(m_textRole) ? listString(map.value(m_textRole))
                                : object                 ? titleVisible ? listString(map.value("title")) : QString()
                                                : item.isNull() ? QString()
                                                         : listString(item);
            auto *native      = new QListWidgetItem(text);
            native->setData(Qt::UserRole, item);
            native->setData(Qt::UserRole + 1, row.value("key"));
            native->setData(Qt::UserRole + 2, row.value("sourceIndex"));
            native->setData(Qt::UserRole + 3, row.value("groupKey"));
            native->setData(Qt::UserRole + 4, row.value("groupTitle"));
            native->setSizeHint(QSize(viewport()->width(), m_itemHeight > 0 ? m_itemHeight : 43));
            addItem(native);
        }
    }
    catch (const std::exception &exception)
    {
        if (stale())
            return;
        error = QStringLiteral("Error: ") + QString::fromUtf8(exception.what());
        clear();
        m_rows.clear();
    }
    catch (...)
    {
        if (stale())
            return;
        error = QStringLiteral("Unable to build list rows");
        clear();
        m_rows.clear();
    }
    const bool changed = m_error != error;
    m_error            = error;
    m_rebuilding       = false;
    arrange();
    if (guard && revision == m_revision && changed)
        emit errorChanged();
}
void EList::arrange()
{
    if (!m_pager)
        return;
    QPointer<EList> guard(this);
    QVariant columns = m_grid.value("columns", m_grid.value("column", 1));
    const QStringList names{"xs", "sm", "md", "lg", "xl", "xxl"};
    const QList<int> widths{0, 576, 768, 992, 1200, 1600};
    for (int index = 0; index < names.size(); ++index)
        if (width() >= widths[index] && m_grid.contains(names[index]))
            columns = m_grid.value(names[index]);
    const double number = listNumber(columns);
    m_columns           = std::isfinite(number) ? int(qBound(1., std::floor(number), 64.)) : 1;
    const int gutter    = qMax(0, m_grid.value("gutter", 12).toInt());
    setViewMode(m_columns > 1 ? QListView::IconMode : QListView::ListMode);
    setMovement(m_columns > 1 ? QListView::Free : QListView::Static);
    setDragEnabled(false);
    viewport()->setAcceptDrops(false);
    setWrapping(m_columns > 1);
    setFlow(m_columns > 1 ? QListView::LeftToRight : QListView::TopToBottom);
    setSpacing(0);
    setItemAlignment(Qt::AlignLeft | Qt::AlignTop);
    if (m_columns > 1)
        setGridSize(QSize(qMax(1, viewport()->width() / m_columns), qMax(1, m_grid.value("itemHeight", 120).toInt())));
    else
        setGridSize(QSize());
    const int border      = m_bordered ? 1 : 0;
    const int width       = qMax(0, this->width() - 2 * border);
    const auto slotHeight = [](QPointer<QWidget> widget)
    {
        if (!widget)
            return 0;
        const int height = widget->sizeHint().height();
        return widget ? qBound(widget->minimumHeight(), height < 0 ? widget->height() : height, widget->maximumHeight())
                      : 0;
    };
    const int headerTextHeight = slotHeight(m_headerText);
    if (!guard)
        return;
    const int footerTextHeight = slotHeight(m_footerText);
    if (!guard)
        return;
    const int headerHeight = slotHeight(m_header);
    if (!guard)
        return;
    const int footerHeight = slotHeight(m_footer);
    if (!guard)
        return;
    {
        QSignalBlocker blocker(m_pager);
        m_pager->setTotal(int(m_model.size()));
        m_pager->setPageSize(m_pageSize);
        m_pager->setPage(m_page);
    }
    m_pager->setVisible(m_pagination);
    const int pagerHeight = m_pagination ? m_pager->sizeHint().height() : 0;
    setViewportMargins(border,
                       border + headerHeight + headerTextHeight,
                       border,
                       border + footerHeight + footerTextHeight + pagerHeight);
    if (auto *surface = findChild<QWidget *>("euiListSurface", Qt::FindDirectChildrenOnly))
    {
        surface->setGeometry(rect());
        surface->lower();
        surface->show();
        surface->update();
    }
    const auto placeSlot = [&](const QPointer<QWidget> &slot, int y, int height)
    {
        const auto widget = slot;
        if (!widget)
            return true;
        widget->setGeometry(border, y, width, height);
        if (!guard || !widget || slot != widget)
            return false;
        widget->show();
        return guard && widget && slot == widget;
    };
    if (!placeSlot(m_header, border + headerTextHeight, headerHeight) ||
        !placeSlot(m_headerText, border, headerTextHeight) ||
        !placeSlot(m_footer, this->height() - border - footerHeight - footerTextHeight - pagerHeight, footerHeight) ||
        !placeSlot(m_footerText, this->height() - border - footerTextHeight - pagerHeight, footerTextHeight))
    {
        if (guard)
            QTimer::singleShot(0, this, &EList::arrange);
        return;
    }
    m_pager->setGeometry(border, this->height() - border - pagerHeight, width, pagerHeight);
    if (m_columns > 1)
    {
        const int cellWidth = qMax(1, viewport()->width() / m_columns);
        setGridSize(QSize(cellWidth, qMax(1, m_grid.value("itemHeight", 120).toInt())));
        for (int index = 0; index < count(); ++index)
            item(index)->setSizeHint(QSize(qMax(1, cellWidth - gutter), m_itemHeight));
    }
    if (m_emptyView)
    {
        const auto hint = m_emptyView->sizeHint();
        m_emptyView->setGeometry(qRound(this->width() / 2.) - qRound(hint.width() / 2.),
                                 qRound(this->height() / 2.) - qRound(hint.height() / 2.),
                                 hint.width(),
                                 hint.height());
        m_emptyView->setVisible(!qobject_cast<const EListy *>(this) && !m_loading && m_model.isEmpty());
        m_emptyView->raise();
    }
    if (m_loadingView)
    {
        m_loadingView->setGeometry(border, border, this->width() - border * 2, this->height() - border * 2);
        m_loadingView->setVisible(m_loading);
        m_loadingView->raise();
    }
    refreshRowSizes();
    if (!guard)
        return;
    refreshSticky();
    scheduleItemWidgets();
    viewport()->update();
}
void EList::scheduleItemWidgets()
{
    if (m_widgetsPending || m_rebuilding || m_updatingWidgets)
        return;
    m_widgetsPending = true;
    QTimer::singleShot(0,
                       this,
                       [this]
                       {
                           m_widgetsPending = false;
                           refreshItemWidgets();
                       });
}
void EList::refreshItemWidgets()
{
    if (m_rebuilding || m_updatingWidgets || !m_error.isEmpty())
        return;
    m_updatingWidgets   = true;
    const auto revision = m_revision;
    const QPointer<EList> guard(this);
    executeDelayedItemsLayout();
    int first = 0, last = count() - 1;
    if (m_virtual)
    {
        first          = count();
        last           = -1;
        // A zero item height means automatic sizing, not a one-pixel row.
        const int unit = m_itemHeight > 0 ? qMin(36, m_itemHeight) : 36;
        const int step = m_factory || m_groupFactory ? 1 : qMax(1, unit / 2);
        for (int y = 0; y < viewport()->height(); y += step)
            for (int column = 0; column < m_columns; ++column)
            {
                const auto index = indexAt(QPoint((column * 2 + 1) * viewport()->width() / (m_columns * 2), y));
                if (index.isValid())
                {
                    first = qMin(first, index.row());
                    last  = qMax(last, index.row());
                }
            }
        const int extra = int(qMin<qint64>(count(), (qint64(m_overscan) / unit + 2) * m_columns));
        if (last < 0)
            first = 0;
        first = qMax(0, first - extra);
        last  = qMin(count() - 1, qMax(first, last) + extra);
    }
    const auto materialized = m_itemWidgets.keys();
    for (int index : materialized)
    {
        if (index < first || index > last)
        {
            auto widget = m_itemWidgets.take(index);
            if (auto *native = item(index))
                removeItemWidget(native);
            delete widget.data();
            if (!guard)
                return;
            if (m_revision != revision)
            {
                m_updatingWidgets = false;
                scheduleItemWidgets();
                return;
            }
        }
    }
    QString error;
    try
    {
        for (int row = first; row <= last; ++row)
        {
            auto *native = item(row);
            if (!native || m_itemWidgets.contains(row))
                continue;
            const QPersistentModelIndex modelIndex(indexFromItem(native));
            const bool header = native->data(Qt::UserRole + 5).toBool();

            const auto itemFactory   = m_factory;
            const auto headerFactory = m_groupFactory;
            QPointer<QWidget> widget;
            if (header && headerFactory)
                widget = headerFactory(
                    native->data(Qt::UserRole + 3), native->data(Qt::UserRole + 4).toString(), viewport());
            else if (!header && itemFactory)
                widget = itemFactory(native->data(Qt::UserRole), native->data(Qt::UserRole + 2).toInt(), viewport());
            else if (!header && !qobject_cast<EListy *>(this))
            {
                auto *content = new EListItem(viewport());
                content->setItemIndex(native->data(Qt::UserRole + 2).toInt());
                content->setItemData(native->data(Qt::UserRole));
                content->setSplit(m_split && m_columns == 1);
                widget = content;
            }
            else
            {
                auto *content = new EText(viewport());
                content->setMargin(header ? 10 : 12);
                if (header)
                {
                    auto font = content->font();
                    font.setBold(true);
                    content->setFont(font);
                    content->setText(native->data(Qt::UserRole + 4).toString());
                    content->setAutoFillBackground(true);
                    auto palette = content->palette();
                    palette.setColor(QPalette::Window, EControlStyle::tokens().surface);
                    content->setPalette(palette);
                }
                else
                    content->setText(native->text());
                widget = content;
            }
            if (!guard)
            {
                if (widget)
                    widget->deleteLater();
                return;
            }
            if (m_revision != revision || !modelIndex.isValid())
            {
                if (widget && widget != this && !widget->isAncestorOf(this) && widget != viewport())
                    widget->deleteLater();
                m_updatingWidgets = false;
                scheduleItemWidgets();
                return;
            }
            if (widget && (widget == this || widget->isAncestorOf(this) || widget == viewport() || widget == m_pager ||
                           widget == m_header || widget == m_footer || widget == m_emptyView ||
                           widget == m_loadingView || widget == m_stickyLabel || widget == m_headerText ||
                           widget == m_footerText || m_itemWidgets.values().contains(widget)))
                throw std::runtime_error("The item factory returned a reserved widget");
            const auto rowStale = [&]
            {
                if (!guard)
                    return true;
                if (widget && modelIndex.isValid() && revision == m_revision)
                    return false;
                m_updatingWidgets = false;
                scheduleItemWidgets();
                return true;
            };
            m_itemWidgets.insert(row, widget);
            if (widget)
            {
                widget->setParent(viewport());
                if (rowStale())
                    return;
                widget->installEventFilter(this);
                if (header ? bool(headerFactory) : bool(itemFactory))
                {
                    const QList<QPair<QByteArray, QVariant>> context =
                        header
                            ? QList<QPair<QByteArray, QVariant>>{{"groupKey", native->data(Qt::UserRole + 3)},
                                                                 {"groupTitle", native->data(Qt::UserRole + 4)}}
                            : QList<QPair<QByteArray, QVariant>>{{"itemData", native->data(Qt::UserRole)},
                                                                 {"itemIndex", native->data(Qt::UserRole + 2)},
                                                                 {"itemKey", native->data(Qt::UserRole + 1)},
                                                                 {"groupKey", native->data(Qt::UserRole + 3)},
                                                                 {"listControl", QVariant::fromValue<QObject *>(this)}};
                    for (const auto &property : context)
                    {
                        widget->setProperty(property.first.constData(), property.second);
                        if (rowStale())
                            return;
                    }
                }
                auto hint = widget->sizeHint();
                if (rowStale())
                    return;
                widget->resize(qMax(0, viewport()->width()), qMax(0, hint.height()));
                if (rowStale())
                    return;
                hint = widget->sizeHint();
                if (rowStale())
                    return;
                if (hint.height() < 0)
                    hint.setHeight(widget->height());
                if (m_columns > 1)
                    hint = QSize(
                        qMax(0, viewport()->width() / m_columns - qMax(0, m_grid.value("gutter", 12).toInt())),
                        qMax(0, m_grid.value("itemHeight", 120).toInt() - qMax(0, m_grid.value("gutter", 12).toInt())));
                else
                    hint.setWidth(viewport()->width());
                if (m_columns > 1)
                {
                    widget->setFixedSize(hint);
                }
                if (rowStale())
                    return;
                native->setSizeHint(hint);
                if (rowStale())
                    return;
                setItemWidget(native, widget);
                if (rowStale())
                    return;
            }
        }
    }
    catch (const std::exception &exception)
    {
        if (!guard)
            return;
        error = QString::fromUtf8(exception.what());
    }
    catch (...)
    {
        if (!guard)
            return;
        error = QStringLiteral("Unable to create list item");
    }
    m_updatingWidgets = false;
    if (revision != m_revision)
    {
        scheduleItemWidgets();
        return;
    }
    if (!error.isEmpty())
    {
        m_error = error;
        clear();
        if (!guard)
            return;
        m_rows.clear();
        viewport()->update();
        emit errorChanged();
    }
}
void EList::refreshSticky()
{
    m_stickyLabel->hide();
    if (!m_sticky || m_columns > 1 || m_group.isEmpty() && !m_groupMethod)
        return;
    auto *visible = itemAt(QPoint(8, 1));
    if (!visible)
        visible = itemAt(QPoint(8, 18));
    if (!visible)
        return;
    const auto title = visible->data(Qt::UserRole + 4).toString();
    m_stickyLabel->setText(title);
    const int height  = m_stickyLabel->sizeHint().height();
    int y             = 0;
    const int current = row(visible);
    for (int index = current + 1; index < count(); ++index)
        if (item(index)->data(Qt::UserRole + 5).toBool())
        {
            y = qMin(0, visualItemRect(item(index)).top() - height);
            break;
        }
    m_stickyLabel->setGeometry(0, y, viewport()->width(), height);
    m_stickyLabel->show();
    m_stickyLabel->raise();
    for (auto *bar : viewport()->findChildren<QScrollBar *>(QString(), Qt::FindDirectChildrenOnly))
        bar->raise();
}
bool EList::scrollTo(double top)
{
    if (!isEnabled() || !std::isfinite(top))
        return false;
    QPointer<EList> guard(this);
    doItemsLayout();
    if (!guard)
        return false;
    verticalScrollBar()->setValue(int(qBound(0., top, double(verticalScrollBar()->maximum()))));
    return true;
}
bool EList::scrollTo(const QVariantMap &options)
{
    if (!isEnabled())
        return false;
    QPointer<EList> guard(this);
    doItemsLayout();
    if (!guard)
        return false;
    QList<int> matches;
    if (options.contains("key") || options.contains("groupKey"))
    {
        const bool key   = options.contains("key");
        const auto value = options.value(key ? "key" : "groupKey");
        for (int index = 0; index < count(); ++index)
            if (!item(index)->data(Qt::UserRole + 5).toBool())
            {
                const auto candidate = item(index)->data(key ? Qt::UserRole + 1 : Qt::UserRole + 3);
                if (sameListKey(candidate, value))
                    matches.append(index);
            }
        if (matches.isEmpty() || key && matches.size() != 1)
            return false;
        const auto align = options.value("align", "auto").toString();
        if (!QStringList{"top", "bottom", "auto"}.contains(align))
            return false;
        const double offset = listNumber(options.value("offset", 0));
        if (!std::isfinite(offset))
            return false;
        const int match = matches.first();
        auto target     = visualItemRect(item(match));
        if (match > 0 && item(match - 1)->data(Qt::UserRole + 5).toBool())
            target = target.united(visualItemRect(item(match - 1)));
        const int delta = align == "top" || align == "auto" && target.top() < 0 ? target.top()
                          : align == "bottom" || align == "auto" && target.bottom() >= viewport()->height()
                              ? target.bottom() + 1 - viewport()->height()
                              : 0;
        verticalScrollBar()->setValue(
            int(qBound(0., verticalScrollBar()->value() + delta + offset, double(verticalScrollBar()->maximum()))));
        if (guard)
            refreshSticky();
        return true;
    }
    const double top = listNumber(options.value("top", verticalScrollBar()->value()));
    if (!std::isfinite(top))
        return false;
    const double left = listNumber(options.value("left", horizontalScrollBar()->value()));
    if (!std::isfinite(left))
        return false;
    scrollTo(top);
    if (guard)
        horizontalScrollBar()->setValue(int(qBound(0., left, double(horizontalScrollBar()->maximum()))));
    return true;
}
void EList::resizeEvent(QResizeEvent *event)
{
    QPointer<EList> guard(this);
    QListWidget::resizeEvent(event);
    if (guard)
        arrange();
}
bool EList::event(QEvent *event)
{
    QPointer<EList> guard(this);
    const bool result = QListWidget::event(event);
    if (guard && (event->type() == QEvent::LayoutRequest || event->type() == QEvent::Show) && m_pager)
        arrange();
    return result;
}
void EList::paintEvent(QPaintEvent *event)
{
    QPointer<EList> guard(this);
    refreshItemWidgets();
    if (!guard)
        return;
    QListWidget::paintEvent(event);
    if (guard)
        refreshSticky();
}
void EList::refreshRowSizes()
{
    if (m_rebuilding || m_updatingWidgets)
        return;
    QPointer<EList> guard(this);
    const auto revision = m_revision;
    const bool simple   = qobject_cast<EListy *>(this);
    QScopedPointer<EListItem> measurement;
    for (int row = 0; row < count(); ++row)
    {
        auto *native = item(row);
        const bool header = native->data(Qt::UserRole + 5).toBool();
        int height        = m_itemHeight > 0 ? m_itemHeight : 43;
        if (header)
        {
            EText text;
            auto font = text.font();
            font.setBold(true);
            text.setFont(font);
            text.setText(native->text());
            text.setMargin(10);
            height = text.sizeHint().height();
        }
        else if (!simple && !m_factory && m_columns == 1)
        {
            if (!measurement)
            {
                measurement.reset(new EListItem);
                measurement->resize(viewport()->width(), 48);
            }
            measurement->setItemData(native->data(Qt::UserRole));
            height = measurement->sizeHint().height();
        }
        if (m_columns > 1)
            height = qMax(1, m_grid.value("itemHeight", 120).toInt());
        if (const QPointer<QWidget> custom = itemWidget(native))
        {
            if (m_columns == 1)
            {
                const QPersistentModelIndex modelIndex(indexFromItem(native));
                custom->resize(viewport()->width(), custom->height());
                if (!guard || !custom || revision != m_revision || !modelIndex.isValid())
                    return;
                auto hint = custom->sizeHint();
                if (!guard || !custom || revision != m_revision || !modelIndex.isValid())
                    return;
                height = hint.height() < 0 ? custom->height() : hint.height();
            }
        }
        const int gutter = qMax(0, m_grid.value("gutter", 12).toInt());
        auto hint = QSize(m_columns > 1 ? qMax(0, viewport()->width() / m_columns - gutter) : viewport()->width(),
                          m_columns > 1 ? qMax(0, height - gutter) : height);
        if (native->sizeHint() != hint)
            native->setSizeHint(hint);
        if (!guard || revision != m_revision)
            return;
    }
    if (m_columns > 1)
    {
        executeDelayedItemsLayout();
        if (!guard || revision != m_revision)
            return;
        for (int row = 0; row < count(); ++row)
        {
            setPositionForIndex(QPoint(row % m_columns * gridSize().width(), row / m_columns * gridSize().height()),
                                model()->index(row, 0));
            if (auto *widget = itemWidget(item(row)))
                widget->setGeometry(visualItemRect(item(row)));
            if (!guard || revision != m_revision)
                return;
        }
        verticalScrollBar()->setRange(
            0, qMax(0, ((count() + m_columns - 1) / m_columns) * gridSize().height() - viewport()->height()));
    }
}
bool EList::eventFilter(QObject *object, QEvent *event)
{
    if (event->type() == QEvent::LayoutRequest)
    {
        QPointer<EList> guard(this);
        if (object == m_header || object == m_footer || object == m_headerText || object == m_footerText)
            arrange();
        else
        {
            QPointer<QWidget> child = qobject_cast<QWidget *>(object);
            const int row           = m_itemWidgets.key(child, -1);
            if (child && row >= 0 && m_columns == 1 && !m_updatingWidgets)
            {
                const QPersistentModelIndex index(model()->index(row, 0));
                const auto hint = child->sizeHint();
                if (!child || !guard)
                    return !child;
                if (index.isValid() && m_itemWidgets.value(index.row()) == child)
                {
                    const QSize size(viewport()->width(), hint.height() < 0 ? child->height() : hint.height());
                    auto *native = item(index.row());
                    if (native && native->sizeHint() != size)
                        native->setSizeHint(size);
                    if (!child)
                        return true;
                }
            }
        }
        if (guard)
            scheduleItemWidgets();
    }
    return false;
}
EListy::EListy(QWidget *parent) : EList(parent)
{
    setUniformItemSizes(false);
    setStyleSheet("QListWidget{background:transparent;border:0;}QListWidget::item{padding:0;margin:0;border:0;min-"
                  "height:0;min-width:0;}");
    setVirtual(true);
}
}
