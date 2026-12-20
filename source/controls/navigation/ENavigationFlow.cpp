#include <QEvent>
#include <QTimer>
#include <QtMath>
#include <QTabBar>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QProxyStyle>
#include <QTextLayout>
#include <QVBoxLayout>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QTextBoundaryFinder>

#include "ENavigation.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class WizardStack : public QStackedWidget
{
public:
    using QStackedWidget::QStackedWidget;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
};
QSize WizardStack::sizeHint() const
{
    const auto hint = currentWidget() ? currentWidget()->sizeHint() : QSize();
    return QSize(0, qMax(160, hint.height()));
}
QSize WizardStack::minimumSizeHint() const
{
    return QSize(0, 0);
}

class TabBarStyle : public QProxyStyle
{
public:
    TabBarStyle();

    int pixelMetric(PixelMetric metric, const QStyleOption *option, const QWidget *widget) const override;
    QRect subElementRect(SubElement element, const QStyleOption *option, const QWidget *widget) const override;
};
TabBarStyle::TabBarStyle() : QProxyStyle(QStringLiteral("Fusion"))
{
}
int TabBarStyle::pixelMetric(PixelMetric metric, const QStyleOption *option, const QWidget *widget) const
{
    // Qt 5 requires present scroll controls to reveal a tab; zero geometry keeps its content viewport unobstructed.
    return metric == PM_TabBarScrollButtonWidth ? 0 : QProxyStyle::pixelMetric(metric, option, widget);
}
QRect TabBarStyle::subElementRect(SubElement element, const QStyleOption *option, const QWidget *widget) const
{
    if (element == SE_TabBarTearIndicatorLeft || element == SE_TabBarTearIndicatorRight)
        return {};
    if (widget && (element == SE_TabBarScrollLeftButton || element == SE_TabBarScrollRightButton))
    {
        const auto *bar     = qobject_cast<const QTabBar *>(widget);
        const bool vertical = bar && (bar->shape() == QTabBar::RoundedWest || bar->shape() == QTabBar::RoundedEast);
        const int edge = (vertical ? widget->height() : widget->width()) + widget->property("euiRevealMargin").toInt();
        return vertical ? QRect(0, edge, widget->width(), 0) : QRect(edge, 0, 0, widget->height());
    }
    return QProxyStyle::subElementRect(element, option, widget);
}
class NavigationTabBar : public QTabBar
{
public:
    explicit NavigationTabBar(ETabs *owner);

