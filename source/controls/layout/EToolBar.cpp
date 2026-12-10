#include <QAction>
#include <QPainter>
#include <QKeyEvent>
#include <QShortcut>
#include <QScopeGuard>
#include <QToolButton>
#include <QResizeEvent>

#include "ELayout.h"
#include "../../EIcons.h"
#include "../basic/EBasic.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"
#include "../navigation/ENavigation.h"

namespace EUI
{
class EToolBar::State
{
public:
    int natural = 0;
    int visible = 0;
    bool mode   = false;
    QVariantList model;
    quint64 revision = 0;
    bool showText    = true;
    QList<int> sources;
    bool refreshing = false;
    QList<QWidget *> controls;
    ESize size          = ESize::Medium;
    EDropdown *overflow = nullptr;
    QList<QShortcut *> shortcuts;
    QMap<int, QPointer<QAction>> actions;
    Qt::Alignment alignment = Qt::AlignLeft;
    QList<QMetaObject::Connection> connections;
    std::function<void(const QVariant &)> handler;
};

EToolBar::EToolBar(QWidget *parent) : QToolBar(parent), m_state(new State)
{
    setMovable(false);
    setIconSize(QSize(18, 18));
    m_state->overflow = new EDropdown(this);
    m_state->overflow->setText(QString());
    m_state->overflow->setPlain(true);
    m_state->overflow->setIconSource(int(EIcons::IconType::ELLIPSIS));
    m_state->overflow->setObjectName("toolbarOverflow");
    m_state->overflow->installEventFilter(this);
    m_state->overflow->hide();
    connect(m_state->overflow,
            &EDropdown::command,
            this,
            [this](const QVariant &value, const QVariant &) { trigger(value.toInt()); });
    connect(ETheme::instance(), &ETheme::changed, this, [this] { update(); });
}
EToolBar::~EToolBar()
{
    for (const auto &connection : m_state->connections)
        disconnect(connection);
}
QVariantList EToolBar::model() const
{
    return m_state->model;
}
bool EToolBar::showText() const
{
    return m_state->showText;
}
ESize EToolBar::controlSize() const
{
    return m_state->size;
}
int EToolBar::visibleCount() const
{
    return m_state->visible;
}
Qt::Alignment EToolBar::alignment() const
{
    return m_state->alignment;
}
QSize EToolBar::sizeHint() const
{
    if (!m_state->mode && !actions().isEmpty())
        return QToolBar::sizeHint();
    return QSize(m_state->natural + 16, EControlStyle::height(int(controlSize())) + 16);
}
void EToolBar::setSize(ESize size)
{
    m_state->size = size;
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    refresh();
}
void EToolBar::setShowText(bool show)
{
    m_state->showText = show;
    refresh();
}
void EToolBar::setAlignment(Qt::Alignment alignment)
{
    m_state->alignment = alignment;
    refresh();
}
void EToolBar::setCommandHandler(std::function<void(const QVariant &)> handler)
{
    m_state->handler = std::move(handler);
}
void EToolBar::setModel(const QVariantList &model)
{
    const auto state = m_state;
    const QPointer<EToolBar> guard(this);
    const auto revision = ++state->revision;
    for (const auto &connection : state->connections)
        disconnect(connection);
    state->connections.clear();
    QList<QPointer<QWidget>> previousControls;
    for (auto *control : state->controls)
        previousControls.append(control);
    QList<QPointer<QShortcut>> previousShortcuts;
    for (auto *shortcut : state->shortcuts)
        previousShortcuts.append(shortcut);
    state->shortcuts.clear();
    state->controls.clear();
    state->sources.clear();
    state->actions.clear();
    state->model = model;
    state->mode  = true;
    for (const auto &shortcut : previousShortcuts)
    {
        if (shortcut)
            shortcut->setParent(nullptr);
        delete shortcut.data();
    }
    for (const auto &control : previousControls)
    {
        if (control)
            control->setParent(nullptr);
        delete control.data();
    }
    if (!guard || state->revision != revision)
        return;
    for (int index = 0; index < model.size(); ++index)
    {
        const auto item = model[index].toMap();
        if (!model[index].canConvert<QVariantMap>() || !item.value("visible", true).toBool())
            continue;
        const int position = m_state->sources.size();
        m_state->sources.append(index);
        auto *action = qobject_cast<QAction *>(item.value("action").value<QObject *>());
        if (item.contains("action"))
        {
            m_state->actions.insert(index, action);
            if (action)
            {
                m_state->connections.append(connect(action, &QAction::changed, this, &EToolBar::refresh));
                m_state->connections.append(connect(action,
                                                    &QObject::destroyed,
                                                    this,
                                                    [this, index, revision]
                                                    {
                                                        if (m_state->revision != revision)
                                                            return;
                                                        auto entry = m_state->model[index].toMap();
                                                        entry.insert("action", QVariant::fromValue<QObject *>(nullptr));
                                                        m_state->model[index] = entry;
                                                        refresh();
                                                    }));
                m_state->connections.append(
                    connect(action,
                            &QAction::triggered,
                            this,
                            [this, index, revision]
                            {
                                if (m_state->revision != revision || index >= m_state->model.size())
                                    return;
                                const auto entry = m_state->model[index];
                                const auto map   = entry.toMap();
                                auto *action     = m_state->actions.value(index).data();
                                emit command(map.value("command", action ? action->text() : QString()), entry);
                            }));
            }
        }
        auto *control = new EButton(this);
        control->setPlain(true);
        control->setLeftIcon(true);
        control->setObjectName(QString("toolbarAction%1").arg(position));
        control->setProperty("euiToolbarIndex", position);
        control->installEventFilter(this);
        connect(control, &QPushButton::clicked, this, [this, position] { trigger(position); });
        if (item.value("separator").toBool())
        {
            auto *divider = new EDivider(control);
            divider->setObjectName(QStringLiteral("toolbarSeparator"));
            divider->setVertical(true);
            divider->setAttribute(Qt::WA_TransparentForMouseEvents);
            divider->show();
        }
        m_state->controls.append(control);
        const QKeySequence sequence(item.value("shortcut").toString());
        if (!action && !sequence.isEmpty())
        {
            auto *shortcut = new QShortcut(sequence, this);
            m_state->shortcuts.append(shortcut);
            connect(shortcut, &QShortcut::activated, this, [this, position] { trigger(position); });
            control->setProperty("euiToolbarShortcut", QVariant::fromValue<QObject *>(shortcut));
        }
    }
    for (auto *action : actions())
        if (auto *widget = widgetForAction(action))
            widget->hide();
    refresh();
}
bool EToolBar::trigger(int index)
{
    if (!isEnabled() || index < 0 || index >= m_state->sources.size())
        return false;
    const int source = m_state->sources[index];
    auto item        = m_state->model[source].toMap();
    auto *action     = m_state->actions.value(source).data();
    if (item.value("separator").toBool() || !item.value("enabled", true).toBool() || item.value("disabled").toBool() ||
        action && !action->isEnabled())
        return false;
    const auto handler = m_state->handler;
    QPointer<EToolBar> guard(this);
    try
    {
        if (action)
            action->trigger();
        else
        {
            if (item.value("checkable").toBool())
            {
                item.insert("checked", !item.value("checked").toBool());
                m_state->model[source] = item;
                refresh();
            }
            if (handler)
                handler(item);
            if (guard)
                emit command(item.value("command", item.value("text")), item);
        }
    }
    catch (...)
    {
        if (guard)
            emit failed(QStringLiteral("Command handler failed"));
        return false;
    }
    return true;
}
bool EToolBar::moveFocus(int index, int direction)
{
    const int count = visibleCount() + (m_state->overflow->isVisible() ? 1 : 0);
    if (!isEnabled() || direction == 0 || count == 0)
        return false;
    for (int distance = 1; distance <= count; ++distance)
    {
        const int next = ((index + distance * (direction < 0 ? -1 : 1)) % count + count) % count;
        auto *control  = next == visibleCount() ? static_cast<QWidget *>(m_state->overflow) : m_state->controls[next];
        if (control->isEnabled() && qobject_cast<EButton *>(control))
        {
            control->setFocus(Qt::TabFocusReason);
            return true;
        }
    }
    return false;
}
void EToolBar::refresh()
{
    if (!m_state->mode || m_state->refreshing)
        return;
    const auto state = m_state;
    const QPointer<EToolBar> guard(this);
    const auto revision = state->revision;
    const auto valid    = [&] { return guard && state->revision == revision; };
    const auto reset    = qScopeGuard(
        [state, guard, revision]
        {
            state->refreshing = false;
            if (guard && state->revision != revision)
                guard->refresh();
        });
    m_state->refreshing = true;

    const int height = EControlStyle::height(int(controlSize()));
    QList<int> widths;
    int natural = 0;
    for (int index = 0; index < m_state->controls.size(); ++index)
    {
        const int source = m_state->sources[index];
        const auto item  = m_state->model[source].toMap();
        auto *action     = m_state->actions.value(source).data();
        auto *control    = m_state->controls[index];
        if (auto *button = qobject_cast<EButton *>(control))
        {
            auto value = font();
            value.setBold(true);
            value.setPixelSize(EControlStyle::fontSize(int(controlSize())));
            button->setFont(value);
            if (!valid())
                return;
            button->setSize(controlSize());
            if (!valid())
                return;
            const auto text =
                item.value("text").toString().isEmpty() && action ? action->text() : item.value("text").toString();
            button->setText(showText() ? text : QString());
            if (!valid())
                return;
            button->setAccessibleName(text);
            if (!valid())
                return;
            button->setToolTip(text);
            button->setIconSource(item.value("iconSource").toInt());
            button->setCheckable(action ? action->isCheckable() : item.value("checkable").toBool());
            button->setChecked(action ? action->isChecked() : item.value("checked").toBool());
            if (!valid())
                return;
            button->setEnabled(!item.value("separator").toBool() && item.value("enabled", true).toBool() &&
                               !item.value("disabled").toBool() && (!action || action->isEnabled()));
            if (!valid())
                return;
        }
        if (auto *shortcut = qobject_cast<QShortcut *>(control->property("euiToolbarShortcut").value<QObject *>()))
            shortcut->setEnabled(isEnabled() && control->isEnabled());
        const int width = item.value("separator").toBool() ? 8 : control->sizeHint().width();
        widths.append(width);
        natural += width + (index ? 6 : 0);
    }
    m_state->natural    = natural;
    const int available = qMax(0, width() - 16);
    m_state->overflow->setAccessibleName(EConfigProvider::textFor(this, "More"));
    if (!valid())
        return;
    auto overflowFont = font();
    overflowFont.setBold(true);
    overflowFont.setPixelSize(EControlStyle::fontSize(int(controlSize())));
    m_state->overflow->setFont(overflowFont);
    if (!valid())
        return;
    m_state->overflow->setSize(controlSize());
    if (!valid())
        return;
    const int overflowWidth = m_state->overflow->sizeHint().width();
    const bool overflow     = natural > available;
    int count               = 0;
    int used                = 0;
    const int limit         = overflow ? available - overflowWidth - 6 : available;
    for (; count < widths.size(); ++count)
    {
        const int width = widths[count] + (count ? 6 : 0);
        if (used + width > limit)
            break;
        used += width;
    }
    while (overflow && count > 0 && m_state->model[m_state->sources[count - 1]].toMap().value("separator").toBool())
    {
        --count;
        used -= widths[count] + (count ? 6 : 0);
    }
    m_state->visible = count;
    const int spare  = qMax(0, available - used - (overflow ? overflowWidth + 6 : 0));
    qreal x          = alignment() == Qt::AlignRight ? spare : alignment() == Qt::AlignHCenter ? spare / 2. : 0;
    QVariantList menu;
    bool divided = false;
    for (int index = 0; index < m_state->controls.size(); ++index)
    {
        auto *control = m_state->controls[index];
        control->setVisible(index < count);
        if (!valid())
            return;
        const qreal top = 8 + qRound((qMax(0, this->height() - 16) - height) / 2.);
        control->setProperty("euiToolbarRect", QRectF(8 + x, top, widths[index], height));
        control->setGeometry(qRound(8 + x), int(top), widths[index], height);
        if (!valid())
            return;
        if (auto *divider = control->findChild<EDivider *>("toolbarSeparator"))
            divider->setGeometry(qRound(widths[index] / 2.) - 1, 4, 1, qMax(0, height - 8));
        if (index < count)
            x += widths[index] + 6;
        else
        {
            const int source = m_state->sources[index];
            const auto item  = m_state->model[source].toMap();
            auto *action     = m_state->actions.value(source).data();
            if (item.value("separator").toBool())
            {
                divided = !menu.isEmpty();
                continue;
            }
            menu.append(QVariantMap{
                {"command", index},
                {"text",
                 item.value("text").toString().isEmpty() && action ? action->text() : item.value("text").toString()},
                {"iconSource", item.value("iconSource", 0)},
                {"divided", divided},
                {"disabled", !control->isEnabled()},
                {"checkable", action ? action->isCheckable() : item.value("checkable").toBool()},
                {"checked", action ? action->isChecked() : item.value("checked").toBool()}});
            divided = false;
        }
    }
    m_state->overflow->setModel(menu);
    if (!valid())
        return;
    m_state->overflow->setVisible(overflow);
    if (!valid())
        return;
    m_state->overflow->setGeometry(8 + qMax(0, available - qMin(available, overflowWidth)),
                                   8 + qRound((qMax(0, this->height() - 16) - height) / 2.),
                                   qMin(available, overflowWidth),
                                   height);
    if (!valid())
        return;
    updateGeometry();
    update();
}
bool EToolBar::event(QEvent *event)
{
    const QPointer<EToolBar> guard(this);
    const bool result = QToolBar::event(event);
    if (!guard)
        return result;
    if (m_state &&
        (event->type() == QEvent::Resize || event->type() == QEvent::Show || event->type() == QEvent::EnabledChange ||
         event->type() == QEvent::LocaleChange || event->type() == QEvent::FontChange))
        refresh();
    return result;
}
bool EToolBar::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::KeyPress)
    {
        const auto key = static_cast<QKeyEvent *>(event)->key();
        if (key == Qt::Key_Left || key == Qt::Key_Right)
        {
            moveFocus(watched == m_state->overflow ? visibleCount() : watched->property("euiToolbarIndex").toInt(),
                      key == Qt::Key_Left ? -1 : 1);
            return true;
        }
    }
    return QToolBar::eventFilter(watched, event);
}
void EToolBar::paintEvent(QPaintEvent *event)
{
    if (!m_state->mode && !actions().isEmpty())
    {
        QToolBar::paintEvent(event);
        return;
    }
    QPainter painter(this);
    painter.fillRect(rect(), EControlStyle::tokens().surface);
    for (auto *button : findChildren<EButton *>(QString(), Qt::FindDirectChildrenOnly))
    {
        if (!button->isVisible())
            continue;
        painter.save();
        painter.setClipRegion(QRegion(rect()).subtracted(button->geometry()));
        painter.translate(button->pos());
        button->paintButton(painter);
        painter.restore();
    }
}
}
