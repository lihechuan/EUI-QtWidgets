#include <cmath>
#include <QEvent>
#include <QLabel>
#include <QTimer>
#include <QtMath>
#include <QCursor>
#include <QWindow>
#include <numeric>
#include <QPainter>
#include <QKeyEvent>
#include <algorithm>
#include <QHelpEvent>
#include <QScrollBar>
#include <QChildEvent>
#include <QGridLayout>
#include <QMouseEvent>
#include <QRubberBand>
#include <QApplication>
#include <QResizeEvent>
#include <QSignalBlocker>
#include <QGraphicsEffect>
#include <QContextMenuEvent>
#include <QVariantAnimation>

#include "ELayout.h"
#include "EWindow.h"
#include "../../EIcons.h"
#include "../data/EData.h"
#include "../basic/EBasic.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../form/EFormControls.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
const QMargins containerMargins(12, 12, 12, 12);

class ContainerLayout : public QBoxLayout
{
public:
    ContainerLayout() : QBoxLayout(TopToBottom) {}

    QSize sizeHint() const override { return emptyWithDefaultMargins() ? QSize(0, 0) : QBoxLayout::sizeHint(); }
    QSize minimumSize() const override { return emptyWithDefaultMargins() ? QSize(0, 0) : QBoxLayout::minimumSize(); }

private:
    bool emptyWithDefaultMargins() const { return count() == 0 && contentsMargins() == containerMargins; }
};

// A Quick Row keeps the fractional advance between buttons until it places each child.
class ButtonRow : public QHBoxLayout
{
public:
    using QHBoxLayout::QHBoxLayout;

    QSize minimumSize() const override { return sizeHint(); }
    QSize sizeHint() const override { return QSize(qCeil(naturalWidth()), QHBoxLayout::sizeHint().height()); }
    void setGeometry(const QRect &rect) override
    {
        QLayout::setGeometry(rect);
        const auto area   = contentsRect();
        const auto origin = property("euiPaintOffsetX").toReal();
        const bool rtl    = parentWidget() && parentWidget()->isRightToLeft();
        qreal x           = alignment().testFlag(Qt::AlignHCenter)
                                ? EControlStyle::anchorCenter(area.width()) - EControlStyle::anchorCenter(naturalWidth())
                                : 0;
        for (int i = 0; i < count(); ++i)
        {
            auto *item = itemAt(i);
            if (item->spacerItem())
            {
                x += qMax(qreal(0), area.width() - naturalWidth());
                continue;
            }
            if (item->isEmpty())
                continue;
            const auto hint    = item->sizeHint();
            const int width    = hint.width();
            const qreal exact  = itemWidth(item);
            const qreal left   = area.x() + (rtl ? area.width() - x - exact : x);
            const int position = qRound(left + origin) - qRound(origin);
            const qreal shift  = EControlStyle::anchorCenter(exact) - EControlStyle::anchorCenter(width);
            if (auto *button = qobject_cast<EButton *>(item->widget()))
                button->setProperty("euiTextOffsetX", left - position + shift);
            else if (auto *label = qobject_cast<EText *>(item->widget()))
                label->setProperty("euiTextOffsetX", left - position);
            const int height = alignment().testFlag(Qt::AlignTop) ? hint.height() : area.height();
            item->setGeometry(QRect(position, area.y(), width, height));
            x += exact + spacing();
        }
    }

private:
    qreal naturalWidth() const
    {
        qreal width = 0;
        for (int i = 0; i < count(); ++i)
            if (!itemAt(i)->isEmpty())
                width += itemWidth(itemAt(i)) + (width > 0 ? spacing() : 0);
        return width;
    }
    qreal itemWidth(QLayoutItem *item) const
    {
        const int hint = item->sizeHint().width();
        if (const auto *label = qobject_cast<const EText *>(item->widget()))
        {
            const auto width = EControlStyle::textSizeF(label->text(), label->font()).width();
            return hint == qCeil(width) ? width : hint;
        }
        const auto *button = qobject_cast<const EButton *>(item->widget());
        if (!button)
            return hint;
        const auto width = EControlStyle::textSizeF(button->displayText(), button->font()).width();
        return hint - (qCeil(width) - width);
    }
};

class LayoutOverflow : public QWidget
{
public:
    explicit LayoutOverflow(QWidget *owner);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void sync();
    void forwardMouse(QMouseEvent *event);
    QWidget *targetAt(const QPoint &global);
    void setHover(QWidget *target, const QPoint &global);

    QRegion m_region;
    bool m_pending    = false;
    bool m_syncing    = false;
    bool m_refreshing = false;
    QPointer<QWidget> m_grab;
    QPointer<QWidget> m_hover;
    QPointer<QWidget> m_owner;
    QPointer<QWidget> m_window;
};

LayoutOverflow::LayoutOverflow(QWidget *owner) : QWidget(owner->parentWidget()), m_owner(owner)
{
    setMouseTracking(true);
    setObjectName(QStringLiteral("layoutOverflow"));
    setAttribute(Qt::WA_NoSystemBackground);
    owner->installEventFilter(this);
    connect(owner, &QObject::destroyed, this, &QObject::deleteLater);
    sync();
}
void LayoutOverflow::sync()
{
    if (!m_owner || m_syncing)
        return;
    QPointer<LayoutOverflow> guard(this);
    m_syncing  = true;
    auto *host = m_owner->parentWidget();
    if (host != parentWidget())
    {
        if (parentWidget() && parentWidget() != m_window)
            parentWidget()->removeEventFilter(this);
        setParent(host);
    }
    if (!guard)
        return;
    if (!host || !m_owner)
    {
        hide();
        if (guard)
            m_syncing = false;
        return;
    }
    host->installEventFilter(this);
    auto *window = host->window();
    if (window != m_window)
    {
        if (m_window && m_window != m_owner)
            m_window->removeEventFilter(this);
        m_window = window;
        window->installEventFilter(this);
    }
    QRegion region;
    for (auto *child : m_owner->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
    {
        child->installEventFilter(this);
        if (child->isVisibleTo(m_owner) && !child->isWindow())
            region += child->geometry().translated(m_owner->pos());
    }
    region -= m_owner->geometry();
    region &= host->rect();
    setGeometry(host->rect());
    if (!guard)
        return;
    if (m_region != region)
    {
        m_region = region;
        setMask(region);
        if (!guard)
            return;
    }
    if (m_owner)
        stackUnder(m_owner);
    if (!guard)
        return;
    setVisible(m_owner && m_owner->isVisible() && !region.isEmpty());
    if (!guard)
        return;
    if (!isVisible())
        setHover(nullptr, QPoint());
    if (guard)
        m_syncing = false;
}
bool LayoutOverflow::eventFilter(QObject *watched, QEvent *event)
{
    if (m_syncing)
        return false;
    const auto type = event->type();
    if (watched == m_window && type == QEvent::UpdateRequest)
    {
        if (isVisible() && !m_refreshing)
        {
            QPointer<LayoutOverflow> guard(this);
            m_refreshing = true;
            repaint();
            if (guard)
                m_refreshing = false;
        }
    }
    else if (!m_pending &&
             (type == QEvent::Move || type == QEvent::Resize || type == QEvent::Show || type == QEvent::Hide ||
              type == QEvent::ParentChange || type == QEvent::LayoutRequest || type == QEvent::ChildPolished ||
              type == QEvent::ChildRemoved || type == QEvent::ZOrderChange))
    {
        // Qt may still be iterating the old parent's children during reparenting or painting.
        m_pending = true;
        QTimer::singleShot(0,
                           this,
                           [this]
                           {
                               m_pending = false;
                               sync();
                           });
    }
    return false;
}
void LayoutOverflow::paintEvent(QPaintEvent *)
{
    if (!m_owner)
        return;
    QPainter painter(this);
    painter.setClipRegion(m_region);
    const auto origin = m_owner->pos();
    for (auto *child : m_owner->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
        if (child->isVisibleTo(m_owner) && !child->isWindow())
            child->render(&painter, origin + child->pos(), QRegion(), QWidget::DrawChildren);
}
QWidget *LayoutOverflow::targetAt(const QPoint &global)
{
    if (!m_owner)
        return nullptr;
    const auto children = m_owner->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly);
    for (int index = children.size() - 1; index >= 0; --index)
    {
        auto *child      = children[index];
        const auto local = child->mapFromGlobal(global);
        if (child->isVisibleTo(m_owner) && !child->isWindow() &&
            !child->testAttribute(Qt::WA_TransparentForMouseEvents) && child->rect().contains(local) &&
            (child->mask().isEmpty() || child->mask().contains(local)))
            return child->childAt(local) ? child->childAt(local) : child;
    }
    if (!parentWidget())
        return nullptr;
    setAttribute(Qt::WA_TransparentForMouseEvents);
    auto *target = parentWidget()->childAt(parentWidget()->mapFromGlobal(global));
    setAttribute(Qt::WA_TransparentForMouseEvents, false);
    return target ? target : parentWidget();
}
void LayoutOverflow::setHover(QWidget *target, const QPoint &global)
{
    if (m_hover == target)
        return;
    QPointer<LayoutOverflow> guard(this);
    QPointer<QWidget> previous = m_hover;
    m_hover                    = target;
    if (previous)
    {
        previous->setAttribute(Qt::WA_UnderMouse, false);
        QEvent leave(QEvent::Leave);
        QApplication::sendEvent(previous, &leave);
        if (!guard)
            return;
    }
    if (m_hover)
    {
        setCursor(m_hover->cursor());
        if (!guard || !m_hover)
            return;
        m_hover->setAttribute(Qt::WA_UnderMouse);
        QEnterEvent enter(m_hover->mapFromGlobal(global), m_hover->window()->mapFromGlobal(global), global);
        QApplication::sendEvent(m_hover, &enter);
    }
    else
        unsetCursor();
}
void LayoutOverflow::forwardMouse(QMouseEvent *event)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const auto global = event->globalPosition().toPoint();
#else
    const auto global = event->globalPos();
#endif
    QPointer<LayoutOverflow> guard(this);
    QPointer<QWidget> hovered = targetAt(global);
    setHover(hovered, global);
    if (!guard)
        return;
    QPointer<QWidget> target = m_grab ? m_grab : hovered;
    if (!target)
        return;
    if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonDblClick)
        m_grab = target;
    QMouseEvent forwarded(event->type(),
                          target->mapFromGlobal(global),
                          target->window()->mapFromGlobal(global),
                          global,
                          event->button(),
                          event->buttons(),
                          event->modifiers(),
                          event->source());
    QApplication::sendEvent(target, &forwarded);
    if (guard && event->type() == QEvent::MouseButtonRelease && !event->buttons())
        m_grab.clear();
    event->accept();
}
bool LayoutOverflow::event(QEvent *event)
{
    if (event->type() == QEvent::MouseMove || event->type() == QEvent::MouseButtonPress ||
        event->type() == QEvent::MouseButtonRelease || event->type() == QEvent::MouseButtonDblClick)
    {
        forwardMouse(static_cast<QMouseEvent *>(event));
        return true;
    }
    if (event->type() == QEvent::Wheel)
    {
        auto *wheel  = static_cast<QWheelEvent *>(event);
        auto *target = targetAt(wheel->globalPosition().toPoint());
        if (target)
        {
            QWheelEvent forwarded(target->mapFromGlobal(wheel->globalPosition().toPoint()),
                                  wheel->globalPosition().toPoint(),
                                  wheel->pixelDelta(),
                                  wheel->angleDelta(),
                                  wheel->buttons(),
                                  wheel->modifiers(),
                                  wheel->phase(),
                                  wheel->inverted(),
                                  wheel->source());
            QApplication::sendEvent(target, &forwarded);
        }
        return true;
    }
    if (event->type() == QEvent::ContextMenu || event->type() == QEvent::ToolTip)
    {
        const auto global = event->type() == QEvent::ContextMenu ? static_cast<QContextMenuEvent *>(event)->globalPos()
                                                                 : static_cast<QHelpEvent *>(event)->globalPos();
        auto *target      = targetAt(global);
        if (target && event->type() == QEvent::ContextMenu)
        {
            auto *menu = static_cast<QContextMenuEvent *>(event);
            QContextMenuEvent forwarded(menu->reason(), target->mapFromGlobal(global), global, menu->modifiers());
            QApplication::sendEvent(target, &forwarded);
        }
        else if (target)
        {
            QHelpEvent forwarded(QEvent::ToolTip, target->mapFromGlobal(global), global);
            QApplication::sendEvent(target, &forwarded);
        }
        return true;
    }
    if (event->type() == QEvent::Leave)
    {
        QPointer<LayoutOverflow> guard(this);
        setHover(nullptr, QPoint());
        if (!guard)
            return true;
    }
    return QWidget::event(event);
}

class FlexLayout : public QBoxLayout
{
public:
    FlexLayout();

    QSize sizeHint() const override;
    QSize minimumSize() const override;
    bool hasHeightForWidth() const override;
    int heightForWidth(int width) const override;
    void setGeometry(const QRect &rect) override;

private:
    QSize arrange(const QRect &rect, bool apply) const;

    QPointer<LayoutOverflow> m_overflow;
};