    void refreshLayout();
    void revealSelection(int index);

protected:
    void leaveEvent(QEvent *event) override;
    QSize tabSizeHint(int index) const override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    QSize minimumTabSizeHint(int index) const override;

private:
    ETabs *m_owner;
    int m_hovered = -1;
};
NavigationTabBar::NavigationTabBar(ETabs *owner) : QTabBar(owner), m_owner(owner)
{
    setMouseTracking(true);
    setDrawBase(false);
    setUsesScrollButtons(true);
    auto *tabStyle = new TabBarStyle;
    tabStyle->setParent(this);
    setStyle(tabStyle);
    setElideMode(Qt::ElideRight);
}
void NavigationTabBar::refreshLayout()
{
    setIconSize(iconSize());
    QTabBar::resizeEvent(nullptr);
}
void NavigationTabBar::revealSelection(int index)
{
    int before = 0, after = 0;
    const bool vertical = shape() == RoundedWest || shape() == RoundedEast;
    if (!vertical && index >= 0 && tabRect(index).right() >= width())
        for (int item = 0; item < count(); ++item)
        {
            const bool card   = m_owner->type() != "line";
            const auto *close = tabButton(item, RightSide);
            const int padding = (card ? 32 : 40) + (close && !close->isHidden() ? 24 : 0);
            before += qMin(width(),
                           EControlStyle::textSize(
                               tabText(item), EControlStyle::font(int(m_owner->controlSize()), item == currentIndex()))
                                   .width() +
                               padding);
            after += qMin(
                width(),
                EControlStyle::textSize(tabText(item), EControlStyle::font(int(m_owner->controlSize()), item == index))
                        .width() +
                    padding);
        }
    // The reference reveals the old label width before checked-state font metrics are applied.
    setProperty("euiRevealMargin", qMax(0, after - before));
}
QSize NavigationTabBar::tabSizeHint(int index) const
{
    const bool vertical  = shape() == RoundedWest || shape() == RoundedEast;
    const auto font      = EControlStyle::font(int(m_owner->controlSize()), index == currentIndex());
    const bool card      = m_owner->type() != "line";
    const auto *close    = tabButton(index, RightSide);
    const auto *label    = tabButton(index, LeftSide);
    const int labelWidth = label ? label->property("euiTabLabelWidth").toInt() : 0;
    const int width      = qMax(EControlStyle::textSize(tabText(index), font).width(), labelWidth) + (card ? 32 : 40) +
                      (close && !close->isHidden() ? 24 : 0);
    return QSize(vertical
                     ? m_owner->navigationWidth()
                     : qMin(width, qMax(0, m_owner->width() - (m_owner->addable() || m_owner->editable() ? 36 : 0))),
                 EControlStyle::height(int(m_owner->controlSize())) + 8);
}
QSize NavigationTabBar::minimumTabSizeHint(int index) const
{
    return tabSizeHint(index);
}
void NavigationTabBar::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    const bool card   = m_owner->type() == "card" || m_owner->type() == "border-card";
    if (shape() != RoundedWest && shape() != RoundedEast)
        painter.fillRect(QRect(0, height() - 2, width(), 2), tokens.border);
    for (int index = 0; index < count(); ++index)
    {
        const QRect area    = tabRect(index);
        const bool selected = index == currentIndex();
        const bool enabled  = isEnabled() && isTabEnabled(index);
        const bool focused  = selected && hasFocus();
        const auto border = !enabled ? tokens.borderDisabled : focused ? ETheme::instance()->primary() : tokens.border;
        EControlStyle::drawSurface(painter,
                                   area,
                                   0,
                                   card && !selected || !card && focused ? tokens.surfaceHover
                                                                         : QColor(Qt::transparent),
                                   card ? border : QColor());
        painter.setFont(EControlStyle::font(int(m_owner->controlSize()), selected));
        QColor foreground = tokens.textRegular;
        if (selected)
            foreground = enabled
                             ? ETheme::instance()->primary()
                             : EControlStyle::mix(ETheme::instance()->primary(), ETheme::instance()->background(), .5);
        else if (!enabled)
            foreground = tokens.textDisabled;
        else if (index == m_hovered)
            foreground = ETheme::instance()->primary();
        painter.setPen(foreground);
        const auto *close    = tabButton(index, RightSide);
        const int closeWidth = close && !close->isHidden() ? 24 : 0;
        if (!tabButton(index, LeftSide))
        {
            const QRect textArea = area.adjusted(card ? 16 : 20, 0, -(card ? 16 : 20) - closeWidth, 0);
            if (EControlStyle::textSize(tabText(index), painter.font()).width() <= textArea.width())
                EControlStyle::drawText(painter, textArea, Qt::AlignLeft | Qt::AlignVCenter, tabText(index));
            else
            {
                QFont metricFont = painter.font();
                metricFont.setHintingPreference(QFont::PreferNoHinting);
                const QFontMetricsF designMetrics(metricFont);
                auto elided = designMetrics.elidedText(tabText(index), elideMode(), qMax(0, textArea.width()));
                while (elided.size() > 1 && EControlStyle::textSize(elided, painter.font()).width() >= textArea.width())
                {
                    QTextBoundaryFinder boundary(QTextBoundaryFinder::Grapheme, elided);
                    boundary.setPosition(elided.size() - 1);
                    const int previous = boundary.toPreviousBoundary();
                    if (previous < 0)
                        break;
                    elided.remove(previous, elided.size() - 1 - previous);
                }
                QTextLayout layout(elided, painter.font());
                QTextOption option;
                option.setUseDesignMetrics(true);
                option.setWrapMode(QTextOption::NoWrap);
                layout.setTextOption(option);
                layout.beginLayout();
                auto line = layout.createLine();
                line.setLineWidth(textArea.width());
                layout.endLayout();
                line.draw(&painter,
                          QPointF(textArea.x(), textArea.y() + (textArea.height() - qCeil(line.height())) / 2.));
            }
        }
        if (selected && !card)
            painter.fillRect(QRect(area.x(), area.bottom() - 1, area.width(), 2), ETheme::instance()->primary());
    }
}
void NavigationTabBar::keyPressEvent(QKeyEvent *event)
{
    const bool next     = event->key() == Qt::Key_Right || event->key() == Qt::Key_Down;
    const bool previous = event->key() == Qt::Key_Left || event->key() == Qt::Key_Up;
    if (next || previous)
    {
        m_owner->selectAdjacent(currentIndex(), next ? 1 : -1);
        event->accept();
        return;
    }
    QTabBar::keyPressEvent(event);
}
void NavigationTabBar::leaveEvent(QEvent *event)
{
    m_hovered = -1;
    update();
    QTabBar::leaveEvent(event);
}
void NavigationTabBar::mouseMoveEvent(QMouseEvent *event)
{
    m_hovered = tabAt(event->pos());
    update();
    QTabBar::mouseMoveEvent(event);
}

}
class ETabs::Pane
{
public:
    explicit Pane(QWidget *host, const QVariant &item);

