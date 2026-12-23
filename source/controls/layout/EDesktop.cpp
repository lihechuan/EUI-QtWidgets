#include <QMenu>
#include <QLabel>
#include <QScreen>
#include <QToolBar>
#include <QGroupBox>
#include <QKeyEvent>
#include <QBoxLayout>
#include <QUndoStack>
#include <QDockWidget>
#include <QMouseEvent>
#include <QToolButton>
#include <QButtonGroup>
#include <QMdiSubWindow>
#include <QSignalBlocker>

#include "EDesktop.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
bool dockArea(Qt::DockWidgetArea area)
{
    return area == Qt::LeftDockWidgetArea || area == Qt::RightDockWidgetArea || area == Qt::TopDockWidgetArea ||
           area == Qt::BottomDockWidgetArea;
}

class ValueCommand : public QUndoCommand
{
public:
    ValueCommand(const QString &name, const QVariant &value);

    const QVariant value;
};
ValueCommand::ValueCommand(const QString &name, const QVariant &value) : QUndoCommand(name), value(value)
{
}
}

EDockManager::EDockManager(QWidget *parent) : QMainWindow(parent, Qt::Widget)
{
    setWindowFlags(Qt::Widget);
    setDockNestingEnabled(true);
    setDockOptions(AllowNestedDocks | AllowTabbedDocks | GroupedDragging);
}
QDockWidget *EDockManager::panel(const QString &id) const
{
    return findChild<QDockWidget *>("eui.panel." + id, Qt::FindDirectChildrenOnly);
}
QByteArray EDockManager::saveLayout() const
{
    return saveState(1);
}
bool EDockManager::restoreLayout(const QByteArray &layout)
{
    if (layout.isEmpty())
        return false;
    const auto previous = saveLayout();
    if (restoreState(layout, 1))
        return true;
    restoreState(previous, 1);
    return false;
}
bool EDockManager::addPanel(const QString &id, const QString &title, QWidget *content, Qt::DockWidgetArea area)
{
    if (!content || content == this || content->isAncestorOf(this) || id.isEmpty() || panel(id) || !dockArea(area))
        return false;
    auto *dock = new QDockWidget(title, this);
    dock->setObjectName("eui.panel." + id);
    dock->setWidget(content);
    addDockWidget(area, dock);
    return true;
}
bool EDockManager::dock(const QString &id, Qt::DockWidgetArea area)
{
    auto *item = panel(id);
    if (!item || !dockArea(area) || !item->isAreaAllowed(area))
        return false;
    item->setFloating(false);
    addDockWidget(area, item);
    item->show();
    return true;
}
bool EDockManager::merge(const QString &first, const QString &second)
{
    auto *a = panel(first);
    auto *b = panel(second);
    if (!a || !b || a == b || a->isFloating() || !b->isAreaAllowed(dockWidgetArea(a)))
        return false;
    b->setFloating(false);
    tabifyDockWidget(a, b);
    b->show();
    b->raise();
    return true;
}
bool EDockManager::floatPanel(const QString &id, const QPoint &position)
{
    auto *item = panel(id);
    if (!item || !(item->features() & QDockWidget::DockWidgetFloatable))
        return false;
    item->setFloating(true);
    item->move(mapToGlobal(position));
    item->show();
    return true;
}