FlexLayout::FlexLayout() : QBoxLayout(QBoxLayout::LeftToRight)
{
}
QSize FlexLayout::sizeHint() const
{
    const auto *flex = static_cast<EFlex *>(parentWidget());
    auto natural     = arrange(QRect(0, 0, QWIDGETSIZE_MAX, QWIDGETSIZE_MAX), false);
    if (flex->wrap())
    {
        const auto wrapped = arrange(flex->rect(), false);
        if (direction() == LeftToRight || direction() == RightToLeft)
            natural.setHeight(wrapped.height());
        else
            natural.setWidth(wrapped.width());
    }
    return natural;
}
QSize FlexLayout::minimumSize() const
{
    return QSize(0, 0);
}
bool FlexLayout::hasHeightForWidth() const
{
    return true;
}
int FlexLayout::heightForWidth(int width) const
{
    return arrange(QRect(0, 0, width, QWIDGETSIZE_MAX), false).height();
}
void FlexLayout::setGeometry(const QRect &rect)
{
    QPointer<FlexLayout> guard(this);
    QLayout::setGeometry(rect);
    arrange(rect, true);
    if (guard && !m_overflow && parentWidget()->parentWidget() &&
        !parentWidget()->rect().contains(parentWidget()->childrenRect()))
        m_overflow = new LayoutOverflow(parentWidget());
}
QSize FlexLayout::arrange(const QRect &rect, bool apply) const
{
    struct Slot
    {
        QLayoutItem *item;
        qreal main;
        qreal base;
        qreal cross;
        qreal minimum;
        qreal maximum;
        qreal grow;
        qreal shrink;
        int order;
        QString align;
    };
    const auto *flex       = static_cast<EFlex *>(parentWidget());
    const bool horizontal  = direction() == LeftToRight || direction() == RightToLeft;
    const auto area        = rect.marginsRemoved(contentsMargins());
    const qreal mainLimit  = qMax(0, horizontal ? area.width() : area.height());
    const qreal crossLimit = qMax(0, horizontal ? area.height() : area.width());
    const qreal mainGap    = horizontal ? flex->gap().width() : flex->gap().height();
    const qreal crossGap   = horizontal ? flex->gap().height() : flex->gap().width();
    QList<Slot> elements;
    for (int i = 0; i < count(); ++i)
    {
        auto *item = itemAt(i);
        if (item->isEmpty())
            continue;
        const auto *elastic   = qobject_cast<EFlexItem *>(item->widget());
        const auto hint       = item->sizeHint();
        const qreal intrinsic = horizontal ? hint.width() : hint.height();
        const qreal basis     = elastic && elastic->basis() >= 0 ? elastic->basis() : qMax(qreal(0), intrinsic);
        const qreal minimum   = elastic ? elastic->minSize() : basis;
        const qreal maximum   = elastic ? qMax(minimum, elastic->maxSize()) : basis;
        const qreal main      = qBound(minimum, basis, maximum);
        elements.append({item,
                         main,
                         main,
                         qreal(horizontal ? hint.height() : hint.width()),
                         minimum,
                         maximum,
                         elastic ? elastic->grow() : 0,
                         elastic ? elastic->shrink() : 0,
                         elastic ? elastic->order() : 0,
                         elastic && elastic->alignSelf() != "auto" ? elastic->alignSelf() : flex->align()});
    }
    std::stable_sort(elements.begin(), elements.end(), [](const Slot &a, const Slot &b) { return a.order < b.order; });
    QList<QList<Slot>> lines;
    QList<Slot> line;
    qreal lineMain = 0;
    for (const auto &slot : elements)
    {
        if (flex->wrap() && !line.isEmpty() && lineMain + mainGap + slot.main > mainLimit + .01)
        {
            lines.append(line);
            line.clear();
            lineMain = 0;
        }
        lineMain += slot.main + (line.isEmpty() ? 0 : mainGap);
        line.append(slot);
    }
    if (!line.isEmpty())
        lines.append(line);
    qreal naturalCross = qMax(0, lines.size() - 1) * crossGap;
    QList<qreal> crossSizes;
    for (const auto &current : lines)
    {
        qreal cross = 0;
        for (const auto &slot : current)
            cross = qMax(cross, slot.cross);
        crossSizes.append(cross);
        naturalCross += cross;
    }
    const auto distribute = [](const QString &mode, qreal spare, int count)
    {
        qreal offset = 0;
        qreal extra  = 0;
        if (mode == "center")
            offset = spare / 2;
        else if (mode == "end" || mode == "flex-end")
            offset = spare;
        else if (mode == "space-between" && count > 1)
            extra = spare / (count - 1);
        else if (mode == "space-around" && count > 0)
        {
            extra  = spare / count;
            offset = extra / 2;
        }
        else if (mode == "space-evenly" && count > 0)
        {
            extra  = spare / (count + 1);
            offset = extra;
        }
        return QPointF(offset, extra);
    };
    const qreal crossSpare    = qMax(qreal(0), crossLimit - naturalCross);
    const auto crossPlacement = distribute(flex->alignContent(), crossSpare, lines.size());
    qreal crossPosition       = crossPlacement.x();
    qreal maximumMain         = 0;
    for (int row = 0; row < lines.size(); ++row)
    {
        auto &current = lines[row];
        qreal cross   = crossSizes[row];
        if (lines.size() == 1 && !flex->wrap())
            cross = qMax(cross, crossLimit);
        else if (flex->alignContent() == "stretch")
            cross += crossSpare / lines.size();
        qreal used = qMax(0, current.size() - 1) * mainGap;
        for (const auto &slot : current)
            used += slot.main;
        qreal remaining = mainLimit - used;
        // Recompute weights after each clamp so constrained items redistribute their unused share.
        for (int pass = 0; apply && pass <= current.size() && qAbs(remaining) > .01; ++pass)
        {
            const bool growing = remaining > 0;
            qreal weight       = 0;
            for (const auto &slot : current)
                if (growing ? slot.grow > 0 && slot.main < slot.maximum : slot.shrink > 0 && slot.main > slot.minimum)
                    weight += growing ? slot.grow : slot.shrink * slot.base;
            if (weight <= 0)
                break;
            qreal consumed = 0;
            for (auto &slot : current)
            {
                if (!(growing ? slot.grow > 0 && slot.main < slot.maximum
                              : slot.shrink > 0 && slot.main > slot.minimum))
                    continue;
                const qreal portion = remaining * (growing ? slot.grow : slot.shrink * slot.base) / weight;
                const qreal next    = qBound(slot.minimum, slot.main + portion, slot.maximum);
                consumed += next - slot.main;
                slot.main = next;
            }
            remaining -= consumed;
            if (qAbs(consumed) < .01)
                break;
        }
        used = qMax(0, current.size() - 1) * mainGap;
        for (const auto &slot : current)
            used += slot.main;
        maximumMain          = qMax(maximumMain, used);
        const auto placement = distribute(flex->justify(), qMax(qreal(0), mainLimit - used), current.size());
        qreal mainPosition   = placement.x();
        for (const auto &slot : current)
        {
            const qreal crossSize = slot.align == "stretch" ? cross : slot.cross;
            const qreal offset    = distribute(slot.align, qMax(qreal(0), cross - crossSize), 1).x();
            const qreal position  = flex->reverse() ? mainLimit - mainPosition - slot.main : mainPosition;
            if (apply)
            {
                const QRectF geometry =
                    horizontal ? QRectF(area.x() + position, area.y() + crossPosition + offset, slot.main, crossSize)
                               : QRectF(area.x() + crossPosition + offset, area.y() + position, crossSize, slot.main);
                if (auto *widget = slot.item->widget())
                    widget->setProperty("euiLayoutRect", geometry);
                slot.item->setGeometry(QRect(
                    qRound(geometry.x()), qRound(geometry.y()), qCeil(geometry.width()), qCeil(geometry.height())));
            }
            mainPosition += slot.main + mainGap + placement.y();
        }
        crossPosition += cross + crossGap + crossPlacement.y();
    }
    const auto margins = contentsMargins();
    return (horizontal ? QSize(qRound(maximumMain), qRound(naturalCross))
                       : QSize(qRound(naturalCross), qRound(maximumMain))) +
           QSize(margins.left() + margins.right(), margins.top() + margins.bottom());
}

class ScrollEdgeMask : public QWidget
{
public:
    explicit ScrollEdgeMask(EScrollbar *scroll);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    EScrollbar *m_scroll;
};

class OverlayScrollHandle : public QScrollBar
{
public:
    OverlayScrollHandle(QAbstractScrollArea *owner, Qt::Orientation orientation);

    void refresh();

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void updateOpacity();
    void refreshOpacity();
    QRectF thumbRect() const;
    void moveThumb(const QPointF &position);
    qreal positionAt(const QPointF &point) const;

    qreal m_opacity    = .45;
    qreal m_dragOffset = 0;
    bool m_refreshing  = false;
    QPointer<QScrollBar> m_source;
    QVariantAnimation m_opacityAnimation;
    QPointer<QAbstractScrollArea> m_owner;
};

OverlayScrollHandle::OverlayScrollHandle(QAbstractScrollArea *owner, Qt::Orientation orientation)
    : QScrollBar(orientation, qobject_cast<EScrollbar *>(owner) || qobject_cast<ETable *>(owner) ? owner : owner->viewport()),
      m_source(orientation == Qt::Vertical ? owner->verticalScrollBar() : owner->horizontalScrollBar()),
      m_opacityAnimation(this), m_owner(owner)
{
    m_opacityAnimation.setDuration(120);
    m_opacityAnimation.setObjectName(QStringLiteral("euiScrollHandleOpacity"));
    connect(&m_opacityAnimation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_opacity = value.toReal();
                update();
            });
    installEventFilter(this);
    owner->installEventFilter(this);
    if (parentWidget() != owner || qobject_cast<ETable *>(owner))
        owner->viewport()->installEventFilter(this);
    connect(m_source, &QScrollBar::rangeChanged, this, [this] { refresh(); });
    connect(m_source, &QScrollBar::valueChanged, this, &QScrollBar::setValue);
    connect(this, &QScrollBar::valueChanged, m_source, &QScrollBar::setValue);
    connect(this, &QScrollBar::sliderPressed, this, &OverlayScrollHandle::refreshOpacity);
    connect(this, &QScrollBar::sliderReleased, this, &OverlayScrollHandle::refreshOpacity);
    connect(ETheme::instance(), &ETheme::changed, this, qOverload<>(&QWidget::update));
    refresh();
}
void OverlayScrollHandle::refresh()
{
    if (m_refreshing || !m_source || !m_owner || !parentWidget())
        return;
    QPointer<OverlayScrollHandle> guard(this);
    m_refreshing        = true;
    const bool vertical = orientation() == Qt::Vertical;
    const auto area = qobject_cast<ETable *>(m_owner.data()) ? m_owner->viewport()->geometry() : parentWidget()->rect();
    setGeometry(vertical ? QRect(area.right() - 15, area.top(), 16, area.height())
                         : QRect(area.left(), area.bottom() - 15, area.width(), 16));
    if (!guard)
        return;
    {
        const QSignalBlocker blocker(this);
        setRange(m_source->minimum(), m_source->maximum());
        setPageStep(m_source->pageStep());
        setSingleStep(m_source->singleStep());
        setValue(m_source->value());
    }
    setVisible(maximum() > minimum());
    if (!guard)
        return;
    raise();
    if (!guard || !m_owner)
        return;
    if (vertical)
    {
        const auto children = parentWidget()->children();
        for (auto *child : children)
            if (auto *bar = dynamic_cast<OverlayScrollHandle *>(child))
                if (bar != this && bar->orientation() == Qt::Horizontal)
                {
                    bar->raise();
                    if (!guard || !m_owner)
                        return;
                }
    }
    if (auto *mask = m_owner->findChild<QWidget *>("euiScrollEdgeMask"))
        mask->raise();
    if (!guard)
        return;
    m_refreshing = false;
    update();
}
bool OverlayScrollHandle::eventFilter(QObject *object, QEvent *event)
{
    const QPointer<QObject> watched(object);
    if (object == m_owner && event->type() == QEvent::DynamicPropertyChange)
    {
        const auto name = static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName();
        if (name == "euiScrollActive")
        {
            refreshOpacity();
            return watched.isNull();
        }
        if (name == "euiScrollPosition")
        {
            update();
            return false;
        }
    }
    if ((object == this && event->type() == QEvent::Move) ||
        (object != this &&
         (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest || event->type() == QEvent::Show)))
        refresh();
    return watched.isNull();
}
bool OverlayScrollHandle::event(QEvent *event)
{
    QPointer<OverlayScrollHandle> guard(this);
    const bool result = QScrollBar::event(event);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    if (guard && event->type() == QEvent::EnabledChange && !isEnabled())
        setAttribute(Qt::WA_UnderMouse, false);
#endif
    if (guard &&
        (event->type() == QEvent::Enter || event->type() == QEvent::Leave || event->type() == QEvent::EnabledChange))
        refreshOpacity();
    return result;
}
void OverlayScrollHandle::refreshOpacity()
{
    if (!parentWidget())
        return;
    const QPointer<OverlayScrollHandle> guard(this);
    QList<QPointer<OverlayScrollHandle>> handles;
    for (auto *child : parentWidget()->children())
        if (auto *bar = dynamic_cast<OverlayScrollHandle *>(child))
            handles.append(bar);
    for (const auto &bar : handles)
    {
        if (bar)
            bar->updateOpacity();
        if (!guard)
            return;
    }
}
void OverlayScrollHandle::updateOpacity()
{
    const QPointer<OverlayScrollHandle> guard(this);
    bool active = m_owner && m_owner->property("euiScrollActive").toBool();
    if (parentWidget())
        for (auto *child : parentWidget()->children())
            if (auto *bar = dynamic_cast<OverlayScrollHandle *>(child))
                active = active || bar->underMouse() || bar->isSliderDown();
    const qreal opacity = !isEnabled() ? .2 : isSliderDown() ? .9 : underMouse() ? .75 : active ? .6 : .45;
    if (m_opacityAnimation.state() != QAbstractAnimation::Stopped && m_opacityAnimation.endValue() == opacity)
        return;
    m_opacityAnimation.stop();
    if (!guard)
        return;
    if (!isVisible() || qFuzzyCompare(m_opacity, opacity))
    {
        m_opacity = opacity;
        update();
        return;
    }
    m_opacityAnimation.setStartValue(m_opacity);
    if (!guard)
        return;
    m_opacityAnimation.setEndValue(opacity);
    if (!guard)
        return;
    m_opacityAnimation.start();
}
QRectF OverlayScrollHandle::thumbRect() const
{
    const bool vertical       = orientation() == Qt::Vertical;
    const qreal available     = qMax(0, (vertical ? height() : width()) - 8);
    const qreal total         = maximum() - minimum() + pageStep();
    const qreal minimumLength = qMin(available * .9, qreal(36));
    qreal length = qMin(available, qMax(minimumLength, total > 0 ? available * pageStep() / total : available));
    const auto contentPosition = m_owner ? m_owner->property("euiScrollPosition") : QVariant();
    const auto handlePosition  = property("euiScrollHandlePosition");
    const qreal offset         = isSliderDown() && handlePosition.isValid() ? handlePosition.toReal()
                                 : contentPosition.canConvert<QPointF>()
                                     ? (vertical ? contentPosition.toPointF().y() : contentPosition.toPointF().x())
                                     : value();
    qreal position = maximum() > minimum() ? (available - length) * (offset - minimum()) / (maximum() - minimum()) : 0;
    if (!isSliderDown() && contentPosition.canConvert<QPointF>())
    {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        length = qBound(qreal(0), length + qMin(qreal(0), position), qMax(qreal(0), available - position));
#else
        length = qMax(minimumLength, qMin(length + qMin(qreal(0), position), qMax(qreal(0), available - position)));
#endif
        position = qBound(qreal(0), position, qMax(qreal(0), available - length));
    }
    return vertical ? QRectF(4, 4 + position, 8, length) : QRectF(4 + position, 4, length, 8);
}
void OverlayScrollHandle::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto color = EControlStyle::tokens().textSecondary;
    if (underMouse() || isSliderDown())
    {
        painter.setOpacity(isSliderDown() ? .12 : .08);
        EControlStyle::drawSurface(painter, rect(), 8, color);
    }
    painter.setOpacity(m_opacity);
    const auto thumb = thumbRect();
    EControlStyle::drawSurface(painter,
                               QRectF(QPointF(float(thumb.x()), float(thumb.y())), thumb.size()),
                               4,
                               color);
}