    QVariant item;
    bool visited = false;
    QPointer<QWidget> host;
    QPointer<QWidget> content;
    std::function<QWidget *(QWidget *)> factory;
};
ETabs::Pane::Pane(QWidget *host, const QVariant &item) : item(item), host(host)
{
}
ETabs::ETabs(QWidget *parent) : QTabWidget(parent)
{
    m_add = new ETextButton(this);
    setTabBar(new NavigationTabBar(this));
    setMovable(false);
    m_add->setText(QString());
    m_add->setIconSize(14);
    m_add->setIconSource(int(EIcons::IconType::PLUS));
    m_add->setAccessibleName(EConfigProvider::textFor(this, "NewTab"));
    setCornerWidget(m_add);
    m_add->hide();
    connect(m_add, &EButton::clicked, this, &ETabs::requestAdd);
    connect(this, &QTabWidget::tabCloseRequested, this, &ETabs::closeTab);
    connect(tabBar(),
            &QTabBar::tabBarClicked,
            this,
            [this](int index)
            {
                if (index >= 0 && index < m_panes.size())
                    emit tabClicked(index, m_panes[index]->item);
            });
    connect(tabBar(),
            &QTabBar::tabMoved,
            this,
            [this](int from, int to)
            {
                if (m_rebuilding || from < 0 || to < 0 || from >= m_panes.size() || to >= m_panes.size())
                    return;
                ++m_revision;
                m_panes.move(from, to);
                m_current = currentIndex();
                emit tabMoved(from, to);
            });
    connect(this,
            &QTabWidget::currentChanged,
            this,
            [this](int index)
            {
                if (m_committing || m_rebuilding)
                    return;
                if (m_current < 0 || m_current >= count() || !isTabEnabled(m_current))
                {
                    normalizeSelection();
                    return;
                }
                {
                    const QSignalBlocker blocker(this);
                    QTabWidget::setCurrentIndex(m_current);
                }
                select(index);
            });
    connect(ETheme::instance(), &ETheme::changed, this, &ETabs::refreshStyle);
    refreshStyle();
}
ETabs::~ETabs() = default;
bool ETabs::lazy() const
{
    return m_lazy;
}
bool ETabs::addable() const
{
    return m_addable;
}
bool ETabs::editable() const
{
    return m_editable;
}
bool ETabs::stretch() const
{
    return m_stretch;
}
QString ETabs::type() const
{
    return m_type;
}
ESize ETabs::controlSize() const
{
    return m_size;
}
int ETabs::navigationWidth() const
{
    return m_navigationWidth;
}
QSize ETabs::sizeHint() const
{
    const bool vertical  = tabPosition() == West || tabPosition() == East;
    const int barHeight  = EControlStyle::height(int(m_size)) + 8;
    const auto *pane     = activePane();
    const int paneHeight = pane ? qMax(0, pane->sizeHint().height()) : 0;
    return QSize(320,
                 vertical ? qMax((count() + int(m_addable || m_editable)) * barHeight, paneHeight)
                          : barHeight + (paneHeight > 0 ? paneHeight + 12 : 0));
}
QVariantList ETabs::model() const
{
    QVariantList result;
    for (const auto &pane : m_panes)
        result.append(pane->item);
    return result;
}
QVariant ETabs::currentName() const
{
    return m_current >= 0 && m_current < m_panes.size() ? m_panes[m_current]->item.toMap().value("name", m_current)
                                                        : QVariant(m_current);
}
QWidget *ETabs::paneAt(int index) const
{
    return index >= 0 && index < m_panes.size() ? m_panes[index]->content.data() : nullptr;
}
QWidget *ETabs::activePane() const
{
    return paneAt(m_current);
}
void ETabs::setLazy(bool lazy)
{
    m_lazy = lazy;
    if (!lazy)
        for (int index = 0; index < m_panes.size(); ++index)
        {
            QPointer<ETabs> guard(this);
            if (!m_panes[index]->item.toMap().value("lazy").toBool())
                ensurePane(index);
            if (!guard)
                return;
        }
}
void ETabs::setSize(ESize size)
{
    m_size = size;
    refreshStyle();
}
void ETabs::setAddable(bool addable)
{
    m_addable = addable;
    refreshStyle();
}
void ETabs::setEditable(bool editable)
{
    m_editable = editable;
    refreshStyle();
}
void ETabs::setStretch(bool stretch)
{
    m_stretch = stretch;
    tabBar()->setExpanding(stretch);
    refreshStyle();
}
void ETabs::setType(const QString &type)
{
    m_type = type == "card" || type == "border-card" ? type : "line";
    refreshStyle();
}
void ETabs::setClosable(bool closable)
{
    setProperty("euiTabsClosable", closable);
    refreshStyle();
}
void ETabs::setCurrentIndex(int index)
{
    select(index);
}
void ETabs::setNavigationWidth(int width)
{
    m_navigationWidth = qMax(1, width);
    refreshStyle();
}
void ETabs::setTabPosition(QTabWidget::TabPosition position)
{
    QTabWidget::setTabPosition(position);
    refreshStyle();
}
void ETabs::setTabPosition(const QString &position)
{
    setTabPosition(position == "left" ? West : position == "right" ? East : position == "bottom" ? South : North);
}
void ETabs::refreshStyle()
{
    setFont(EControlStyle::font(int(m_size)));
    tabBar()->setFont(font());
    tabBar()->setExpanding(m_stretch);
    setStyleSheet(QStringLiteral("EUI--ETabs::pane{border:0px;background:transparent;}"));
    bool closable = m_editable || property("euiTabsClosable").toBool();
    for (const auto &pane : m_panes)
        closable = closable || pane->item.toMap().value("closable").toBool();
    setTabsClosable(closable);
    for (int index = 0; index < m_panes.size(); ++index)
    {
        const bool visible = m_editable || property("euiTabsClosable").toBool() ||
                             m_panes[index]->item.toMap().value("closable").toBool();
        auto *old    = tabBar()->tabButton(index, QTabBar::RightSide);
        auto *button = qobject_cast<ETextButton *>(old);
        if (closable && !button)
        {
            button = new ETextButton(tabBar());
            button->setSize(ESize::Small);
            button->setIconSize(12);
            button->setIconSource(int(EIcons::IconType::XMARK));
            button->setFixedSize(24, 24);
            tabBar()->setTabButton(index, QTabBar::RightSide, button);
            if (old)
                old->deleteLater();
            connect(button,
                    &EButton::clicked,
                    this,
                    [this, button]
                    {
                        for (int index = 0; index < count(); ++index)
                            if (tabBar()->tabButton(index, QTabBar::RightSide) == button)
                            {
                                closeTab(index);
                                return;
                            }
                    });
        }
        if (button)
        {
            button->setEnabled(isTabEnabled(index));
            button->setAccessibleName(EConfigProvider::textFor(this, "Close") + tabText(index));
            button->setVisible(visible);
        }
    }
    if (cornerWidget() == m_add)
        setCornerWidget(nullptr);
    m_add->setParent(this);
    m_add->setVisible(m_addable || m_editable);
    static_cast<NavigationTabBar *>(tabBar())->refreshLayout();
    placeAddButton();
    QTimer::singleShot(0, this, &ETabs::placeAddButton);
    tabBar()->updateGeometry();
    tabBar()->update();
    updateGeometry();
}
void ETabs::placeAddButton()
{
    const bool vertical      = tabPosition() == West || tabPosition() == East;
    const int barHeight      = EControlStyle::height(int(m_size)) + 8;
    const bool visible       = m_addable || m_editable;
    const int availableWidth = qMax(0, width() - (!vertical && visible ? 36 : 0));
    const int barWidth       = vertical ? m_navigationWidth : availableWidth;
    tabBar()->setExpanding(!vertical && m_stretch);
    tabBar()->setMaximumHeight(QWIDGETSIZE_MAX);
    tabBar()->setGeometry(tabPosition() == East ? availableWidth - barWidth : 0,
                          tabPosition() == South ? height() - barHeight : 0,
                          barWidth,
                          vertical ? qMax(0, height() - (visible ? barHeight : 0)) : barHeight);
    for (int index = 0; index < count(); ++index)
        if (auto *label = tabBar()->tabButton(index, QTabBar::LeftSide))
        {
            const auto *close = tabBar()->tabButton(index, QTabBar::RightSide);
            const int padding = m_type == "line" ? 20 : 16;
            label->setGeometry(
                tabBar()->tabRect(index).adjusted(padding, 0, -padding - (close && !close->isHidden() ? 24 : 0), 0));
            label->raise();
        }
    for (int index = 0; index < count(); ++index)
        if (auto *button = tabBar()->tabButton(index, QTabBar::RightSide))
        {
            const QRect row = tabBar()->tabRect(index);
            button->move(row.right() + 1 - 28, row.y() + qRound(row.height() / 2.) - 12);
            button->raise();
        }
    if (auto *stack = findChild<QStackedWidget *>())
        stack->setGeometry(tabPosition() == West ? barWidth + 12 : 0,
                           tabPosition() == North ? barHeight + 12 : 0,
                           qMax(0, availableWidth - (vertical ? barWidth + 12 : 0)),
                           qMax(0, height() - (vertical ? 0 : barHeight + 12)));
    m_add->setFixedSize(vertical ? barWidth : 32, barHeight);
    m_add->move(vertical ? tabBar()->x() : width() - 32, vertical ? tabBar()->height() : tabBar()->y());
    m_add->raise();
}
bool ETabs::event(QEvent *event)
{
    const bool result = QTabWidget::event(event);
    if ((event->type() == QEvent::Show || event->type() == QEvent::LayoutRequest) && m_add)
        placeAddButton();
    return result;
}
void ETabs::resizeEvent(QResizeEvent *event)
{
    QTabWidget::resizeEvent(event);
    placeAddButton();
}
void ETabs::setModel(const QVariantList &model)
{
    ++m_revision;
    m_rebuilding = true;
    while (count())
    {
        auto *page = widget(0);
        QTabWidget::removeTab(0);
        if (page)
        {
            page->hide();
            page->deleteLater();
        }
    }
    m_panes.clear();
    for (const auto &item : model)
    {
        const auto map = item.toMap();
        auto *host     = new QWidget(this);
        auto *layout   = new QVBoxLayout(host);
        layout->setContentsMargins(0, 0, 0, 0);
        auto pane     = QSharedPointer<Pane>::create(host, item);
        auto *content = qobject_cast<QWidget *>(map.value("content").value<QObject *>());
        bool reused   = false;
        for (const auto &existing : m_panes)
            reused = reused || existing->content == content;
        if (content && !reused && content != this && !content->isAncestorOf(this))
        {
            layout->addWidget(content);
            pane->content = content;
            pane->visited = true;
        }
        m_panes.append(pane);
        QTabWidget::addTab(host,
                           item.userType() == QMetaType::QString ? item.toString()
                                                                 : map.value("text", map.value("label")).toString());
        setTabEnabled(count() - 1, !map.value("disabled").toBool());
    }
    m_rebuilding = false;
    m_current    = -1;
    refreshStyle();
    normalizeSelection();
}
void ETabs::tabInserted(int index)
{
    if (m_rebuilding)
        return;
    ++m_revision;
    auto pane     = QSharedPointer<Pane>::create(widget(index), QVariantMap{{"text", tabText(index)}});
    pane->content = widget(index);
    pane->visited = true;
    m_panes.insert(index, pane);
    refreshStyle();
    normalizeSelection();
}
void ETabs::tabRemoved(int index)
{
    if (m_rebuilding)
        return;
    ++m_revision;
    if (index >= 0 && index < m_panes.size())
        m_panes.removeAt(index);
    m_current = QTabWidget::currentIndex();
    normalizeSelection();
}
void ETabs::normalizeSelection()
{
    int index = m_current;
    if (index < 0 || index >= count() || !isTabEnabled(index))
    {
        index = -1;
        for (int next = 0; next < count(); ++next)
            if (isTabEnabled(next))
            {
                index = next;
                break;
            }
    }
    if (index >= 0)
        commitSelection(index, m_revision);
    else
    {
        m_current    = -1;
        m_committing = true;
        for (const auto &pane : m_panes)
            if (pane->host)
                pane->host->hide();
        QPointer<ETabs> guard(this);
        QTabWidget::setCurrentIndex(-1);
        if (guard)
            m_committing = false;
    }
}
void ETabs::ensurePane(int index)
{
    if (index < 0 || index >= m_panes.size())
        return;
    const auto pane = m_panes[index];
    if (pane->visited || !pane->host)
        return;
    const auto factory = pane->factory;
    pane->visited      = true;
    if (!factory)
        return;
    const auto revision = m_revision;
    QPointer<ETabs> guard(this);
    QPointer<QWidget> content;
    try
    {
        content = factory(pane->host);
    }
    catch (...)
    {
        return;
    }
    if (!guard)
    {
        if (content && !content->parent())
            content->deleteLater();
        return;
    }
    if (!content || content == this || content->isAncestorOf(this) || content == pane->host ||
        content->isAncestorOf(pane->host))
        return;
    if (revision != m_revision || m_panes.value(index) != pane)
    {
        content->deleteLater();
        return;
    }
    pane->content = content;
    pane->host->layout()->addWidget(content);
    content->show();
}
void ETabs::setPaneFactory(int index, std::function<QWidget *(QWidget *)> factory)
{
    if (index < 0 || index >= m_panes.size())
        return;
    const auto pane = m_panes[index];
    if (!pane->host || pane->content == pane->host)
        return;
    if (pane->content)
    {
        pane->content->hide();
        pane->content->deleteLater();
        pane->content.clear();
    }
    pane->visited = false;
    pane->factory = std::move(factory);
    if ((!m_lazy && !pane->item.toMap().value("lazy").toBool()) || index == m_current)
        ensurePane(index);
}
void ETabs::setLabelWidget(int index, QWidget *widget)
{
    if (index < 0 || index >= count() || (widget && (widget == this || widget->isAncestorOf(this))))
        return;
    if (widget)
    {
        widget->setProperty("euiTabLabelWidth", widget->sizeHint().width());
        widget->setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    tabBar()->setTabButton(index, QTabBar::LeftSide, widget);
    static_cast<NavigationTabBar *>(tabBar())->refreshLayout();
    placeAddButton();
}
void ETabs::setBeforeLeave(std::function<bool(const QVariant &, const QVariant &)> handler)
{
    ++m_revision;
    m_asyncBeforeLeave = {};
    m_beforeLeave      = std::move(handler);
}
void ETabs::setAsyncBeforeLeave(
    std::function<void(const QVariant &, const QVariant &, std::function<void(bool)>)> handler)
{
    ++m_revision;
    m_beforeLeave      = {};
    m_asyncBeforeLeave = std::move(handler);
}
bool ETabs::commitSelection(int index, quint64 revision)
{
    if (revision != m_revision || index < 0 || index >= count() || index >= m_panes.size() || !isTabEnabled(index))
        return false;
    const bool changed = index != m_current;
    m_current          = index;
    m_committing       = true;
    QPointer<ETabs> guard(this);
    static_cast<NavigationTabBar *>(tabBar())->revealSelection(index);
    QTabWidget::setCurrentIndex(index);
    if (!guard)
        return true;
    m_committing = false;
    if (revision != m_revision || index >= m_panes.size())
        return true;
    if (m_panes[index]->host)
        m_panes[index]->host->show();
    ensurePane(index);
    if (guard)
    {
        static_cast<NavigationTabBar *>(tabBar())->refreshLayout();
        placeAddButton();
    }
    if (guard && revision == m_revision && changed)
        emit tabChanged(currentName());
    return true;
}
bool ETabs::select(int index)
{
    if (!isEnabled() || index < 0 || index >= count() || index >= m_panes.size() || !isTabEnabled(index))
        return false;
    if (index == m_current)
        return true;
    const quint64 revision = ++m_revision;
    const QVariant next = m_panes[index]->item.toMap().value("name", index), previous = currentName();
    QPointer<ETabs> guard(this);
    try
    {
        if (m_asyncBeforeLeave)
        {
            const auto handler = m_asyncBeforeLeave;
            auto settled       = QSharedPointer<bool>::create(false);
            handler(next,
                    previous,
                    [guard, index, revision, settled](bool allowed)
                    {
                        if (!guard)
                            return;
                        QMetaObject::invokeMethod(
                            guard,
                            [guard, index, revision, settled, allowed]
                            {
                                if (!guard || *settled || guard->m_revision != revision)
                                    return;
                                *settled = true;
                                if (allowed)
                                    guard->commitSelection(index, revision);
                                else
                                    emit guard->selectionRejected(index);
                            },
                            Qt::QueuedConnection);
                    });
            return true;
        }
        const auto handler = m_beforeLeave;
        if (handler && !handler(next, previous))
        {
            if (guard && m_revision == revision)
                emit selectionRejected(index);
            return false;
        }
    }
    catch (...)
    {
        if (guard && m_revision == revision)
            emit selectionRejected(index);
        return false;
    }
    return guard && commitSelection(index, revision);
}
bool ETabs::selectName(const QVariant &name)
{
    for (int index = 0; index < m_panes.size(); ++index)
    {
        const auto value = m_panes[index]->item.toMap().value("name", index);
        if (value.userType() == name.userType() && value == name)
            return select(index);
    }
    return false;
}
bool ETabs::selectAdjacent(int index, int direction)
{
    if (!isEnabled() || count() < 1 || direction == 0)
        return false;
    for (int distance = 1; distance <= count(); ++distance)
    {
        const int next = ((index + distance * (direction < 0 ? -1 : 1)) % count() + count()) % count();
        if (isTabEnabled(next))
        {
            QPointer<ETabs> guard(this);
            if (!select(next))
                return false;
            if (guard)
            {
                tabBar()->setFocus();
                if (next < m_panes.size())
                    emit tabClicked(next, m_panes[next]->item);
            }
            return true;
        }
    }
    return false;
}
bool ETabs::requestAdd()
{
    if (!isEnabled() || !(m_addable || m_editable))
        return false;
    QPointer<ETabs> guard(this);
    emit tabAddRequested();
    if (guard)
        emit edited(QVariant(), QStringLiteral("add"));
    return true;
}
bool ETabs::closeTab(int index)
{
    if (!isEnabled() || index < 0 || index >= m_panes.size() || !isTabEnabled(index))
        return false;
    const auto pane = m_panes[index];
    const auto item = pane->item;
    const auto name = item.toMap().value("name", index);
    ++m_revision;
    m_rebuilding = true;
    QPointer<ETabs> guard(this);
    QTabWidget::removeTab(index);
    if (!guard)
        return true;
    m_panes.removeAt(index);
    m_current    = index < m_current ? m_current - 1 : index == m_current ? qMin(index, count() - 1) : m_current;
    m_rebuilding = false;
    if (pane->host)
    {
        pane->host->hide();
        pane->host->deleteLater();
    }
    refreshStyle();
    normalizeSelection();
    if (!guard)
        return true;
    emit tabClosed(index, item);
    if (guard)
        emit edited(name, QStringLiteral("remove"));
    return true;
}
bool ETabs::moveTab(int from, int to)
{
    if (!isEnabled() || from < 0 || to < 0 || from >= count() || to >= count() || from == to || !isTabEnabled(from))
        return false;
    tabBar()->moveTab(from, to);
    return true;
}
void ETabs::changeEvent(QEvent *event)
{
    QTabWidget::changeEvent(event);
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        ++m_revision;
}

EWizard::EWizard(QWidget *parent)
    : EContainer(parent), m_next(new EButton(this)), m_steps(new ESteps(this)), m_cancel(new EButton(this)),
      m_previous(new EButton(this)), m_stack(new WizardStack(this))
{
    setSpacing(16);
    contentLayout()->setContentsMargins(16, 16, 16, 16);
    m_nextText     = EConfigProvider::textFor(this, "WizardNext");
    m_finishText   = EConfigProvider::textFor(this, "WizardFinish");
    m_previousText = EConfigProvider::textFor(this, "WizardPrevious");
    m_cancel->setText(EConfigProvider::textFor(this, "Cancel"));
    m_next->setStyleType(EStyle::Primary);
    m_stack->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    addWidget(m_steps);
    addWidget(m_stack, 1);
    auto *row = EControlStyle::buttonRow(nullptr, 8);
    row->addWidget(m_cancel);
    row->addStretch(1);
    row->addWidget(m_previous);
    row->addWidget(m_next);
    contentLayout()->addLayout(row);
    connect(m_cancel, &EButton::clicked, this, &EWizard::cancel);
    connect(m_previous, &EButton::clicked, this, &EWizard::previous);
    connect(m_next, &EButton::clicked, this, &EWizard::next);
    connect(m_steps, &ESteps::stepClicked, this, [this](int index, const QVariant &) { navigate(index); });
    refresh();
}
bool EWizard::busy() const
{
    return m_busy;
}
QSize EWizard::sizeHint() const
{
    return QSize(560, m_steps->sizeHint().height() + m_stack->sizeHint().height() + m_next->sizeHint().height() + 64);
}
bool EWizard::complete() const
{
    return m_complete;
}
bool EWizard::lazy() const
{
    return m_lazy;
}
int EWizard::current() const
{
    return m_current;
}
bool EWizard::hasNext() const
{
    return adjacent(current(), 1) >= 0;
}
bool EWizard::hasPrevious() const
{
    return adjacent(current(), -1) >= 0;
}
QWidget *EWizard::currentPage() const
{
    if (current() < 0)
        return nullptr;
    return m_factories.contains(current()) ? m_contents.value(current()).data() : m_stack->currentWidget();
}
int EWizard::adjacent(int index, int direction) const
{
    for (int next = index + direction; next >= 0 && next < m_model.size(); next += direction)
        if (!m_model[next].toMap().value("disabled").toBool())
            return next;
    return -1;
}
void EWizard::refresh()
{
    m_steps->setClickable(m_allowJump && !m_busy && !m_complete);
    QPointer<EWizard> guard(this);
    m_steps->setActive(m_complete ? m_model.size() : current());
    if (!guard)
        return;
    const bool hasSteps = m_steps->sizeHint().height() > 0;
    m_steps->setVisible(hasSteps);
    contentLayout()->setContentsMargins(16, 16, 16, hasSteps ? 16 : 32);
    m_previous->setText(m_previousText);
    m_next->setText(hasNext() ? m_nextText : m_finishText);
    m_previous->setEnabled(hasPrevious() && !m_busy && !m_complete);
    m_next->setEnabled(current() >= 0 && !m_busy && !m_complete);
    m_next->setLoading(m_busy);
    m_cancel->setEnabled(!m_busy);
    updateGeometry();
}
void EWizard::setLazy(bool lazy)
{
    m_lazy = lazy;
    if (!lazy)
        for (int index = 0; index < m_model.size(); ++index)
        {
            QPointer<EWizard> guard(this);
            ensurePage(index);
            if (!guard)
                return;
        }
}
void EWizard::setAllowJump(bool allow)
{
    m_allowJump = allow;
    refresh();
}
void EWizard::setShowCancel(bool visible)
{
    m_cancel->setVisible(visible);
}
void EWizard::setNextText(const QString &text)
{
    m_nextText = text;
    refresh();
}
void EWizard::setFinishText(const QString &text)
{
    m_finishText = text;
    refresh();
}
void EWizard::setPreviousText(const QString &text)
{
    m_previousText = text;
    refresh();
}
void EWizard::setModel(const QVariantList &model)
{
    ++m_revision;
    m_busy     = false;
    m_complete = false;
    m_factories.clear();
    m_contents.clear();
    while (m_stack->count())
    {
        auto *page = m_stack->widget(0);
        m_stack->removeWidget(page);
        page->hide();
        page->deleteLater();
    }
    m_model = model;
    for (const auto &entry : model)
    {
        auto *page = qobject_cast<QWidget *>(entry.toMap().value("content").value<QObject *>());
        if (!page || page == this || page->isAncestorOf(this) || m_stack->indexOf(page) >= 0)
            page = new QWidget;
        m_stack->addWidget(page);
    }
    m_steps->setModel(m_model);
    reset();
}
void EWizard::addPage(const QString &title, QWidget *page)
{
    if (!page || page == this || page->isAncestorOf(this) || m_stack->indexOf(page) >= 0)
        return;
    ++m_revision;
    m_busy     = false;
    m_complete = false;
    m_model.append(QVariantMap{{"title", title}});
    m_stack->addWidget(page);
    if (m_current < 0)
        m_current = adjacent(-1, 1);
    m_stack->setVisible(m_current >= 0);
    m_steps->setModel(m_model);
    refresh();
}
void EWizard::addPageFactory(const QString &title, std::function<QWidget *(QWidget *)> factory)
{
    auto *host   = new QWidget;
    auto *layout = new QVBoxLayout(host);
    layout->setContentsMargins(0, 0, 0, 0);
    QPointer<EWizard> guard(this);
    addPage(title, host);
    if (!guard)
        return;
    const int index    = m_model.size() - 1;
    m_factories[index] = std::move(factory);
    if (!m_lazy || current() == index)
        ensurePage(index);
}
void EWizard::ensurePage(int index)
{
    if (!m_factories.contains(index) || m_contents.contains(index) || index < 0 || index >= m_stack->count())
        return;
    const auto factory     = m_factories.value(index);
    const quint64 revision = m_revision;
    QPointer<QWidget> host(m_stack->widget(index));
    QPointer<EWizard> guard(this);
    m_contents.insert(index, nullptr);
    QPointer<QWidget> page;
    try
    {
        page = factory ? factory(host) : nullptr;
    }
    catch (...)
    {
        return;
    }
    if (!guard)
    {
        if (page && !page->parent())
            page->deleteLater();
        return;
    }
    if (!page || page == this || page->isAncestorOf(this) || !host || page == host || page->isAncestorOf(host))
        return;
    if (revision != m_revision || m_stack->widget(index) != host)
    {
        page->deleteLater();
        return;
    }
    m_contents[index] = page;
    host->layout()->addWidget(page);
    page->show();
}
void EWizard::setPageDisabled(int index, bool disabled)
{
    if (index < 0 || index >= m_model.size())
        return;
    ++m_revision;
    m_busy    = false;
    auto item = m_model[index].toMap();
    item.insert("disabled", disabled);
    m_model[index] = item;
    m_steps->setModel(m_model);
    if (index == current() && disabled)
        reset();
    else
        refresh();
}
void EWizard::setValidator(std::function<bool(int)> validator)
{
    setBeforeLeave([validator](int from, int) { return !validator || validator(from); });
}
void EWizard::setBeforeLeave(std::function<bool(int, int)> handler)
{
    ++m_revision;
    m_busy             = false;
    m_asyncBeforeLeave = {};
    m_beforeLeave      = std::move(handler);
    refresh();
}
void EWizard::setAsyncBeforeLeave(std::function<void(int, int, std::function<void(bool)>)> handler)
{
    ++m_revision;
    m_busy             = false;
    m_beforeLeave      = {};
    m_asyncBeforeLeave = std::move(handler);
    refresh();
}
void EWizard::reset()
{
    ++m_revision;
    m_busy          = false;
    m_complete      = false;
    const int index = adjacent(-1, 1);
    m_current       = index;
    m_stack->setVisible(index >= 0);
    m_stack->setCurrentIndex(index);
    QPointer<EWizard> guard(this);
    ensurePage(index);
    if (!guard)
        return;
    refresh();
    if (guard)
        emit changed(index);
}
void EWizard::cancel()
{
    if (isEnabled() && !m_busy)
        emit canceled();
}
bool EWizard::next()
{
    const int index = adjacent(current(), 1);
    return index >= 0 ? navigate(index) : finish();
}
bool EWizard::previous()
{
    return navigate(adjacent(current(), -1));
}
bool EWizard::finish()
{
    return !hasNext() && current() >= 0 ? navigate(m_model.size()) : false;
}
bool EWizard::setCurrent(int index)
{
    return navigate(index);
}
bool EWizard::navigate(int index)
{
    if (!isEnabled() || m_busy || m_complete || current() < 0 || index < 0 || index > m_model.size() ||
        index == m_model.size() && hasNext() ||
        index < m_model.size() && m_model[index].toMap().value("disabled").toBool())
        return false;
    if (index == current())
    {
        refresh();
        return true;
    }
    const quint64 revision = ++m_revision;
    m_busy                 = true;
    QPointer<EWizard> guard(this);
    refresh();
    if (!guard)
        return false;
    try
    {
        if (m_asyncBeforeLeave)
        {
            const auto handler = m_asyncBeforeLeave;
            handler(current(),
                    index,
                    [guard, index, revision](bool allowed)
                    {
                        if (!guard)
                            return;
                        QMetaObject::invokeMethod(
                            guard,
                            [guard, index, revision, allowed]
                            {
                                if (guard)
                                    guard->commit(index, revision, allowed);
                            },
                            Qt::QueuedConnection);
                    });
            return true;
        }
        const auto handler = m_beforeLeave;
        const bool allowed = !handler || handler(current(), index);
        return guard && commit(index, revision, allowed);
    }
    catch (...)
    {
        if (guard && revision == m_revision)
        {
            m_busy = false;
            refresh();
            if (guard)
                emit navigationRejected(index, QStringLiteral("exception"));
        }
        return false;
    }
}
bool EWizard::commit(int index, quint64 revision, bool allowed)
{
    if (revision != m_revision || !m_busy || !isEnabled())
        return false;
    m_busy = false;
    QPointer<EWizard> guard(this);
    if (!allowed)
    {
        refresh();
        if (guard)
            emit navigationRejected(index, QStringLiteral("validation"));
        return false;
    }
    if (index == m_model.size())
    {
        m_complete = true;
        refresh();
        if (!guard)
            return true;
        emit completed();
        if (guard)
            emit finished();
    }
    else
    {
        m_current = index;
        m_stack->setCurrentIndex(index);
        ensurePage(index);
        if (!guard)
            return true;
        refresh();
        if (guard)
            emit changed(index);
    }
    return true;
}
void EWizard::changeEvent(QEvent *event)
{
    EContainer::changeEvent(event);
    if (event->type() == QEvent::EnabledChange && !isEnabled())
    {
        ++m_revision;
        m_busy = false;
        refresh();
    }
}
}