EMdiArea::EMdiArea(QWidget *parent) : QMdiArea(parent)
{
    setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    const auto applyTheme = [this] { setBackground(EControlStyle::tokens().surfaceHover); };
    connect(ETheme::instance(), &ETheme::changed, this, applyTheme);
    applyTheme();
}
QString EMdiArea::activeId() const
{
    const auto *window = activeSubWindow();
    return window ? window->objectName() : QString();
}
QMdiSubWindow *EMdiArea::document(const QString &id) const
{
    const auto windows = subWindowList();
    for (auto *window : windows)
        if (window->objectName() == id)
            return window;
    return nullptr;
}
bool EMdiArea::add(const QString &id, const QString &title, QWidget *content)
{
    if (id.isEmpty() || document(id) || !content || content == this || content->isAncestorOf(this) ||
        isAncestorOf(content))
        return false;
    auto *window = addSubWindow(content);
    window->setObjectName(id);
    window->setWindowTitle(title);
    window->setAttribute(Qt::WA_DeleteOnClose);
    window->show();
    setActiveSubWindow(window);
    return true;
}
bool EMdiArea::closeDocument(const QString &id)
{
    auto *window = document(id);
    return window && window->close();
}
bool EMdiArea::activate(const QString &id)
{
    auto *window = document(id);
    if (!window)
        return false;
    if (window->isMinimized())
        window->showNormal();
    setActiveSubWindow(window);
    return true;
}
bool EMdiArea::arrange(const QString &mode)
{
    const auto windows = subWindowList();
    if (windows.isEmpty() || !isEnabled())
        return false;
    if (mode == "tile")
        tileSubWindows();
    else if (mode == "cascade")
        cascadeSubWindows();
    else if (mode == "horizontal" || mode == "vertical")
    {
        const bool horizontal = mode == "horizontal";
        const auto bounds     = viewport()->size();
        const int extent      = horizontal ? bounds.width() : bounds.height();
        const int count       = windows.size();
        for (auto *window : windows)
        {
            const QSize required = window->minimumSizeHint().expandedTo(window->minimumSize());
            if (required.width() > bounds.width() / (horizontal ? count : 1) ||
                required.height() > bounds.height() / (horizontal ? 1 : count))
                return false;
        }
        for (int i = 0; i < count; ++i)
        {
            auto *window = windows.at(i);
            if (window->isMaximized() || window->isMinimized())
                window->showNormal();
            const int start = extent * i / count;
            const int size  = extent * (i + 1) / count - start;
            window->setGeometry(horizontal ? QRect(start, 0, size, bounds.height())
                                           : QRect(0, start, bounds.width(), size));
        }
    }
    else
        return false;
    return true;
}
bool EMdiArea::setDocumentGeometry(const QString &id, const QRect &rect)
{
    auto *window = document(id);
    if (!window || !rect.isValid())
        return false;
    if (!isVisible())
    {
        window->setGeometry(rect);
        return true;
    }
    const auto size = rect.size().expandedTo(window->minimumSizeHint()).boundedTo(viewport()->size());
    const auto x    = qBound(0, rect.x(), viewport()->width() - size.width());
    const auto y    = qBound(0, rect.y(), viewport()->height() - size.height());
    window->setGeometry(QRect(QPoint(x, y), size));
    return true;
}

EStatusBar::EStatusBar(QWidget *parent) : QStatusBar(parent)
{
    setSizeGripEnabled(false);
    m_label = new QLabel(this);
    m_label->setTextFormat(Qt::PlainText);
    addWidget(m_label, 1);
}
void EStatusBar::setText(const QString &value)
{
    m_label->setText(value);
}
QString EStatusBar::text() const
{
    return m_label->text();
}
QString EStatusBar::displayText() const
{
    return currentMessage().isEmpty() ? text() : currentMessage();
}
bool EStatusBar::showMessage(const QString &message, int timeout)
{
    if (timeout < 0)
        return false;
    QStatusBar::showMessage(message, timeout);
    return true;
}

EUndoView::EUndoView(QWidget *parent) : QUndoView(parent)
{
    m_history = new QUndoStack(this);
    setStack(m_history);
    setEmptyLabel(EConfigProvider::textFor(this, "UndoInitial"));
    connect(m_history, &QUndoStack::indexChanged, this, [this] { emit valueChanged(currentValue()); });
}
EUndoView::~EUndoView()
{
    // QUndoStack clears its commands during child teardown, after m_initial has been destroyed.
    disconnect(m_history, &QUndoStack::indexChanged, this, nullptr);
}
int EUndoView::position() const
{
    return m_history->index();
}
QVariant EUndoView::currentValue() const
{
    const auto *command =
        position() > 0 ? dynamic_cast<const ValueCommand *>(m_history->command(position() - 1)) : nullptr;
    return command ? command->value : m_initial;
}
bool EUndoView::undo()
{
    return goTo(position() - 1);
}
bool EUndoView::redo()
{
    return goTo(position() + 1);
}
bool EUndoView::goTo(int step)
{
    if (step < 0 || step > m_history->count())
        return false;
    m_history->setIndex(step);
    return true;
}
void EUndoView::reset(const QVariant &initial)
{
    m_initial = initial;
    if (!m_history->count())
        emit valueChanged(initial);
    else
        m_history->clear();
}
bool EUndoView::setLimit(int limit)
{
    if (limit < 0)
        return false;
    if (limit == m_history->undoLimit())
        return true;
    const int cursor = position();
    const int start  = limit ? qMax(0, cursor - limit) : 0;
    const int end    = limit ? qMin(m_history->count(), start + limit) : m_history->count();
    QList<QPair<QString, QVariant>> commands;
    for (int i = 0; i < end; ++i)
    {
        const auto *command = dynamic_cast<const ValueCommand *>(m_history->command(i));
        if (!command)
            return false;
        if (i < start)
            m_initial = command->value;
        else
            commands.append(qMakePair(command->text(), command->value));
    }
    {
        const QSignalBlocker block(this);
        m_history->clear();
        m_history->setUndoLimit(limit);
        for (const auto &entry : commands)
            m_history->push(new ValueCommand(entry.first, entry.second));
        m_history->setIndex(cursor - start);
    }
    emit valueChanged(currentValue());
    return true;
}
bool EUndoView::push(const QString &name, const QVariant &value)
{
    if (name.isEmpty() || !isEnabled())
        return false;
    if (m_history->undoLimit() > 0 && position() == m_history->undoLimit())
    {
        const auto *first = dynamic_cast<const ValueCommand *>(m_history->command(0));
        if (first)
            m_initial = first->value;
    }
    m_history->push(new ValueCommand(name, value));
    return true;
}