qreal OverlayScrollHandle::positionAt(const QPointF &point) const
{
    const bool vertical     = orientation() == Qt::Vertical;
    const qreal available   = qMax(0, (vertical ? height() : width()) - 8);
    const qreal total       = maximum() - minimum() + pageStep();
    const qreal size        = total > 0 ? pageStep() / total : 1;
    const qreal minimumSize = qMin(qreal(.9), 36 / qMax(qreal(1), available));
    qreal position          = (vertical ? point.y() : point.x()) - 4;
    if (minimumSize > size && minimumSize != 1)
        position = position * (1 - size) / (1 - minimumSize);
    return available > 0 ? position / available : 0;
}
void OverlayScrollHandle::moveThumb(const QPointF &point)
{
    const qreal total    = maximum() - minimum() + pageStep();
    const qreal size     = total > 0 ? pageStep() / total : 1;
    const qreal position = qBound(qreal(0), positionAt(point) - m_dragOffset, 1 - size);
    const qreal value    = minimum() + position * total;
    QPointer<OverlayScrollHandle> guard(this);
    setSliderPosition(qRound(value));
    if (guard && sliderPosition() == qRound(value))
    {
        const auto previous = property("euiScrollHandlePosition");
        setProperty("euiScrollHandlePosition", value);
        if (!guard)
            return;
        if (previous == QVariant(value))
        {
            // The integer source may have reset a consumer's fractional position meanwhile.
            QDynamicPropertyChangeEvent changed("euiScrollHandlePosition");
            QApplication::sendEvent(this, &changed);
            if (!guard)
                return;
        }
        update();
    }
}
void OverlayScrollHandle::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || !isEnabled() || maximum() <= minimum())
        return;
    const auto point        = event->localPos();
    const bool vertical     = orientation() == Qt::Vertical;
    const qreal available   = qMax(0, (vertical ? height() : width()) - 8);
    const qreal total       = maximum() - minimum() + pageStep();
    const qreal size        = total > 0 ? pageStep() / total : 1;
    const qreal minimumSize = qMin(qreal(.9), 36 / qMax(qreal(1), available));
    const qreal span =
        qMax(size, minimumSize > size && minimumSize != 1 ? minimumSize * (1 - size) / (1 - minimumSize) : minimumSize);
    const auto contentPosition = m_owner ? m_owner->property("euiScrollPosition") : QVariant();
    const qreal offset         = contentPosition.canConvert<QPointF>()
                                     ? vertical ? contentPosition.toPointF().y() : contentPosition.toPointF().x()
                                     : value();
    m_dragOffset               = positionAt(point) - (total > 0 ? (offset - minimum()) / total : 0);
    if (m_dragOffset < 0 || m_dragOffset > span)
        m_dragOffset = span / 2;
    QPointer<OverlayScrollHandle> guard(this);
    event->accept();
    setSliderDown(true);
    if (guard)
        moveThumb(point);
}
void OverlayScrollHandle::mouseMoveEvent(QMouseEvent *event)
{
    if (!isSliderDown())
        return;
    event->accept();
    moveThumb(event->localPos());
}
void OverlayScrollHandle::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || !isSliderDown())
        return;
    QPointer<OverlayScrollHandle> guard(this);
    event->accept();
    moveThumb(event->localPos());
    if (guard)
        setSliderDown(false);
}
class SpaceLayout : public QBoxLayout
{
public:
    SpaceLayout();

    QSize sizeHint() const override;
    QSize minimumSize() const override;
    QSize maximumSize() const override;
    QList<QRectF> separators() const;
    bool hasHeightForWidth() const override;
    int heightForWidth(int width) const override;
    void setGeometry(const QRect &rect) override;

private:
    bool useBoxLayout() const;
    QSize arrange(const QRect &rect, bool apply) const;

    mutable QList<QRectF> m_separators;
};

class SpaceSeparators : public QWidget
{
public:
    explicit SpaceSeparators(ESpace *space);

protected:
    void paintEvent(QPaintEvent *event) override;
};
SpaceSeparators::SpaceSeparators(ESpace *space) : QWidget(space)
{
    setAttribute(Qt::WA_NoSystemBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents);
}
void SpaceSeparators::paintEvent(QPaintEvent *)
{
    const auto *space = static_cast<ESpace *>(parentWidget());
    QPainter painter(this);
    auto font = space->font();
    font.setPixelSize(EControlStyle::fontSize(1));
    painter.setFont(font);
    painter.setPen(ETheme::instance()->dark() ? QColor("#ffffff") : QColor("#141414"));
    for (const auto &rect : static_cast<SpaceLayout *>(space->contentLayout())->separators())
        EControlStyle::drawText(painter, rect, Qt::AlignCenter, space->spacer());
}

class RowLayout : public QLayout
{
public:
    ~RowLayout() override;
    explicit RowLayout(ERow *parent);

    int count() const override;
    QSize sizeHint() const override;
    QSize minimumSize() const override;
    bool hasHeightForWidth() const override;
    QLayoutItem *takeAt(int index) override;
    void addItem(QLayoutItem *item) override;
    int heightForWidth(int width) const override;
    void setGeometry(const QRect &rect) override;
    QLayoutItem *itemAt(int index) const override;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void watchWindow();
    int arrange(const QRect &rect, bool apply) const;

    ERow *m_row;
    QPointer<QWidget> m_window;
    QList<QLayoutItem *> m_items;
};

RowLayout::RowLayout(ERow *parent) : QLayout(parent), m_row(parent)
{
    setContentsMargins(0, 0, 0, 0);
    parent->installEventFilter(this);
    watchWindow();
}
RowLayout::~RowLayout()
{
    while (auto *item = takeAt(0))
        delete item;
}
int RowLayout::count() const
{
    return m_items.size();
}
QSize RowLayout::sizeHint() const
{
    return isEmpty() ? QSize(0, 0) : QSize(400, heightForWidth(400));
}
QSize RowLayout::minimumSize() const
{
    return QSize(0, 0);
}
bool RowLayout::hasHeightForWidth() const
{
    return true;
}
QLayoutItem *RowLayout::takeAt(int index)
{
    return index >= 0 && index < count() ? m_items.takeAt(index) : nullptr;
}
void RowLayout::addItem(QLayoutItem *item)
{
    if (item)
        m_items.append(item);
    invalidate();
}
int RowLayout::heightForWidth(int width) const
{
    return arrange(QRect(0, 0, width, 0), false);
}
void RowLayout::setGeometry(const QRect &rect)
{
    QLayout::setGeometry(rect);
    arrange(rect, true);
}
QLayoutItem *RowLayout::itemAt(int index) const
{
    return m_items.value(index);
}
void RowLayout::watchWindow()
{
    auto *window = m_row->window();
    if (m_window == window)
        return;
    if (m_window && m_window != m_row)
        m_window->removeEventFilter(this);
    m_window = window;
    if (m_window && m_window != m_row)
        m_window->installEventFilter(this);
}
bool RowLayout::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_row && (event->type() == QEvent::ParentChange || event->type() == QEvent::Show))
    {
        watchWindow();
        invalidate();
    }
    if (watched == m_window && event->type() == QEvent::Resize && m_row->viewportWidth() < 0)
    {
        invalidate();
        activate();
        m_row->updateGeometry();
    }
    return QLayout::eventFilter(watched, event);
}
int RowLayout::arrange(const QRect &rect, bool apply) const
{
    struct Slot
    {
        QLayoutItem *item;
        qreal width;
        int height;
        qreal offset;
        qreal shift;
    };
    QList<Slot> line;
    const qreal unit      = (rect.width() + m_row->horizontalGutter()) / 24.;
    qreal lineWidth       = 0;
    int lineHeight        = 0;
    int y                 = 0;
    const auto finishLine = [&]
    {
        if (line.isEmpty())
            return;
        const auto justify = m_row->justify();
        const qreal spare  = qMax(qreal(0), rect.width() - lineWidth);
        const qreal extra  = justify == "space-between"  ? spare / qMax(1, line.size() - 1)
                             : justify == "space-around" ? spare / line.size()
                             : justify == "space-evenly" ? spare / (line.size() + 1)
                                                         : 0;
        qreal x            = justify == "end"            ? spare
                             : justify == "center"       ? spare / 2
                             : justify == "space-around" ? extra / 2
                             : justify == "space-evenly" ? extra
                                                         : 0;
        for (const auto &slot : line)
        {
            x += slot.offset;
            const qreal vertical = m_row->align() & Qt::AlignVCenter  ? (lineHeight - slot.height) / 2.
                                   : m_row->align() & Qt::AlignBottom ? lineHeight - slot.height
                                                                      : 0;
            if (apply)
            {
                const QRectF area(rect.x() + x + slot.shift, rect.y() + y + vertical, slot.width, slot.height);
                if (auto *widget = slot.item->widget())
                    widget->setProperty("euiLayoutRect", area);
                slot.item->setGeometry(
                    QRect(qRound(area.x()), qRound(area.y()), qMax(0, qCeil(area.width())), slot.height));
            }
            x += slot.width + m_row->horizontalGutter() + extra;
        }
        y += lineHeight + m_row->verticalGutter();
        line.clear();
        lineWidth  = 0;
        lineHeight = 0;
    };
    for (auto *item : m_items)
    {
        if (item->isEmpty())
            continue;
        auto *widget          = item->widget();
        const auto *column    = qobject_cast<ECol *>(widget);
        const auto properties = column
                                    ? column->responsiveProperties(m_row->viewportWidth() < 0 ? m_row->window()->width()
                                                                                              : m_row->viewportWidth())
                                    : QVariantMap();
        const int span        = column ? properties.value("span").toInt() : widget->property("euiRowSpan").toInt();
        const qreal width     = span > 0 ? qMax(qreal(0), unit * span - m_row->horizontalGutter())
                                : column ? 0
                                         : item->sizeHint().width();
        if (width <= 0)
        {
            if (apply)
            {
                widget->setProperty("euiLayoutRect", QRectF(widget->x(), widget->y(), 0, widget->height()));
                widget->resize(0, widget->height());
            }
            continue;
        }
        const qreal offset = unit * properties.value("offset").toInt();
        const qreal needed = offset + width + (line.isEmpty() ? 0 : m_row->horizontalGutter());
        if (!line.isEmpty() && lineWidth + needed > rect.width() + .1)
            finishLine();
        const int height = item->hasHeightForWidth() ? item->heightForWidth(qRound(width)) : item->sizeHint().height();
        lineWidth += offset + width + (line.isEmpty() ? 0 : m_row->horizontalGutter());
        lineHeight = qMax(lineHeight, height);
        line.append({item,
                     width,
                     height,
                     offset,
                     unit * (properties.value("push").toInt() - properties.value("pull").toInt())});
    }
    finishLine();
    return qMax(0, y - m_row->verticalGutter());
}

