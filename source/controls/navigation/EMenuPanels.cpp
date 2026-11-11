#include <QTimer>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QApplication>
#include <QResizeEvent>
#include <QSignalBlocker>

#include "ENavigation.h"
#include "../feedback/EFeedback.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
QVariantMap panelItem(const QVariant &value)
{
    return value.userType() == QMetaType::QString ? QVariantMap{{"text", value}} : value.toMap();
}
QVariantList panelChildren(const QVariantMap &map)
{
    const auto children = map.value("children");
    return children.userType() == QMetaType::QVariantList ? children.toList() : QVariantList();
}
class SidebarPanel : public EContainer
{
public:
    explicit SidebarPanel(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};
class MegaPopup : public QFrame
{
public:
    explicit MegaPopup(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};
MegaPopup::MegaPopup(QWidget *parent) : QFrame(parent, Qt::Popup | Qt::FramelessWindowHint)
{
    setAttribute(Qt::WA_TranslucentBackground);
}
void MegaPopup::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(painter, rect(), 6, tokens.surface, tokens.border);
}
class MegaButton : public ETextButton
{
public:
    explicit MegaButton(const QString &text, QWidget *parent);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;
};
MegaButton::MegaButton(const QString &text, QWidget *parent) : ETextButton(text, parent)
{
    setFont(EControlStyle::font(1));
}
QSize MegaButton::sizeHint() const
{
    auto textFont = EControlStyle::font(1);
    textFont.setBold(iconSource() != 0);
    return QSize(EControlStyle::textSize(text(), textFont).width() + (iconSource() ? 46 : 20),
                 EControlStyle::height(1));
}
void MegaButton::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    const bool active = styleType() == EStyle::Primary;
    auto background   = EControlStyle::seed(int(EStyle::Primary));
    background.setAlphaF(ETheme::instance()->dark() ? 0.2 : 0.1);
    EControlStyle::drawSurface(painter,
                               rect(),
                               6,
                               active         ? background
                               : underMouse() ? tokens.surfaceHover
                                              : QColor(Qt::transparent));
    const auto color = !isEnabled()                                ? tokens.textDisabled
                       : active || (underMouse() && !iconSource()) ? EControlStyle::seed(int(EStyle::Primary))
                                                                   : tokens.textRegular;
    painter.setPen(color);
    auto textFont = EControlStyle::font(1);
    textFont.setBold(iconSource() != 0);
    painter.setFont(textFont);
    const auto textArea =
        rect().adjusted(iconSource() ? 12 : 10, 0, iconSource() ? property("vertical").toBool() ? -36 : -34 : -10, 0);
    EControlStyle::drawText(painter,
                            textArea,
                            Qt::AlignLeft | Qt::AlignVCenter,
                            EControlStyle::textSize(text(), textFont).width() <= textArea.width()
                                ? text()
                                : painter.fontMetrics().elidedText(text(), Qt::ElideRight, textArea.width()));
    if (iconSource())
    {
        QFont iconFont("EIcons");
        iconFont.setPixelSize(14);
        const int iconHeight = QFontMetrics(iconFont).height();
        EControlStyle::drawIcon(painter,
                                QRect(width() - (property("vertical").toBool() ? 28 : 26),
                                      qRound(height() / 2.) - qRound(iconHeight / 2.),
                                      14,
                                      iconHeight),
                                iconSource(),
                                tokens.textSecondary,
                                14);
    }
}
SidebarPanel::SidebarPanel(QWidget *parent) : EContainer(parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    setSpacing(8);
}
void SidebarPanel::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens  = EControlStyle::tokens();
    const auto variant = property("variant").toString();
    EControlStyle::drawSurface(
        painter, rect(), variant == "floating" ? 12 : 0, tokens.surface, variant == "inset" ? QColor() : tokens.border);
}
class SidebarTrigger : public ETextButton
{
public:
    explicit SidebarTrigger(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};
SidebarTrigger::SidebarTrigger(QWidget *parent) : ETextButton(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}
void SidebarTrigger::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    const auto hover  = underMouse() ? tokens.surfaceHover : QColor(Qt::transparent);
    EControlStyle::drawSurface(painter, rect().adjusted(4, 0, -4, 0), 4, hover, hover);
    QFont iconFont("EIcons");
    iconFont.setPixelSize(18);
    const int iconHeight = QFontMetrics(iconFont).height();
    EControlStyle::drawIcon(painter,
                            QRect(16, qRound(height() / 2.) - qRound(iconHeight / 2.), 18, iconHeight),
                            int(EIcons::IconType::BARS_UNALIGNED),
                            tokens.textSecondary,
                            18);
    auto textFont = EControlStyle::font(1);
    textFont.setBold(true);
    painter.setFont(textFont);
    painter.setPen(QColor(ETheme::instance()->dark() ? "#ffffff" : "#141414"));
    const QRect area = rect().adjusted(44, 0, -19, 0);
    EControlStyle::drawText(painter,
                            area,
                            Qt::AlignLeft | Qt::AlignVCenter,
                            EControlStyle::textSize(text(), textFont).width() <= area.width()
                                ? text()
                                : QFontMetrics(textFont).elidedText(text(), Qt::ElideRight, area.width()));
}
}
class ESidebar::State
{
public:
    EMenu *menu;
    QString title;
    QWidget *extra;
    QString current;
    QWidget *footer;
    QWidget *header;
    bool open = true;
    QVariantList model;
    bool legacy  = false;
    bool overlay = false;
    ETextButton *trigger;
    qreal breakpoint   = 768;
    bool collapsed     = false;
    bool responsive    = true;
    int collapsedWidth = 64;
    bool drawerOpen    = false;
    int expandedWidth  = 240;
    QPointer<QWidget> owner;
    bool refreshing     = false;
    bool openOnHover    = false;
    bool closeOnSelect  = true;
    EDrawer *drawer     = nullptr;
    SidebarPanel *panel = nullptr;
    QString mode        = QStringLiteral("icon");
    QString side        = QStringLiteral("left");
    QString variant     = QStringLiteral("sidebar");
};
ESidebar::ESidebar(QWidget *parent) : QListWidget(parent), m_state(new State)
{
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
    setFrameShape(QFrame::NoFrame);
    setStyleSheet(QStringLiteral("QListWidget{background:transparent;border:0px;}"));
    viewport()->hide();
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_state->drawer = new EDrawer(this);
    m_state->drawer->setAutofocus(false);
    m_state->drawer->installEventFilter(this);
    m_state->drawer->bodyWidget()->installEventFilter(this);
    connect(m_state->drawer,
            &EDialog::closed,
            this,
            [this]
            {
                m_state->drawerOpen = false;
                if (overlayMode() && isOpen())
                    setOpen(false);
            });
    m_state->panel = new SidebarPanel(this);
    m_state->panel->setProperty("variant", variant());
    m_state->panel->installEventFilter(this);
    m_state->trigger = new SidebarTrigger(m_state->panel);
    m_state->trigger->setIconSource(int(EIcons::IconType::BARS));
    m_state->trigger->setLeftIcon(true);
    m_state->trigger->setIconSize(18);
    m_state->header = new QWidget(m_state->panel);
    m_state->footer = new QWidget(m_state->panel);
    m_state->extra  = new QWidget(m_state->panel);
    for (auto *slot : {m_state->header, m_state->footer, m_state->extra})
    {
        auto *box = new QVBoxLayout(slot);
        box->setContentsMargins(0, 0, 0, 0);
        slot->hide();
    }
    m_state->menu = new EMenu(m_state->panel);
    m_state->menu->setModel({});
    connect(m_state->trigger, &QPushButton::clicked, this, [this] { toggle(); });
    connect(m_state->menu,
            &EMenu::itemSelected,
            this,
            [this](const QString &index, const QStringList &, const QVariant &item)
            {
                m_state->current = index;
                const auto value = m_state->legacy ? panelItem(item).value("key", index) : QVariant(index);
                const bool close = closeOnSelect() && overlayMode();
                QPointer<ESidebar> guard(this);
                emit selected(value);
                if (!guard)
                    return;
                emit itemSelected(index, item);
                if (guard && close)
                    setOpen(false);
            });
    connect(m_state->menu, &EMenu::branchOpened, this, [this] { refresh(); });
    connect(m_state->menu, &EMenu::branchClosed, this, [this] { refresh(); });
    connect(ETheme::instance(), &ETheme::changed, this, [this] { m_state->panel->update(); });
    connect(this,
            &QListWidget::itemClicked,
            this,
            [this](QListWidgetItem *item) { m_state->menu->select(item->data(Qt::UserRole).toString()); });
    QTimer::singleShot(0,
                       this,
                       [this]
                       {
                           syncOwner();
                           refresh();
                       });
}
ESidebar::~ESidebar()
{
    for (auto *child : findChildren<QObject *>())
        disconnect(child, nullptr, this, nullptr);
    if (m_state->owner)
        m_state->owner->removeEventFilter(this);
    m_state->refreshing = true;
    m_state->drawer->removeEventFilter(this);
    m_state->drawer->bodyWidget()->removeEventFilter(this);
    m_state->panel->removeEventFilter(this);
    delete m_state->drawer;
    m_state->panel  = nullptr;
    m_state->drawer = nullptr;
}
bool ESidebar::isOpen() const
{
    return m_state->open;
}
bool ESidebar::collapsed() const
{
    return m_state->collapsed;
}
bool ESidebar::overlay() const
{
    return m_state->overlay;
}
bool ESidebar::responsive() const
{
    return m_state->responsive;
}
bool ESidebar::openOnHover() const
{
    return m_state->openOnHover;
}
bool ESidebar::closeOnSelect() const
{
    return m_state->closeOnSelect;
}
QString ESidebar::title() const
{
    return m_state->title;
}
QString ESidebar::mode() const
{
    return m_state->mode;
}
QString ESidebar::side() const
{
    return m_state->side;
}
QString ESidebar::variant() const
{
    return m_state->variant;
}
qreal ESidebar::breakpoint() const
{
    return m_state->breakpoint;
}
int ESidebar::collapsedWidth() const
{
    return m_state->collapsedWidth;
}
int ESidebar::expandedWidth() const
{
    return m_state->expandedWidth;
}
QString ESidebar::currentIndex() const
{
    return m_state->current;
}
QVariantList ESidebar::model() const
{
    return m_state->model;
}
EMenu *ESidebar::menu() const
{
    return m_state->menu;
}
QWidget *ESidebar::panel() const
{
    return m_state->panel;
}
QWidget *ESidebar::overlayWidget() const
{
    return m_state->drawer->overlayWidget();
}
bool ESidebar::overlayMode() const
{
    return overlay() || mode() == "offcanvas" || (responsive() && parentWidget() && window()->width() < breakpoint());
}
bool ESidebar::iconMode() const
{
    return !overlayMode() && collapsed() && mode() == "icon";
}
QSize ESidebar::sizeHint() const
{
    return QSize(overlayMode() || !isOpen() ? 0 : iconMode() ? collapsedWidth() : expandedWidth(), 480);
}
QSize ESidebar::minimumSizeHint() const
{
    return QSize(sizeHint().width(), 0);
}
void ESidebar::setOpen(bool open)
{
    if (m_state->open == open)
        return;
    m_state->open = open;
    refresh();
    emit openChanged(open);
}
void ESidebar::setCollapsed(bool collapsed)
{
    if (m_state->collapsed == collapsed)
        return;
    m_state->collapsed = collapsed;
    refresh();
    emit collapsedChanged(collapsed);
}
void ESidebar::setOverlay(bool overlay)
{
    m_state->overlay = overlay;
    refresh();
}
void ESidebar::setResponsive(bool responsive)
{
    m_state->responsive = responsive;
    refresh();
}
void ESidebar::setOpenOnHover(bool hover)
{
    m_state->openOnHover = hover;
}
void ESidebar::setCloseOnSelect(bool close)
{
    m_state->closeOnSelect = close;
}
void ESidebar::setTitle(const QString &title)
{
    m_state->title = title;
    refresh();
}
void ESidebar::setMode(const QString &mode)
{
    if (mode == "icon" || mode == "offcanvas" || mode == "collapsible")
    {
        m_state->mode = mode;
        refresh();
    }
}
void ESidebar::setSide(const QString &side)
{
    if (side == "left" || side == "right")
    {
        m_state->side = side;
        refresh();
    }
}
void ESidebar::setVariant(const QString &variant)
{
    if (variant == "sidebar" || variant == "floating" || variant == "inset")
    {
        m_state->variant = variant;
        m_state->panel->setProperty("variant", variant);
        m_state->panel->update();
    }
}
void ESidebar::setBreakpoint(qreal breakpoint)
{
    if (qIsFinite(breakpoint))
    {
        m_state->breakpoint = qMax(qreal(0), breakpoint);
        refresh();
    }
}
void ESidebar::setCollapsedWidth(int width)
{
    m_state->collapsedWidth = qMax(0, width);
    refresh();
}
void ESidebar::setExpandedWidth(int width)
{
    m_state->expandedWidth = qMax(0, width);
    refresh();
}
void ESidebar::setCurrentIndex(const QString &index)
{
    m_state->current = index;
    m_state->menu->setCurrentIndex(index);
}
void ESidebar::replaceSlot(QWidget *host, QWidget *widget)
{
    if (widget == this ||
        widget && (widget->isAncestorOf(this) || widget == m_state->panel || widget->isAncestorOf(host)))
        return;
    while (auto *item = host->layout()->takeAt(0))
    {
        if (auto *old = item->widget())
        {
            old->hide();
            old->setParent(this);
        }
        delete item;
    }
    if (widget)
    {
        host->layout()->addWidget(widget);
        widget->show();
    }
    host->setVisible(widget != nullptr);
    refresh();
}
void ESidebar::setHeaderWidget(QWidget *widget)
{
    replaceSlot(m_state->header, widget);
}
void ESidebar::setFooterWidget(QWidget *widget)
{
    replaceSlot(m_state->footer, widget);
}
void ESidebar::setContentWidget(QWidget *widget)
{
    replaceSlot(m_state->extra, widget);
}
void ESidebar::setItems(const QVariantList &items)
{
    m_state->legacy = true;
    m_state->model  = items;
    const QSignalBlocker blocker(this);
    QListWidget::clear();
    for (int index = 0; index < items.size(); ++index)
    {
        const auto map = panelItem(items[index]);
        auto *item     = new QListWidgetItem(map.value("label", map.value("text")).toString(), this);
        item->setData(Qt::UserRole, map.value("index", map.value("key", index)));
        if (map.value("disabled").toBool())
            item->setFlags(item->flags() & ~Qt::ItemIsEnabled);
    }
    m_state->menu->setModel(items);
    refresh();
}
void ESidebar::setModel(const QVariantList &model)
{
    m_state->legacy = false;
    m_state->model  = model;
    QListWidget::clear();
    m_state->menu->setModel(model);
    refresh();
}
bool ESidebar::toggle()
{
    if (!isEnabled())
        return false;
    if (overlayMode())
        setOpen(!isOpen());
    else
        setCollapsed(!collapsed());
    return true;
}
void ESidebar::syncOwner()
{
    auto *owner = parentWidget() ? window() : nullptr;
    if (owner == m_state->owner)
        return;
    if (m_state->owner)
        m_state->owner->removeEventFilter(this);
    m_state->owner = owner;
    if (owner)
        owner->installEventFilter(this);
}
void ESidebar::refresh()
{
    if (m_state->refreshing || !m_state->drawer || !m_state->panel)
        return;
    m_state->refreshing = true;
    syncOwner();
    const bool overlay = overlayMode();
    auto *drawer       = m_state->drawer;
    if (overlay && m_state->owner)
    {
        drawer->setAttribute(Qt::WA_DontShowOnScreen, testAttribute(Qt::WA_DontShowOnScreen));
        drawer->setTitle(title());
        drawer->setEdge(side() == "right" ? Qt::RightEdge : Qt::LeftEdge);
        drawer->setDrawerSize(expandedWidth());
        if (m_state->panel->parentWidget() != drawer)
            m_state->panel->setParent(drawer);
        const bool visible = isOpen() && isVisible();
        if (visible != m_state->drawerOpen)
        {
            m_state->drawerOpen = visible;
            if (visible)
                drawer->open();
            else
                drawer->close();
        }
        auto *body = drawer->bodyWidget();
        m_state->panel->setGeometry(
            QRect(body->mapTo(drawer, QPoint()), QSize(body->width(), qMax(0, drawer->height() - 64))));
    }
    else
    {
        m_state->drawerOpen = false;
        drawer->hide();
        if (m_state->panel->parentWidget() != this)
            m_state->panel->setParent(this);
        m_state->panel->setGeometry(rect());
    }
    m_state->panel->setEnabled(isEnabled());
    m_state->panel->setVisible(isOpen() && isVisible());
    m_state->trigger->setVisible(m_state->header->layout()->count() == 0);
    m_state->trigger->setText(iconMode() ? QString() : title());
    m_state->trigger->setAccessibleName(title());
    if (m_state->menu->collapse() != iconMode())
        m_state->menu->setCollapse(iconMode());
    m_state->menu->setAttribute(Qt::WA_DontShowOnScreen, testAttribute(Qt::WA_DontShowOnScreen));
    const int panelWidth   = m_state->panel->width();
    const bool headerSlot  = m_state->header->layout()->count() > 0;
    const int headerHeight = headerSlot ? m_state->header->sizeHint().height() : 0;
    const int footerHeight = m_state->footer->layout()->count() ? m_state->footer->sizeHint().height() : 0;
    m_state->trigger->setGeometry(4, 8, qMax(0, panelWidth - 8), 32);
    m_state->header->setGeometry(0, 0, panelWidth, headerHeight);
    m_state->footer->setGeometry(0, qMax(0, m_state->panel->height() - footerHeight), panelWidth, footerHeight);
    m_state->menu->setGeometry(
        4, headerSlot ? headerHeight + 8 : 48, qMax(0, panelWidth - 8), m_state->menu->sizeHint().height());
    const int extraY = m_state->menu->y() + m_state->menu->height() + 12;
    m_state->extra->setGeometry(8, extraY, qMax(0, panelWidth - 16), qMax(0, m_state->footer->y() - extraY));
    viewport()->hide();
    m_state->panel->raise();
    m_state->refreshing = false;
    updateGeometry();
}
bool ESidebar::event(QEvent *event)
{
    const bool result = QListWidget::event(event);
    if (m_state && (event->type() == QEvent::Show || event->type() == QEvent::Hide ||
                    event->type() == QEvent::ParentChange || event->type() == QEvent::EnabledChange))
        refresh();
    return result;
}
void ESidebar::resizeEvent(QResizeEvent *event)
{
    QListWidget::resizeEvent(event);
    refresh();
}
bool ESidebar::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_state->owner && (event->type() == QEvent::Resize || event->type() == QEvent::Show))
        refresh();
    if (m_state->drawer && (watched == m_state->drawer || watched == m_state->drawer->bodyWidget()) &&
        (event->type() == QEvent::Resize || event->type() == QEvent::Show || event->type() == QEvent::LayoutRequest))
        refresh();
    if (watched == m_state->panel && event->type() == QEvent::LayoutRequest)
        refresh();
    if (watched == m_state->panel && openOnHover() && !overlayMode())
    {
        if (event->type() == QEvent::Enter)
            setCollapsed(false);
        else if (event->type() == QEvent::Leave)
            setCollapsed(true);
    }
    return QListWidget::eventFilter(watched, event);
}
class EMegaMenu::State
{
public:
    QFrame *popup;
    int active = -1;
    QVariantList model;
    bool legacy     = false;
    int columnWidth = 180;
    bool vertical   = false;
    QList<ETextButton *> buttons;
    std::function<void(const QVariant &)> handler;
};
EMegaMenu::EMegaMenu(QWidget *parent) : EContainer(parent), m_state(new State)
{
    contentLayout()->setContentsMargins(4, 4, 4, 4);
    setSpacing(4);
    setOrientation(Qt::Horizontal);
    contentLayout()->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    m_state->popup = new MegaPopup(this);
    m_state->popup->setObjectName(QStringLiteral("euiMegaPopup"));
    m_state->popup->installEventFilter(this);
    auto *box = new QHBoxLayout(m_state->popup);
    box->setContentsMargins(16, 16, 16, 16);
    box->setSpacing(20);
    connect(ETheme::instance(), &ETheme::changed, this, &EMegaMenu::refreshStyle);
    refreshStyle();
}
EMegaMenu::~EMegaMenu()
{
    for (auto *child : findChildren<QObject *>())
        disconnect(child, nullptr, this, nullptr);
}
int EMegaMenu::activeIndex() const
{
    return m_state->active;
}
bool EMegaMenu::vertical() const
{
    return m_state->vertical;
}
int EMegaMenu::columnWidth() const
{
    return m_state->columnWidth;
}
QWidget *EMegaMenu::popupWidget() const
{
    return m_state->popup;
}
QVariantList EMegaMenu::model() const
{
    return m_state->model;
}
QVariantList EMegaMenu::groups() const
{
    return activeIndex() >= 0 && activeIndex() < model().size() ? panelChildren(panelItem(model()[activeIndex()]))
                                                                : QVariantList();
}
void EMegaMenu::setVertical(bool vertical)
{
    m_state->vertical = vertical;
    setOrientation(vertical ? Qt::Vertical : Qt::Horizontal);
    rebuild();
}
void EMegaMenu::setColumnWidth(int width)
{
    m_state->columnWidth = qMax(1, width);
    rebuild();
}
void EMegaMenu::setCommandHandler(std::function<void(const QVariant &)> handler)
{
    m_state->handler = std::move(handler);
}
void EMegaMenu::setModel(const QVariantList &model)
{
    close();
    m_state->legacy = false;
    m_state->model  = model;
    rebuild();
}
void EMegaMenu::setGroups(const QVariantList &groups)
{
    close();
    m_state->legacy = true;
    m_state->model  = {QVariantMap{{"label", tr("Actions")}, {"children", groups}}};
    rebuild();
}
void EMegaMenu::refreshStyle()
{
    m_state->popup->update();
    update();
    for (int index = 0; index < m_state->buttons.size(); ++index)
    {
        m_state->buttons[index]->setBg(index == activeIndex());
        m_state->buttons[index]->setStyleType(index == activeIndex() ? EStyle::Primary : EStyle::Default);
    }
}
void EMegaMenu::rebuild()
{
    while (auto *item = contentLayout()->takeAt(0))
    {
        if (auto *widget = item->widget())
        {
            widget->hide();
            widget->deleteLater();
        }
        delete item;
    }
    m_state->buttons.clear();
    for (int index = 0; index < model().size(); ++index)
    {
        const auto entry = panelItem(model()[index]);
        auto *button     = new MegaButton(entry.value("label", entry.value("text")).toString(), this);
        button->setEnabled(!entry.value("disabled").toBool());
        button->setIconSize(14);
        button->setProperty("vertical", vertical());
        button->setIconSource(int(vertical() ? EIcons::IconType::CHEVRON_RIGHT : EIcons::IconType::CHEVRON_DOWN));
        if (vertical())
            button->setFixedWidth(qMax(0, columnWidth() - 8));
        addWidget(button);
        button->show();
        m_state->buttons.append(button);
        connect(button,
                &QPushButton::clicked,
                this,
                [this, index]
                {
                    if (activeIndex() == index)
                        close();
                    else
                        open(index);
                });
        button->installEventFilter(this);
    }
    refreshStyle();
    updateGeometry();
}
void EMegaMenu::rebuildPopup()
{
    while (auto *item = m_state->popup->layout()->takeAt(0))
    {
        if (auto *widget = item->widget())
        {
            widget->hide();
            widget->deleteLater();
        }
        delete item;
    }
    for (const auto &group : groups())
    {
        const auto entry = panelItem(group);
        auto *column     = new EContainer(m_state->popup);
        column->setFixedWidth(columnWidth());
        column->setSpacing(6);
        column->contentLayout()->setContentsMargins(0, 0, 0, 0);
        column->contentLayout()->setAlignment(Qt::AlignTop);
        auto *heading = new EContainer(column);
        heading->contentLayout()->setContentsMargins(10, 4, 0, 6);
        auto *title = new EText(entry.value("label", entry.value("text")).toString(), heading);
        auto font   = EControlStyle::font(0, true);
        font.setPixelSize(12);
        title->setFont(font);
        title->setColor(EControlStyle::tokens().textSecondary);
        heading->addWidget(title);
        column->addWidget(heading);
        for (const auto &item : panelChildren(entry))
        {
            const auto map = panelItem(item);
            auto *button   = new MegaButton(map.value("label", map.value("text")).toString(), column);
            button->setFixedWidth(columnWidth());
            button->setEnabled(!map.value("disabled").toBool());
            column->addWidget(button);
            connect(button, &QPushButton::clicked, this, [this, item] { trigger(item); });
        }
        m_state->popup->layout()->addWidget(column);
        column->show();
    }
    m_state->popup->adjustSize();
}
bool EMegaMenu::open(int index)
{
    if (!isEnabled() || index < 0 || index >= model().size() || panelItem(model()[index]).value("disabled").toBool())
        return false;
    m_state->active = index;
    rebuildPopup();
    refreshStyle();
    m_state->popup->setAttribute(Qt::WA_DontShowOnScreen, testAttribute(Qt::WA_DontShowOnScreen));
    QPoint position = mapToGlobal(vertical() ? QPoint(width() + 4, 0) : QPoint(0, height() + 4));
    if (auto *owner = window(); owner && owner != this)
    {
        const QRect bounds(owner->mapToGlobal(QPoint()), owner->size());
        position.setX(
            qBound(bounds.left(), position.x(), qMax(bounds.left(), bounds.right() - m_state->popup->width() + 1)));
        position.setY(
            qBound(bounds.top(), position.y(), qMax(bounds.top(), bounds.bottom() - m_state->popup->height() + 1)));
    }
    m_state->popup->move(position);
    m_state->popup->show();
    return true;
}
bool EMegaMenu::close()
{
    m_state->active = -1;
    refreshStyle();
    m_state->popup->hide();
    return true;
}
bool EMegaMenu::trigger(const QVariant &item)
{
    const auto map = panelItem(item);
    if (!isEnabled() || map.isEmpty() || map.value("disabled").toBool())
        return false;
    const auto value   = map.value("command", map.value("value", m_state->legacy ? map.value("key") : QVariant()));
    const auto handler = m_state->handler;
    QPointer<EMegaMenu> guard(this);
    close();
    if (!guard)
        return true;
    emit selected(value);
    if (!guard)
        return true;
    emit command(value, item);
    if (!guard)
        return true;
    try
    {
        if (handler)
            handler(item);
    }
    catch (...)
    {
        if (guard)
            emit failed(QStringLiteral("Mega menu command handler failed"));
        return false;
    }
    return true;
}
void EMegaMenu::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(painter, rect(), 6, tokens.surface, tokens.border);
}
void EMegaMenu::changeEvent(QEvent *event)
{
    EContainer::changeEvent(event);
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        close();
}
bool EMegaMenu::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_state->popup && event->type() == QEvent::Hide)
    {
        m_state->active = -1;
        refreshStyle();
    }
    if (event->type() == QEvent::KeyPress)
    {
        const int key = static_cast<QKeyEvent *>(event)->key();
        if (key == Qt::Key_Escape)
        {
            close();
            return true;
        }
        if (key == Qt::Key_Left || key == Qt::Key_Right || key == Qt::Key_Up || key == Qt::Key_Down)
        {
            const int count = m_state->buttons.size();
            const int delta = key == Qt::Key_Left || key == Qt::Key_Up ? -1 : 1;
            for (int offset = 1; offset <= count; ++offset)
            {
                const int index = (qMax(0, activeIndex()) + delta * offset + count * 2) % count;
                if (m_state->buttons[index]->isEnabled())
                    return open(index);
            }
        }
    }
    return EContainer::eventFilter(watched, event);
}
}