ERibbon::ERibbon(QWidget *parent) : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    m_bar = new QToolBar(this);
    m_bar->hide();
    m_tabs = new QTabWidget(this);
    m_tabs->setDocumentMode(true);
    layout->addWidget(m_bar);
    layout->addWidget(m_tabs);
    connect(m_tabs, &QTabWidget::currentChanged, this, &ERibbon::pageChanged);
}
int ERibbon::currentIndex() const
{
    return m_tabs->currentIndex();
}
QString ERibbon::context() const
{
    return m_context;
}
QVariantList ERibbon::pages() const
{
    return m_pages;
}
QVariantList ERibbon::visiblePages() const
{
    return m_visible;
}
QVariantList ERibbon::quickActions() const
{
    return m_actions;
}
QVariantMap ERibbon::currentPage() const
{
    return m_visible.value(currentIndex()).toMap();
}
void ERibbon::setPages(const QVariantList &pages)
{
    m_pages = pages;
    refresh();
}
void ERibbon::setContext(const QString &context)
{
    m_context = context;
    refresh();
}
void ERibbon::setQuickActions(const QVariantList &actions)
{
    m_actions = actions;
    m_bar->clear();
    populate(m_bar, actions);
    m_bar->setVisible(!actions.isEmpty());
}
bool ERibbon::invoke(const QVariantMap &action)
{
    if (!isEnabled() || !action.contains("id") || action.value("disabled").toBool())
        return false;
    emit triggered(action.value("id"));
    return true;
}
bool ERibbon::select(int index)
{
    if (index < 0 || index >= m_tabs->count() || !m_tabs->isTabEnabled(index))
        return false;
    m_tabs->setCurrentIndex(index);
    return true;
}
void ERibbon::populate(QToolBar *bar, const QVariantList &actions)
{
    bar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    for (const auto &entry : actions)
    {
        const auto action = entry.toMap();
        if (action.value("separator").toBool())
        {
            bar->addSeparator();
            continue;
        }
        auto *item = bar->addAction(action.value("icon").value<QIcon>(), action.value("label").toString());
        item->setEnabled(!action.value("disabled").toBool());
        connect(item, &QAction::triggered, this, [this, action] { invoke(action); });
    }
}
void ERibbon::refresh()
{
    const auto current = currentPage();
    {
        const QSignalBlocker block(m_tabs);
        while (m_tabs->count())
            delete m_tabs->widget(0);
        m_visible.clear();
        for (const auto &value : m_pages)
        {
            const auto page    = value.toMap();
            const auto context = page.value("context").toString();
            if (!context.isEmpty() && context != m_context)
                continue;
            m_visible.append(page);
            auto *content     = new QWidget;
            auto *layout      = new QHBoxLayout(content);
            const auto groups = page.value("groups").toList();
            for (const auto &entry : groups)
            {
                const auto group = entry.toMap();
                auto *frame      = new QGroupBox(group.value("label").toString(), content);
                auto *box        = new QVBoxLayout(frame);
                auto *bar        = new QToolBar(frame);
                populate(bar, group.value("actions").toList());
                box->addWidget(bar);
                layout->addWidget(frame);
            }
            layout->addStretch();
            const int index = m_tabs->addTab(content, page.value("label").toString());
            m_tabs->setTabEnabled(index, !page.value("disabled").toBool());
        }
        select(m_visible.indexOf(current));
    }
    emit pageChanged(currentIndex());
}

ESystemTrayIcon::ESystemTrayIcon(QObject *parent) : QSystemTrayIcon(parent)
{
    m_menu = new QMenu;
    setContextMenu(m_menu);
}
ESystemTrayIcon::~ESystemTrayIcon()
{
    hide();
    setContextMenu(nullptr);
    delete m_menu;
}
bool ESystemTrayIcon::available() const
{
    return isSystemTrayAvailable();
}
bool ESystemTrayIcon::shown() const
{
    return available() && isVisible() && !icon().isNull();
}
QVariantList ESystemTrayIcon::actions() const
{
    return m_actions;
}
void ESystemTrayIcon::setActions(const QVariantList &actions)
{
    m_actions = actions;
    m_menu->clear();
    for (int i = 0; i < actions.size(); ++i)
    {
        const auto entry = actions.at(i).toMap();
        if (entry.value("separator").toBool())
        {
            m_menu->addSeparator();
            continue;
        }
        auto *action = m_menu->addAction(entry.value("label").toString());
        action->setEnabled(!entry.value("disabled").toBool());
        connect(action, &QAction::triggered, this, [this, i] { invoke(i); });
    }
}
bool ESystemTrayIcon::invoke(int index)
{
    const auto item = m_actions.value(index).toMap();
    if (item.isEmpty() || item.value("disabled").toBool() || item.value("separator").toBool())
        return false;
    emit actionTriggered(item.value("id", index));
    return true;
}
bool ESystemTrayIcon::notify(const QString &title, const QString &message, int duration)
{
    if (!shown() || !supportsMessages() || duration < 0)
        return false;
    showMessage(title, message, Information, duration);
    return true;
}