SpaceLayout::SpaceLayout() : QBoxLayout(QBoxLayout::LeftToRight)
{
}
QSize SpaceLayout::sizeHint() const
{
    auto size = QBoxLayout::sizeHint();
    if (!useBoxLayout())
    {
        const auto *space     = static_cast<ESpace *>(parentWidget());
        const auto actual     = arrange(QRect(QPoint(), parentWidget()->size()), false);
        const bool horizontal = direction() == QBoxLayout::LeftToRight || direction() == QBoxLayout::RightToLeft;
        if (horizontal)
        {
            if (space->fill())
            {
                int visible = 0;
                for (int i = 0; i < count(); ++i)
                    visible += !itemAt(i)->isEmpty();
                size.setWidth(
                    qCeil(visible * (parentWidget()->width() - contentsMargins().left() - contentsMargins().right()) *
                          qBound(qreal(0), space->fillRatio(), qreal(100)) / 100) +
                    qMax(0, visible - 1) * spacing() + contentsMargins().left() + contentsMargins().right());
            }
            size.setHeight(actual.height());
        }
        else
        {
            size.setWidth(actual.width());
            size.setHeight(arrange(QRect(0, 0, parentWidget()->width(), 0), false).height());
        }
        size.setWidth(qMin(size.width(), parentWidget()->maximumWidth()));
        if (parentWidget()->sizePolicy().horizontalPolicy() == QSizePolicy::Ignored)
            size.setWidth(qMin(size.width(), parentWidget()->width()));
    }
    return size;
}
QSize SpaceLayout::minimumSize() const
{
    return useBoxLayout() ? QBoxLayout::minimumSize() : QSize(0, 0);
}
QSize SpaceLayout::maximumSize() const
{
    return useBoxLayout() ? QBoxLayout::maximumSize() : QSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
}
QList<QRectF> SpaceLayout::separators() const
{
    return m_separators;
}
bool SpaceLayout::useBoxLayout() const
{
    const auto *space = qobject_cast<ESpace *>(parentWidget());
    if (!space)
        return true;
    for (int i = 0; i < count(); ++i)
        if (stretch(i) > 0 || itemAt(i)->spacerItem())
            return true;
    return false;
}
bool SpaceLayout::hasHeightForWidth() const
{
    return !useBoxLayout() || QBoxLayout::hasHeightForWidth();
}
int SpaceLayout::heightForWidth(int width) const
{
    return useBoxLayout() ? QBoxLayout::heightForWidth(width)
                          : arrange(QRect(0, 0, qMin(width, parentWidget()->maximumWidth()), 0), false).height();
}
void SpaceLayout::setGeometry(const QRect &rect)
{
    if (useBoxLayout())
    {
        m_separators.clear();
        QBoxLayout::setGeometry(rect);
    }
    else
    {
        const auto previous = geometry();
        QLayout::setGeometry(rect);
        arrange(rect, true);
        if (previous.size() != rect.size())
            parentWidget()->updateGeometry();
    }
}
QSize SpaceLayout::arrange(const QRect &rect, bool apply) const
{
    const auto *space     = static_cast<ESpace *>(parentWidget());
    const bool horizontal = direction() == QBoxLayout::LeftToRight || direction() == QBoxLayout::RightToLeft;
    const auto area       = rect.marginsRemoved(contentsMargins());
    const int mainGap     = horizontal ? spacing() : space->verticalGap();
    const int crossGap    = horizontal ? space->verticalGap() : spacing();
    const int limit       = horizontal ? area.width() : area.height();
    struct Slot
    {
        QLayoutItem *item;
        int main;
        int cross;
    };
    QList<Slot> line;
    int lineMain      = 0;
    int lineCross     = 0;
    int totalMain     = 0;
    int crossPosition = 0;
    if (apply)
        m_separators.clear();
    const auto finishLine = [&]
    {
        if (line.isEmpty())
            return;
        int mainPosition = 0;
        for (int i = 0; i < line.size(); ++i)
        {
            const auto &slot = line[i];
            const bool centered =
                horizontal ? space->alignment() & Qt::AlignVCenter : space->alignment() & Qt::AlignHCenter;
            const bool end = horizontal ? space->alignment() & Qt::AlignBottom : space->alignment() & Qt::AlignRight;
            const bool stretch = !space->alignment();
            const int cross    = stretch ? lineCross : slot.cross;
            const int offset   = centered ? qRound((lineCross - cross) / 2.) : end ? lineCross - cross : 0;
            if (apply)
            {
                const auto geometry =
                    horizontal ? QRect(area.x() + mainPosition, area.y() + crossPosition + offset, slot.main, cross)
                               : QRect(area.x() + crossPosition + offset, area.y() + mainPosition, cross, slot.main);
                if ((space->fill() || stretch) && slot.item->widget())
                    slot.item->widget()->setGeometry(geometry);
                else
                    slot.item->setGeometry(geometry);
                if (i + 1 < line.size())
                    m_separators.append(
                        horizontal
                            ? QRectF(area.x() + mainPosition + slot.main, area.y() + crossPosition, mainGap, lineCross)
                            : QRectF(
                                  area.x() + crossPosition, area.y() + mainPosition + slot.main, lineCross, mainGap));
            }
            mainPosition += slot.main + mainGap;
        }
        totalMain = qMax(totalMain, lineMain);
        crossPosition += lineCross + crossGap;
        line.clear();
        lineMain  = 0;
        lineCross = 0;
    };
    for (int i = 0; i < count(); ++i)
    {
        auto *item = itemAt(i);
        if (item->isEmpty())
            continue;
        auto size = item->sizeHint();
        if (const auto *widget = item->widget())
        {
            size = size.expandedTo(widget->minimumSize());
            if (horizontal && widget->sizePolicy().horizontalPolicy() == QSizePolicy::Ignored)
                size.setWidth(qBound(widget->minimumWidth(), area.width(), widget->maximumWidth()));
        }
        if (space->fill())
            size.setWidth(qRound(area.width() * qBound(qreal(0), space->fillRatio(), qreal(100)) / 100));
        if (item->hasHeightForWidth())
            size.setHeight(item->heightForWidth(size.width()));
        const int main  = horizontal ? size.width() : size.height();
        const int cross = horizontal ? size.height() : size.width();
        if (space->wrap() && limit > 0 && !line.isEmpty() && lineMain + mainGap + main > limit)
            finishLine();
        lineMain += main + (line.isEmpty() ? 0 : mainGap);
        lineCross = qMax(lineCross, cross);
        line.append({item, main, cross});
    }
    finishLine();
    const int cross = qMax(0, crossPosition - crossGap);
    return (horizontal ? QSize(totalMain, cross) : QSize(cross, totalMain)) +
           QSize(contentsMargins().left() + contentsMargins().right(),
                 contentsMargins().top() + contentsMargins().bottom());
}

ScrollEdgeMask::ScrollEdgeMask(EScrollbar *scroll) : QWidget(scroll), m_scroll(scroll)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_NoSystemBackground);
    setProperty("maskSize", 40);
    setObjectName("euiScrollEdgeMask");
    hide();
    for (auto *bar : {scroll->verticalScrollBar(), scroll->horizontalScrollBar()})
    {
        connect(bar, &QScrollBar::valueChanged, this, [this] { update(); });
        connect(bar, &QScrollBar::rangeChanged, this, [this] { update(); });
    }
    connect(ETheme::instance(), &ETheme::changed, this, [this] { update(); });
}
void ScrollEdgeMask::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    auto color = EControlStyle::tokens().surface;
    auto clear = color;
    clear.setAlpha(0);
    const int mask  = property("maskSize").toInt();
    const auto draw = [&painter, color, clear](const QRect &rect, const QPoint &start, const QPoint &end)
    {
        QLinearGradient gradient(start, end);
        gradient.setColorAt(0, color);
        gradient.setColorAt(1, clear);
        painter.fillRect(rect, gradient);
    };
    const auto *vertical   = m_scroll->verticalScrollBar();
    const auto *horizontal = m_scroll->horizontalScrollBar();
    if (vertical->value() > vertical->minimum())
        draw(QRect(0, 0, width(), mask), QPoint(0, 0), QPoint(0, mask));
    if (vertical->maximum() == vertical->minimum() || vertical->value() < vertical->maximum())
        draw(QRect(0, height() - mask, width(), mask), QPoint(0, height()), QPoint(0, height() - mask));
    if (horizontal->value() > horizontal->minimum())
        draw(QRect(0, 0, mask, height()), QPoint(0, 0), QPoint(mask, 0));
    if (horizontal->maximum() == horizontal->minimum() || horizontal->value() < horizontal->maximum())
        draw(QRect(width() - mask, 0, mask, height()), QPoint(width(), 0), QPoint(width() - mask, 0));
}
}

QBoxLayout *EControlStyle::buttonRow(QWidget *parent, int spacing)
{
    auto *row = new ButtonRow(parent);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(spacing);
    return row;
}
void EControlStyle::installScrollHandles(QAbstractScrollArea *area)
{
    new OverlayScrollHandle(area, Qt::Vertical);
    new OverlayScrollHandle(area, Qt::Horizontal);
}
class SplitterCollapseButton : public ETextButton
{
public:
    explicit SplitterCollapseButton(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};

SplitterCollapseButton::SplitterCollapseButton(QWidget *parent) : ETextButton(parent)
{
    setProperty("euiCustomButtonPainting", true);
    setIconSize(10);
    setFocusPolicy(Qt::NoFocus);
}
void SplitterCollapseButton::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto colors = EControlStyle::colors(0, true, true, underMouse(), isDown(), isEnabled());
    EControlStyle::drawSurface(painter, rect(), 4, colors.background, colors.background);
    EControlStyle::drawIcon(painter, rect(), iconSource(), colors.text, 10);
}

class SplitterHandle : public QSplitterHandle
{
public:
    explicit SplitterHandle(QSplitter *splitter);

    void setBarGeometry(const QRect &rect);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    int panelIndex() const;
    QRect collapseRect(int side) const;

    QRect m_bar;
    QPoint m_press;
    QPoint m_pressGlobal;
    int m_collapseSide = -1;
    bool m_dragging    = false;
    QList<QPointer<SplitterCollapseButton>> m_buttons;
};

SplitterHandle::SplitterHandle(QSplitter *splitter) : QSplitterHandle(splitter->orientation(), splitter)
{
    connect(ETheme::instance(), &ETheme::changed, this, qOverload<>(&QWidget::update));
}
void SplitterHandle::setBarGeometry(const QRect &bar)
{
    auto *owner = qobject_cast<ESplitter *>(splitter());
    if (!owner)
        return;
    const int index = panelIndex();
    bool collapsible[2]{};
    for (int side = 0; side < 2; ++side)
        if (const auto *panel = qobject_cast<ESplitterPanel *>(owner->widget(index + side)))
            collapsible[side] = panel->collapsible();
    auto area = bar;
    if (collapsible[0] || collapsible[1])
    {
        if (orientation() == Qt::Horizontal)
            area.adjust(
                -(qMax(18, bar.width()) - bar.width()) / 2, 0, (qMax(18, bar.width()) - bar.width() + 1) / 2, 0);
        else
            area.adjust(
                0, -(qMax(24, bar.height()) - bar.height()) / 2, 0, (qMax(24, bar.height()) - bar.height() + 1) / 2);
    }
    m_bar = bar.translated(-area.topLeft());
    setGeometry(area);
    QRegion region(m_bar);
    QPointer<SplitterHandle> guard(this);
    for (int side = 0; side < 2; ++side)
    {
        while (m_buttons.size() <= side)
            m_buttons.append(nullptr);
        if (collapsible[side] && !m_buttons[side])
        {
            auto *button = new SplitterCollapseButton(this);
            button->setObjectName(QString("splitterCollapse-%1-%2").arg(index).arg(side));
            connect(button,
                    &QPushButton::clicked,
                    owner,
                    [this, side]
                    {
                        if (auto *owner = qobject_cast<ESplitter *>(splitter()))
                            owner->collapsePanel(panelIndex() + side,
                                                 QVariant(),
                                                 side ? QStringLiteral("end") : QStringLiteral("start"));
                    });
            m_buttons[side] = button;
        }
        auto *button = m_buttons[side].data();
        if (!button)
            continue;
        button->setVisible(collapsible[side]);
        if (!guard)
            return;
        if (collapsible[side])
        {
            const auto rect = collapseRect(side);
            button->setGeometry(rect);
            const int source =
                int(orientation() == Qt::Vertical ? side ? EIcons::IconType::CHEVRON_DOWN : EIcons::IconType::CHEVRON_UP
                    : side                        ? EIcons::IconType::CHEVRON_RIGHT
                                                  : EIcons::IconType::CHEVRON_LEFT);
            if (button->iconSource() != source)
                button->setIconSource(source);
            region += rect;
            button->raise();
        }
    }
    setMask(region);
    if (guard)
        raise();
}
int SplitterHandle::panelIndex() const
{
    for (int index = 1; index < splitter()->count(); ++index)
        if (splitter()->handle(index) == this)
            return index - 1;
    return -1;
}
QRect SplitterHandle::collapseRect(int side) const
{
    return orientation() == Qt::Vertical ? QRect(width() / 2 + (side ? 2 : -20), (height() - 24) / 2, 18, 24)
                                         : QRect((width() - 18) / 2, height() / 2 + (side ? 2 : -26), 18, 24);
}
void SplitterHandle::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(m_bar.isValid() ? m_bar : rect(),
                     m_dragging ? ETheme::instance()->primary() : EControlStyle::tokens().surfacePressed);
}
bool SplitterHandle::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::Paint)
        if (auto *guide = qobject_cast<QRubberBand *>(watched))
        {
            QPainter painter(guide);
            painter.setOpacity(.6);
            painter.fillRect(guide->rect(), ETheme::instance()->primary());
            return true;
        }
    return QSplitterHandle::eventFilter(watched, event);
}
void SplitterHandle::mousePressEvent(QMouseEvent *event)
{
    auto *owner = qobject_cast<ESplitter *>(splitter());
    if (!owner || !owner->usesPanelLayout())
    {
        QSplitterHandle::mousePressEvent(event);
        return;
    }
    if (event->button() != Qt::LeftButton)
        return;
    m_press = event->pos();
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    m_pressGlobal = event->globalPosition().toPoint();
#else
    m_pressGlobal     = event->globalPos();
#endif
    m_collapseSide = -1;
    for (int side = 0; side < 2; ++side)
    {
        const auto *panel = qobject_cast<ESplitterPanel *>(owner->widget(panelIndex() + side));
        if (panel && panel->collapsible() && collapseRect(side).contains(m_press))
            m_collapseSide = side;
    }
    event->accept();
    if (m_collapseSide < 0)
    {
        m_dragging = true;
        update();
        owner->beginResize(panelIndex());
    }
}
void SplitterHandle::mouseMoveEvent(QMouseEvent *event)
{
    auto *owner = qobject_cast<ESplitter *>(splitter());
    if (!owner || !owner->usesPanelLayout())
    {
        QSplitterHandle::mouseMoveEvent(event);
        return;
    }
    if (!m_dragging)
        return;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const auto delta = event->globalPosition().toPoint() - m_pressGlobal;
#else
    const auto delta  = event->globalPos() - m_pressGlobal;
#endif
    event->accept();
    owner->updateResize(orientation() == Qt::Horizontal ? delta.x() : delta.y());
}
void SplitterHandle::mouseReleaseEvent(QMouseEvent *event)
{
    auto *owner = qobject_cast<ESplitter *>(splitter());
    if (!owner || !owner->usesPanelLayout())
    {
        QSplitterHandle::mouseReleaseEvent(event);
        return;
    }
    event->accept();
    const bool dragging = m_dragging;
    m_dragging          = false;
    update();
    if (dragging)
        owner->endResize();
    else if (m_collapseSide >= 0 && (event->pos() - m_press).manhattanLength() < 3 &&
             collapseRect(m_collapseSide).contains(event->pos()))
        owner->collapsePanel(panelIndex() + m_collapseSide,
                             QVariant(),
                             m_collapseSide ? QStringLiteral("end") : QStringLiteral("start"));
}

