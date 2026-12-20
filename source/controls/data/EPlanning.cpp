#include <QDrag>
#include <cmath>
#include <QTimer>
#include <QPainter>
#include <QMimeData>
#include <QDataStream>
#include <QHBoxLayout>
#include <QSignalBlocker>

#include "EData.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
bool sameKey(const QVariant &first, const QVariant &second)
{
    return first.userType() == second.userType() && first == second;
}
bool containsKey(const QVariantList &values, const QVariant &value)
{
    for (const auto &candidate : values)
        if (sameKey(candidate, value))
            return true;
    return false;
}
class TaskPanel : public EContainer
{
public:
    using EContainer::EContainer;

protected:
    void paintEvent(QPaintEvent *event) override
    {
        QPainter painter(this);
        const auto tokens = EControlStyle::tokens();
        EControlStyle::drawSurface(painter, rect(), 8, tokens.surfaceHover, tokens.border);
        painter.end();
        EContainer::paintEvent(event);
    }
};
class TaskColumn : public QListWidget
{
public:
    explicit TaskColumn(QWidget *parent);

protected:
    QStringList mimeTypes() const override;
    void startDrag(Qt::DropActions actions) override;
    Qt::DropActions supportedDropActions() const override;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QMimeData *mimeData(const QList<QListWidgetItem *> &items) const override;
#else
    QMimeData *mimeData(const QList<QListWidgetItem *> items) const override;
#endif
    bool dropMimeData(int index, const QMimeData *payload, Qt::DropAction action) override;

public:
    std::function<bool(const QVariant &, int)> onDrop;
};
TaskColumn::TaskColumn(QWidget *parent) : QListWidget(parent)
{
    setDragEnabled(true);
    setAcceptDrops(true);
    setDropIndicatorShown(true);
    setWordWrap(true);
    setDefaultDropAction(Qt::MoveAction);
    setSpacing(4);
}
QStringList TaskColumn::mimeTypes() const
{
    return {"application/x-eui-task"};
}
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
QMimeData *TaskColumn::mimeData(const QList<QListWidgetItem *> &items) const
#else
QMimeData *TaskColumn::mimeData(const QList<QListWidgetItem *> items) const
#endif
{
    auto *payload = new QMimeData;
    if (!items.isEmpty())
    {
        QByteArray bytes;
        QDataStream stream(&bytes, QIODevice::WriteOnly);
        stream << items.first()->data(Qt::UserRole);
        payload->setData(mimeTypes().first(), bytes);
    }
    return payload;
}
bool TaskColumn::dropMimeData(int index, const QMimeData *payload, Qt::DropAction)
{
    if (!onDrop || !payload->hasFormat(mimeTypes().first()))
        return false;
    QDataStream stream(payload->data(mimeTypes().first()));
    QVariant key;
    stream >> key;
    return stream.status() == QDataStream::Ok && onDrop(key, index);
}
void TaskColumn::startDrag(Qt::DropActions)
{
    const auto selection = selectedItems();
    if (selection.isEmpty() || !selection.first()->flags().testFlag(Qt::ItemIsDragEnabled))
        return;
    QPointer<QDrag> drag = new QDrag(this);
    drag->setMimeData(mimeData(selection));
    drag->setPixmap(viewport()->grab(visualItemRect(selection.first())));
    drag->exec(Qt::MoveAction);
    if (drag)
        drag->deleteLater();
}
Qt::DropActions TaskColumn::supportedDropActions() const
{
    return Qt::MoveAction;
}
}
ETaskBoard::ETaskBoard(QWidget *parent) : QWidget(parent), m_search(new EInput(this)), m_scroll(new EScrollbar(this))
{
    auto *column = new QVBoxLayout(this);
    column->setContentsMargins(0, 0, 0, 0);
    column->setSpacing(12);
    m_search->setPrefixIcon(int(EIcons::IconType::MAGNIFIER));
    m_search->setPlaceholderText(EConfigProvider::textFor(this, "Search2"));
    m_search->setClearable(true);
    m_search->hide();
    column->addWidget(m_search);
    column->addWidget(m_scroll, 1);
    connect(m_search, &EInput::textChanged, this, &ETaskBoard::setFilter);
    connect(ETheme::instance(), &ETheme::changed, this, &ETaskBoard::rebuild);
    setColumns({QVariantMap{{"key", "todo"}, {"title", EConfigProvider::textFor(this, "TaskTodo")}},
                QVariantMap{{"key", "doing"}, {"title", EConfigProvider::textFor(this, "TaskDoing")}},
                QVariantMap{{"key", "done"}, {"title", EConfigProvider::textFor(this, "TaskDone")}}});
}
bool ETaskBoard::readOnly() const
{
    return m_readOnly;
}
bool ETaskBoard::draggable() const
{
    return m_draggable;
}
bool ETaskBoard::filterable() const
{
    return m_filterable;
}
int ETaskBoard::columnWidth() const
{
    return m_columnWidth;
}
QString ETaskBoard::keyField() const
{
    return m_keyField;
}
QString ETaskBoard::titleField() const
{
    return m_titleField;
}
QString ETaskBoard::statusField() const
{
    return m_statusField;
}
QString ETaskBoard::filterText() const
{
    return m_filter;
}
QVariantList ETaskBoard::tasks() const
{
    return m_tasks;
}
QVariantList ETaskBoard::columns() const
{
    return m_columns;
}
QString ETaskBoard::errorString() const
{
    return m_error;
}
QSize ETaskBoard::sizeHint() const
{
    return QSize(qMin(900, m_columns.size() * (m_columnWidth + 12)), 380);
}
void ETaskBoard::setReadOnly(bool readOnly)
{
    m_readOnly = readOnly;
    ++m_revision;
    rebuild();
}
void ETaskBoard::setDraggable(bool draggable)
{
    m_draggable = draggable;
    ++m_revision;
    rebuild();
}
void ETaskBoard::setFilterable(bool filterable)
{
    m_filterable = filterable;
    m_search->setVisible(filterable);
}
void ETaskBoard::setColumnWidth(int width)
{
    m_columnWidth = qBound(64, width, 4096);
    ++m_revision;
    QPointer<ETaskBoard> guard(this);
    rebuild();
    if (guard)
        updateGeometry();
}
void ETaskBoard::setKeyField(const QString &field)
{
    m_keyField = field;
    ++m_revision;
    validate(m_columns, m_tasks);
    rebuild();
}
void ETaskBoard::setTitleField(const QString &field)
{
    m_titleField = field;
    ++m_revision;
    rebuild();
}
void ETaskBoard::setStatusField(const QString &field)
{
    m_statusField = field;
    ++m_revision;
    validate(m_columns, m_tasks);
    rebuild();
}
void ETaskBoard::setFilterText(const QString &filter)
{
    setFilter(filter);
}
void ETaskBoard::setFilter(const QString &filter)
{
    m_filter = filter;
    ++m_revision;
    const QSignalBlocker blocker(m_search);
    m_search->setText(filter);
    rebuild();
}
void ETaskBoard::setBeforeMove(std::function<bool(const QVariantMap &, const QVariant &, int)> handler)
{
    m_beforeMove = std::move(handler);
    ++m_revision;
}
void ETaskBoard::setCardFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory)
{
    m_cardFactory = std::move(factory);
    ++m_revision;
    rebuild();
}
QVariantList ETaskBoard::tasksFor(const QVariant &status) const
{
    QVariantList result;
    if (!m_error.isEmpty())
        return result;
    for (const auto &task : m_tasks)
    {
        const auto entry = task.toMap();
        if (sameKey(entry.value(m_statusField), status) &&
            entry.value(m_titleField).toString().contains(m_filter, Qt::CaseInsensitive))
            result.append(task);
    }
    return result;
}
bool ETaskBoard::validate(const QVariantList &columns, const QVariantList &tasks)
{
    QVariantList statuses, keys;
    for (const auto &column : columns)
    {
        const auto key = column.toMap().value("key");
        if (!key.isValid() || containsKey(statuses, key))
        {
            m_error = "invalid-column-key";
            return false;
        }
        statuses.append(key);
    }
    for (const auto &task : tasks)
    {
        const auto entry = task.toMap();
        const auto key   = entry.value(m_keyField);
        if (!key.isValid() || containsKey(keys, key) || !containsKey(statuses, entry.value(m_statusField)))
        {
            m_error = "invalid-task-key-or-status";
            return false;
        }
        keys.append(key);
    }
    m_error.clear();
    return true;
}
bool ETaskBoard::setColumns(const QVariantList &columns)
{
    if (!validate(columns, m_tasks))
        return false;
    m_columns = columns;
    ++m_revision;
    QPointer<ETaskBoard> guard(this);
    rebuild();
    if (guard)
        updateGeometry();
    return true;
}
bool ETaskBoard::setTasks(const QVariantList &tasks)
{
    if (!validate(m_columns, tasks))
        return false;
    m_tasks = tasks;
    ++m_revision;
    QPointer<ETaskBoard> guard(this);
    rebuild();
    if (guard)
        emit changed(tasks);
    return true;
}
void ETaskBoard::rebuild()
{
    if (m_rebuilding)
        return;
    m_rebuilding = true;
    auto *body   = new QWidget;
    auto *row    = new QHBoxLayout(body);
    row->setContentsMargins(0, 0, 0, 0);
    row->setAlignment(Qt::AlignLeft);
    row->setSpacing(12);
    const auto columns  = m_columns;
    const auto factory  = m_cardFactory;
    const auto revision = m_revision;
    const auto tokens   = EControlStyle::tokens();
    QPointer<ETaskBoard> guard(this);
    for (const auto &column : columns)
    {
        const auto definition = column.toMap();
        const auto entries    = tasksFor(definition.value("key"));
        auto *panel           = new TaskPanel(body);
        panel->setFixedWidth(m_columnWidth);
        panel->setObjectName("taskBoardPanel");
        // QListWidget adds half of the eight-pixel card gap around the outer items.
        panel->contentLayout()->setContentsMargins(8, 16, 8, 8);
        panel->setSpacing(8);
        auto *header = new QWidget(panel);
        header->setFixedHeight(24);
        auto *heading = new QHBoxLayout(header);
        heading->setContentsMargins(22, 0, 4, 0);
        heading->setSpacing(8);
        const EStyle styles[] = {EStyle::Info, EStyle::Primary, EStyle::Success};
        auto *dot             = new ERectangle(header);
        dot->setFixedSize(6, 6);
        dot->setRadius(3);
        dot->setBorderWidth(0);
        dot->setColor(EControlStyle::seed(int(styles[row->count() % 3])));
        dot->move(8, 8);
        auto *title = new EText(definition.value("title").toString(), header);
        auto font   = title->font();
        font.setBold(true);
        title->setFont(font);
        title->setTruncated(true);
        title->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        title->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        heading->addWidget(title, 1);
        auto *badge = new ERectangle(header);
        badge->setColor(tokens.surface);
        badge->setRadius(12);
        badge->setBorderWidth(0);
        auto *count = new EText(QString::number(entries.size()), badge);
        count->setFont(EControlStyle::font(int(ESize::Small)));
        count->setColor(tokens.textSecondary);
        const auto countSize = count->sizeHint();
        badge->setFixedSize(qMax(24, countSize.width() + 12), 24);
        EControlStyle::centerLabel(count, countSize);
        heading->addWidget(badge);
        panel->addWidget(header);
        auto *list = new TaskColumn(panel);
        list->setObjectName("taskBoardColumn");
        list->setProperty("columnKey", definition.value("key"));
        list->setStyleSheet(
            QString("QListWidget{border:0;background:transparent;}QListWidget::item{padding:%6;border:1px solid "
                    "%1;border-radius:6px;background:%2;color:%3;}QListWidget::item:disabled{color:%4;}QListWidget::"
                    "item:hover{border-color:%5;}")
                .arg(tokens.border.name(),
                     tokens.surface.name(),
                     tokens.textRegular.name(),
                     tokens.textDisabled.name(),
                     ETheme::instance()->primary().name(),
                     factory ? QStringLiteral("11px") : QStringLiteral("5px 10px")));
        panel->addWidget(list, 1);
        row->addWidget(panel);
        list->setDragEnabled(m_draggable && !m_readOnly);
        list->setAcceptDrops(m_draggable && !m_readOnly && !definition.value("disabled").toBool());
        for (const auto &raw : entries)
        {
            const auto entry = raw.toMap();
            auto *item       = new QListWidgetItem(entry.value(m_titleField).toString(), list);
            item->setSizeHint(QSize(m_columnWidth - 48, 72));
            item->setData(Qt::UserRole, entry.value(m_keyField));
            item->setData(Qt::UserRole + 1, entry);
            if (entry.value("disabled").toBool())
                item->setFlags(Qt::NoItemFlags);
            QWidget *card = nullptr;
            try
            {
                card = factory ? factory(entry, list->viewport()) : nullptr;
            }
            catch (...)
            {
            }
            if (!guard || revision != m_revision)
            {
                delete body;
                if (guard)
                {
                    m_rebuilding = false;
                    QTimer::singleShot(0, this, &ETaskBoard::rebuild);
                }
                return;
            }
            if (card && card != this && card != body && !card->isAncestorOf(this))
            {
                item->setText(QString());
                item->setSizeHint(card->sizeHint().expandedTo(QSize(m_columnWidth - 48, 72)));
                card->setAttribute(Qt::WA_TransparentForMouseEvents);
                card->setEnabled(!entry.value("disabled").toBool());
                list->setItemWidget(item, card);
            }
        }
        connect(list,
                &QListWidget::itemClicked,
                this,
                [this](QListWidgetItem *item) { emit taskClicked(item->data(Qt::UserRole + 1).toMap()); });
        list->onDrop = [this, definition](const QVariant &key, int index)
        { return moveTask(key, definition.value("key"), index); };
    }
    if (auto *previous = m_scroll->takeWidget())
    {
        previous->hide();
        previous->deleteLater();
    }
    m_scroll->setWidget(body);
    m_rebuilding = false;
}
bool ETaskBoard::moveTask(const QVariant &key, const QVariant &status, int position)
{
    if (!isEnabled() || m_readOnly || !validate(m_columns, m_tasks) || position < -1)
        return false;
    QVariantMap column;
    for (const auto &raw : m_columns)
        if (sameKey(raw.toMap().value("key"), status))
            column = raw.toMap();
    if (column.isEmpty() || column.value("disabled").toBool())
        return false;
    int index = -1;
    for (int i = 0; i < m_tasks.size(); ++i)
        if (sameKey(m_tasks[i].toMap().value(m_keyField), key))
            index = i;
    if (index < 0 || m_tasks[index].toMap().value("disabled").toBool())
        return false;
    auto entry          = m_tasks[index].toMap();
    const auto previous = entry.value(m_statusField);
    auto result         = m_tasks;
    result.removeAt(index);
    QList<int> destination;
    for (int i = 0; i < result.size(); ++i)
        if (sameKey(result[i].toMap().value(m_statusField), status))
            destination.append(i);
    if (position == -1)
        position = destination.size();
    const auto limit = column.value("limit").toDouble();
    if (position > destination.size() ||
        std::isfinite(limit) && limit > 0 && !sameKey(previous, status) && destination.size() >= limit)
        return false;
    const auto revision   = m_revision;
    const auto beforeMove = m_beforeMove;
    QPointer<ETaskBoard> guard(this);
    try
    {
        if (beforeMove && !beforeMove(entry, status, position))
            return false;
    }
    catch (...)
    {
        return false;
    }
    if (!guard || m_revision != revision || !isEnabled() || m_readOnly)
        return false;
    const int insert     = position < destination.size() ? destination[position] : result.size();
    entry[m_statusField] = status;
    result.insert(insert, entry);
    if (result == m_tasks)
        return false;
    m_tasks = result;
    ++m_revision;
    rebuild();
    if (!guard)
        return true;
    emit taskMoved(entry, previous, status, position);
    if (guard)
        emit changed(m_tasks);
    return true;
}
}