ETrigger::ETrigger(QWidget *parent) : QFrame(parent, Qt::Popup)
{
    setFrameShape(StyledPanel);
    new QVBoxLayout(this);
}
QWidget *ETrigger::target() const
{
    return m_target;
}
void ETrigger::setTarget(QWidget *target)
{
    if (target == this || isAncestorOf(target))
        return;
    if (m_target)
        m_target->removeEventFilter(this);
    hide();
    m_target = target;
    if (target)
        target->installEventFilter(this);
}
void ETrigger::setContent(QWidget *content)
{
    if (content == this || content == m_content || content && (content->isAncestorOf(this) || content == m_target))
        return;
    if (m_content)
    {
        layout()->removeWidget(m_content);
        m_content->hide();
        m_content->setParent(nullptr);
    }
    m_content = content;
    if (content)
        layout()->addWidget(content);
}
bool ETrigger::open()
{
    if (!m_target || !m_target->isEnabled() || !m_target->isVisible() || !isEnabled())
        return false;
    adjustSize();
    const auto area = m_target->screen()->availableGeometry();
    auto position   = m_target->mapToGlobal(QPoint(0, m_target->height()));
    if (position.y() + height() > area.bottom())
        position.setY(position.y() - height() - m_target->height());
    position.setX(qBound(area.left(), position.x(), qMax(area.left(), area.right() + 1 - width())));
    position.setY(qBound(area.top(), position.y(), qMax(area.top(), area.bottom() + 1 - height())));
    move(position);
    show();
    return true;
}
bool ETrigger::eventFilter(QObject *target, QEvent *event)
{
    if (target == m_target)
    {
        if (event->type() == QEvent::Hide || event->type() == QEvent::Destroy)
            hide();
        if ((event->type() == QEvent::MouseButtonRelease &&
             static_cast<QMouseEvent *>(event)->button() == Qt::LeftButton) ||
            (event->type() == QEvent::KeyPress && static_cast<QKeyEvent *>(event)->key() == Qt::Key_Down))
        {
            if (isVisible())
                hide();
            else
                open();
        }
    }
    return QFrame::eventFilter(target, event);
}

EBottomNavigation::EBottomNavigation(QWidget *parent) : QWidget(parent)
{
    auto *row = new QHBoxLayout(this);
    row->setSpacing(0);
    row->setContentsMargins(0, 0, 0, 0);
    m_group = new QButtonGroup(this);
    connect(m_group, &QButtonGroup::idClicked, this, &EBottomNavigation::currentChanged);
}
int EBottomNavigation::currentIndex() const
{
    return m_group->checkedId();
}
QVariantList EBottomNavigation::items() const
{
    return m_items;
}
void EBottomNavigation::setItems(const QVariantList &items)
{
    const int previous = currentIndex();
    qDeleteAll(m_group->buttons());
    m_items = items;
    for (int i = 0; i < items.size(); ++i)
    {
        const auto item  = items.at(i).toMap();
        auto *button     = new QToolButton(this);
        const auto badge = item.value("badge").toString();
        button->setText(item.value("label", items.at(i)).toString() + (badge.isEmpty() ? QString() : "  " + badge));
        button->setIcon(item.value("icon").value<QIcon>());
        button->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        button->setEnabled(!item.value("disabled").toBool());
        button->setCheckable(true);
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        m_group->addButton(button, i);
        layout()->addWidget(button);
    }
    if (!select(previous))
        step(1);
}
bool EBottomNavigation::select(int index)
{
    auto *button = m_group->button(index);
    if (!button || !button->isEnabled())
        return false;
    if (button->isChecked())
        return true;
    button->setChecked(true);
    emit currentChanged(index);
    return true;
}
bool EBottomNavigation::step(int delta)
{
    if (!delta || m_items.isEmpty())
        return false;
    int index       = currentIndex();
    const int count = m_items.size();
    for (int n = 0; n < count; ++n)
    {
        index = (index + (delta > 0 ? 1 : -1) + count) % count;
        if (select(index))
            return true;
    }
    return false;
}
}