EContainer::EContainer(QWidget *parent) : EContainer(new ContainerLayout, parent)
{
}
EContainer::EContainer(QBoxLayout *layout, QWidget *parent) : QFrame(parent), m_layout(layout)
{
    setLayout(m_layout);
    m_layout->setContentsMargins(containerMargins);
    m_layout->setSpacing(12);
}
void EContainer::paintEvent(QPaintEvent *event)
{
    QFrame::paintEvent(event);
    QPainter painter(this);
    for (auto *shadow : findChildren<EShadow *>())
        shadow->drawOverflow(painter, this);
    for (auto *slider : findChildren<ESlider *>())
        slider->drawOverflow(painter, this);
    for (auto *rate : findChildren<ERate *>())
        rate->drawOverflow(painter, this);
    for (auto *knob : findChildren<EKnob *>())
        knob->drawOverflow(painter, this);
    for (auto *toggle : findChildren<ESwitch *>())
        toggle->drawOverflow(painter, this);
    for (auto *badge : findChildren<EBadge *>())
        badge->drawOverflow(painter, this);
    for (auto *deferred : findChildren<EDeferred *>())
        deferred->drawOverflow(painter, this);
    for (auto *item : findChildren<EListItem *>())
        item->drawOverflow(painter, this);
    for (auto *code : findChildren<ECodeView *>())
        code->drawOverflow(painter, this);
    for (auto *meter : findChildren<EMeterGroup *>())
        meter->drawOverflow(painter, this);
    for (auto *order : findChildren<EOrderList *>())
        order->drawOverflow(painter, this);
    for (auto *inplace : findChildren<EInplace *>())
        inplace->drawOverflow(painter, this);
    for (auto *compare : findChildren<ECompare *>())
        compare->drawOverflow(painter, this);
    for (auto *status : findChildren<EStatusView *>())
        status->drawOverflow(painter, this);
    for (auto *timeline : findChildren<ETimeline *>())
        timeline->drawOverflow(painter, this);
    for (auto *description : findChildren<EDescriptions *>())
        description->drawOverflow(painter, this);
    for (auto *text : findChildren<EText *>())
        EControlStyle::drawTextOverflow(painter, text, this);
    for (auto *divider : findChildren<EDivider *>())
        divider->drawOverflow(painter, this);
    for (auto *text : findChildren<ECopyableText *>())
        text->drawOverflow(painter, this);
    for (auto *progress : findChildren<EProgress *>())
        progress->drawOverflow(painter, this);
}
QBoxLayout *EContainer::contentLayout() const
{
    return m_layout;
}
void EContainer::setSpacing(int spacing)
{
    m_layout->setSpacing(qMax(0, spacing));
}
void EContainer::addWidget(QWidget *widget, int stretch)
{
    if (widget)
        m_layout->addWidget(widget, stretch);
}
void EContainer::setOrientation(Qt::Orientation orientation)
{
    m_layout->setDirection(orientation == Qt::Horizontal ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);
}
ESpace::ESpace(QWidget *parent) : EContainer(new SpaceLayout, parent)
{
    setOrientation(Qt::Horizontal);
    contentLayout()->setContentsMargins(0, 0, 0, 0);
}
QSize ESpace::sizeHint() const
{
    return contentLayout()->sizeHint();
}
bool ESpace::wrap() const
{
    return m_wrap;
}
bool ESpace::fill() const
{
    return m_fill;
}
qreal ESpace::fillRatio() const
{
    return m_fillRatio;
}
QString ESpace::spacer() const
{
    return m_spacer;
}
int ESpace::verticalGap() const
{
    return m_verticalGap < 0 ? contentLayout()->spacing() : m_verticalGap;
}
Qt::Alignment ESpace::alignment() const
{
    return m_alignment;
}
void ESpace::setSize(int size)
{
    setSize(QSize(size, size));
}
void ESpace::setFill(bool fill)
{
    m_fill = fill;
    refreshLayout();
}
void ESpace::setWrap(bool wrap)
{
    m_wrap = wrap;
    refreshLayout();
}
void ESpace::setSize(const QSize &size)
{
    setSpacing(qMax(0, size.width()));
    m_verticalGap = qMax(0, size.height());
    refreshLayout();
}
void ESpace::setFillRatio(qreal ratio)
{
    m_fillRatio = qIsFinite(ratio) ? ratio : 100;
    refreshLayout();
}
void ESpace::setSpacer(const QString &spacer)
{
    QPointer<ESpace> guard(this);
    m_spacer = spacer;
    if (!spacer.isEmpty() && !m_spacerLayer)
    {
        m_spacerLayer = new SpaceSeparators(this);
        m_spacerLayer->setGeometry(rect());
    }
    if (m_spacerLayer)
        m_spacerLayer->setVisible(!spacer.isEmpty());
    if (guard)
        refreshLayout();
}
void ESpace::setAlignment(Qt::Alignment alignment)
{
    m_alignment = alignment;
    contentLayout()->setAlignment(alignment);
    refreshLayout();
}
void ESpace::refreshLayout()
{
    QPointer<ESpace> guard(this);
    contentLayout()->invalidate();
    contentLayout()->activate();
    if (!guard)
        return;
    updateGeometry();
    if (m_spacerLayer)
        m_spacerLayer->update();
    update();
}
bool ESpace::event(QEvent *event)
{
    QPointer<ESpace> guard(this);
    const bool handled = EContainer::event(event);
    if (guard && m_spacerLayer &&
        (event->type() == QEvent::Resize || event->type() == QEvent::Show || event->type() == QEvent::LayoutRequest))
    {
        QPointer<QWidget> layer = m_spacerLayer;
        layer->setGeometry(rect());
        if (!guard || !layer)
            return handled;
        layer->raise();
        if (guard && layer)
            layer->update();
    }
    return handled;
}
EFlex::EFlex(QWidget *parent) : EContainer(new FlexLayout, parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
}
QSize EFlex::sizeHint() const
{
    return contentLayout()->sizeHint();
}
QSize EFlex::gap() const
{
    return QSize(contentLayout()->spacing(), m_verticalGap);
}
void EFlex::setGap(int gap)
{
    setGap(QSize(gap, gap));
}
void EFlex::setGap(const QSize &gap)
{
    setSpacing(qMax(0, gap.width()));
    m_verticalGap = qMax(0, gap.height());
    refreshLayout();
}
void EFlex::refreshLayout()
{
    contentLayout()->invalidate();
    updateGeometry();
}
bool EFlex::wrap() const
{
    return m_wrap;
}
void EFlex::setWrap(bool value)
{
    m_wrap = value;
    refreshLayout();
}
bool EFlex::reverse() const
{
    return m_reverse;
}
void EFlex::setReverse(bool value)
{
    m_reverse = value;
    refreshLayout();
}
QString EFlex::align() const
{
    return m_align;
}
void EFlex::setAlign(const QString &value)
{
    m_align = value;
    refreshLayout();
}
QString EFlex::justify() const
{
    return m_justify;
}
void EFlex::setJustify(const QString &value)
{
    m_justify = value;
    refreshLayout();
}
QString EFlex::alignContent() const
{
    return m_alignContent;
}
void EFlex::setAlignContent(const QString &value)
{
    m_alignContent = value;
    refreshLayout();
}
EFlexItem::EFlexItem(QWidget *parent) : EContainer(parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}
void EFlexItem::refreshLayout()
{
    if (auto *container = parentWidget())
    {
        if (container->layout())
            container->layout()->invalidate();
        container->updateGeometry();
    }
    updateGeometry();
}
int EFlexItem::order() const
{
    return m_order;
}
void EFlexItem::setOrder(int value)
{
    m_order = value;
    refreshLayout();
}
qreal EFlexItem::grow() const
{
    return m_grow;
}
void EFlexItem::setGrow(qreal value)
{
    m_grow = qIsFinite(value) ? qMax(qreal(0), value) : 0;
    refreshLayout();
}
qreal EFlexItem::basis() const
{
    return m_basis;
}
void EFlexItem::setBasis(qreal value)
{
    m_basis = qIsFinite(value) ? qMax(qreal(-1), value) : -1;
    refreshLayout();
}
qreal EFlexItem::shrink() const
{
    return m_shrink;
}
void EFlexItem::setShrink(qreal value)
{
    m_shrink = qIsFinite(value) ? qMax(qreal(0), value) : 0;
    refreshLayout();
}
qreal EFlexItem::minSize() const
{
    return m_minSize;
}
void EFlexItem::setMinSize(qreal value)
{
    m_minSize = qIsFinite(value) ? qMax(qreal(0), value) : 0;
    refreshLayout();
}
qreal EFlexItem::maxSize() const
{
    return m_maxSize;
}
void EFlexItem::setMaxSize(qreal value)
{
    m_maxSize = qIsFinite(value) ? qMax(qreal(0), value) : QWIDGETSIZE_MAX;
    refreshLayout();
}
QString EFlexItem::alignSelf() const
{
    return m_alignSelf;
}
void EFlexItem::setAlignSelf(const QString &value)
{
    m_alignSelf = value;
    refreshLayout();
}
namespace
{
int splitterExtent(const QVariant &value, int extent, int fallback)
{
    auto text          = value.toString().trimmed();
    const bool percent = text.endsWith('%');
    if (percent)
        text.chop(1);
    bool okay        = false;
    const qreal size = text.toDouble(&okay);
    return okay && qIsFinite(size)
               ? qRound(qBound(qreal(0), percent ? extent * size / 100 : size, qreal(QWIDGETSIZE_MAX)))
               : fallback;
}
}

