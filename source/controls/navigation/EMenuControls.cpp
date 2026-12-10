#include <QTimer>
#include <QtMath>
#include <QAction>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QProxyStyle>
#include <QApplication>
#include <QResizeEvent>
#include <QFontMetricsF>
#include <QStyleOptionMenuItem>

#include "ENavigation.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../form/EPickerFormats.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
QVariantMap commandMap(const QVariant &value)
{
    return value.userType() == QMetaType::QString ? QVariantMap{{"text", value}} : value.toMap();
}
QVariantList commandChildren(const QVariantMap &item)
{
    const auto children = item.value("children");
    return children.userType() == QMetaType::QVariantList ? children.toList() : QVariantList();
}
class MenuBarStyle : public QProxyStyle
{
public:
    MenuBarStyle();

    int pixelMetric(PixelMetric metric, const QStyleOption *option, const QWidget *widget) const override;
    QSize sizeFromContents(ContentsType type,
                           const QStyleOption *option,
                           const QSize &size,
                           const QWidget *widget) const override;
};
MenuBarStyle::MenuBarStyle() : QProxyStyle(QStringLiteral("Fusion"))
{
}
int MenuBarStyle::pixelMetric(PixelMetric metric, const QStyleOption *option, const QWidget *widget) const
{
    if (metric == PM_MenuBarHMargin || metric == PM_MenuBarPanelWidth)
        return 0;
    if (metric == PM_MenuBarVMargin || metric == PM_MenuBarItemSpacing)
        return 4;
    return QProxyStyle::pixelMetric(metric, option, widget);
}
QSize MenuBarStyle::sizeFromContents(ContentsType type,
                                     const QStyleOption *option,
                                     const QSize &size,
                                     const QWidget *widget) const
{
    if (type == CT_MenuBarItem)
        if (const auto *item = qstyleoption_cast<const QStyleOptionMenuItem *>(option))
            return QSize(EControlStyle::textSize(item->text, widget ? widget->font() : item->font).width() + 30,
                         EControlStyle::height(1));
    return QProxyStyle::sizeFromContents(type, option, size, widget);
}
class DropdownArrow : public QWidget
{
public:
    explicit DropdownArrow(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};
DropdownArrow::DropdownArrow(QWidget *parent) : QWidget(parent, Qt::ToolTip | Qt::FramelessWindowHint)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_ShowWithoutActivating);
    resize(12, 6);
}
void DropdownArrow::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    QPolygonF triangle;
    if (property("above").toBool())
        triangle << QPointF(0, 0) << QPointF(12, 0) << QPointF(6, 6);
    else
        triangle << QPointF(0, 6) << QPointF(12, 6) << QPointF(6, 0);
    const auto tokens = EControlStyle::tokens();
    painter.setPen(Qt::NoPen);
    painter.setBrush(property("dark").toBool() ? tokens.textPrimary : tokens.surface);
    painter.drawPolygon(triangle);
}
}
class EDropdown::State
{
public:
    EMenu *menu;
    QTimer hideTimer;
    QTimer showTimer;
    int maxHeight = 0;
    QVariantList model;
    ETextButton *split;
    bool legacy   = false;
    int menuWidth = 160;
    DropdownArrow *arrow;
    int hideTimeout  = 150;
    int showTimeout  = 150;
    bool persistent  = true;
    bool showArrow   = false;
    bool hideOnClick = true;
    bool splitButton = false;
    QPointer<QWidget> reference;
    QString effect    = QStringLiteral("light");
    QString trigger   = QStringLiteral("click");
    QString placement = QStringLiteral("bottom-start");
    QList<int> keys{Qt::Key_Return, Qt::Key_Enter, Qt::Key_Space, Qt::Key_Down};
};
EDropdown::EDropdown(QWidget *parent) : EButton(parent), m_state(new State)
{
    m_state->menu  = new EMenu(this);
    m_state->split = new ETextButton(this);
    m_state->arrow = new DropdownArrow(this);
    setProperty("euiRightPadding", 12);
    setIconSize(12);
    setIconSource(int(EIcons::IconType::CHEVRON_DOWN));
    m_state->split->setIconSize(12);
    m_state->split->setIconSource(int(EIcons::IconType::CHEVRON_DOWN));
    m_state->split->hide();
    m_state->showTimer.setSingleShot(true);
    m_state->hideTimer.setSingleShot(true);
    installEventFilter(this);
    m_state->menu->installEventFilter(this);
    connect(&m_state->showTimer, &QTimer::timeout, this, [this] { open(); });
    connect(&m_state->hideTimer,
            &QTimer::timeout,
            this,
            [this]
            {
                if (!underMouse() && (!reference() || !reference()->underMouse()) && !popupMenu()->underMouse())
                    close();
            });
    connect(this,
            &QPushButton::clicked,
            this,
            [this]
            {
                if (!splitButton() && trigger() == "click")
                {
                    if (isOpen())
                        close();
                    else
                        open();
                }
            });
    connect(m_state->split,
            &QPushButton::clicked,
            this,
            [this]
            {
                if (isOpen())
                    close();
                else
                    open();
            });
    connect(m_state->menu,
            &EMenu::itemSelected,
            this,
            [this](const QString &index, const QStringList &, const QVariant &item)
            {
                const auto map = commandMap(item);
                const QVariant value =
                    map.value("command", m_state->legacy ? map.value("key", index) : QVariant(index.toInt()));
                QPointer<EDropdown> guard(this);
                emit selected(value);
                if (!guard)
                    return;
                emit command(value, item);
                if (!guard)
                    return;
                if (!hideOnClick())
                    QTimer::singleShot(0, this, [this] { open(); });
            });
    connect(m_state->menu, &QMenu::aboutToShow, this, [this] { emit visibleChangedByUser(true); });
    connect(m_state->menu,
            &QMenu::aboutToHide,
            this,
            [this]
            {
                m_state->arrow->hide();
                if (!persistent())
                    QTimer::singleShot(0,
                                       this,
                                       [this]
                                       {
                                           if (!isOpen())
                                               m_state->menu->setItems({});
                                       });
                emit visibleChangedByUser(false);
            });
}
EDropdown::~EDropdown()
{
    // EButton's animation sends a child event while the base class is being destroyed.
    removeEventFilter(this);
    for (auto *child : findChildren<QObject *>())
    {
        child->removeEventFilter(this);
        disconnect(child, nullptr, this, nullptr);
    }
    if (auto *anchor = reference())
    {
        anchor->removeEventFilter(this);
        disconnect(anchor, nullptr, this, nullptr);
    }
}
EMenu *EDropdown::popupMenu() const
{
    return m_state->menu;
}
bool EDropdown::isOpen() const
{
    return m_state->menu->isVisible();
}
bool EDropdown::showArrow() const
{
    return m_state->showArrow;
}
bool EDropdown::persistent() const
{
    return m_state->persistent;
}
bool EDropdown::splitButton() const
{
    return m_state->splitButton;
}
bool EDropdown::hideOnClick() const
{
    return m_state->hideOnClick;
}
QString EDropdown::effect() const
{
    return m_state->effect;
}
QString EDropdown::trigger() const
{
    return m_state->trigger;
}
int EDropdown::menuWidth() const
{
    return m_state->menuWidth;
}
int EDropdown::maxHeight() const
{
    return m_state->maxHeight;
}
int EDropdown::showTimeout() const
{
    return m_state->showTimeout;
}
int EDropdown::hideTimeout() const
{
    return m_state->hideTimeout;
}
QString EDropdown::placement() const
{
    return m_state->placement;
}
QList<int> EDropdown::triggerKeys() const
{
    return m_state->keys;
}
QWidget *EDropdown::reference() const
{
    return m_state->reference;
}
QVariantList EDropdown::model() const
{
    return m_state->model;
}
QSize EDropdown::sizeHint() const
{
    return EButton::sizeHint();
}
void EDropdown::setItems(const QVariantList &items)
{
    m_state->legacy = true;
    m_state->model  = items;
    updateModel();
}
void EDropdown::setModel(const QVariantList &model)
{
    m_state->legacy = false;
    m_state->model  = model;
    updateModel();
}
void EDropdown::setShowArrow(bool show)
{
    m_state->showArrow = show;
    if (!show)
        m_state->arrow->hide();
}
void EDropdown::setPersistent(bool persistent)
{
    m_state->persistent = persistent;
}
void EDropdown::setSplitButton(bool split)
{
    m_state->splitButton = split;
    setProperty("euiRightPadding", split ? 36 : 12);
    arrange();
    updateGeometry();
    update();
}
void EDropdown::setHideOnClick(bool hide)
{
    m_state->hideOnClick = hide;
}
void EDropdown::setEffect(const QString &effect)
{
    if (effect == "light" || effect == "dark")
    {
        m_state->effect = effect;
        m_state->menu->setPopperEffect(effect);
    }
}
void EDropdown::setTrigger(const QString &trigger)
{
    if (trigger == "click" || trigger == "hover" || trigger == "contextmenu")
    {
        m_state->trigger = trigger;
        m_state->showTimer.stop();
        m_state->hideTimer.stop();
    }
}
void EDropdown::setMenuWidth(int width)
{
    m_state->menuWidth = qMax(100, width);
    m_state->menu->setFixedWidth(m_state->menuWidth);
}
void EDropdown::setMaxHeight(int height)
{
    m_state->maxHeight = qMax(0, height);
    m_state->menu->setMaximumHeight(height > 0 ? height : QWIDGETSIZE_MAX);
}
void EDropdown::setShowTimeout(int timeout)
{
    m_state->showTimeout = qMax(0, timeout);
}
void EDropdown::setHideTimeout(int timeout)
{
    m_state->hideTimeout = qMax(0, timeout);
}
void EDropdown::setPlacement(const QString &placement)
{
    const auto side = placement.section('-', 0, 0);
    if (side == "top" || side == "bottom" || side == "left" || side == "right")
        m_state->placement = placement;
}
void EDropdown::setTriggerKeys(const QList<int> &keys)
{
    m_state->keys = keys;
}
void EDropdown::setReference(QWidget *reference)
{
    if (reference == this)
        reference = nullptr;
    if (reference == m_state->menu || reference && isAncestorOf(reference))
        return;
    close();
    if (m_state->reference)
    {
        m_state->reference->removeEventFilter(this);
        disconnect(m_state->reference, nullptr, this, nullptr);
    }
    m_state->reference = reference;
    if (reference)
    {
        reference->installEventFilter(this);
        connect(reference,
                &QObject::destroyed,
                this,
                [this]
                {
                    m_state->reference.clear();
                    close();
                });
    }
}
void EDropdown::updateModel()
{
    auto items = m_state->model;
    for (int index = 0; index < items.size(); ++index)
    {
        auto item = commandMap(items[index]);
        if (!item.contains("command"))
            item.insert("command", m_state->legacy ? item.value("key", index) : QVariant(index));
        items[index] = item;
    }
    m_state->menu->setItems(items);
}
bool EDropdown::showAt(const QPoint &global)
{
    if (!isEnabled() || m_state->model.isEmpty() ||
        reference() && (!reference()->isEnabled() || !reference()->isVisible()))
        return false;
    if (!persistent() && m_state->menu->actions().isEmpty())
        updateModel();
    m_state->showTimer.stop();
    m_state->hideTimer.stop();
    m_state->menu->setAttribute(Qt::WA_DontShowOnScreen, testAttribute(Qt::WA_DontShowOnScreen));
    m_state->menu->setFixedWidth(menuWidth());
    m_state->menu->setMaximumHeight(maxHeight() > 0 ? maxHeight() : QWIDGETSIZE_MAX);
    const int height = qMin(m_state->menu->sizeHint().height(), m_state->menu->maximumHeight());
    m_state->menu->resize(menuWidth(), height);
    QPoint position = global;
    auto *anchor    = reference() ? reference() : this;
    auto *owner     = anchor->window();
    if (owner && owner != this)
    {
        const QRect bounds(owner->mapToGlobal(QPoint()), owner->size());
        position.setX(qBound(bounds.left(), position.x(), qMax(bounds.left(), bounds.right() - menuWidth() + 1)));
        position.setY(qBound(bounds.top(), position.y(), qMax(bounds.top(), bounds.bottom() - height + 1)));
    }
    QPointer<EDropdown> guard(this);
    m_state->menu->popup(position);
    if (!guard)
        return false;
    if (showArrow())
    {
        auto *arrow = m_state->arrow;
        arrow->setAttribute(Qt::WA_DontShowOnScreen, testAttribute(Qt::WA_DontShowOnScreen));
        const bool above = placement().startsWith("top");
        arrow->setProperty("above", above);
        arrow->setProperty("dark", effect() == "dark");
        arrow->move(m_state->menu->x() + (m_state->menu->width() - 12) / 2,
                    m_state->menu->y() + (above ? m_state->menu->height() : -6));
        arrow->show();
    }
    return isOpen();
}
bool EDropdown::open()
{
    if (!isEnabled() || m_state->model.isEmpty() ||
        reference() && (!reference()->isEnabled() || !reference()->isVisible()))
        return false;
    if (!persistent() && m_state->menu->actions().isEmpty())
        updateModel();
    auto *anchor    = reference() ? reference() : this;
    const auto side = placement().section('-', 0, 0);
    if (side == "top" || side == "bottom")
    {
        const int height = maxHeight() > 0 ? qMin(m_state->menu->sizeHint().height(), maxHeight())
                                           : m_state->menu->sizeHint().height();
        const int x      = placement().endsWith("end")     ? anchor->width() - menuWidth()
                           : placement().endsWith("start") ? 0
                                                           : qRound((anchor->width() - menuWidth()) / 2.);
        return showAt(anchor->mapToGlobal(QPoint(x, side == "top" ? -height - 6 : anchor->height() + 6)));
    }
    m_state->menu->resize(menuWidth(), m_state->menu->sizeHint().height());
    EPickerFormats::position(anchor, m_state->menu, placement(), {});
    return showAt(m_state->menu->pos());
}
bool EDropdown::openAt(const QPoint &point, QWidget *reference)
{
    if (reference)
        setReference(reference);
    auto *anchor = this->reference() ? this->reference() : this;
    return showAt(anchor->mapToGlobal(point));
}
bool EDropdown::close()
{
    m_state->showTimer.stop();
    m_state->hideTimer.stop();
    m_state->arrow->hide();
    m_state->menu->hide();
    return true;
}
void EDropdown::arrange()
{
    m_state->split->setVisible(splitButton());
    m_state->split->setGeometry(qMax(0, width() - 28), 0, 28, height());
}
void EDropdown::resizeEvent(QResizeEvent *event)
{
    EButton::resizeEvent(event);
    arrange();
}
void EDropdown::changeEvent(QEvent *event)
{
    EButton::changeEvent(event);
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        close();
}
void EDropdown::paintEvent(QPaintEvent *event)
{
    EButton::paintEvent(event);
}
bool EDropdown::eventFilter(QObject *watched, QEvent *event)
{
    const bool anchor = watched == this || watched == reference();
    if (anchor)
    {
        if (event->type() == QEvent::KeyPress)
        {
            auto *key = static_cast<QKeyEvent *>(event);
            if (isEnabled() && triggerKeys().contains(key->key()))
            {
                open();
                return true;
            }
            if (key->key() == Qt::Key_Escape && isOpen())
            {
                close();
                return true;
            }
        }
        if (event->type() == QEvent::MouseButtonRelease)
        {
            auto *mouse = static_cast<QMouseEvent *>(event);
            if (trigger() == "contextmenu" && mouse->button() == Qt::RightButton)
            {
                openAt(mouse->pos(), qobject_cast<QWidget *>(watched));
                return true;
            }
            if (watched == reference() && trigger() == "click" && mouse->button() == Qt::LeftButton)
            {
                if (isOpen())
                    close();
                else
                    open();
                return true;
            }
        }
        if ((event->type() == QEvent::Hide || event->type() == QEvent::EnabledChange) && watched == reference())
            close();
    }
    if ((anchor || watched == popupMenu()) && trigger() == "hover")
    {
        if (event->type() == QEvent::Enter)
        {
            m_state->hideTimer.stop();
            if (anchor)
                m_state->showTimer.start(showTimeout());
        }
        else if (event->type() == QEvent::Leave)
        {
            m_state->showTimer.stop();
            m_state->hideTimer.start(hideTimeout());
        }
    }
    return EButton::eventFilter(watched, event);
}
class EMenuBar::State
{
public:
    int active = -1;
    QString current;
    QVariantList model;
    QPointer<QAction> pressed;
    QList<QPointer<EMenu>> menus;
    QList<QPointer<QAction>> actions;
};
EMenuBar::EMenuBar(QWidget *parent) : QMenuBar(parent), m_state(new State)
{
    setNativeMenuBar(false);
    installEventFilter(this);
    auto *menuStyle = new MenuBarStyle;
    menuStyle->setParent(this);
    setStyle(menuStyle);
    connect(ETheme::instance(), &ETheme::changed, this, &EMenuBar::refreshStyle);
    refreshStyle();
}
EMenuBar::~EMenuBar()
{
    for (auto *child : findChildren<QObject *>())
        disconnect(child, nullptr, this, nullptr);
}
int EMenuBar::activeIndex() const
{
    return m_state->active;
}
QString EMenuBar::currentIndex() const
{
    return m_state->current;
}
QVariantList EMenuBar::model() const
{
    return m_state->model;
}
QSize EMenuBar::sizeHint() const
{
    const auto hint = QMenuBar::sizeHint();
    return QSize(qMax(8, hint.width() + 4), 40);
}
void EMenuBar::refreshStyle()
{
    auto textFont = EControlStyle::font(1);
    textFont.setBold(true);
    setFont(textFont);
}
void EMenuBar::setModel(const QVariantList &model)
{
    close();
    for (auto menu : m_state->menus)
        if (menu)
        {
            disconnect(menu, nullptr, this, nullptr);
            menu->deleteLater();
        }
    QMenuBar::clear();
    m_state->menus.clear();
    m_state->actions.clear();
    m_state->model = model;
    for (int index = 0; index < model.size(); ++index)
    {
        const auto item     = commandMap(model[index]);
        const auto children = commandChildren(item);
        QAction *action     = nullptr;
        EMenu *menu         = nullptr;
        if (!children.isEmpty())
        {
            menu = new EMenu(this);
            menu->setTitle(item.value("text", item.value("label")).toString());
            QVariantList entries;
            std::function<QVariantList(const QVariantList &)> normalize = [&normalize](const QVariantList &items)
            {
                QVariantList result;
                for (const auto &value : items)
                {
                    auto item = commandMap(value);
                    if (!item.contains("index"))
                        item.insert("index", item.value("text", item.value("label")));
                    const auto children = commandChildren(item);
                    if (!children.isEmpty())
                        item.insert("children", normalize(children));
                    result.append(item);
                }
                return result;
            };
            menu->setItems(normalize(children));
            menu->setFixedWidth(200);
            for (auto *submenu : menu->findChildren<EMenu *>())
                submenu->setFixedWidth(200);
            action = addMenu(menu);
            connect(menu,
                    &EMenu::itemSelected,
                    this,
                    [this](const QString &key, const QStringList &, const QVariant &item) { trigger(key, item); });
            connect(menu, &QMenu::aboutToShow, this, [this, index] { m_state->active = index; });
            connect(menu,
                    &QMenu::aboutToHide,
                    this,
                    [this, index]
                    {
                        if (m_state->active == index)
                            m_state->active = -1;
                    });
        }
        else
        {
            action = addAction(item.value("text", item.value("label")).toString());
            connect(action,
                    &QAction::triggered,
                    this,
                    [this, index, item] { trigger(item.value("index", index).toString(), item); });
        }
        action->setEnabled(!item.value("disabled").toBool());
        m_state->menus.append(menu);
        m_state->actions.append(action);
    }
    updateGeometry();
}
bool EMenuBar::open(int index)
{
    if (!isEnabled() || index < 0 || index >= m_state->actions.size() || !m_state->actions[index] ||
        !m_state->actions[index]->isEnabled())
        return false;
    close();
    m_state->active = index;
    setActiveAction(m_state->actions[index]);
    if (auto menu = m_state->menus[index])
    {
        menu->setAttribute(Qt::WA_DontShowOnScreen, testAttribute(Qt::WA_DontShowOnScreen));
        QPointer<EMenu> popup(menu);
        menu->popup(mapToGlobal(actionGeometry(m_state->actions[index]).bottomLeft() + QPoint(0, 1)));
        if (popup && !popup->actions().isEmpty())
            popup->setActiveAction(popup->actions().first());
    }
    return true;
}
bool EMenuBar::close()
{
    m_state->active = -1;
    setActiveAction(nullptr);
    const auto menus = m_state->menus;
    QPointer<EMenuBar> guard(this);
    for (auto menu : menus)
    {
        if (menu)
            menu->hide();
        if (!guard)
            return true;
    }
    return true;
}
bool EMenuBar::move(int direction)
{
    const int count = m_state->actions.size();
    if (!isEnabled() || !count || (direction != -1 && direction != 1))
        return false;
    const int start = activeIndex() >= 0 ? activeIndex() : 0;
    for (int offset = 1; offset <= count; ++offset)
    {
        const int index = (start + direction * offset + count * 2) % count;
        if (m_state->actions[index] && m_state->actions[index]->isEnabled())
            return open(index);
    }
    return false;
}
bool EMenuBar::trigger(const QString &index, const QVariant &item)
{
    if (!isEnabled() || !item.isValid() || commandMap(item).value("disabled").toBool())
        return false;
    m_state->current = index;
    close();
    emit command(index, item);
    return true;
}
void EMenuBar::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    painter.fillRect(rect(), tokens.surface);
    for (auto *action : actions())
    {
        if (!action->isVisible())
            continue;
        QStyleOptionMenuItem option;
        initStyleOption(&option, action);
        option.rect        = actionGeometry(action);
        const bool hovered = underMouse() && action == activeAction();
        const bool pressed = action == m_state->pressed;
        const auto colors  = EControlStyle::colors(0, true, true, hovered, pressed, action->isEnabled(), {});
        if (action->isEnabled() && (hovered || pressed || actions().indexOf(action) == activeIndex()))
            EControlStyle::drawSurface(painter,
                                       QRect(option.rect.x(), 4, option.rect.width(), EControlStyle::height(1)),
                                       4,
                                       pressed ? tokens.surfacePressed : tokens.surfaceHover,
                                       pressed ? tokens.surfacePressed : tokens.surfaceHover);
        const QRect row = option.rect;
        painter.setFont(font());
        painter.setPen(colors.text);
        const int textWidth = EControlStyle::textSize(action->text(), font()).width();
        const qreal left    = row.x() + 15 + qRound(qMax(0, row.width() - 30) / 2.) - qRound(textWidth / 2.);
        EControlStyle::drawText(painter,
                                QRectF(left,
                                       row.y() - qreal((row.height() - qCeil(QFontMetricsF(font()).height())) % 2) / 2,
                                       textWidth,
                                       row.height()),
                                Qt::AlignCenter,
                                action->text());
    }
}
void EMenuBar::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape)
    {
        close();
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_Right)
    {
        move(event->key() == Qt::Key_Left ? -1 : 1);
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_Down && activeIndex() >= 0)
    {
        open(activeIndex());
        event->accept();
        return;
    }
    QMenuBar::keyPressEvent(event);
}
void EMenuBar::changeEvent(QEvent *event)
{
    QMenuBar::changeEvent(event);
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        close();
}
bool EMenuBar::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == this)
    {
        if (event->type() == QEvent::MouseButtonPress)
        {
            const auto *mouse = static_cast<QMouseEvent *>(event);
            if (mouse->button() == Qt::LeftButton)
                m_state->pressed = actionAt(mouse->pos());
        }
        else if (event->type() == QEvent::Leave || event->type() == QEvent::MouseButtonRelease)
            m_state->pressed.clear();
    }
    return QMenuBar::eventFilter(watched, event);
}

}
