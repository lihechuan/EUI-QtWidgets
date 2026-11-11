#include <QTimer>
#include <QtMath>
#include <QAction>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QApplication>
#include <QResizeEvent>
#include <QSignalBlocker>
#include <QVariantAnimation>

#include "ENavigation.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
QVariantList menuList(const QVariant &value)
{
    return value.userType() == QMetaType::QVariantList ? value.toList() : QVariantList();
}
QVariantMap menuItem(const QVariant &value)
{
    return value.userType() == QMetaType::QString ? QVariantMap{{"text", value}} : value.toMap();
}
QString menuText(const QVariantMap &item)
{
    return item.value("text", item.value("label", item.value("title"))).toString();
}
class MenuRow : public QPushButton
{
public:
    explicit MenuRow(QWidget *parent);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;
};
MenuRow::MenuRow(QWidget *parent) : QPushButton(parent)
{
    setFlat(true);
    setMouseTracking(true);
    setStyleSheet(QStringLiteral("QPushButton{min-height:0px;padding:0px;border:0px;}"));
}
QSize MenuRow::sizeHint() const
{
    const auto font    = EControlStyle::font(1);
    int textWidth      = QFontMetrics(font).horizontalAdvance(text());
    int wideCharacters = 0;
    for (const auto character : text())
        if (character.unicode() >= 0x4e00 && character.unicode() <= 0x9fff)
            ++wideCharacters;
    textWidth           = qMax(textWidth, wideCharacters * 14);
    const auto *owner   = qobject_cast<const EMenu *>(parentWidget());
    const int iconWidth = property("iconSource").toInt() && owner ? owner->iconSize() + 8 : 0;
    const int width     = qMax(88, textWidth + 32 + iconWidth);
    return QSize(width, property("group").toBool() ? 32 : qMax(1, property("itemHeight").toInt()));
}
void MenuRow::paintEvent(QPaintEvent *)
{
    auto *owner = qobject_cast<EMenu *>(parentWidget());
    if (!owner)
        return;
    QPainter painter(this);
    const auto tokens     = EControlStyle::tokens();
    const bool horizontal = owner->direction() == Qt::Horizontal;
    const bool selected   = property("selected").toBool();
    const bool group      = property("group").toBool();
    const auto background = owner->backgroundColor().alpha() ? owner->backgroundColor() : tokens.surface;
    const auto hover =
        owner->hoverColor().alpha()
            ? owner->hoverColor()
            : EControlStyle::mix(EControlStyle::seed(int(EStyle::Primary)), ETheme::instance()->background(), .9);
    const auto accent =
        owner->activeTextColor().alpha() ? owner->activeTextColor() : EControlStyle::seed(int(owner->styleType()));
    const auto foreground = !isEnabled() || group        ? tokens.textDisabled
                            : selected                   ? accent
                            : owner->textColor().alpha() ? owner->textColor()
                                                         : tokens.textRegular;
    const auto selection =
        EControlStyle::mix(EControlStyle::seed(int(EStyle::Primary)), ETheme::instance()->background(), .8);
    painter.fillRect(rect(), selected && !horizontal ? selection : underMouse() || hasFocus() ? hover : background);
    if (selected && horizontal)
        painter.fillRect(QRect(0, height() - 3, width(), 3), accent);
    painter.setFont(EControlStyle::font(1));
    painter.setPen(foreground);
    int left       = horizontal ? 16 : owner->collapse() ? 14 : 14 + property("level").toInt() * owner->indent();
    const int icon = property("iconSource").toInt();
    if (icon)
    {
        EControlStyle::drawIcon(
            painter,
            QRect(left, qRound((height() - owner->iconSize()) / 2.), owner->iconSize(), owner->iconSize()),
            icon,
            foreground,
            owner->iconSize());
        left += owner->iconSize() + 8;
    }
    if (!owner->collapse() || horizontal)
    {
        const int available = qMax(0, width() - left - (horizontal ? 0 : property("branch").toBool() ? 34 : 14));
        EControlStyle::drawText(painter,
                                QRect(left,
                                      qFloor((height() - painter.fontMetrics().height()) / 2.),
                                      available,
                                      painter.fontMetrics().height()),
                                Qt::AlignTop | Qt::AlignLeft,
                                painter.fontMetrics().elidedText(text(), Qt::ElideRight, available));
    }
    if (property("branch").toBool() && !group && !horizontal && !owner->collapse())
        EControlStyle::drawIcon(
            painter,
            QRect(
                width() - 28, qRound((height() - 14) / 2.) - (QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? 1 : 0), 14, 14),
            property("branchIcon").toInt(),
            foreground,
            14);
}
}
class EMenu::State
{
public:
    QString current;
    int indent   = 20;
    int focused  = -1;
    qreal offset = 0;
    int iconSize = 16;
    QSize animatedHint;
    int duration = 180;
    QVariantList model;
    QStringList opened;
    int itemHeight  = 44;
    int popupScroll = 0;
    bool ellipsis   = true;
    QVariantList entries;
    quint64 revision = 0;
    bool collapse    = false;
    int hideTimeout  = 150;
    int showTimeout  = 150;
    bool arranging   = false;
    bool persistent  = true;
    bool inlineMode  = false;
    bool transition  = false;
    QList<MenuRow *> buttons;
    bool closeOutside = true;
    bool uniqueOpened = true;
    QVariantAnimation *animation;
    QColor text  = Qt::transparent;
    QColor hover = Qt::transparent;
    QPointer<ETextButton> overflow;
    EStyle style      = EStyle::Primary;
    QColor active     = Qt::transparent;
    QColor background = Qt::transparent;
    QList<QPointer<QMenu>> nativeChildren;
    QHash<QString, QPointer<QMenu>> popups;
    QHash<QString, QPointer<QWidget>> custom;
    Qt::Orientation direction = Qt::Vertical;
    QString effect            = QStringLiteral("light");
    QString trigger           = QStringLiteral("hover");
    std::function<void(const QVariant &)> handler;
    int ellipsisIcon  = int(EIcons::IconType::ELLIPSIS);
    int expandOpen    = int(EIcons::IconType::CHEVRON_UP);
    int expandClose   = int(EIcons::IconType::CHEVRON_DOWN);
    int collapseOpen  = int(EIcons::IconType::CHEVRON_RIGHT);
    int collapseClose = int(EIcons::IconType::CHEVRON_RIGHT);
};
EMenu::EMenu(QWidget *parent) : QMenu(parent), m_state(new State)
{
    setAttribute(Qt::WA_TranslucentBackground);
    installEventFilter(this);
    connect(this, &QMenu::aboutToShow, this, [this] { m_state->popupScroll = 0; });
    connect(this,
            &QMenu::hovered,
            this,
            [this](QAction *action)
            {
                if (inlineMode() || !action)
                    return;
                const auto row = actionGeometry(action).translated(0, -m_state->popupScroll);
                if (row.top() < 6)
                    m_state->popupScroll += row.top() - 6;
                else if (row.bottom() >= height() - 6)
                    m_state->popupScroll += row.bottom() - height() + 7;
                m_state->popupScroll = qMax(0, m_state->popupScroll);
                update();
            });
    m_state->animation = new QVariantAnimation(this);
    connect(m_state->animation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_state->animatedHint = value.toSize();
                updateGeometry();
            });
    connect(ETheme::instance(), &ETheme::changed, this, &EMenu::refreshStyle);
    refreshStyle();
}
EMenu::~EMenu()
{
    for (auto *child : findChildren<QObject *>())
        disconnect(child, nullptr, this, nullptr);
}
int EMenu::indent() const
{
    return m_state->indent;
}
int EMenu::duration() const
{
    return m_state->duration;
}
int EMenu::iconSize() const
{
    return m_state->iconSize;
}
int EMenu::itemHeight() const
{
    return m_state->itemHeight;
}
int EMenu::showTimeout() const
{
    return m_state->showTimeout;
}
int EMenu::hideTimeout() const
{
    return m_state->hideTimeout;
}
bool EMenu::collapse() const
{
    return m_state->collapse;
}
bool EMenu::ellipsis() const
{
    return m_state->ellipsis;
}
bool EMenu::persistent() const
{
    return m_state->persistent;
}
bool EMenu::inlineMode() const
{
    return m_state->inlineMode;
}
bool EMenu::uniqueOpened() const
{
    return m_state->uniqueOpened;
}
qreal EMenu::popperOffset() const
{
    return m_state->offset;
}
QString EMenu::menuTrigger() const
{
    return m_state->trigger;
}
QString EMenu::popperEffect() const
{
    return m_state->effect;
}
bool EMenu::closeOnClickOutside() const
{
    return m_state->closeOutside;
}
bool EMenu::collapseTransition() const
{
    return m_state->transition;
}
QColor EMenu::textColor() const
{
    return m_state->text;
}
QColor EMenu::hoverColor() const
{
    return m_state->hover;
}
QColor EMenu::activeTextColor() const
{
    return m_state->active;
}
QColor EMenu::backgroundColor() const
{
    return m_state->background;
}
EStyle EMenu::styleType() const
{
    return m_state->style;
}
Qt::Orientation EMenu::direction() const
{
    return m_state->direction;
}
QString EMenu::currentIndex() const
{
    return m_state->current;
}
QStringList EMenu::openedIndexes() const
{
    return m_state->opened;
}
QVariantList EMenu::model() const
{
    return m_state->model;
}
QVariantList EMenu::allEntries() const
{
    return m_state->entries;
}
bool EMenu::isOpened(const QString &index) const
{
    return m_state->opened.contains(index);
}
QVariantMap EMenu::findEntry(const QString &index) const
{
    for (const auto &value : m_state->entries)
        if (value.toMap().value("index").toString() == index)
            return value.toMap();
    return {};
}
QVariantList EMenu::visibleEntries() const
{
    QVariantList result;
    const bool popup = collapse() || direction() == Qt::Horizontal;
    for (const auto &value : m_state->entries)
    {
        const auto entry = value.toMap();
        const auto path  = entry.value("indexPath").toStringList();
        if (popup && path.size() > 1)
            continue;
        bool visible = true;
        for (int index = 0; index + 1 < path.size(); ++index)
            if (!isOpened(path[index]) && !findEntry(path[index]).value("item").toMap().value("group").toBool())
            {
                visible = false;
                break;
            }
        if (visible)
            result.append(entry);
    }
    return result;
}
void EMenu::setModel(const QVariantList &model)
{
    setInlineMode(true);
    setItems(model);
}
void EMenu::setItems(const QVariantList &items)
{
    for (auto popup : m_state->popups)
        if (popup)
        {
            disconnect(popup, nullptr, this, nullptr);
            popup->hide();
            popup->deleteLater();
        }
    m_state->popups.clear();
    ++m_state->revision;
    m_state->model = items;
    m_state->entries.clear();
    std::function<void(const QVariantList &, QStringList, bool, int)> visit;
    visit = [this, &visit](const QVariantList &items, QStringList path, bool disabled, int depth)
    {
        if (depth >= 128)
            return;
        for (int index = 0; index < items.size(); ++index)
        {
            auto item            = menuItem(items[index]);
            const auto fallback  = (path + QStringList{QString::number(index)}).join('-');
            const auto key       = item.value("index", item.value("key", fallback)).toString();
            const auto childPath = path + QStringList{key};
            const auto children  = menuList(item.value("children"));
            const bool blocked   = disabled || item.value("disabled").toBool() || !item.value("enabled", true).toBool();
            m_state->entries.append(QVariantMap{{"index", key},
                                                {"indexPath", childPath},
                                                {"item", items[index]},
                                                {"text", menuText(item).isEmpty() ? key : menuText(item)},
                                                {"level", depth},
                                                {"disabled", blocked},
                                                {"hasChildren", !children.isEmpty()},
                                                {"iconSource", item.value("iconSource")}});
            visit(children, childPath, blocked, depth + 1);
        }
    };
    visit(items, {}, false, 0);
    rebuild();
}
void EMenu::setInlineMode(bool enabled)
{
    if (m_state->inlineMode == enabled)
        return;
    m_state->inlineMode = enabled;
    setWindowFlags(enabled ? Qt::Widget : Qt::Popup);
    setFocusPolicy(enabled ? Qt::StrongFocus : Qt::NoFocus);
    setSizePolicy(direction() == Qt::Horizontal ? QSizePolicy::Expanding : QSizePolicy::Preferred,
                  QSizePolicy::Preferred);
    rebuild();
}
void EMenu::setIndent(int value)
{
    m_state->indent = qMax(0, value);
    rebuild();
}
void EMenu::setDuration(int value)
{
    m_state->duration = qMax(0, value);
}
void EMenu::setIconSize(int value)
{
    m_state->iconSize = qMax(0, value);
    rebuild();
}
void EMenu::setItemHeight(int value)
{
    m_state->itemHeight = qMax(1, value);
    rebuild();
}
void EMenu::setShowTimeout(int value)
{
    m_state->showTimeout = qMax(0, value);
}
void EMenu::setHideTimeout(int value)
{
    m_state->hideTimeout = qMax(0, value);
}
void EMenu::setCollapse(bool value)
{
    if (collapse() != value)
    {
        m_state->collapse = value;
        rebuild();
    }
}
void EMenu::setEllipsis(bool value)
{
    m_state->ellipsis = value;
    arrange();
}
void EMenu::setPersistent(bool value)
{
    m_state->persistent = value;
}
void EMenu::setUniqueOpened(bool value)
{
    m_state->uniqueOpened = value;
}
void EMenu::setPopperOffset(qreal value)
{
    if (qIsFinite(value))
        m_state->offset = value;
}
void EMenu::setMenuTrigger(const QString &value)
{
    if (value == "hover" || value == "click")
        m_state->trigger = value;
}
void EMenu::setPopperEffect(const QString &value)
{
    if (value == "light" || value == "dark")
    {
        m_state->effect = value;
        for (auto popup : m_state->popups)
            if (auto *menu = qobject_cast<EMenu *>(popup.data()))
                menu->setPopperEffect(value);
        refreshStyle();
    }
}
void EMenu::setCloseOnClickOutside(bool value)
{
    m_state->closeOutside = value;
    for (auto *child : findChildren<EMenu *>(QString(), Qt::FindDirectChildrenOnly))
        child->setCloseOnClickOutside(value);
}
void EMenu::setCollapseTransition(bool value)
{
    m_state->transition = value;
}
void EMenu::setTextColor(const QColor &value)
{
    m_state->text = value;
    refreshStyle();
}
void EMenu::setHoverColor(const QColor &value)
{
    m_state->hover = value;
    refreshStyle();
}
void EMenu::setActiveTextColor(const QColor &value)
{
    m_state->active = value;
    refreshStyle();
}
void EMenu::setBackgroundColor(const QColor &value)
{
    m_state->background = value;
    refreshStyle();
}
void EMenu::setStyleType(EStyle value)
{
    m_state->style = value;
    refreshStyle();
}
void EMenu::setDirection(Qt::Orientation value)
{
    m_state->direction = value;
    setSizePolicy(value == Qt::Horizontal ? QSizePolicy::Expanding : QSizePolicy::Preferred, QSizePolicy::Preferred);
    rebuild();
}
void EMenu::setExpandOpenIcon(int value)
{
    m_state->expandOpen = value;
    rebuild();
}
void EMenu::setExpandCloseIcon(int value)
{
    m_state->expandClose = value;
    rebuild();
}
void EMenu::setCollapseOpenIcon(int value)
{
    m_state->collapseOpen = value;
    rebuild();
}
void EMenu::setCollapseCloseIcon(int value)
{
    m_state->collapseClose = value;
    rebuild();
}
void EMenu::setEllipsisIcon(int value)
{
    m_state->ellipsisIcon = value;
    rebuild();
}
void EMenu::setCurrentIndex(const QString &index)
{
    m_state->current = index;
    for (auto *button : m_state->buttons)
    {
        button->setProperty("selected",
                            button->property("entryKey").toString() == index && !button->property("branch").toBool());
        button->update();
    }
}
void EMenu::setOpenedIndexes(const QStringList &indexes)
{
    m_state->opened = indexes;
    rebuild();
}
void EMenu::setCommandHandler(std::function<void(const QVariant &)> handler)
{
    m_state->handler = std::move(handler);
}
void EMenu::setItemWidget(const QString &index, QWidget *widget)
{
    if (widget == this || widget && widget->isAncestorOf(this))
        return;
    for (auto it = m_state->custom.begin(); it != m_state->custom.end(); ++it)
        if (it.value() == widget && it.key() != index)
            it.value().clear();
    auto previous = m_state->custom.value(index);
    if (previous && previous != widget)
    {
        previous->hide();
        previous->setParent(this);
    }
    m_state->custom.insert(index, widget);
    rebuild();
}
bool EMenu::updateActiveIndex(const QString &index)
{
    const auto entry = findEntry(index);
    if (!isEnabled() || entry.isEmpty() || entry.value("disabled").toBool() || entry.value("hasChildren").toBool() ||
        entry.value("item").toMap().value("group").toBool())
        return false;
    setCurrentIndex(index);
    return true;
}
bool EMenu::select(const QString &index)
{
    const auto entry = findEntry(index);
    if (!updateActiveIndex(index))
        return false;
    const auto item    = entry.value("item");
    const auto map     = menuItem(item);
    const auto key     = map.value("command", map.value("key", index));
    const auto handler = m_state->handler;
    const bool popup   = collapse() || direction() == Qt::Horizontal;
    QPointer<EMenu> guard(this);
    try
    {
        if (handler)
            handler(item);
    }
    catch (...)
    {
        if (guard)
            emit failed(QStringLiteral("Menu command handler failed"));
        return false;
    }
    if (!guard)
        return true;
    emit itemSelected(index, entry.value("indexPath").toStringList(), item);
    if (!guard)
        return true;
    emit triggeredKey(key);
    if (!guard)
        return true;
    if (popup)
        changeOpened({});
    return true;
}
bool EMenu::changeOpened(const QStringList &next)
{
    const auto previous = m_state->opened;
    if (previous == next)
        return false;
    m_state->opened     = next;
    const auto revision = ++m_state->revision;
    QPointer<EMenu> guard(this);
    rebuild();
    for (const auto &key : previous)
        if (!next.contains(key))
        {
            const auto path = findEntry(key).value("indexPath").toStringList();
            emit closed(key);
            if (!guard || revision != m_state->revision)
                return true;
            emit branchClosed(key, path);
            if (!guard || revision != m_state->revision)
                return true;
        }
    for (const auto &key : next)
        if (!previous.contains(key))
        {
            const auto path = findEntry(key).value("indexPath").toStringList();
            emit opened(key);
            if (!guard || revision != m_state->revision)
                return true;
            emit branchOpened(key, path);
            if (!guard || revision != m_state->revision)
                return true;
        }
    return true;
}
bool EMenu::open(const QString &index)
{
    const auto entry = findEntry(index);
    if (!isEnabled() || entry.isEmpty() || entry.value("disabled").toBool() || !entry.value("hasChildren").toBool() ||
        isOpened(index))
        return false;
    const auto path = entry.value("indexPath").toStringList();
    auto next       = uniqueOpened() ? QStringList() : openedIndexes();
    for (const auto &key : path)
        if (!next.contains(key))
            next.append(key);
    return changeOpened(next);
}
bool EMenu::close(const QString &index)
{
    if (!isOpened(index))
        return false;
    auto next = openedIndexes();
    for (const auto &key : openedIndexes())
        if (key == index || findEntry(key).value("indexPath").toStringList().contains(index))
            next.removeAll(key);
    return changeOpened(next);
}
bool EMenu::toggle(const QString &index)
{
    return isOpened(index) ? close(index) : open(index);
}
void EMenu::refreshStyle()
{
    const auto tokens  = EControlStyle::tokens();
    const bool dark    = popperEffect() == "dark";
    const auto surface = backgroundColor().alpha() ? backgroundColor() : dark ? tokens.textPrimary : tokens.surface;
    const auto text    = textColor().alpha() ? textColor() : dark ? tokens.surface : tokens.textRegular;
    setFont(EControlStyle::font(1));
    setStyleSheet(QStringLiteral("QMenu{background:%1;color:%2;border:1px solid "
                                 "%3;border-radius:4px;padding:5px;}QMenu::item{padding:7px 24px 7px "
                                 "12px;min-height:20px;}QMenu::item:selected{background:%4;}QMenu::item:disabled{color:"
                                 "%5;}QMenu::separator{height:1px;background:%3;margin:3px 6px 4px 6px;}")
                      .arg(surface.name(QColor::HexArgb),
                           text.name(QColor::HexArgb),
                           tokens.border.name(QColor::HexArgb),
                           tokens.surfaceHover.name(QColor::HexArgb),
                           tokens.textDisabled.name(QColor::HexArgb)));
    for (auto *button : m_state->buttons)
        button->update();
    update();
}
void EMenu::rebuild()
{
    m_state->popupScroll = 0;
    for (const auto &widget : m_state->custom)
        if (widget)
        {
            widget->hide();
            widget->setParent(this);
        }
    for (auto *button : m_state->buttons)
    {
        button->hide();
        button->deleteLater();
    }
    m_state->buttons.clear();
    if (m_state->overflow)
    {
        m_state->overflow->hide();
        m_state->overflow->deleteLater();
        m_state->overflow.clear();
    }
    for (const auto &key : m_state->popups.keys())
        if (auto popup = m_state->popups.value(key))
        {
            if (!isOpened(key))
            {
                const QSignalBlocker blocker(popup);
                popup->hide();
            }
            if ((!persistent() && !popup->isVisible()) || key.isEmpty())
            {
                disconnect(popup, nullptr, this, nullptr);
                popup->hide();
                popup->deleteLater();
                m_state->popups.remove(key);
            }
        }
    QMenu::clear();
    for (auto child : m_state->nativeChildren)
        if (child)
        {
            child->hide();
            child->deleteLater();
        }
    m_state->nativeChildren.clear();
    if (!inlineMode())
    {
        std::function<void(QMenu *, const QVariantList &, QStringList, bool)> append;
        append = [this, &append](QMenu *menu, const QVariantList &items, QStringList path, bool disabled)
        {
            if (path.size() >= 128)
                return;
            for (int index = 0; index < items.size(); ++index)
            {
                const auto item = menuItem(items[index]);
                const auto key =
                    item.value("index", item.value("key", (path + QStringList{QString::number(index)}).join('-')))
                        .toString();
                const auto children = menuList(item.value("children"));
                const bool blocked =
                    disabled || item.value("disabled").toBool() || !item.value("enabled", true).toBool();
                if (item.value("separator").toBool())
                {
                    menu->addSeparator();
                    continue;
                }
                if (item.value("divided").toBool())
                    menu->addSeparator();
                if (item.value("group").toBool())
                {
                    auto *title = menu->addAction(menuText(item));
                    title->setEnabled(false);
                    append(menu, children, path + QStringList{key}, blocked);
                    continue;
                }
                QAction *action = nullptr;
                if (!children.isEmpty())
                {
                    auto *submenu = new EMenu(menu);
                    submenu->setTitle(menuText(item));
                    submenu->setCloseOnClickOutside(closeOnClickOutside());
                    submenu->setStyleSheet(styleSheet());
                    submenu->setFont(font());
                    submenu->setAttribute(Qt::WA_DontShowOnScreen, testAttribute(Qt::WA_DontShowOnScreen));
                    m_state->nativeChildren.append(submenu);
                    action = menu->addMenu(submenu);
                    append(submenu, children, path + QStringList{key}, blocked);
                }
                else
                {
                    action = menu->addAction(menuText(item));
                    connect(action, &QAction::triggered, this, [this, key] { select(key); });
                }
                action->setEnabled(!blocked);
                action->setCheckable(item.value("checkable", item.contains("checked")).toBool());
                action->setChecked(item.value("checked").toBool());
                action->setData(key);
                const auto shortcut = item.value("shortcut").toString();
                if (!shortcut.isEmpty())
                    action->setShortcut(QKeySequence(shortcut));
                const int icon = item.value("iconSource").toInt();
                action->setProperty("euiIconSource", icon);
                if (icon)
                {
                    QPixmap pixmap(iconSize(), iconSize());
                    pixmap.fill(Qt::transparent);
                    QPainter painter(&pixmap);
                    EControlStyle::drawIcon(
                        painter, pixmap.rect(), icon, EControlStyle::tokens().textRegular, iconSize());
                    action->setIcon(QIcon(pixmap));
                }
            }
        };
        append(this, m_state->model, {}, false);
    }
    else
    {
        for (const auto &value : visibleEntries())
        {
            const auto entry = value.toMap();
            const auto item  = menuItem(entry.value("item"));
            if (item.value("separator").toBool())
                continue;
            const auto key = entry.value("index").toString();
            auto *button   = new MenuRow(this);
            button->setText(entry.value("text").toString());
            button->setProperty("entryKey", key);
            button->setProperty("level", entry.value("level"));
            button->setProperty("iconSize", iconSize());
            button->setProperty("itemHeight", itemHeight());
            button->setProperty("iconSource", entry.value("iconSource"));
            button->setProperty("branch", entry.value("hasChildren"));
            button->setProperty("group", item.value("group"));
            button->setProperty("selected", key == currentIndex() && !entry.value("hasChildren").toBool());
            button->setProperty("branchIcon",
                                item.value(isOpened(key) ? "expandOpenIcon" : "expandCloseIcon",
                                           isOpened(key) ? m_state->expandOpen : m_state->expandClose));
            button->setEnabled(!entry.value("disabled").toBool() && !item.value("group").toBool());
            button->setToolTip(collapse() ? button->text() : QString());
            button->installEventFilter(this);
            m_state->buttons.append(button);
            connect(button,
                    &QPushButton::clicked,
                    this,
                    [this, key]
                    {
                        const auto entry = findEntry(key);
                        if (entry.value("hasChildren").toBool())
                        {
                            toggle(key);
                        }
                        else
                            select(key);
                    });
            if (auto widget = m_state->custom.value(key))
            {
                widget->setParent(button);
                widget->setAttribute(Qt::WA_TransparentForMouseEvents);
                widget->show();
            }
        }
        if (direction() == Qt::Horizontal && ellipsis())
        {
            auto *overflow = new ETextButton(this);
            overflow->setIconSource(m_state->ellipsisIcon);
            m_state->overflow = overflow;
            connect(overflow, &QPushButton::clicked, this, [this, overflow] { showBranch(QString(), overflow); });
        }
        arrange();
    }
    if (inlineMode())
    {
        int height = 0, width = 0;
        for (auto *button : m_state->buttons)
        {
            height += button->sizeHint().height();
            width += button->sizeHint().width();
        }
        const QSize target =
            direction() == Qt::Horizontal ? QSize(width, itemHeight()) : QSize(collapse() ? 64 : 240, height);
        m_state->animation->stop();
        if (collapseTransition() && isVisible() && m_state->animatedHint.isValid() && duration() > 0 &&
            target != m_state->animatedHint)
        {
            m_state->animation->setDuration(duration());
            m_state->animation->setStartValue(m_state->animatedHint);
            m_state->animation->setEndValue(target);
            m_state->animation->start();
        }
        else
            m_state->animatedHint = target;
    }
    updateGeometry();
    update();
}
QSize EMenu::sizeHint() const
{
    if (!inlineMode())
        return QMenu::sizeHint();
    return m_state->animatedHint.isValid() ? m_state->animatedHint : QSize(240, 0);
}
void EMenu::arrange()
{
    if (!inlineMode() || m_state->arranging)
        return;
    m_state->arranging = true;
    int position       = 0;
    bool overflow      = false;
    for (auto *button : m_state->buttons)
    {
        const auto hint       = button->sizeHint();
        const bool horizontal = direction() == Qt::Horizontal;
        const bool fits       = !horizontal || !ellipsis() ||
                          position + hint.width() + (button != m_state->buttons.last() ? 44 : 0) <= width();
        button->setVisible(fits && !overflow);
        if (fits && !overflow)
        {
            button->setGeometry(horizontal ? QRect(position, 0, hint.width(), hint.height())
                                           : QRect(0, position, width(), hint.height()));
            position += horizontal ? hint.width() : hint.height();
        }
        else
            overflow = true;
        if (auto widget = m_state->custom.value(button->property("entryKey").toString()))
            widget->setGeometry(button->rect().adjusted(14, 0, -14, 0));
    }
    if (m_state->overflow)
    {
        m_state->overflow->setVisible(overflow);
        m_state->overflow->setGeometry(position, 0, 44, itemHeight());
    }
    m_state->arranging = false;
    if (collapse() || direction() == Qt::Horizontal)
        for (auto *button : m_state->buttons)
            if (button->isVisible() && isOpened(button->property("entryKey").toString()))
                showBranch(button->property("entryKey").toString(), button);
}
void EMenu::showBranch(const QString &index, QWidget *button)
{
    if (!inlineMode() || !isVisible() || !button)
        return;
    if (auto popup = m_state->popups.value(index))
    {
        const int offset = qRound(popperOffset());
        const auto position =
            button->mapToGlobal(QPoint(direction() == Qt::Horizontal ? 0 : button->width() + offset,
                                       direction() == Qt::Horizontal ? button->height() + offset : 0));
        if (!popup->isVisible())
            popup->popup(position);
        else
            popup->move(position);
        return;
    }
    QVariantList items;
    std::function<QVariant(const QVariant &, const QString &, const QStringList &)> normalize;
    normalize = [&normalize](const QVariant &value, const QString &key, const QStringList &path) -> QVariant
    {
        auto item = menuItem(value);
        item.insert("index", key);
        const auto children = menuList(item.value("children"));
        QVariantList normalized;
        for (int position = 0; position < children.size(); ++position)
        {
            const auto child    = menuItem(children[position]);
            const auto fallback = (path + QStringList{QString::number(position)}).join('-');
            const auto childKey = child.value("index", child.value("key", fallback)).toString();
            normalized.append(normalize(children[position], childKey, path + QStringList{childKey}));
        }
        if (!children.isEmpty())
            item.insert("children", normalized);
        return item;
    };
    if (index.isEmpty())
    {
        for (auto *row : m_state->buttons)
            if (row->isHidden())
            {
                const auto entry = findEntry(row->property("entryKey").toString());
                items.append(normalize(
                    entry.value("item"), entry.value("index").toString(), entry.value("indexPath").toStringList()));
            }
    }
    else
        items = menuList(
            normalize(findEntry(index).value("item"), index, findEntry(index).value("indexPath").toStringList())
                .toMap()
                .value("children"));
    auto *popup = new EMenu(this);
    popup->setAttribute(Qt::WA_DontShowOnScreen, testAttribute(Qt::WA_DontShowOnScreen));
    popup->setPopperEffect(popperEffect());
    popup->setCloseOnClickOutside(closeOnClickOutside());
    popup->setItems(items);
    popup->setMinimumWidth(200);
    m_state->popups.insert(index, popup);
    connect(popup,
            &EMenu::itemSelected,
            this,
            [this](const QString &childKey, const QStringList &, const QVariant &) { select(childKey); });
    connect(popup,
            &QMenu::aboutToHide,
            this,
            [this, index]
            {
                if (!index.isEmpty() && isOpened(index))
                    close(index);
            });
    const int offset = qRound(popperOffset());
    popup->popup(button->mapToGlobal(QPoint(direction() == Qt::Horizontal ? 0 : button->width() + offset,
                                            direction() == Qt::Horizontal ? button->height() + offset : 0)));
}
void EMenu::paintEvent(QPaintEvent *)
{
    if (!inlineMode())
    {
        QPainter painter(this);
        const auto tokens     = EControlStyle::tokens();
        const bool inverse    = popperEffect() == "dark";
        const auto background = backgroundColor().alpha() ? backgroundColor()
                                : inverse                 ? tokens.textPrimary
                                                          : tokens.surface;
        EControlStyle::drawSurface(painter, rect(), 4, background, tokens.border);
        painter.setClipRect(rect().adjusted(6, 6, -6, -6));
        for (auto *action : actions())
        {
            if (!action->isVisible())
                continue;
            auto row = actionGeometry(action).translated(0, -m_state->popupScroll);
            row.setWidth(qMax(0, width() - row.x() - 6));
            if (action->isSeparator())
            {
                painter.fillRect(QRect(row.x() + 6, row.y(), row.width() - 12, 1), tokens.border);
                continue;
            }
            const bool hovered = action == activeAction() && action->isEnabled();
            const auto hover   = ETheme::instance()->dark() != inverse ? QColor("#272727") : QColor("#f5f7fa");
            EControlStyle::drawSurface(painter, row, 3, hovered ? hover : QColor(Qt::transparent));
            const auto color = !action->isEnabled()
                                   ? ETheme::instance()->dark() != inverse ? QColor("#6c6e72") : QColor("#c0c4cc")
                               : hovered                               ? EControlStyle::seed(1)
                               : textColor().alpha()                   ? textColor()
                               : ETheme::instance()->dark() != inverse ? QColor("#c0c4cc")
                                                                       : QColor("#6c6e72");
            painter.setPen(color);
            painter.setFont(EControlStyle::font(1));
            const int left = row.x() + 10;
            if (action->isCheckable() && action->isChecked())
                EControlStyle::drawIcon(
                    painter,
                    QRect(left,
                          row.y() + qRound(row.height() / 2.) - (QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? 8 : 7),
                          14,
                          14),
                    int(EIcons::IconType::CHECK),
                    EControlStyle::seed(1),
                    14);
            const int icon = action->property("euiIconSource").toInt();
            if (icon)
                EControlStyle::drawIcon(painter,
                                        QRect(left, row.y() + qRound(row.height() / 2.) - 8, 16, 16),
                                        icon,
                                        inverse ? tokens.surface : tokens.textRegular,
                                        16);
            const int padding = action->isCheckable() || !action->icon().isNull() ? 24 : 0;
            const QRect textRect(
                left + padding, row.y(), qMax(0, row.width() - 20 - padding - (action->menu() ? 18 : 0)), row.height());
            EControlStyle::drawText(painter,
                                    textRect,
                                    Qt::AlignLeft | Qt::AlignVCenter,
                                    painter.fontMetrics().elidedText(action->text(), Qt::ElideRight, textRect.width()));
            if (action->menu())
                EControlStyle::drawIcon(painter,
                                        QRect(row.right() - 21, row.y() + qRound(row.height() / 2.) - 6, 12, 12),
                                        int(EIcons::IconType::CHEVRON_RIGHT),
                                        inverse ? tokens.surface : tokens.textRegular,
                                        12);
        }
        return;
    }
    QPainter painter(this);
    painter.fillRect(rect(), backgroundColor().alpha() ? backgroundColor() : EControlStyle::tokens().surface);
}
void EMenu::resizeEvent(QResizeEvent *event)
{
    if (!inlineMode())
    {
        QMenu::resizeEvent(event);
        return;
    }
    if (auto popup = m_state->popups.take(QString()))
    {
        popup->hide();
        popup->deleteLater();
    }
    arrange();
}
void EMenu::changeEvent(QEvent *event)
{
    QMenu::changeEvent(event);
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        for (auto popup : m_state->popups)
            if (popup)
                popup->hide();
}
void EMenu::mousePressEvent(QMouseEvent *event)
{
    if (inlineMode())
    {
        QWidget::mousePressEvent(event);
        return;
    }
    if (!closeOnClickOutside() && !rect().contains(event->pos()))
    {
        event->accept();
        return;
    }
    QMenu::mousePressEvent(event);
}
void EMenu::keyPressEvent(QKeyEvent *event)
{
    if (!inlineMode())
    {
        QMenu::keyPressEvent(event);
        return;
    }
    const bool next     = event->key() == Qt::Key_Down || event->key() == Qt::Key_Right;
    const bool previous = event->key() == Qt::Key_Up || event->key() == Qt::Key_Left;
    if (next || previous)
    {
        const int count = m_state->buttons.size();
        for (int offset = 1; offset <= count; ++offset)
        {
            const int index = (m_state->focused + (next ? offset : -offset) + count * 2) % count;
            auto *button    = m_state->buttons[index];
            if (button->isEnabled() && !button->isHidden())
            {
                m_state->focused = index;
                button->setFocus();
                event->accept();
                return;
            }
        }
    }
    if (event->key() == Qt::Key_Escape)
    {
        changeOpened({});
        event->accept();
        return;
    }
    QWidget::keyPressEvent(event);
}
bool EMenu::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == this && !inlineMode() && sizeHint().height() > height() &&
        (event->type() == QEvent::MouseMove || event->type() == QEvent::MouseButtonPress ||
         event->type() == QEvent::MouseButtonRelease))
    {
        auto *mouse = static_cast<QMouseEvent *>(event);
        if (!rect().contains(mouse->pos()))
            return QMenu::eventFilter(watched, event);
        QAction *target = nullptr;
        if (rect().adjusted(6, 6, -6, -6).contains(mouse->pos()))
            for (auto *action : actions())
                if (action->isVisible() && action->isEnabled() && !action->isSeparator() &&
                    actionGeometry(action).translated(0, -m_state->popupScroll).contains(mouse->pos()))
                {
                    target = action;
                    break;
                }
        QPointer<EMenu> guard(this);
        QPointer<QAction> active(target);
        setActiveAction(target);
        if (!guard)
            return true;
        target = active.data();
        if (event->type() == QEvent::MouseButtonRelease && mouse->button() == Qt::LeftButton && target &&
            !target->menu())
        {
            QPointer<QAction> action(target);
            hide();
            if (action)
                action->trigger();
        }
        mouse->accept();
        return true;
    }

    auto *button = qobject_cast<QPushButton *>(watched);
    if (button && m_state->buttons.contains(static_cast<MenuRow *>(button)))
    {
        const auto key = button->property("entryKey").toString();
        if (event->type() == QEvent::FocusIn)
            m_state->focused = m_state->buttons.indexOf(static_cast<MenuRow *>(button));
        if (event->type() == QEvent::KeyPress)
        {
            auto *keyEvent = static_cast<QKeyEvent *>(event);
            if (keyEvent->key() == Qt::Key_Down || keyEvent->key() == Qt::Key_Up || keyEvent->key() == Qt::Key_Left ||
                keyEvent->key() == Qt::Key_Right || keyEvent->key() == Qt::Key_Escape)
            {
                keyPressEvent(keyEvent);
                return true;
            }
        }
        if ((collapse() || direction() == Qt::Horizontal) && menuTrigger() == "hover" && button->isEnabled())
        {
            if (event->type() == QEvent::Enter)
            {
                QPointer<QWidget> row(button);
                const auto revision = m_state->revision;
                QTimer::singleShot(showTimeout(),
                                   this,
                                   [this, row, key, revision]
                                   {
                                       if (row && row->underMouse() && revision == m_state->revision)
                                           open(key);
                                   });
            }
            else if (event->type() == QEvent::Leave)
                QTimer::singleShot(hideTimeout(),
                                   this,
                                   [this, key]
                                   {
                                       auto popup = m_state->popups.value(key);
                                       if (popup && !popup->underMouse() && isOpened(key))
                                           close(key);
                                   });
        }
    }
    return QMenu::eventFilter(watched, event);
}
}