ESplitterPanel::ESplitterPanel(QWidget *parent) : EContainer(parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
}
bool ESplitterPanel::resizable() const
{
    return m_resizable;
}
bool ESplitterPanel::collapsed() const
{
    return m_collapsed;
}
bool ESplitterPanel::collapsible() const
{
    return m_collapsible;
}
QVariant ESplitterPanel::panelSize() const
{
    return m_size;
}
QVariant ESplitterPanel::maximumExtent() const
{
    return m_maximum;
}
QVariant ESplitterPanel::minimumExtent() const
{
    return m_minimum;
}
QSize ESplitterPanel::sizeHint() const
{
    auto hint            = contentLayout()->sizeHint();
    const auto *splitter = qobject_cast<QSplitter *>(parentWidget());
    const auto axis      = splitter ? splitter->orientation() : Qt::Horizontal;
    const int extent     = splitter ? axis == Qt::Horizontal ? splitter->width() : splitter->height() : 0;
    if (axis == Qt::Horizontal)
        hint.setWidth(preferredExtent(extent, axis));
    else
        hint.setHeight(preferredExtent(extent, axis));
    return hint;
}
int ESplitterPanel::preferredExtent(int extent, Qt::Orientation orientation) const
{
    const auto hint = contentLayout()->sizeHint();
    return m_collapsed ? 0
                       : splitterExtent(m_preferred.isValid() ? m_preferred : m_size,
                                        extent,
                                        qMax(0, orientation == Qt::Horizontal ? hint.width() : hint.height()));
}
void ESplitterPanel::setResizable(bool resizable)
{
    m_resizable = resizable;
    if (auto *splitter = qobject_cast<ESplitter *>(parentWidget()))
        splitter->refreshPanels();
    else if (auto *native = qobject_cast<QSplitter *>(parentWidget()))
        applyConstraints(native->orientation() == Qt::Horizontal ? native->width() : native->height(),
                         native->orientation());
}
void ESplitterPanel::setCollapsed(bool collapsed)
{
    if (!m_collapsible || collapsed == m_collapsed)
        return;
    if (collapsed)
        m_restoreSize = m_axis == Qt::Horizontal ? width() : height();
    else if (m_restoreSize > 0)
    {
        m_size = m_restoreSize;
        m_preferred.clear();
    }
    m_collapsed = collapsed;
    if (auto *splitter = qobject_cast<ESplitter *>(parentWidget()))
        splitter->refreshPanels();
    else if (auto *native = qobject_cast<QSplitter *>(parentWidget()))
    {
        applyConstraints(native->orientation() == Qt::Horizontal ? native->width() : native->height(),
                         native->orientation());
        auto values     = native->sizes();
        const int index = native->indexOf(this);
        if (index >= 0)
        {
            values[index] = collapsed ? 0 : qMax(1, m_restoreSize);
            native->setSizes(values);
        }
    }
}
void ESplitterPanel::setCollapsible(bool collapsible)
{
    if (!collapsible && m_collapsed)
        setCollapsed(false);
    m_collapsible = collapsible;
    if (auto *splitter = qobject_cast<QSplitter *>(parentWidget()))
        splitter->setCollapsible(splitter->indexOf(this), collapsible);
    if (auto *owner = qobject_cast<ESplitter *>(parentWidget()))
        owner->refreshPanels();
}
void ESplitterPanel::setPanelSize(const QVariant &size)
{
    m_size = size;
    m_preferred.clear();
    updateGeometry();
    if (auto *splitter = qobject_cast<ESplitter *>(parentWidget()))
        splitter->refreshPanels();
    else if (auto *native = qobject_cast<QSplitter *>(parentWidget()))
        applyConstraints(native->orientation() == Qt::Horizontal ? native->width() : native->height(),
                         native->orientation());
}
void ESplitterPanel::setMinimumExtent(const QVariant &size)
{
    m_minimum = size;
    updateGeometry();
    if (auto *splitter = qobject_cast<ESplitter *>(parentWidget()))
        splitter->refreshPanels();
    else if (auto *native = qobject_cast<QSplitter *>(parentWidget()))
        applyConstraints(native->orientation() == Qt::Horizontal ? native->width() : native->height(),
                         native->orientation());
}
void ESplitterPanel::setMaximumExtent(const QVariant &size)
{
    m_maximum = size;
    updateGeometry();
    if (auto *splitter = qobject_cast<ESplitter *>(parentWidget()))
        splitter->refreshPanels();
    else if (auto *native = qobject_cast<QSplitter *>(parentWidget()))
        applyConstraints(native->orientation() == Qt::Horizontal ? native->width() : native->height(),
                         native->orientation());
}
void ESplitterPanel::resizeEvent(QResizeEvent *event)
{
    QPointer<ESplitterPanel> guard(this);
    EContainer::resizeEvent(event);
    if (!guard)
        return;
    const auto *splitter = qobject_cast<ESplitter *>(parentWidget());
    if (splitter && splitter->m_activeHandle >= 0 && splitter->opaqueResize())
    {
        const qreal size = splitter->orientation() == Qt::Horizontal ? width() : height();
        QTimer::singleShot(0, this, [this, size] { emit sizeUpdated(size); });
    }
}
void ESplitterPanel::applyConstraints(int extent, Qt::Orientation orientation)
{
    if (m_axis != orientation)
    {
        if (m_axis == Qt::Horizontal)
        {
            setMinimumWidth(0);
            setMaximumWidth(QWIDGETSIZE_MAX);
        }
        else
        {
            setMinimumHeight(0);
            setMaximumHeight(QWIDGETSIZE_MAX);
        }
        m_axis = orientation;
    }
    const int preferred = preferredExtent(extent, orientation);
    const int minimum   = m_collapsed ? 0 : !m_resizable ? preferred : splitterExtent(m_minimum, extent, 0);
    const int maximum   = m_collapsed    ? 0
                          : !m_resizable ? preferred
                                         : qMax(minimum, splitterExtent(m_maximum, extent, QWIDGETSIZE_MAX));
    if (orientation == Qt::Horizontal)
    {
        setMinimumWidth(minimum);
        setMaximumWidth(maximum);
    }
    else
    {
        setMinimumHeight(minimum);
        setMaximumHeight(maximum);
    }
    if (auto *splitter = qobject_cast<QSplitter *>(parentWidget()))
    {
        const int index = splitter->indexOf(this);
        splitter->setCollapsible(index, m_collapsible);
        if (!qobject_cast<ESplitter *>(splitter) && index >= 0 && m_size.isValid() && splitter->isVisible())
        {
            auto values         = splitter->sizes();
            const int previous  = values[index];
            values[index]       = qBound(minimum, preferred, maximum);
            const int others    = std::accumulate(values.cbegin(), values.cend(), 0) - values[index];
            const int available = qMax(0, others + previous - values[index]);
            for (int slot = 0; slot < values.size(); ++slot)
                if (slot != index)
                    values[slot] = others > 0 ? qRound(qreal(values[slot]) * available / others)
                                              : available / qMax(1, values.size() - 1);
            splitter->setSizes(values);
        }
    }
}
EFloatButtonGroup::EFloatButtonGroup(QWidget *parent)
    : ESpace(parent), m_iconSource(int(EIcons::IconType::PLUS)), m_closeIconSource(int(EIcons::IconType::XMARK)),
      m_button(new EFloatButton(this)), m_menu(new ESpace(parent ? parent : this))
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    setWrap(false);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    m_menu->setObjectName("floatButtonGroupMenu");
    m_menu->setWrap(false);
    m_menu->setAttribute(Qt::WA_NoSystemBackground);
    m_button->setObjectName("floatButtonGroupTrigger");
    m_button->setText(QString());
    m_button->installEventFilter(this);
    m_menu->installEventFilter(this);
    installEventFilter(this);
    m_hoverClose.setSingleShot(true);
    m_hoverClose.setInterval(120);
    connect(&m_hoverClose,
            &QTimer::timeout,
            this,
            [this]
            {
                const auto point      = QCursor::pos();
                const auto buttonRect = QRect(mapToGlobal(QPoint()), size());
                const auto menuRect   = QRect(m_menu->mapToGlobal(QPoint()), m_menu->size());
                if (!buttonRect.united(menuRect).contains(point))
                    setOpen(false);
            });
    connect(m_button,
            &QPushButton::clicked,
            this,
            [this]
            {
                if (isEnabled() && menuMode())
                    setOpen(!m_open);
            });
    refresh();
}
EFloatButtonGroup::~EFloatButtonGroup()
{
    delete m_menu;
}
bool EFloatButtonGroup::isOpen() const
{
    return m_open;
}
QString EFloatButtonGroup::trigger() const
{
    return m_trigger;
}
QString EFloatButtonGroup::shape() const
{
    return m_shape;
}
QString EFloatButtonGroup::placement() const
{
    return m_placement;
}
bool EFloatButtonGroup::menuMode() const
{
    return m_trigger == "click" || m_trigger == "hover";
}
QSize EFloatButtonGroup::sizeHint() const
{
    return menuMode() ? QSize(m_buttonSize, m_buttonSize) : ESpace::sizeHint();
}
void EFloatButtonGroup::addWidget(QWidget *widget, int)
{
    if (!widget)
        return;
    m_actions.append(widget);
    widget->installEventFilter(this);
    refresh();
}
void EFloatButtonGroup::setOpen(bool open)
{
    open = open && isEnabled();
    if (m_open == open)
        return;
    m_open = open;
    refresh();
    emit changed(open);
}
void EFloatButtonGroup::setGap(int gap)
{
    m_gap = qMax(0, gap);
    refresh();
}
void EFloatButtonGroup::setButtonSize(int size)
{
    m_buttonSize = qMax(1, size);
    refresh();
}
void EFloatButtonGroup::setIconSource(int source)
{
    m_iconSource = source;
    refresh();
}
void EFloatButtonGroup::setCloseIconSource(int source)
{
    m_closeIconSource = source;
    refresh();
}
void EFloatButtonGroup::setTrigger(const QString &trigger)
{
    m_trigger = trigger == "click" || trigger == "hover" ? trigger : QString();
    refresh();
}
void EFloatButtonGroup::setShape(const QString &shape)
{
    m_shape = shape == "square" ? shape : QStringLiteral("circle");
    refresh();
}
void EFloatButtonGroup::setPlacement(const QString &placement)
{
    m_placement = QStringList{"left", "right", "bottom", "top"}.contains(placement) ? placement : QStringLiteral("top");
    refresh();
}
bool EFloatButtonGroup::arc() const
{
    return m_arc;
}
int EFloatButtonGroup::arcRadius() const
{
    return m_arcRadius;
}
qreal EFloatButtonGroup::startAngle() const
{
    return m_startAngle;
}
qreal EFloatButtonGroup::spanAngle() const
{
    return m_spanAngle;
}
void EFloatButtonGroup::setArc(bool enabled)
{
    m_arc = enabled;
    refresh();
}
void EFloatButtonGroup::setArcRadius(int radius)
{
    m_arcRadius = qBound(0, radius, 10000);
    refresh();
}
void EFloatButtonGroup::setStartAngle(qreal angle)
{
    if (qIsFinite(angle))
    {
        m_startAngle = std::fmod(angle, 360.);
        refresh();
    }
}
void EFloatButtonGroup::setSpanAngle(qreal angle)
{
    if (qIsFinite(angle))
    {
        m_spanAngle = qBound(-360., angle, 360.);
        refresh();
    }
}
void EFloatButtonGroup::arrangeArc()
{
    int count = 0;
    for (const auto &action : m_actions)
        if (action)
            ++count;
    const int steps  = qAbs(m_spanAngle) == 360 ? count : count - 1;
    const int extent = m_arcRadius * 2 + m_buttonSize;
    m_menu->resize(extent, extent);
    QRegion mask;
    int index = 0;
    for (const auto &action : m_actions)
    {
        if (!action)
            continue;
        const auto angle = qDegreesToRadians(m_startAngle + m_spanAngle * (steps > 0 ? qreal(index) / steps : .5));
        const int x      = qRound(m_arcRadius * (1 + std::cos(angle)));
        const int y      = qRound(m_arcRadius * (1 + std::sin(angle)));
        action->setGeometry(x, y, m_buttonSize, m_buttonSize);
        mask += action->geometry();
        ++index;
    }
    m_menu->setMask(mask);
}
void EFloatButtonGroup::refresh()
{
    if (!m_menu)
        return;
    const bool menu       = menuMode();
    const bool horizontal = m_placement == "left" || m_placement == "right";
    auto *host            = menu ? m_menu.data() : static_cast<ESpace *>(this);
    if (m_menu->parentWidget() != (parentWidget() ? parentWidget() : this))
        m_menu->setParent(parentWidget() ? parentWidget() : this);
    const bool radial = menu && m_arc;
    m_menu->contentLayout()->setEnabled(!radial);
    if (!radial)
        m_menu->clearMask();
    host->setOrientation(horizontal ? Qt::Horizontal : Qt::Vertical);
    host->setSize(m_gap);
    for (const auto &action : m_actions)
    {
        if (!action)
            continue;
        if (action->parentWidget() != host || host->contentLayout()->indexOf(action) < 0)
            host->ESpace::addWidget(action);
        if (auto *floating = qobject_cast<EFloatButton *>(action))
            floating->setShape(m_shape);
        action->setVisible(!menu || m_open);
    }
    m_button->setFixedSize(m_buttonSize, m_buttonSize);
    m_button->setShape(m_shape);
    m_button->setIconSource(m_open ? m_closeIconSource : m_iconSource);
    m_button->setVisible(menu);
    QPoint position;
    if (menu)
    {
        m_button->move(0, 0);
        if (radial)
            arrangeArc();
        else
            m_menu->adjustSize();
        position = parentWidget() ? pos() : QPoint();
        position += radial                    ? QPoint(-m_arcRadius, -m_arcRadius)
                    : m_placement == "left"   ? QPoint(-m_menu->width() - m_gap, 0)
                    : m_placement == "right"  ? QPoint(m_buttonSize + m_gap, 0)
                    : m_placement == "bottom" ? QPoint(0, m_buttonSize + m_gap)
                                              : QPoint(0, -m_menu->height() - m_gap);
        m_menu->move(position);
    }
    m_menu->setEnabled(isEnabled());
    m_menu->setVisible(menu && m_open && isVisible());
    if (menu && m_open && isVisible())
        m_menu->move(position);
    m_menu->raise();
    updateGeometry();
}
bool EFloatButtonGroup::event(QEvent *event)
{
    const bool result = ESpace::event(event);
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        setOpen(false);
    if (event->type() == QEvent::Show || event->type() == QEvent::Hide || event->type() == QEvent::Move ||
        event->type() == QEvent::Resize || event->type() == QEvent::ParentChange)
        refresh();
    return result;
}
bool EFloatButtonGroup::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::KeyPress && static_cast<QKeyEvent *>(event)->key() == Qt::Key_Escape)
    {
        setOpen(false);
        return true;
    }
    if (m_trigger == "hover")
    {
        if (event->type() == QEvent::Enter)
        {
            m_hoverClose.stop();
            setOpen(true);
        }
        else if (event->type() == QEvent::Leave)
            m_hoverClose.start();
    }
    return ESpace::eventFilter(watched, event);
}
ESplitter::ESplitter(QWidget *parent) : QSplitter(Qt::Horizontal, parent)
{
    setChildrenCollapsible(false);
    setHandleWidth(6);
    m_finishTimer.setInterval(16);
    m_finishTimer.setSingleShot(true);
    connect(&m_finishTimer,
            &QTimer::timeout,
            this,
            [this]
            {
                const auto values       = sizes();
                const int resizedIndex  = m_resizeIndex;
                const int finishedIndex = m_finishedIndex;
                const auto events       = m_collapseEvents;
                m_resizeIndex           = -1;
                m_finishedIndex         = -1;
                m_collapseEvents.clear();
                QPointer<ESplitter> guard(this);
                if (resizedIndex >= 0)
                    emit resized(resizedIndex, values);
                if (!guard)
                    return;
                if (finishedIndex >= 0)
                    emit resizeEnd(finishedIndex, values);
                if (!guard)
                    return;
                for (const auto &event : events)
                {
                    emit collapsed(event.first, event.second, values);
                    if (!guard)
                        return;
                }
            });
}
QList<int> ESplitter::sizes() const
{
    if (!usesPanelLayout())
        return QSplitter::sizes();
    QList<int> result;
    for (int index = 0; index < count(); ++index)
        result.append(widget(index)->isHidden()         ? 0
                      : orientation() == Qt::Horizontal ? widget(index)->width()
                                                        : widget(index)->height());
    return result;
}
bool ESplitter::usesPanelLayout() const
{
    for (int index = 0; index < count(); ++index)
        if (qobject_cast<ESplitterPanel *>(widget(index)))
            return true;
    return false;
}
void ESplitter::setOrientation(Qt::Orientation orientation)
{
    QSplitter::setOrientation(orientation);
    refreshPanels();
}
void ESplitter::setSizes(const QList<int> &values)
{
    QPointer<ESplitter> guard(this);
    const bool previous = m_refreshing;
    m_refreshing        = true;
    QSplitter::setSizes(values);
    if (!guard)
        return;
    const auto actual = QSplitter::sizes();
    for (int index = 0; index < qMin(count(), actual.size()); ++index)
        if (auto *panel = qobject_cast<ESplitterPanel *>(widget(index)))
            panel->m_preferred = actual[index];
    m_refreshing = previous;
    refreshPanels();
}
bool ESplitter::resizePanels(int index, qreal delta)
{
    if (index < 0 || index + 1 >= count() || !qIsFinite(delta))
        return false;
    auto *first  = qobject_cast<ESplitterPanel *>(widget(index));
    auto *second = qobject_cast<ESplitterPanel *>(widget(index + 1));
    if (!first || !second || !first->resizable() || !second->resizable())
        return false;
    const auto values     = m_initialSizes.size() == count() ? m_initialSizes : sizes();
    const bool horizontal = orientation() == Qt::Horizontal;
    const int total       = values[index] + values[index + 1];
    const int minimum     = qMax(horizontal ? first->minimumWidth() : first->minimumHeight(),
                             total - (horizontal ? second->maximumWidth() : second->maximumHeight()));
    const int maximum = qMin(horizontal ? first->maximumWidth() : first->maximumHeight(),
                             total - (horizontal ? second->minimumWidth() : second->minimumHeight()));
    if (minimum > maximum)
        return false;
    const int size      = qRound(qBound(qreal(minimum), values[index] + delta, qreal(maximum)));
    first->m_preferred  = size;
    second->m_preferred = total - size;
    refreshPanels();
    return true;
}
bool ESplitter::collapsePanel(int index, const QVariant &collapsed, const QString &side)
{
    auto *panel = index >= 0 && index < count() ? qobject_cast<ESplitterPanel *>(widget(index)) : nullptr;
    if (!panel || !panel->collapsible())
        return false;
    QPointer<ESplitter> guard(this);
    panel->setCollapsed(collapsed.isValid() ? collapsed.toBool() : !panel->collapsed());
    if (!guard)
        return true;
    m_collapseEvents.append({index, side.isEmpty() ? QStringLiteral("start") : side});
    m_finishTimer.start();
    return true;
}
void ESplitter::beginResize(int index)
{
    m_activeHandle    = index;
    m_initialSizes    = sizes();
    m_pendingDelta    = 0;
    const auto values = m_initialSizes;
    emit resizeStart(index, values);
}
void ESplitter::updateResize(qreal delta)
{
    m_pendingDelta = delta;
    QPointer<ESplitter> guard(this);
    if (!opaqueResize())
    {
        const auto *first = widget(m_activeHandle);
        setRubberBand((orientation() == Qt::Horizontal ? first->x() + first->width() : first->y() + first->height()) +
                      qRound(delta));
        if (auto *guide = findChild<QRubberBand *>())
        {
            guide->installEventFilter(handle(m_activeHandle + 1));
            guide->clearMask();
            guide->lower();
        }
    }
    else if (resizePanels(m_activeHandle, delta) && guard)
    {
        m_resizeIndex = m_activeHandle;
        m_finishTimer.start();
        const auto *first = widget(m_activeHandle);
        emit splitterMoved(orientation() == Qt::Horizontal ? first->x() + first->width() : first->y() + first->height(),
                           m_activeHandle + 1);
    }
}
void ESplitter::endResize()
{
    QPointer<ESplitter> guard(this);
    if (!opaqueResize())
    {
        setRubberBand(-1);
        if (!guard)
            return;
        resizePanels(m_activeHandle, m_pendingDelta);
        if (!guard)
            return;
        m_resizeIndex = m_activeHandle;
    }
    m_finishedIndex = m_activeHandle;
    m_activeHandle  = -1;
    m_pendingDelta  = 0;
    m_finishTimer.start();
}
QSplitterHandle *ESplitter::createHandle()
{
    return new SplitterHandle(this);
}
void ESplitter::refreshPanels()
{
    if (m_refreshing || !isVisible() || !usesPanelLayout())
        return;
    QPointer<ESplitter> guard(this);
    m_refreshing          = true;
    const bool horizontal = orientation() == Qt::Horizontal;
    const int extent      = horizontal ? width() : height();
    const int handle      = qMax(2, handleWidth());
    QList<int> visible;
    QList<QPointer<QWidget>> items;
    for (int index = 0; index < count(); ++index)
    {
        items.append(widget(index));
        if (auto *panel = qobject_cast<ESplitterPanel *>(items.last()))
            panel->applyConstraints(extent, orientation());
        if (!guard)
            return;
        if (items.last() && !items.last()->isHidden())
            visible.append(index);
    }
    QList<int> values;
    QList<QRect> rectangles;
    for (const auto &item : items)
    {
        values.append(0);
        rectangles.append(item ? item->geometry() : QRect());
    }
    int available = qMax(0, extent - qMax(0, visible.size() - 1) * handle);
    int position  = 0;
    for (int slot = 0; slot < visible.size(); ++slot)
    {
        const int index = visible[slot];
        const auto item = items[index];
        if (!item)
            continue;
        const auto *panel = qobject_cast<ESplitterPanel *>(item);
        const auto hint   = item->sizeHint();
        const int minimum = horizontal ? item->minimumWidth() : item->minimumHeight();
        const int maximum = horizontal ? item->maximumWidth() : item->maximumHeight();
        const int preferred =
            panel ? panel->preferredExtent(extent, orientation()) : qMax(0, horizontal ? hint.width() : hint.height());
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        int followingMinimum = 0;
        for (int remaining = slot + 1; remaining < visible.size(); ++remaining)
            if (const auto next = items[visible[remaining]])
                followingMinimum += horizontal ? next->minimumWidth() : next->minimumHeight();
        const int desired =
            slot + 1 == visible.size() ? available : qMin(preferred, qMax(0, available - followingMinimum));
#else
        const int desired = slot + 1 == visible.size() ? available : preferred;
#endif
        const int size    = qBound(minimum, desired, maximum);
        values[index]     = size;
        rectangles[index] = horizontal ? QRect(position, 0, size, height()) : QRect(0, position, width(), size);
        available         = qMax(0, available - size);
        position += size + handle;
    }
    QSplitter::setSizes(values);
    if (!guard)
        return;
    for (int index = 0; index < items.size(); ++index)
    {
        if (items[index] && !items[index]->isHidden())
            items[index]->setGeometry(rectangles[index]);
        if (!guard)
            return;
    }
    for (int slot = 1; slot < visible.size(); ++slot)
    {
        const auto area       = rectangles[visible[slot - 1]];
        const int barPosition = horizontal ? area.x() + area.width() : area.y() + area.height();
        auto *divider         = static_cast<SplitterHandle *>(this->handle(visible[slot]));
        divider->setBarGeometry(horizontal ? QRect(barPosition, 0, handle, height())
                                           : QRect(0, barPosition, width(), handle));
        if (!guard)
            return;
        divider->show();
        if (!guard)
            return;
    }
    m_refreshing = false;
}
bool ESplitter::event(QEvent *event)
{
    QPointer<ESplitter> guard(this);
    const bool handled = QSplitter::event(event);
    if (guard && !m_refreshing && !m_refreshPending &&
        (event->type() == QEvent::LayoutRequest || event->type() == QEvent::ChildPolished ||
         event->type() == QEvent::ChildRemoved))
    {
        m_refreshPending = true;
        QTimer::singleShot(0,
                           this,
                           [this]
                           {
                               m_refreshPending = false;
                               refreshPanels();
                           });
    }
    return handled;
}
void ESplitter::showEvent(QShowEvent *event)
{
    QSplitter::showEvent(event);
    refreshPanels();
}
void ESplitter::resizeEvent(QResizeEvent *event)
{
    QSplitter::resizeEvent(event);
    refreshPanels();
}
EScrollbar::EScrollbar(QWidget *parent) : QScrollArea(parent), m_edgeMask(new ScrollEdgeMask(this))
{
    setWidgetResizable(true);
    setFrameShape(QFrame::NoFrame);
    setStyleSheet("EUI--EScrollbar { background:transparent; border:0; }");
    viewport()->setAutoFillBackground(false);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    EControlStyle::installScrollHandles(this);
    for (auto *bar : {verticalScrollBar(), horizontalScrollBar()})
    {
        connect(bar, &QScrollBar::valueChanged, this, &EScrollbar::notifyScroll);
    }
}
qreal EScrollbar::distance() const
{
    return m_distance;
}
void EScrollbar::setDistance(qreal distance)
{
    if (!std::isfinite(distance))
        return;
    m_distance = qMax(0., distance);
}
void EScrollbar::notifyScroll()
{
    const QPointer<EScrollbar> guard(this);
    emit scrolled(scrollTop(), scrollLeft());
    if (!guard)
        return;
    const auto *vertical   = verticalScrollBar();
    const auto *horizontal = horizontalScrollBar();
    const int next =
        (scrollTop() <= vertical->minimum() + m_distance ? Qt::TopEdge : 0) |
        (scrollLeft() <= horizontal->minimum() + m_distance ? Qt::LeftEdge : 0) |
        (vertical->maximum() > vertical->minimum() && scrollTop() >= vertical->maximum() - m_distance ? Qt::BottomEdge
                                                                                                      : 0) |
        (horizontal->maximum() > horizontal->minimum() && scrollLeft() >= horizontal->maximum() - m_distance
             ? Qt::RightEdge
             : 0);
    for (auto edge : {Qt::TopEdge, Qt::BottomEdge, Qt::LeftEdge, Qt::RightEdge})
    {
        if (!guard)
            return;
        if ((next & edge) && !(m_edges & edge))
            emit endReached(edge == Qt::TopEdge      ? QStringLiteral("top")
                            : edge == Qt::BottomEdge ? QStringLiteral("bottom")
                            : edge == Qt::LeftEdge   ? QStringLiteral("left")
                                                     : QStringLiteral("right"));
    }
    if (guard)
        m_edges = next;
}
int EScrollbar::scrollTop() const
{
    return verticalScrollBar()->value();
}
int EScrollbar::scrollLeft() const
{
    return horizontalScrollBar()->value();
}
void EScrollbar::setAlways(bool always)
{
    QPointer<EScrollbar> guard(this);
    setProperty("euiAlways", always);
    if (!guard)
        return;
    const auto children = this->children();
    for (auto *child : children)
    {
        if (auto *handle = dynamic_cast<OverlayScrollHandle *>(child))
            handle->refresh();
        if (!guard)
            return;
    }
}
void EScrollbar::setWidget(QWidget *widget)
{
    const bool autoFill = widget && widget->autoFillBackground();
    QScrollArea::setWidget(widget);
    if (widget)
        widget->setAutoFillBackground(autoFill);
}
QSize EScrollbar::sizeHint() const
{
    return widget() ? QScrollArea::sizeHint() : QSize(0, -1);
}
void EScrollbar::setEdgeMask(bool enabled)
{
    m_edgeMask->setVisible(enabled);
    m_edgeMask->setGeometry(viewport()->rect());
    m_edgeMask->raise();
}
void EScrollbar::setMaskSize(int size)
{
    m_edgeMask->setProperty("maskSize", qMax(0, size));
    m_edgeMask->update();
}
void EScrollbar::setScrollTop(int position)
{
    verticalScrollBar()->setValue(position);
}
void EScrollbar::setScrollLeft(int position)
{
    horizontalScrollBar()->setValue(position);
}
void EScrollbar::resizeEvent(QResizeEvent *event)
{
    QScrollArea::resizeEvent(event);
    m_edgeMask->setGeometry(viewport()->rect());
    m_edgeMask->raise();
}
EFieldset::EFieldset(QWidget *parent) : QGroupBox(parent), m_toggle(new ETextButton(this))
{
    setStyleSheet(QStringLiteral("EUI--EFieldset { border:0; margin:0; padding:0; background:transparent; }"));
    new QVBoxLayout(this);
    layout()->setContentsMargins(16, 28, 16, 16);
    m_toggle->setObjectName("fieldsetToggle");
    m_toggle->setAttribute(Qt::WA_OpaquePaintEvent);
    m_toggle->setLeftIcon(true);
    m_toggle->setFixedHeight(26);
    m_toggle->setIconSize(14);
    connect(m_toggle, &QPushButton::clicked, this, &EFieldset::toggle);
    connect(ETheme::instance(), &ETheme::changed, this, &EFieldset::refresh);
    refresh();
}
bool EFieldset::collapsed() const
{
    return m_collapsed;
}
bool EFieldset::toggle()
{
    if (!isEnabled() || !m_toggleable)
        return false;
    setCollapsed(!m_collapsed);
    emit toggled(m_collapsed);
    return true;
}
QSize EFieldset::sizeHint() const
{
    return QSize(320, m_collapsed ? 36 : layout()->sizeHint().height());
}
QSize EFieldset::minimumSizeHint() const
{
    return QSize(0, m_collapsed ? 36 : layout()->minimumSize().height());
}
void EFieldset::setContent(QWidget *widget)
{
    if (widget)
    {
        layout()->addWidget(widget);
        widget->setVisible(!m_collapsed);
        updateGeometry();
    }
}
void EFieldset::setTitle(const QString &title)
{
    QGroupBox::setTitle(title);
    m_toggle->setText(title);
    refresh();
}
void EFieldset::setCollapsed(bool collapsed)
{
    if (m_collapsed == collapsed)
        return;
    if (collapsed)
        m_expandedMargins = layout()->contentsMargins();
    m_collapsed = collapsed;
    layout()->setContentsMargins(collapsed ? QMargins(16, 12, 16, 12) : m_expandedMargins);
    refresh();
}
void EFieldset::setToggleable(bool toggleable)
{
    m_toggleable = toggleable;
    refresh();
}
void EFieldset::refresh()
{
    setContentsMargins(0, 0, 0, 0);
    for (int index = 0; index < layout()->count(); ++index)
        if (auto *widget = layout()->itemAt(index)->widget())
            widget->setVisible(!m_collapsed);
    m_toggle->setText(title());
    m_toggle->setIconSource(
        m_toggleable ? int(m_collapsed ? EIcons::IconType::CHEVRON_RIGHT : EIcons::IconType::CHEVRON_DOWN) : 0);
    m_toggle->setAccessibleDescription(m_collapsed ? QStringLiteral("collapsed") : QStringLiteral("expanded"));
    m_toggle->setProperty("euiButtonBackground", EControlStyle::tokens().surface);
    m_toggle->setGeometry(
        12, 0, m_toggle->sizeHint().width() - 2 * EControlStyle::padding(int(m_toggle->controlSize())) + 16, 26);
    if (!m_overflow && parentWidget() && !rect().contains(m_toggle->geometry()))
        m_overflow = new LayoutOverflow(this);
    layout()->invalidate();
    updateGeometry();
    update();
}
void EFieldset::resizeEvent(QResizeEvent *event)
{
    QGroupBox::resizeEvent(event);
    refresh();
}
void EFieldset::changeEvent(QEvent *event)
{
    QGroupBox::changeEvent(event);
    if (layout() && (event->type() == QEvent::FontChange || event->type() == QEvent::StyleChange))
        refresh();
}
void EFieldset::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    // The scene graph excludes the opaque title before sampling the rounded background.
    painter.setClipRegion(
        QRegion(QRect(0, 12, width(), qMax(0, height() - 12))).subtracted(QRegion(m_toggle->geometry())),
        Qt::IntersectClip);
    painter.setRenderHint(QPainter::Antialiasing);
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(
        painter, QRectF(0, 12, width(), qMax(0, height() - 12)), 6, tokens.surface, tokens.border);
}
ERow::ERow(QWidget *parent) : QWidget(parent), m_layout(new RowLayout(this))
{
}
QString ERow::justify() const
{
    return m_justify;
}
int ERow::viewportWidth() const
{
    return m_viewportWidth;
}
Qt::Alignment ERow::align() const
{
    return m_align;
}
int ERow::verticalGutter() const
{
    return m_verticalGutter;
}
int ERow::horizontalGutter() const
{
    return m_horizontalGutter;
}
void ERow::setSpacing(int spacing)
{
    setGutter(spacing);
}
void ERow::setAlign(Qt::Alignment align)
{
    m_align = align;
    refreshLayout();
}
void ERow::setJustify(const QString &justify)
{
    const QStringList values{"start", "end", "center", "space-between", "space-around", "space-evenly"};
    m_justify = values.contains(justify) ? justify : QStringLiteral("start");
    refreshLayout();
}
void ERow::setViewportWidth(int viewportWidth)
{
    m_viewportWidth = qMax(-1, viewportWidth);
    refreshLayout();
}
void ERow::addWidget(QWidget *widget, int span)
{
    if (!widget)
        return;
    widget->setProperty("euiRowSpan", span == 0 ? 0 : qBound(1, span, 24));
    m_layout->addWidget(widget);
    if (auto *column = qobject_cast<ECol *>(widget))
        connect(column, &ECol::layoutChanged, this, &ERow::refreshLayout);
    refreshLayout();
}
void ERow::setGutter(int horizontal, int vertical)
{
    m_horizontalGutter = qMax(0, horizontal);
    m_verticalGutter   = qMax(0, vertical < 0 ? horizontal : vertical);
    refreshLayout();
}
void ERow::refreshLayout()
{
    m_layout->invalidate();
    m_layout->activate();
    updateGeometry();
}
EStaggeredLayout::EStaggeredLayout(QWidget *parent) : QLayout(parent)
{
    setSpacing(12);
    setContentsMargins(0, 0, 0, 0);
}
EStaggeredLayout::~EStaggeredLayout()
{
    while (auto *item = takeAt(0))
        delete item;
}
int EStaggeredLayout::count() const
{
    return m_items.size();
}
bool EStaggeredLayout::hasHeightForWidth() const
{
    return true;
}
QSize EStaggeredLayout::sizeHint() const
{
    return minimumSize();
}
QLayoutItem *EStaggeredLayout::itemAt(int index) const
{
    return m_items.value(index);
}
QLayoutItem *EStaggeredLayout::takeAt(int index)
{
    if (index < 0 || index >= count())
        return nullptr;
    auto *item = m_items.takeAt(index);
    invalidate();
    return item;
}
void EStaggeredLayout::addItem(QLayoutItem *item)
{
    if (item)
    {
        m_items.append(item);
        invalidate();
    }
}
void EStaggeredLayout::setColumnWidth(int width)
{
    m_columnWidth = qMax(40, width);
    invalidate();
}
void EStaggeredLayout::setColumns(int columns)
{
    m_columns = qBound(0, columns, 64);
    invalidate();
}
void EStaggeredLayout::setSpacing(int spacing)
{
    QLayout::setSpacing(qMax(0, spacing));
}
int EStaggeredLayout::heightForWidth(int width) const
{
    return arrange(QRect(0, 0, width, 0), false);
}
QSize EStaggeredLayout::minimumSize() const
{
    QSize size;
    for (const auto *item : m_items)
        size = size.expandedTo(item->minimumSize());
    return size;
}
void EStaggeredLayout::setGeometry(const QRect &rect)
{
    QLayout::setGeometry(rect);
    arrange(rect, true);
}
int EStaggeredLayout::arrange(const QRect &rect, bool apply) const
{
    const auto area   = rect.marginsRemoved(contentsMargins());
    const int gap     = qMax(0, spacing());
    const int columns = m_columns > 0 ? m_columns : qMax(1, (area.width() + gap) / (m_columnWidth + gap));
    const qreal width = qMax(qreal(0), (area.width() - gap * (columns - 1)) / qreal(columns));
    QVector<int> heights(columns, 0);
    for (auto *item : m_items)
    {
        if (item->isEmpty() && !item->spacerItem())
            continue;
        const int height = item->hasHeightForWidth() ? item->heightForWidth(qRound(width)) : item->sizeHint().height();
        if (height <= 0)
        {
            if (apply)
            {
                auto previous = item->geometry();
                previous.setWidth(qCeil(width));
                previous.setHeight(0);
                if (auto *widget = item->widget())
                    widget->setProperty("euiLayoutRect", QRectF(previous.x(), previous.y(), width, 0));
                item->setGeometry(previous);
            }
            continue;
        }
        const auto shortest = std::min_element(heights.begin(), heights.end());
        const int column    = int(shortest - heights.begin());
        if (apply)
        {
            const QRectF placement(area.x() + column * (width + gap), area.y() + *shortest, width, height);
            if (auto *widget = item->widget())
                widget->setProperty("euiLayoutRect", placement);
            item->setGeometry(QRect(qRound(placement.x()), qRound(placement.y()), qCeil(width), height));
        }
        heights[column] += height + gap;
    }
    return qMax(0, *std::max_element(heights.begin(), heights.end()) - gap) + contentsMargins().top() +
           contentsMargins().bottom();
}
namespace
{
#ifdef Q_OS_MACOS
constexpr int appBarButtonWidth  = 28;
constexpr int appBarActionMargin = 16;
#else
constexpr int appBarButtonWidth  = 44;
constexpr int appBarActionMargin = 12;
#endif

class AppBarWindowButton : public ETextButton
{
public:
    explicit AppBarWindowButton(EAppBar *bar);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    EAppBar *m_bar;
};

AppBarWindowButton::AppBarWindowButton(EAppBar *bar) : ETextButton(bar), m_bar(bar)
{
    setCursor(Qt::ArrowCursor);
}
void AppBarWindowButton::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const bool close = objectName() == "eAppBarCloseButton";
    if (isEnabled() && (underMouse() || isDown()))
    {
        const auto fill = close      ? QColor(isDown() ? "#991b1b" : "#c42b1c")
                          : isDown() ? m_bar->buttonPressedColor()
                                     : m_bar->buttonHoverColor();
        painter.fillRect(rect(), fill);
    }
    EControlStyle::drawIcon(
        painter, rect(), iconSource(), close && underMouse() ? QColor(Qt::white) : m_bar->textColor(), 12);
}
}

EAppBar::EAppBar(QWidget *parent)
    : QWidget(parent), m_actions(new QWidget(this)), m_close(new AppBarWindowButton(this)),
      m_maximize(new AppBarWindowButton(this)), m_minimize(new AppBarWindowButton(this))
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_actions->setObjectName("eAppBarActions");
    auto *row = new QHBoxLayout(m_actions);
    row->setSpacing(12);
    row->setContentsMargins(0, 0, 0, 0);
    resize(sizeHint());
    m_actions->installEventFilter(this);
    m_close->setObjectName("eAppBarCloseButton");
    m_minimize->setObjectName("eAppBarMinimizeButton");
    m_maximize->setObjectName("eAppBarMaximizeButton");
    m_close->setIconSource(int(EIcons::IconType::XMARK));
    m_minimize->setIconSource(int(EIcons::IconType::MINUS));
    connect(m_close,
            &QPushButton::clicked,
            this,
            [this]
            {
                QPointer<EAppBar> guard(this);
                emit closeRequested();
                if (guard)
                    window()->close();
            });
    connect(m_minimize, &QPushButton::clicked, this, [this] { window()->showMinimized(); });
    connect(m_maximize, &QPushButton::clicked, this, &EAppBar::toggleMaximized);
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this]
            {
                refreshButtons();
                updateLayout();
            });
    refreshButtons();
    updateWindow();
}
QString EAppBar::title() const
{
    return m_title.isNull() ? window()->windowTitle() : m_title;
}
int EAppBar::iconSource() const
{
    return m_iconSource;
}
bool EAppBar::showClose() const
{
    return !m_close->isHidden();
}
bool EAppBar::showMaximize() const
{
    return !m_maximize->isHidden();
}
bool EAppBar::showMinimize() const
{
    return !m_minimize->isHidden();
}
QColor EAppBar::textColor() const
{
    return m_textColor.isValid() ? m_textColor : EControlStyle::tokens().textPrimary;
}
QColor EAppBar::backgroundColor() const
{
    return m_backgroundColor.isValid() ? m_backgroundColor : EControlStyle::tokens().surface;
}
QColor EAppBar::buttonHoverColor() const
{
    return QColor(ETheme::instance()->dark() ? "#414145" : "#d8d8de");
}
QColor EAppBar::buttonPressedColor() const
{
    return QColor(ETheme::instance()->dark() ? "#55555b" : "#c2c2ca");
}
QSize EAppBar::sizeHint() const
{
    const int buttons = showClose() + showMaximize() + showMinimize();
    return QSize(16 + appBarActionMargin + buttons * appBarButtonWidth + actionsLayout()->sizeHint().width(), 40);
}
void EAppBar::setTitle(const QString &title)
{
    m_title = title.isNull() ? QStringLiteral("") : title;
    update();
}
QBoxLayout *EAppBar::actionsLayout() const
{
    return static_cast<QBoxLayout *>(m_actions->layout());
}
void EAppBar::setIconSource(int source)
{
    m_iconSource = source;
    update();
}
void EAppBar::addActionWidget(QWidget *widget)
{
    if (widget)
    {
        actionsLayout()->addWidget(widget, 0, Qt::AlignTop);
        updateLayout();
    }
}
void EAppBar::setShowClose(bool visible)
{
    m_close->setVisible(visible);
    updateLayout();
}
void EAppBar::setShowMaximize(bool visible)
{
    m_maximize->setVisible(visible);
    updateLayout();
}
void EAppBar::setShowMinimize(bool visible)
{
    m_minimize->setVisible(visible);
    updateLayout();
}
void EAppBar::setTextColor(const QColor &color)
{
    m_textColor = color;
    refreshButtons();
}
void EAppBar::setBackgroundColor(const QColor &color)
{
    m_backgroundColor = color;
    update();
}
void EAppBar::updateLayout()
{
    int x = width();
    for (auto *button : {m_close, m_maximize, m_minimize})
        if (!button->isHidden())
        {
            x -= appBarButtonWidth;
            button->setGeometry(x, 0, appBarButtonWidth, height());
        }
    const auto hint = actionsLayout()->sizeHint();
    m_actions->setGeometry(
        x - appBarActionMargin - hint.width(), qRound((height() - hint.height()) / 2.), hint.width(), hint.height());
    if (!m_overflow && parentWidget() && !rect().contains(childrenRect()))
        m_overflow = new LayoutOverflow(this);
    updateGeometry();
    update();
}
void EAppBar::updateWindow()
{
    if (m_host == window())
        return;
    if (m_host)
        m_host->removeEventFilter(this);
    m_host = window();
    m_host->installEventFilter(this);
    refreshButtons();
}
void EAppBar::refreshButtons()
{
    const bool maximized = window()->isMaximized();
    const bool restore   = maximized || window()->isFullScreen();
    m_maximize->setIconSource(int(maximized ? EIcons::IconType::COPY : EIcons::IconType::SQUARE));
    m_close->setAccessibleName(EConfigProvider::textFor(this, "Close"));
    m_minimize->setAccessibleName(EConfigProvider::textFor(this, "Minimize"));
    m_maximize->setAccessibleName(restore ? EConfigProvider::textFor(this, "Restore")
                                          : EConfigProvider::textFor(this, "Maximize"));
    for (auto *button : {m_close, m_maximize, m_minimize})
        button->update();
    update();
}
void EAppBar::toggleMaximized()
{
    if (window()->isMaximized())
        window()->showNormal();
    else
        window()->showMaximized();
}
bool EAppBar::event(QEvent *event)
{
    if (event->type() == QEvent::ParentChange || event->type() == QEvent::Show)
        updateWindow();
    if (event->type() == QEvent::Show || event->type() == QEvent::FontChange)
        updateLayout();
    return QWidget::event(event);
}
bool EAppBar::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_actions && event->type() == QEvent::LayoutRequest)
        updateLayout();
    if (watched == m_host && (event->type() == QEvent::WindowStateChange || event->type() == QEvent::WindowTitleChange))
        refreshButtons();
    return QWidget::eventFilter(watched, event);
}
void EAppBar::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    updateLayout();
}
void EAppBar::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), backgroundColor());
    int x = 16;
    if (m_iconSource > 0)
    {
        EControlStyle::drawIcon(painter, QRectF(x, (height() - 18) / 2., 18, 18), m_iconSource, textColor(), 16);
        x += 28;
    }
    auto titleFont = font();
    titleFont.setPixelSize(13);
    titleFont.setWeight(QFont::Normal);
    painter.setFont(titleFont);
    painter.setPen(textColor());
    const int available  = qMax(0, m_actions->x() - x);
    const auto text      = QFontMetrics(titleFont).elidedText(title(), Qt::ElideRight, available);
    const int textHeight = QFontMetrics(titleFont).height();
    const int y          = qRound(height() / 2.) - qRound(textHeight / 2.);
    EControlStyle::drawText(painter, QRectF(x, y, available, textHeight), Qt::AlignTop | Qt::AlignLeft, text);
}
void EAppBar::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        const auto handle = window()->windowHandle();
        m_dragging        = !handle || !handle->startSystemMove();
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        m_dragOffset = event->globalPosition().toPoint() - window()->frameGeometry().topLeft();
#else
        m_dragOffset      = event->globalPos() - window()->frameGeometry().topLeft();
#endif
        event->accept();
    }
    else
        QWidget::mousePressEvent(event);
}
void EAppBar::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging && event->buttons().testFlag(Qt::LeftButton))
    {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        window()->move(event->globalPosition().toPoint() - m_dragOffset);
#else
        window()->move(event->globalPos() - m_dragOffset);
#endif
        event->accept();
    }
    else
        QWidget::mouseMoveEvent(event);
}
void EAppBar::mouseReleaseEvent(QMouseEvent *event)
{
    m_dragging = false;
    QWidget::mouseReleaseEvent(event);
}
void EAppBar::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && showMaximize())
    {
        m_dragging = false;
        toggleMaximized();
        event->accept();
    }
    else
        QWidget::mouseDoubleClickEvent(event);
}
EFocusTrap::EFocusTrap(QWidget *parent) : EContainer(parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    contentLayout()->setSpacing(0);
}
bool EFocusTrap::active() const
{
    return m_active;
}
void EFocusTrap::setActive(bool active)
{
    m_active = active;
}
QSize EFocusTrap::sizeHint() const
{
    if (contentLayout()->count() > 0)
        return EContainer::sizeHint();
    QRect bounds;
    for (auto *child : findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
        if (!child->isWindow())
            bounds = bounds.united(child->geometry());
    return bounds.size();
}
bool EFocusTrap::focusNext(bool reverse)
{
    if (!m_active || !isEnabled())
        return false;
    QList<QWidget *> items;
    for (QWidget *item = nextInFocusChain(); item != this; item = item->nextInFocusChain())
    {
        if (!isAncestorOf(item) || !item->isVisible() || !item->isEnabled() || !(item->focusPolicy() & Qt::TabFocus))
            continue;
        auto *parent = item->parentWidget();
        while (parent != this && !(parent->focusPolicy() & Qt::TabFocus))
            parent = parent->parentWidget();
        if (parent == this)
            items.append(item);
    }
    if (items.isEmpty())
        return false;
    int current = -1;
    for (int index = 0; index < items.size(); ++index)
        if (items[index]->hasFocus())
            current = index;
    const int next =
        current < 0 ? (reverse ? items.size() - 1 : 0) : (current + (reverse ? -1 : 1) + items.size()) % items.size();
    items[next]->setFocus(reverse ? Qt::BacktabFocusReason : Qt::TabFocusReason);
    return true;
}
bool EFocusTrap::focusNextPrevChild(bool next)
{
    if (!m_active)
        return EContainer::focusNextPrevChild(next);
    focusNext(!next);
    return true;
}
bool EFocusTrap::event(QEvent *event)
{
    const auto type = event->type();
    if (type == QEvent::ChildAdded)
        static_cast<QChildEvent *>(event)->child()->installEventFilter(this);
    else if (type == QEvent::ChildRemoved)
        static_cast<QChildEvent *>(event)->child()->removeEventFilter(this);
    QPointer<EFocusTrap> guard(this);
    const bool result = EContainer::event(event);
    if (guard && (type == QEvent::ChildAdded || type == QEvent::ChildRemoved))
        updateGeometry();
    return result;
}
bool EFocusTrap::eventFilter(QObject *watched, QEvent *event)
{
    if (!contentLayout()->count() && (event->type() == QEvent::Move || event->type() == QEvent::Resize))
        updateGeometry();
    return EContainer::eventFilter(watched, event);
}
}
