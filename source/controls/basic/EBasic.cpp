#include <QUrl>
#include <QFile>
#include <cmath>
#include <QStyle>
#include <QtMath>
#include <QPainter>
#include <QKeyEvent>
#include <QMetaEnum>
#include <QClipboard>
#include <QHelpEvent>
#include <QMatrix4x4>
#include <QScrollBar>
#include <QTextBlock>
#include <functional>
#include <QHBoxLayout>
#include <QMouseEvent>
#include <QTextCursor>
#include <QTextLayout>
#include <QApplication>
#include <QButtonGroup>
#include <QImageReader>
#include <QPainterPath>
#include <QFontMetricsF>
#include <QTextDocument>
#include <QGraphicsEffect>
#include <QDesktopServices>
#include <QContextMenuEvent>
#include <QScopedValueRollback>
#include <QAbstractTextDocumentLayout>

#include "EBasic.h"
#include "../../EIcons.h"
#include "../data/EData.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../feedback/EFeedback.h"
#include "../form/EFormControls.h"
#include "../../style/EControlStyle.h"
#include "../../style/EWidgetPaintDevice.h"

namespace EUI
{
class RotatingIconEffect : public QGraphicsEffect
{
public:
    ~RotatingIconEffect() override;
    explicit RotatingIconEffect(ERotatingIcon *target);

    void refresh();
    QTransform inverse() const;

protected:
    void draw(QPainter *painter) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
    QRectF boundingRectFor(const QRectF &rect) const override;

private:
    QPointer<QWidget> m_grab;
    bool m_forwarding = false;
};

namespace
{
QRect rectangleContentRect(const QWidget *target);

// Nested routers must not reinterpret an event whose local coordinates are already transformed.
QEvent *routedInputEvent = nullptr;

QPointF rotatingPosition(QWidget *target, const QPoint &global)
{
    QList<QWidget *> ancestors;
    for (auto *widget = target; widget != target->window(); widget = widget->parentWidget())
        ancestors.prepend(widget);
    QPointF point = target->window()->mapFromGlobal(global);
    for (auto *widget : ancestors)
    {
        point -= widget->pos();
        if (auto *effect = dynamic_cast<RotatingIconEffect *>(widget->graphicsEffect()))
            if (effect->isEnabled())
                point = effect->inverse().map(point);
    }
    return point;
}

QWidget *rotatingTargetAt(QWidget *widget, QPointF point, QPointF *position)
{
    const auto *effect  = dynamic_cast<RotatingIconEffect *>(widget->graphicsEffect());
    const bool rotating = effect && effect->isEnabled();
    if (rotating)
        point = effect->inverse().map(point);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    const bool inside = QRectF(QPointF(), widget->size()).contains(point);
#else
    const bool inside =
        point.x() >= 0 && point.y() >= 0 && point.x() < widget->width() && point.y() < widget->height();
#endif
    if ((!inside && !rotating && !qobject_cast<ERectangle *>(widget)) ||
        (!widget->mask().isEmpty() && !widget->mask().contains(point.toPoint())))
        return nullptr;
    const auto children = widget->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly);
    for (int index = children.size() - 1; index >= 0; --index)
    {
        auto *child = children[index];
        if (child->isHidden() || child->isWindow() || !child->isEnabled() ||
            child->testAttribute(Qt::WA_TransparentForMouseEvents))
            continue;
        if (auto *target = rotatingTargetAt(child, point - child->pos(), position))
            return target;
    }
    *position = point;
    return inside ? widget : nullptr;
}

class RotatingChildEffect : public QGraphicsEffect
{
public:
    ~RotatingChildEffect() override;
    RotatingChildEffect(QWidget *target, ERotatingIcon *owner);

protected:
    void draw(QPainter *painter) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    QPointer<QWidget> m_target;
    QPointer<ERotatingIcon> m_owner;
};
RotatingChildEffect::RotatingChildEffect(QWidget *target, ERotatingIcon *owner)
    : QGraphicsEffect(target), m_target(target), m_owner(owner)
{
    setEnabled(false);
    target->installEventFilter(this);
}
RotatingChildEffect::~RotatingChildEffect()
{
    setParent(nullptr);
}
void RotatingChildEffect::draw(QPainter *painter)
{
    drawSource(painter);
}
bool RotatingChildEffect::eventFilter(QObject *, QEvent *event)
{
    if (event->type() == QEvent::ParentChange && (!m_owner || !m_owner->isAncestorOf(m_target)))
        deleteLater();
    return false;
}

class RectangleOverflow : public QGraphicsEffect
{
public:
    explicit RectangleOverflow(QWidget *target);

    void refresh();

protected:
    void draw(QPainter *painter) override;
    QRectF boundingRectFor(const QRectF &rect) const override;
};

class RectangleInput : public QObject
{
public:
    explicit RectangleInput(ERectangle *owner);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void setHover(QWidget *target, const QPoint &global);

    QPointer<QWidget> m_grab;
    QPointer<QWidget> m_hover;
    bool m_forwarding = false;
    QPointer<ERectangle> m_owner;
};

QWidget *rectangleTargetAt(QWidget *widget, const QPoint &global)
{
    const QPoint local = widget->mapFromGlobal(global);
    const bool inside  = widget->rect().contains(local);
    if ((!inside && !qobject_cast<ERectangle *>(widget)) ||
        (!widget->mask().isEmpty() && !widget->mask().contains(local)))
        return nullptr;
    const auto children = widget->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly);
    for (int index = children.size() - 1; index >= 0; --index)
    {
        auto *child = children[index];
        if (child->isHidden() || child->isWindow() || !child->isEnabled() ||
            child->testAttribute(Qt::WA_TransparentForMouseEvents))
            continue;
        if (auto *target = rectangleTargetAt(child, global))
            return target;
    }
    return inside ? widget : nullptr;
}

RectangleInput::RectangleInput(ERectangle *owner) : QObject(owner), m_owner(owner)
{
    qApp->installEventFilter(this);
}
void RectangleInput::setHover(QWidget *target, const QPoint &global)
{
    if (m_hover == target)
        return;
    const QPointer<RectangleInput> guard(this);
    const auto previous = m_hover;
    m_hover             = target;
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
        m_hover->setAttribute(Qt::WA_UnderMouse);
        QEnterEvent enter(m_hover->mapFromGlobal(global), m_hover->window()->mapFromGlobal(global), global);
        QApplication::sendEvent(m_hover, &enter);
    }
}
bool RectangleInput::eventFilter(QObject *watched, QEvent *event)
{
    if (m_forwarding || event == routedInputEvent || !m_owner)
        return false;
    const auto type = event->type();
    if (type == QEvent::Hide || type == QEvent::EnabledChange)
    {
        if (m_grab && (!m_grab->isVisible() || !m_grab->isEnabled()))
            m_grab.clear();
        if (m_hover && (!m_hover->isVisible() || !m_hover->isEnabled()))
            setHover(nullptr, QPoint());
        return false;
    }
    if (!m_owner->isVisible() || qobject_cast<ERectangle *>(m_owner->parentWidget()))
        return false;
    auto *widget = qobject_cast<QWidget *>(watched);
    if (!widget || widget->window() != m_owner->window())
        return false;
    const bool mouse = type == QEvent::MouseMove || type == QEvent::MouseButtonPress ||
                       type == QEvent::MouseButtonRelease || type == QEvent::MouseButtonDblClick;
    if (!mouse && type != QEvent::Wheel && type != QEvent::ContextMenu && type != QEvent::ToolTip)
        return false;
    QPoint global;
    if (mouse)
    {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        global = static_cast<QMouseEvent *>(event)->globalPosition().toPoint();
#else
        global = static_cast<QMouseEvent *>(event)->globalPos();
#endif
    }
    else if (type == QEvent::Wheel)
        global = static_cast<QWheelEvent *>(event)->globalPosition().toPoint();
    else if (type == QEvent::ContextMenu)
        global = static_cast<QContextMenuEvent *>(event)->globalPos();
    else
        global = static_cast<QHelpEvent *>(event)->globalPos();
    auto *window             = widget->window();
    QPointer<QWidget> target = rectangleTargetAt(window, global);
    auto *native             = window->childAt(window->mapFromGlobal(global));
    const bool expanded      = target && target != native && m_owner->isAncestorOf(target);
    const QPointer<RectangleInput> guard(this);
    if (mouse)
    {
        if (expanded)
            setHover(target, global);
        else if (m_hover == target)
            m_hover.clear();
        else
            setHover(nullptr, global);
        if (!guard)
            return true;
    }
    if (mouse && m_grab)
        target = m_grab;
    else if (!expanded)
        return false;
    if (!target || !target->isEnabled())
        return false;
    m_forwarding = true;
    if (mouse)
    {
        auto *source = static_cast<QMouseEvent *>(event);
        if (type == QEvent::MouseButtonPress || type == QEvent::MouseButtonDblClick)
        {
            m_grab = target;
            if (target->focusPolicy() & Qt::ClickFocus)
                target->setFocus(Qt::MouseFocusReason);
        }
        if (guard && target)
        {
            // Keep QWidget's native clipping for ordinary containers while routing visible rectangle overflow.
            QMouseEvent forwarded(type,
                                  target->mapFromGlobal(global),
                                  target->window()->mapFromGlobal(global),
                                  global,
                                  source->button(),
                                  source->buttons(),
                                  source->modifiers(),
                                  source->source());
            QScopedValueRollback<QEvent *> forwarding(routedInputEvent, &forwarded);
            QApplication::sendEvent(target, &forwarded);
        }
        if (guard && type == QEvent::MouseButtonRelease && !source->buttons())
            m_grab.clear();
    }
    else if (type == QEvent::Wheel)
    {
        auto *source = static_cast<QWheelEvent *>(event);
        QWheelEvent forwarded(target->mapFromGlobal(global),
                              global,
                              source->pixelDelta(),
                              source->angleDelta(),
                              source->buttons(),
                              source->modifiers(),
                              source->phase(),
                              source->inverted(),
                              source->source());
        QScopedValueRollback<QEvent *> forwarding(routedInputEvent, &forwarded);
        QApplication::sendEvent(target, &forwarded);
    }
    else if (type == QEvent::ContextMenu)
    {
        auto *source = static_cast<QContextMenuEvent *>(event);
        QContextMenuEvent forwarded(source->reason(), target->mapFromGlobal(global), global, source->modifiers());
        QScopedValueRollback<QEvent *> forwarding(routedInputEvent, &forwarded);
        QApplication::sendEvent(target, &forwarded);
    }
    else
    {
        QHelpEvent forwarded(type, target->mapFromGlobal(global), global);
        QScopedValueRollback<QEvent *> forwarding(routedInputEvent, &forwarded);
        QApplication::sendEvent(target, &forwarded);
    }
    if (guard)
        m_forwarding = false;
    event->accept();
    return true;
}

QRect rectangleContentRect(const QWidget *target)
{
    QRect area = target->rect();
    for (auto *child : target->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
    {
        if (child->isHidden() || child->isWindow())
            continue;
        QRectF bounds = qobject_cast<const ERectangle *>(child) ? rectangleContentRect(child) : child->rect();
        if (child->graphicsEffect() && child->graphicsEffect()->isEnabled() &&
            !dynamic_cast<RectangleOverflow *>(child->graphicsEffect()))
            bounds = bounds.united(child->graphicsEffect()->boundingRectFor(child->rect()));
        area = area.united(bounds.translated(child->pos()).toAlignedRect());
    }
    return area;
}

void renderRectangle(QPainter *painter, QWidget *target, bool force = false)
{
    const QPointer<QWidget> guard(target);
    const bool expands =
        force || (qobject_cast<ERectangle *>(target) &&
                  (!target->graphicsEffect() || dynamic_cast<RectangleOverflow *>(target->graphicsEffect())));
    target->render(painter, QPoint(), QRegion(), expands ? QWidget::RenderFlags() : QWidget::DrawChildren);
    if (!guard || !expands)
        return;
    QList<QPointer<QWidget>> children;
    for (auto *child : target->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
        children.append(child);
    for (const auto &child : children)
    {
        if (!guard)
            return;
        if (!child || child->isHidden() || child->isWindow())
            continue;
        painter->save();
        painter->translate(child->pos());
        renderRectangle(painter, child);
        painter->restore();
    }
}

RectangleOverflow::RectangleOverflow(QWidget *target) : QGraphicsEffect(target)
{
}
void RectangleOverflow::refresh()
{
    updateBoundingRect();
    update();
}
QRectF RectangleOverflow::boundingRectFor(const QRectF &rect) const
{
    const auto *target = static_cast<QWidget *>(parent());
    return rect.united(QRectF(rectangleContentRect(target)).translated(rect.topLeft()));
}
void RectangleOverflow::draw(QPainter *painter)
{
    auto *target = static_cast<QWidget *>(parent());
    painter->save();
    painter->setClipRect(rectangleContentRect(target), Qt::IntersectClip);
    // Render rectangle descendants separately so QWidget's recursive renderer does not clip each intermediate
    // parent.
    renderRectangle(painter, target);
    painter->restore();
}

int buttonTextCut(const QTextLayout &layout, const QTextLine &line, qreal width)
{
    int cut           = line.textStart();
    const int end     = cut + line.textLength();
    const qreal limit = line.cursorToX(cut) + width;
    while (cut < end)
    {
        const int next = layout.nextCursorPosition(cut);
        if (next <= cut || next > end || line.cursorToX(next) >= limit)
            break;
        cut = next;
    }
    return cut;
}
QSizeF buttonRichText(QPainter *painter,
                      const QString &text,
                      const QFont &font,
                      const QPointF &position = {},
                      const QSizeF &bounds    = {},
                      bool underline          = false)
{
    QTextDocument document;
    document.setDocumentMargin(0);
    document.setDefaultFont(font);
    document.setUseDesignMetrics(true);
    document.setHtml(text);
    if (bounds.isValid())
    {
        document.documentLayout()->documentSize();
        int cut      = -1;
        bool elided  = false;
        qreal height = 0;
        for (auto block = document.begin(); block.isValid() && cut < 0; block = block.next())
        {
            const auto *layout = block.layout();
            for (int index = 0; index < layout->lineCount(); ++index)
            {
                const auto line = layout->lineAt(index);
                if (height > 0 && height + line.height() > bounds.height())
                {
                    cut = block.position() + line.textStart() - 1;
                    break;
                }
                height += line.height();
                if (bounds.width() > 0 && line.naturalTextWidth() > bounds.width())
                {
                    const qreal ellipsis = QFontMetricsF(font).horizontalAdvance(QChar(0x2026));
                    cut                  = block.position() + buttonTextCut(*layout, line, bounds.width() - ellipsis);
                    elided               = ellipsis <= bounds.width();
                    break;
                }
            }
        }
        if (cut >= 0)
        {
            QTextCursor cursor(&document);
            cursor.setPosition(cut);
            cursor.movePosition(QTextCursor::End, QTextCursor::KeepAnchor);
            cursor.removeSelectedText();
            if (elided)
            {
                QTextCharFormat format;
                format.setFont(font);
                cursor.insertText(QString(QChar(0x2026)), format);
            }
        }
    }
    if (painter)
    {
        painter->save();
        painter->translate(position);
        EControlStyle::drawTextDocument(*painter, document, bounds.width() > 0 ? qCeil(bounds.width()) : 1000000);
        if (underline)
            for (auto block = document.begin(); block.isValid(); block = block.next())
            {
                const auto *layout = block.layout();
                for (int index = 0; index < layout->lineCount(); ++index)
                {
                    const auto line = layout->lineAt(index);
                    QRectF ink;
                    qreal thickness = 0;
                    qreal offset    = 0;
                    for (const auto &run : line.glyphRuns())
                    {
                        ink = ink.united(run.boundingRect());
                        if (run.rawFont().lineThickness() > thickness)
                        {
                            thickness = run.rawFont().lineThickness();
                            offset    = run.rawFont().underlinePosition();
                        }
                    }
                    painter->fillRect(
                        QRectF(layout->position().x() + ink.x(),
                               qRound(position.y() + layout->position().y() + line.y() + line.ascent() + offset) -
                                   position.y(),
                               ink.width(),
                               thickness),
                        painter->pen().color());
                }
            }
        painter->restore();
    }
    return QSizeF(document.idealWidth(), document.size().height());
}
QRectF buttonContentBounds(const EButton *owner)
{
    EText label(owner->displayText());
    label.setFont(owner->font());
    const auto text = label.sizeHint();
    const bool glyph = owner->loading() || owner->iconSource() || owner->iconContent() || !owner->icon().isNull();
    const auto *content = owner->loading() ? owner->loadingContent() : owner->iconContent();
    const QPointer<const EButton> guard(owner);
    const auto icon = content ? content->sizeHint() : QSize(qMax(0, owner->iconPixelSize()), qMax(0, owner->iconPixelSize()));
    if (!guard)
        return {};
    const int gap = glyph && (owner->loading() || owner->iconSource() || !owner->icon().isNull()) && !owner->text().isEmpty()
                        ? owner->paddingSpacing() : 0;
    const int padding = owner->circle() ? 0 : EControlStyle::padding(int(owner->controlSize()));
    const int right = owner->circle() ? 0 : owner->property("euiRightPadding").isValid() ? owner->property("euiRightPadding").toInt() : padding;
    const qreal left = padding + qRound(qMax(0, owner->width() - padding - right) / 2.) -
                       qRound((text.width() + (glyph ? icon.width() : 0) + gap) / 2.);
    QRectF bounds(left + (owner->leftIcon() && glyph ? icon.width() + gap : 0),
                  6 + qRound(qMax(0, owner->height() - 12) / 2.) - qRound(text.height() / 2.), text.width(), text.height());
    const auto title = owner->displayText();
    if (!title.isEmpty())
    {
        const auto metrics = owner->fontMetrics();
        bounds.adjust(qMin(0, metrics.leftBearing(title.front())), 0, -qMin(0, metrics.rightBearing(title.back())), 0);
    }
    if (glyph)
    {
        QRectF iconBounds(owner->leftIcon() ? left : left + text.width() + gap,
                          6 + qRound(qMax(0, owner->height() - 12) / 2.) - qRound(icon.height() / 2.),
                          icon.width(),
                          icon.height());
        if (owner->loading() && !content)
        {
            // A rotated canvas can extend past the unrotated icon even when the button size stays fixed.
            const qreal diameter = std::hypot(icon.width(), icon.height());
            const qreal dx       = (diameter - icon.width()) / 2.;
            const qreal dy       = (diameter - icon.height()) / 2.;
            iconBounds.adjust(-dx, -dy, dx, dy);
        }
        bounds = bounds.united(iconBounds);
    }
    return QRectF(owner->rect()).united(bounds);
}
class ButtonOverflowEffect : public QGraphicsEffect
{
public:
    ButtonOverflowEffect(EButton *owner, std::function<void(QPainter &)> paint) : QGraphicsEffect(owner), m_paint(std::move(paint))
    {
        owner->installEventFilter(this);
        connect(owner, &EButton::textChanged, this, &ButtonOverflowEffect::refresh);
        connect(owner, &EButton::iconSizeChanged, this, &ButtonOverflowEffect::refresh);
        connect(owner, &EButton::leftIconChanged, this, &ButtonOverflowEffect::refresh);
        connect(owner, &EButton::loadingChanged, this, &ButtonOverflowEffect::refresh);
        connect(owner, &EButton::iconSourceChanged, this, &ButtonOverflowEffect::refresh);
        connect(owner, &EButton::displayTextChanged, this, &ButtonOverflowEffect::refresh);
        connect(owner, &EButton::iconContentChanged, this, &ButtonOverflowEffect::refresh);
        connect(owner, &EButton::loadingContentChanged, this, &ButtonOverflowEffect::refresh);
        connect(owner, &EButton::paddingSpacingChanged, this, &ButtonOverflowEffect::refresh);
    }

    void refresh()
    {
        const QPointer<ButtonOverflowEffect> guard(this);
        const QPointer<EButton> owner(static_cast<EButton *>(parent()));
        const auto bounds = buttonContentBounds(owner);
        if (!guard || !owner)
            return;
        setEnabled(!QRectF(owner->rect()).contains(bounds));
        if (!guard)
            return;
        updateBoundingRect();
        update();
    }

protected:
    QRectF boundingRectFor(const QRectF &rect) const override
    {
        return rect.united(buttonContentBounds(static_cast<EButton *>(parent())).translated(rect.topLeft()));
    }
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        const QPointer<QObject> guard(watched);
        if (event->type() == QEvent::Resize || event->type() == QEvent::FontChange || event->type() == QEvent::Show ||
            event->type() == QEvent::DynamicPropertyChange)
            refresh();
        return !guard;
    }
    void draw(QPainter *painter) override
    {
        const auto paint = m_paint;
        paint(*painter);
    }

private:
    std::function<void(QPainter &)> m_paint;
};

bool setButtonContentVisible(EButton *owner, QWidget *content, bool visible)
{
    if (!content)
        return true;
    const QPointer<EButton> guard(owner);
    const QPointer<QWidget> child(content);
    const bool detach = content->parent() == owner && owner->isVisible() && content->isVisible() != visible;
    if (detach)
        child->QObject::setParent(nullptr);
    if (!guard)
    {
        delete child.data();
        return false;
    }
    if (child)
        child->setVisible(visible);
    if (!guard)
    {
        if (detach)
            delete child.data();
        return false;
    }
    if (detach && child && !child->parent() && (owner->iconContent() == child || owner->loadingContent() == child))
        child->QObject::setParent(owner);
    return guard;
}
}
EButton::EButton(QWidget *parent) : EButton(QString(), parent)
{
}
EButton::EButton(const QString &text, QWidget *parent) : QPushButton(text, parent), m_loadingAnimation(this)
{
    setFont(EControlStyle::font(int(m_size), true));
    setAttribute(Qt::WA_Hover);
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    setFocusPolicy(Qt::StrongFocus);
    QAbstractButton::setCheckable(true);
    QWidget::setAccessibleName(text);
    m_loadingAnimation.setStartValue(0.);
    m_loadingAnimation.setEndValue(1.);
    m_loadingAnimation.setLoopCount(-1);
    connect(&m_loadingAnimation, &QVariantAnimation::valueChanged, this, QOverload<>::of(&QWidget::update));
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
    connect(this, &QAbstractButton::clicked, this, &EButton::activateForm);
    connect(this, &QAbstractButton::toggled, this, [this]
    {
        if (!inherits("EUI::ECheckBoxButton"))
            emit checkedChanged();
    });
    QTimer::singleShot(0,
                       this,
                       [this]
                       {
                           const QPointer<EButton> guard(this);
                           if (!inherits("EUI::ECheckBoxButton") && !property("euiLink").toBool() &&
                               !property("euiCustomButtonPainting").toBool() && !graphicsEffect())
                           {
                               auto *effect = new ButtonOverflowEffect(
                                   this, [this](QPainter &painter) { paintWithChildren(painter); });
                               setGraphicsEffect(effect);
                               if (!guard)
                                   return;
                               effect->refresh();
                           }
                           if (guard && m_autofocus)
                               setFocus(Qt::OtherFocusReason);
                       });
}
bool EButton::isCheckable() const
{
    return inherits("EUI::ECheckBoxButton") ? QAbstractButton::isCheckable() : m_checkable;
}
void EButton::setCheckable(bool checkable)
{
    const QPointer<EButton> guard(this);
    if (inherits("EUI::ECheckBoxButton"))
    {
        const bool previous = QAbstractButton::isCheckable();
        QAbstractButton::setCheckable(checkable);
        if (guard && previous != QAbstractButton::isCheckable())
            emit checkableChanged();
        return;
    }
    if (m_checkable == checkable)
        return;
    m_checkable = checkable;
    emit checkableChanged();
}
void EButton::setChecked(bool checked)
{
    if (inherits("EUI::ECheckBoxButton"))
    {
        QAbstractButton::setChecked(checked);
        return;
    }
    if (isChecked() == checked)
        return;
    const QPointer<EButton> guard(this);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    if (checked && !isCheckable())
        setCheckable(true);
    if (!guard)
        return;
#endif
    const bool exclusive = autoExclusive();
    const QPointer<QButtonGroup> buttons(group());
    const bool groupExclusive = buttons && buttons->exclusive();
    if (!checked)
    {
        setAutoExclusive(false);
        if (buttons)
            buttons->setExclusive(false);
    }
    QAbstractButton::setChecked(checked);
    if (!guard || checked)
        return;
    setAutoExclusive(exclusive);
    if (buttons)
        buttons->setExclusive(groupExclusive);
}
void EButton::toggle()
{
    if (inherits("EUI::ECheckBoxButton"))
        QAbstractButton::toggle();
    else
        setChecked(!isChecked());
}
void EButton::nextCheckState()
{
    const auto *buttons  = group();
    const bool exclusive = buttons ? buttons->exclusive() : autoExclusive();
    if (isCheckable() && (!exclusive || !isChecked() || (buttons && buttons->checkedButton() != this)))
        setChecked(!isChecked());
}
bool EButton::bg() const
{
    return m_options & 1;
}
bool EButton::link() const
{
    return m_options & 128;
}
bool EButton::autoInsertSpace() const
{
    return m_options & 256;
}
QString EButton::displayText() const
{
    const QString value = text();
    if (!property("euiLink").toBool() && autoInsertSpace() && value.size() == 2 && value[0].unicode() >= 0x4e00 &&
        value[0].unicode() <= 0x9fff && value[1].unicode() >= 0x4e00 && value[1].unicode() <= 0x9fff)
        return value.left(1) + ' ' + value.right(1);
    return value;
}
int EButton::duration() const
{
    return m_loadingDuration;
}
int EButton::strokeWidth() const
{
    return m_strokeWidth;
}
void EButton::setDuration(int duration)
{
    if (m_loadingDuration == duration)
        return;
    m_loadingDuration = duration;
    if (loading())
        m_loadingAnimation.setDuration(qMax(1, duration));
    update();
    emit durationChanged();
}
void EButton::setStrokeWidth(int width)
{
    if (m_strokeWidth == width)
        return;
    m_strokeWidth = width;
    update();
    emit strokeWidthChanged();
}
int EButton::loadingIconSource() const
{
    return m_loadingIconSource;
}
bool EButton::plain() const
{
    return m_options & 2;
}
bool EButton::round() const
{
    return m_options & 4;
}
bool EButton::circle() const
{
    return m_options & 8;
}
bool EButton::dashed() const
{
    return m_options & 16;
}
bool EButton::leftIcon() const
{
    return m_options & 32;
}
bool EButton::textButton() const
{
    return m_options & 64 || !m_textButtonExplicit && link();
}
int EButton::iconSource() const
{
    return m_iconSource;
}
qreal EButton::progress() const
{
    return m_progress;
}
ESize EButton::controlSize() const
{
    return m_size;
}
EStyle EButton::styleType() const
{
    return m_style;
}
QColor EButton::color() const
{
    return m_color;
}
bool EButton::loading() const
{
    return m_loading;
}
void EButton::setLoading(bool loading)
{
    if (loading == m_loading)
        return;
    const QPointer<EButton> guard(this);
    m_loading = loading;
    if (!setButtonContentVisible(this, m_iconContent, !loading && !property("euiLink").toBool()))
        return;
    if (!guard || m_loading != loading)
        return;
    if (!setButtonContentVisible(this, m_loadingContent, loading && !property("euiLink").toBool()))
        return;
    if (!guard || m_loading != loading)
        return;
    if (loading)
    {
        m_loadingAnimation.setDuration(qMax(1, duration()));
        m_loadingAnimation.start();
    }
    else
        m_loadingAnimation.stop();
    if (!guard || m_loading != loading)
        return;
    updateGeometry();
    if (!guard || m_loading != loading)
        return;
    update();
    emit loadingChanged();
}
void EButton::setStyleType(EStyle value)
{
    const QPointer<EButton> guard(this);
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnStyle", int(value));
    if (!guard)
        return;
    const bool changed      = m_style != value;
    m_style                 = value;
    const QStringList names = {"default", "primary", "success", "info", "warning", "danger"};
    setProperty("euiRole", names.value(static_cast<int>(value)));
    if (!guard || m_style != value)
        return;
    update();
    if (changed)
        emit styleTypeChanged();
}
void EButton::setOption(int flag, bool value)
{
    const QPointer<EButton> guard(this);
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnOptions", property("euiOwnOptions").toInt() | flag);
    if (!guard)
        return;
    const bool previous = m_options & flag;
    m_options           = value ? m_options | flag : m_options & ~flag;
    updateGeometry();
    if (!guard)
        return;
    update();
    if (previous == value)
        return;
    switch (flag)
    {
    case 1:
        emit bgChanged();
        break;
    case 2:
        emit plainChanged();
        break;
    case 4:
        emit roundChanged();
        break;
    case 8:
        emit circleChanged();
        break;
    case 16:
        emit dashedChanged();
        break;
    case 32:
        emit leftIconChanged();
        break;
    case 128:
        emit linkChanged();
        break;
    case 256:
        emit autoInsertSpaceChanged();
        break;
    }
}
void EButton::setBg(bool value)
{
    setOption(1, value);
}
void EButton::setLink(bool value)
{
    const QPointer<EButton> guard(this);
    const bool previous = textButton();
    setOption(128, value);
    if (guard && previous != textButton())
        emit textButtonChanged();
}
void EButton::setAutoInsertSpace(bool enabled)
{
    const QPointer<EButton> guard(this);
    const auto previous = displayText();
    setOption(256, enabled);
    if (guard && previous != displayText())
        emit displayTextChanged();
}
void EButton::setLoadingIconSource(int source)
{
    if (m_loadingIconSource == source)
        return;
    m_loadingIconSource = source;
    update();
    emit loadingIconSourceChanged();
}
void EButton::setIconContent(QWidget *content)
{
    if (m_iconContent == content ||
        content && (content == m_loadingContent || content == this || content->isAncestorOf(this)))
        return;
    const QPointer<EButton> guard(this);
    const QPointer<QWidget> previous(m_iconContent);
    const QPointer<QWidget> replacement(content);
    m_iconContent = content;
    if (content)
        content->setParent(this);
    if (!guard || replacement != m_iconContent)
        return;
    if (previous)
        previous->QObject::setParent(nullptr);
    delete previous.data();
    if (!guard || replacement != m_iconContent)
        return;
    if (replacement)
    {
        replacement->setAttribute(Qt::WA_TransparentForMouseEvents);
        if (!guard || replacement != m_iconContent)
            return;
        if (!setButtonContentVisible(this, replacement, !loading() && !property("euiLink").toBool()))
            return;
    }
    if (!guard || replacement != m_iconContent)
        return;
    updateGeometry();
    if (!guard || replacement != m_iconContent)
        return;
    update();
    emit iconContentChanged();
}
void EButton::setPlain(bool value)
{
    setOption(2, value);
}
void EButton::setRound(bool value)
{
    setOption(4, value);
}
void EButton::setCircle(bool value)
{
    setOption(8, value);
}
void EButton::setDashed(bool value)
{
    setOption(16, value);
}
void EButton::setLeftIcon(bool value)
{
    setOption(32, value);
}
void EButton::setTextButton(bool value)
{
    const QPointer<EButton> guard(this);
    const bool previous = textButton();
    if (!property("euiApplyingConfig").toBool())
        m_textButtonExplicit = true;
    setOption(64, value);
    if (guard && previous != textButton())
        emit textButtonChanged();
}
void EButton::setSize(ESize size)
{
    const QPointer<EButton> guard(this);
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    if (!guard)
        return;
    const auto previous      = m_size;
    const int previousIcon   = iconPixelSize();
    const int previousHeight = minHeight();
    m_size                   = size;
    auto labelFont           = font();
    labelFont.setPixelSize(EControlStyle::fontSize(int(size)));
    setFont(labelFont);
    if (!guard || m_size != size)
        return;
    updateGeometry();
    if (!guard || m_size != size)
        return;
    update();
    if (previous != m_size)
        emit sizeChanged();
    if (!guard)
        return;
    if (previousIcon != iconPixelSize())
        emit iconSizeChanged();
    if (guard && previousHeight != minHeight())
        emit minHeightChanged();
}
void EButton::setColor(const QColor &color)
{
    if (m_color == color)
        return;
    m_color = color;
    update();
    emit colorChanged();
}
void EButton::setIconSource(int source)
{
    if (m_iconSource == source)
        return;
    m_iconSource = source;
    const QPointer<EButton> guard(this);
    updateGeometry();
    if (!guard)
        return;
    update();
    emit iconSourceChanged();
}
void EButton::setIconSize(int size)
{
    const int previous = iconPixelSize();
    m_iconSizeExplicit = true;
    m_iconSize         = size;
    const QPointer<EButton> guard(this);
    updateGeometry();
    if (!guard)
        return;
    update();
    if (previous != iconPixelSize())
        emit iconSizeChanged();
}
void EButton::setProgress(qreal progress)
{
    if (m_progress == progress || qIsNaN(m_progress) && qIsNaN(progress))
        return;
    m_progress = progress;
    update();
    emit progressChanged();
}
bool EButton::autofocus() const
{
    return m_autofocus;
}
int EButton::minHeight() const
{
    return m_minHeightExplicit ? m_minHeight : EControlStyle::height(int(m_size));
}
int EButton::iconPixelSize() const
{
    return m_iconSizeExplicit ? m_iconSize : int(m_size) == 0 ? 12 : 14;
}
int EButton::paddingSpacing() const
{
    return m_paddingSpacing;
}
QString EButton::nativeType() const
{
    return m_nativeType;
}
QWidget *EButton::iconContent() const
{
    return m_iconContent;
}
QWidget *EButton::loadingContent() const
{
    return m_loadingContent;
}
QString EButton::accessibleName() const
{
    return m_accessibleNameExplicit ? m_accessibleName : text();
}
void EButton::setAutofocus(bool autofocus)
{
    if (m_autofocus == autofocus)
        return;
    m_autofocus = autofocus;
    emit autofocusChanged();
}
void EButton::setMinHeight(int height)
{
    const int previous  = minHeight();
    m_minHeightExplicit = true;
    m_minHeight         = height;
    const QPointer<EButton> guard(this);
    updateGeometry();
    if (!guard)
        return;
    update();
    if (previous != minHeight())
        emit minHeightChanged();
}
void EButton::setPaddingSpacing(int spacing)
{
    if (m_paddingSpacing == spacing)
        return;
    m_paddingSpacing = spacing;
    const QPointer<EButton> guard(this);
    updateGeometry();
    if (!guard)
        return;
    update();
    emit paddingSpacingChanged();
}
void EButton::setNativeType(const QString &type)
{
    if (m_nativeType == type)
        return;
    m_nativeType = type;
    emit nativeTypeChanged();
}
void EButton::setAccessibleName(const QString &name)
{
    const auto previous      = accessibleName();
    m_accessibleNameExplicit = true;
    m_accessibleName         = name;
    const QPointer<EButton> guard(this);
    QWidget::setAccessibleName(name);
    if (guard && previous != accessibleName())
        emit accessibleNameChanged();
}
void EButton::setText(const QString &text)
{
    if (this->text() == text)
        return;
    const auto previousDisplay = displayText();
    const auto previousName    = accessibleName();
    const QPointer<EButton> guard(this);
    QPushButton::setText(text);
    if (!guard)
        return;
    if (!m_accessibleNameExplicit)
        QWidget::setAccessibleName(accessibleName());
    if (!guard)
        return;
    emit textChanged();
    if (!guard)
        return;
    if (previousDisplay != displayText())
        emit displayTextChanged();
    if (guard && previousName != accessibleName())
        emit accessibleNameChanged();
}
void EButton::activateForm()
{
    if (loading() || !isEnabled() || m_nativeType == "button")
        return;
    for (auto *ancestor = parentWidget(); ancestor; ancestor = ancestor->parentWidget())
        if (auto *form = qobject_cast<EForm *>(ancestor))
        {
            if (m_nativeType == "submit")
                form->submit();
            else if (m_nativeType == "reset")
                form->resetFields();
            return;
        }
}
void EButton::setLoadingContent(QWidget *content)
{
    if (m_loadingContent == content ||
        content && (content == m_iconContent || content == this || content->isAncestorOf(this)))
        return;
    const QPointer<EButton> guard(this);
    const QPointer<QWidget> previous(m_loadingContent);
    const QPointer<QWidget> replacement(content);
    m_loadingContent = content;
    if (replacement)
        replacement->setParent(this);
    if (!guard || replacement != m_loadingContent)
        return;
    if (previous)
        previous->QObject::setParent(nullptr);
    delete previous.data();
    if (!guard || replacement != m_loadingContent)
        return;
    if (replacement)
    {
        replacement->setAttribute(Qt::WA_TransparentForMouseEvents);
        if (!guard || replacement != m_loadingContent)
            return;
        if (!setButtonContentVisible(this, replacement, loading() && !property("euiLink").toBool()))
            return;
    }
    if (!guard || replacement != m_loadingContent)
        return;
    updateGeometry();
    if (!guard || replacement != m_loadingContent)
        return;
    update();
    emit loadingContentChanged();
}
QSize EButton::sizeHint() const
{
    const int size  = int(m_size);
    const bool link = property("euiLink").toBool();
    if (circle() && !qobject_cast<const EFloatButton *>(this))
        return QSize(minHeight(), qMax(0, minHeight()));
    EText label(displayText());
    label.setFont(font());
    const int textWidth = link && Qt::mightBeRichText(displayText())
                              ? qCeil(buttonRichText(nullptr, displayText(), font()).width())
                              : label.sizeHint().width();
    const bool glyph    = !link && (loading() || m_iconSource || m_iconContent || !icon().isNull());
    const auto *content = loading() ? m_loadingContent.data() : m_iconContent.data();
    const int iconWidth = glyph && content ? content->sizeHint().width() : glyph ? qMax(0, iconPixelSize()) : 0;
    const bool spacing  = !link && (loading() || m_iconSource || !icon().isNull());
    const int left      = circle() ? 0 : EControlStyle::padding(size);
    const int right = circle() ? 0 : property("euiRightPadding").isValid() ? property("euiRightPadding").toInt() : left;
    return QSize(textWidth + left + right + iconWidth + (spacing && !text().isEmpty() ? m_paddingSpacing : 0),
                 qMax(0, minHeight()));
}
QSize EButton::minimumSizeHint() const
{
    return sizeHint();
}
bool EButton::event(QEvent *event)
{
    const bool independent  = inherits("EUI::ECheckBoxButton");
    const bool mousePress   = event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonDblClick;
    const bool mouseRelease = event->type() == QEvent::MouseButtonRelease;
    if (m_loading && (mousePress || mouseRelease && !m_pointerPressed))
        return true;
    if (!independent && isEnabled() && mousePress && static_cast<QMouseEvent *>(event)->button() == Qt::LeftButton)
        m_pointerPressed = true;
    if (mouseRelease)
        m_pointerPressed = false;
    if (m_loading && (event->type() == QEvent::KeyPress || event->type() == QEvent::KeyRelease))
    {
        const auto key = static_cast<QKeyEvent *>(event)->key();
        if (key == Qt::Key_Space || key == Qt::Key_Return || key == Qt::Key_Enter)
            return true;
    }
    if (!independent && !isEnabled() && (m_pointerPressed || isDown()))
    {
        const QPointer<EButton> guard(this);
        m_pointerPressed = false;
        setDown(false);
        if (!guard)
            return true;
        const bool result = QPushButton::event(event);
        if (guard)
            emit canceled();
        return result;
    }
    if (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave ||
        event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
        update();
    return QPushButton::event(event);
}
void EButton::mouseMoveEvent(QMouseEvent *event)
{
    if (inherits("EUI::ECheckBoxButton"))
    {
        QPushButton::mouseMoveEvent(event);
        return;
    }
    const QPointer<EButton> guard(this);
    const bool blocked = blockSignals(true);
    QPushButton::mouseMoveEvent(event);
    if (guard)
        blockSignals(blocked);
}
void EButton::mouseReleaseEvent(QMouseEvent *event)
{
    if (!inherits("EUI::ECheckBoxButton") && event->button() == Qt::LeftButton && !rect().contains(event->pos()))
    {
        setDown(false);
        event->accept();
        emit canceled();
    }
    else
        QPushButton::mouseReleaseEvent(event);
}
void EButton::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    paintButton(painter);
}
QRectF EButton::overflowBounds() const
{
    return buttonContentBounds(this);
}
void EButton::paintWithChildren(QPainter &painter, const std::function<void()> &overlay)
{
    const QPointer<EButton> guard(this);
    painter.save();
    paintButton(painter, overlay);
    painter.restore();
    if (!guard)
        return;
    QList<QPointer<QWidget>> children;
    for (auto *child : findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
        children.append(child);
    for (const auto &child : children)
    {
        if (!guard)
            return;
        if (!child || child->isHidden() || child->isWindow())
            continue;
        painter.save();
        painter.translate(child->pos());
        child->render(&painter, QPoint(), QRegion(child->rect()), QWidget::DrawChildren);
        painter.restore();
    }
}
void EButton::paintButton(QPainter &painter, const std::function<void()> &overlay)
{
    const auto toolbarArea = property("euiToolbarRect").toRectF();
    if (toolbarArea.isValid())
        painter.translate(toolbarArea.x() - qRound(toolbarArea.x()), 0);
    painter.setRenderHint(QPainter::Antialiasing);
    auto colors =
        EControlStyle::colors(int(m_style), plain(), textButton(), underMouse(), isDown(), isEnabled(), m_color);
    colors.text                = QColor::fromRgb(colors.text.rgb());
    const bool specializedText = qobject_cast<ETextButton *>(this) && !property("euiLink").toBool();
    const bool openBackground  = specializedText ? static_cast<ETextButton *>(this)->isOpenBackgroundColor() : bg();
    if (specializedText || textButton())
    {
        const auto theme  = EControlStyle::tokens();
        if (!isEnabled())
            colors.background = openBackground ? ETheme::instance()->background() : QColor(Qt::transparent);
        else
            colors.background = isDown()                         ? theme.surfacePressed
                                : underMouse() || openBackground ? theme.surfaceHover
                                                                 : QColor(Qt::transparent);
        colors.border     = colors.background;
    }
    const auto background = property("euiButtonBackground").value<QColor>();
    if (background.isValid())
        colors.background = colors.border = background;
    const qreal radius = background.isValid() ? 0 : circle() ? width() / 2. : round() ? 20 : 4;
    if (dashed() && !textButton() && !specializedText)
    {
        EControlStyle::drawSurface(painter, rect(), radius, colors.background);
        const qreal corner = qMax(qreal(0), qMin(radius, qMin(width(), height()) / 2. - .5));
        QPainterPath path;
        path.moveTo(.5 + corner, .5);
        path.lineTo(width() - corner - .5, .5);
        path.quadTo(width() - .5, .5, width() - .5, corner + .5);
        path.lineTo(width() - .5, height() - corner - .5);
        path.quadTo(width() - .5, height() - .5, width() - corner - .5, height() - .5);
        path.lineTo(corner + .5, height() - .5);
        path.quadTo(.5, height() - .5, .5, height() - corner - .5);
        path.lineTo(.5, corner + .5);
        path.quadTo(.5, .5, corner + .5, .5);
        path.closeSubpath();
        QPen border(QColor::fromRgba(colors.border.rgba()), 1, Qt::SolidLine, Qt::FlatCap, Qt::MiterJoin);
        border.setMiterLimit(10);
        border.setDashPattern({4, 3});
        const qreal ratio = devicePixelRatioF();
        QImage stroke(size() * ratio, QImage::Format_ARGB32_Premultiplied);
        stroke.setDevicePixelRatio(ratio);
        stroke.fill(Qt::transparent);
        {
            QPainter outline(&stroke);
            outline.setRenderHint(QPainter::Antialiasing);
            outline.setPen(border);
            outline.setBrush(Qt::NoBrush);
            outline.drawPath(path);
        }
        painter.save();
        painter.setRenderHint(QPainter::Antialiasing, false);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        painter.drawPixmap(rect(), QPixmap::fromImage(stroke), stroke.rect());
        painter.restore();
    }
    else
        EControlStyle::drawSurface(painter,
                                   rect(),
                                   radius,
                                   colors.background,
                                   textButton() || specializedText ? colors.background : colors.border);
    if (!specializedText && qIsFinite(m_progress) && m_progress >= 0)
        EControlStyle::drawSurface(
            painter, QRectF(0, height() - 2, width() * qBound(qreal(0), m_progress, qreal(1)), 2), 1, colors.text);
    if (overlay)
        overlay();
    const auto layoutArea = property("euiLayoutRect").toRectF();
    painter.translate(property("euiTextOffsetX").toDouble() +
                          (layoutArea.isValid() ? qFloor(layoutArea.x()) - qRound(layoutArea.x()) : 0),
                      property("euiTextOffsetY").toDouble());
    QFont labelFont = font();
    if (property("euiLink").toBool() && isEnabled())
    {
        const QVariant underline = property("underline");
        labelFont.setUnderline(
            underline.toString() == "always" ||
            (underline.toString() == "hover" || underline.userType() == QMetaType::Bool && underline.toBool()) &&
                underMouse());
    }
    const int iconSize = qMax(0, iconPixelSize());
    const bool link    = property("euiLink").toBool();
    const QPointer<QWidget> content(loading() ? m_loadingContent : m_iconContent);
    const bool custom    = !link && content;
    const bool glyph     = !link && (loading() || m_iconSource || custom || !icon().isNull());
    const QPointer<EButton> guard(this);
    const auto contentSize = custom ? content->sizeHint() : QSize(iconSize, iconSize);
    if (!guard || custom && !content)
        return;
    const int iconWidth = contentSize.width();
    const int iconHeight = contentSize.height();
    const int gap =
        glyph && (loading() || m_iconSource || !icon().isNull()) && !text().isEmpty() ? m_paddingSpacing : 0;
    const int padding = circle() ? 0 : EControlStyle::padding(int(m_size));
    const int right   = circle()                                ? 0
                        : property("euiRightPadding").isValid() ? property("euiRightPadding").toInt()
                                                                : padding;
    const int available = qMax(0, width() - padding - right);
    if (link && !available)
        return;
    const bool rich = Qt::mightBeRichText(displayText());
    // Both supported Qt Quick button styles provide six pixels of vertical content padding.
    const QSizeF richBounds = link ? QSizeF(available, qMax(0, height() - 12)) : QSizeF();
    const auto richSize     = rich ? buttonRichText(nullptr, displayText(), labelFont, {}, richBounds) : QSizeF();
    EText label(displayText());
    label.setFont(labelFont);
    const auto labelHint     = link ? QSizeF() : label.layoutText(nullptr, 1000000);
    const qreal textWidth    = labelHint.width();
    const qreal contentWidth = textWidth + (glyph ? iconWidth : 0) + gap;
    const qreal left         = link ? padding : padding + qRound(available / 2.) - EControlStyle::anchorCenter(contentWidth);
    const QRectF iconRect(
        leftIcon() ? left : left + textWidth + gap, (height() - iconHeight) / 2., iconWidth, iconHeight);
    const auto paintIcon = [&]
    {
        const qreal position = m_loadingAnimation.currentValue().toReal();
        const qreal angle    = position * 360;
        if (custom)
        {
            const int x = qRound(iconRect.x());
            const int y = 6 + qRound(qMax(0, height() - 12) / 2.) - qRound(iconHeight / 2.);
            if (auto *icon = qobject_cast<EIcon *>(content.data()))
                icon->setProperty("euiTextOffsetX", iconRect.x() - x);
            if (guard && content)
                content->setGeometry(x, y, iconWidth, iconHeight);
        }
        else if (!iconSize)
            return;
        else if (loading() && m_loadingIconSource)
        {
            QFont iconFont("EIcons");
            iconFont.setPixelSize(iconSize);
            const bool iconOnly   = text().isEmpty();
            const int glyphHeight = iconOnly ? iconHeight : QFontMetrics(iconFont).height();
            qreal centerY         = iconRect.center().y();
            if (!iconOnly)
            {
                const int textCenter = 6 + qRound(qMax(0, height() - 12) / 2.);
                centerY              = textCenter - qRound(glyphHeight / 2.) + glyphHeight / 2.;
            }
            painter.save();
            painter.translate(iconRect.center().x(), centerY);
            painter.rotate(angle);
            EControlStyle::drawIcon(painter,
                                    QRectF(-iconSize / 2., -glyphHeight / 2., iconSize, glyphHeight),
                                    m_loadingIconSource,
                                    colors.text,
                                    iconSize);
            painter.restore();
        }
        else if (loading())
        {
            const qreal phase = 1 - qPow(1 - position, 2);
            const qreal tail  = phase > .5 ? (phase - .5) * 2 : 0;
            const qreal sweep = phase <= .5 ? 15 + 255 * phase * 2 : 270 - 255 * tail;
            const qreal start = m_loadingAnimation.currentLoop() * 255. + 255 * tail;
            const qreal inset = m_strokeWidth / 2.;
            if (m_strokeWidth <= 0 || m_strokeWidth >= iconSize)
                return;
            const auto ratio = painter.device()->devicePixelRatioF();
            QImage canvas(QSize(iconSize, iconSize) * ratio, QImage::Format_ARGB32_Premultiplied);
            canvas.setDevicePixelRatio(ratio);
            canvas.fill(Qt::transparent);
            QPainter drawing(&canvas);
            drawing.setRenderHint(QPainter::Antialiasing);
            drawing.setPen(QPen(colors.text, m_strokeWidth, Qt::SolidLine, Qt::RoundCap));
            const QRectF ring(inset, inset, iconSize - m_strokeWidth, iconSize - m_strokeWidth);
            QPainterPath path;
            path.arcMoveTo(ring, 90 - start);
            path.arcTo(ring, 90 - start, -sweep);
            drawing.drawPath(path);
            drawing.end();
            painter.save();
            painter.setRenderHint(QPainter::Antialiasing, false);
            painter.setRenderHint(QPainter::SmoothPixmapTransform);
            painter.translate(iconRect.center());
            painter.rotate(qRound(angle));
            painter.drawPixmap(
                QRectF(-iconSize / 2., -iconSize / 2., iconSize, iconSize), QPixmap::fromImage(canvas), canvas.rect());
            painter.restore();
        }
        else if (m_iconSource)
        {
            auto glyphRect = iconRect;
            if (!text().isEmpty())
            {
                QFont iconFont("EIcons");
                iconFont.setPixelSize(qMax(1, iconSize));
                const int glyphHeight = QFontMetrics(iconFont).height();
                const int top         = 6 + qRound(qMax(0, height() - 12) / 2.) - qRound(glyphHeight / 2.);
                glyphRect             = QRectF(iconRect.x(), top, iconSize, glyphHeight);
            }
            EControlStyle::drawIcon(painter, glyphRect, m_iconSource, colors.text, iconSize);
        }
        else
            icon().paint(&painter, iconRect.toRect(), Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
    };
    if (glyph && leftIcon())
        paintIcon();
    if (!guard || custom && !content)
        return;
    const bool underline = labelFont.underline();
    labelFont.setUnderline(false);
    painter.setFont(labelFont);
    painter.setPen(colors.text);
    painter.setRenderHint(QPainter::Antialiasing, false);
    if (link && !rich)
    {
        const auto value = displayText();
        QTextLayout layout(value, labelFont);
        QTextOption option;
        option.setWrapMode(QTextOption::NoWrap);
        option.setUseDesignMetrics(true);
        layout.setTextOption(option);
        const auto firstLine = [&layout, available]
        {
            layout.beginLayout();
            auto line = layout.createLine();
            if (line.isValid())
                line.setLineWidth(available);
            layout.endLayout();
            return line;
        };
        auto line = firstLine();
        if (line.isValid() && line.naturalTextWidth() > available)
        {
            // Qt Quick uses design metrics for the text and the hinted advance for the ellipsis.
            const QChar ellipsis(0x2026);
            const QFontMetricsF metrics(labelFont);
            const qreal remaining = available - metrics.horizontalAdvance(ellipsis);
            if (remaining < 0)
                return;
            layout.setText(value.isRightToLeft() ? metrics.elidedText(value, Qt::ElideRight, available)
                                                 : value.left(buttonTextCut(layout, line, remaining)) + ellipsis);
            line = firstLine();
        }
        if (line.isValid())
        {
            const qreal top = (height() - qCeil(line.height())) / 2.;
            EControlStyle::drawTextLine(painter, line, QPointF(left, top));
            if (underline)
            {
                qreal thickness = 0;
                qreal offset    = 0;
                for (const auto &run : line.glyphRuns())
                    if (run.rawFont().lineThickness() > thickness)
                    {
                        thickness = run.rawFont().lineThickness();
                        offset    = run.rawFont().underlinePosition();
                    }
                painter.fillRect(
                    QRectF(left, qRound(top + line.ascent() + offset), qCeil(line.naturalTextWidth()), thickness),
                    colors.text);
            }
        }
    }
    else if (link)
        buttonRichText(&painter,
                       displayText(),
                       labelFont,
                       QPointF(left, (height() - richSize.height()) / 2.),
                       richBounds,
                       underline);
    else
    {
        painter.save();
        painter.translate(left + (leftIcon() && glyph ? iconWidth + gap : 0),
                          6 + qRound(qMax(0, height() - 12) / 2.) - qRound(labelHint.height() / 2.));
        label.layoutText(&painter, qCeil(labelHint.width()));
        painter.restore();
    }
    if (glyph && !leftIcon())
        paintIcon();
    if (guard && custom && content)
        for (auto *text : content->findChildren<EText *>())
            EControlStyle::drawTextOverflow(painter, text, this);
}
ETextButton::ETextButton(QWidget *parent) : ETextButton(QString(), parent)
{
}
ETextButton::ETextButton(const QString &text, QWidget *parent) : EButton(text, parent)
{
    setProperty("euiRole", "text");
    setPlain(true);
    setTextButton(true);
}
bool ETextButton::isOpenBackgroundColor() const
{
    return m_openBackgroundColor;
}
void ETextButton::setOpenBackgroundColor(bool enabled)
{
    if (m_openBackgroundColor == enabled)
        return;
    m_openBackgroundColor = enabled;
    update();
    emit openBackgroundColorChanged();
}
EText::EText(QWidget *parent) : EText(QString(), parent)
{
}
EText::EText(const QString &text, QWidget *parent) : QLabel(text, parent)
{
    setSize(ESize::Medium);
    setProperty("euiOwnSize", QVariant());
    setWordWrap(false);
    setAlignment(Qt::AlignLeft | Qt::AlignTop);
    setTextInteractionFlags(Qt::NoTextInteraction);
    refreshColor();
    connect(ETheme::instance(), &ETheme::changed, this, &EText::refreshColor);
}
QString EText::type() const
{
    return m_type;
}
QColor EText::color() const
{
    if (m_color.isValid())
        return m_color;
    if (m_type.isEmpty())
        return QColor(ETheme::instance()->dark() ? "#ffffff" : "#141414");
    const int style = m_type == "primary"   ? 1
                      : m_type == "success" ? 2
                      : m_type == "warning" ? 4
                      : m_type == "danger"  ? 5
                                            : 3;
    return EControlStyle::seed(style);
}
int EText::lineClamp() const
{
    return m_lineClamp;
}
bool EText::truncated() const
{
    return m_truncated;
}
qreal EText::lineHeight() const
{
    return m_lineHeight;
}
ESize EText::controlSize() const
{
    return m_size;
}
void EText::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size     = size;
    auto value = font();
    value.setPixelSize(EControlStyle::fontSize(int(size)));
    setFont(value);
}
void EText::setType(const QString &type)
{
    m_type  = type;
    m_color = QColor();
    refreshColor();
}
void EText::setColor(const QColor &color)
{
    m_color = color;
    refreshColor();
}
void EText::setLineClamp(int lineClamp)
{
    m_lineClamp = qMax(0, lineClamp);
    setWordWrap(m_lineClamp > 0);
    updateGeometry();
    update();
}
void EText::setTruncated(bool truncated)
{
    m_truncated = truncated;
    updateGeometry();
    update();
}
void EText::setLineHeight(qreal lineHeight)
{
    m_lineHeight = qIsFinite(lineHeight) && lineHeight > 0 ? lineHeight : 1;
    updateGeometry();
    update();
}
void EText::refreshColor()
{
    auto colors = palette();
    colors.setColor(QPalette::WindowText, color());
    colors.setColor(QPalette::Text, color());
    setPalette(colors);
    update();
}
QSizeF EText::layoutText(QPainter *painter, int width, int maximumHeight) const
{
    // A centered line needs the original advance even when the widget rectangle rounds up.
    const qreal textWidth = painter && m_truncated && !wordWrap() ? property("euiTextWidth").toReal() : 0;
    const int available   = qMax(0, width);
    const qreal lineWidth = textWidth > 0 ? textWidth : available;
    if (textFormat() == Qt::RichText || textFormat() == Qt::AutoText && Qt::mightBeRichText(text()))
    {
        QTextDocument document;
        document.setDocumentMargin(0);
        document.setDefaultFont(font());
        document.setUseDesignMetrics(true);
        auto option = document.defaultTextOption();
        option.setWrapMode(wordWrap() ? QTextOption::WordWrap : QTextOption::NoWrap);
        option.setAlignment(alignment() & Qt::AlignHorizontal_Mask);
        document.setDefaultTextOption(option);
        document.setHtml(text());
        document.setTextWidth(available);
        if (!wordWrap() && (m_truncated || m_lineClamp == 1))
        {
            document.documentLayout()->documentSize();
            const auto *layout = document.firstBlock().layout();
            const qreal limit  = m_lineClamp == 1 && layout->lineCount() ? qCeil(layout->lineAt(0).height()) : 1000000;
            const QSizeF bounds(available, limit);
            const auto size     = buttonRichText(nullptr, text(), font(), {}, bounds);
            const qreal advance = document.blockCount() == 1 && layout->lineCount() == 1 &&
                                          layout->lineAt(0).naturalTextWidth() <= available
                                      ? layout->lineAt(0).horizontalAdvance()
                                      : size.width();
            const qreal left    = alignment().testFlag(Qt::AlignRight)     ? available - size.width()
                                  : alignment().testFlag(Qt::AlignHCenter) ? (lineWidth - advance) / 2
                                                                           : 0;
            if (painter)
                buttonRichText(painter, text(), font(), QPointF(left, 0), bounds);
            return QSizeF(width >= 1000000 ? document.idealWidth() : size.width(), size.height());
        }
        if (painter)
            EControlStyle::drawTextDocument(*painter, document, available);
        return QSizeF(document.idealWidth(), document.size().height());
    }
    auto value = text();
    value.replace('\n', QChar::LineSeparator);
    QTextLayout layout(value, font());
    QTextOption option;
    option.setWrapMode(wordWrap() ? m_lineClamp > 0 ? QTextOption::WrapAtWordBoundaryOrAnywhere : QTextOption::WordWrap
                                  : QTextOption::NoWrap);
    option.setUseDesignMetrics(true);
    option.setAlignment(alignment() & Qt::AlignHorizontal_Mask);
    layout.setTextOption(option);
    int maximumLines       = m_lineClamp;
    const bool wholeLayout = !m_truncated && m_lineClamp <= 0;
    if (!wholeLayout && wordWrap() && maximumHeight >= 0)
    {
        if (maximumHeight <= 0)
            return QSizeF();
        QTextLayout measure(value, font());
        measure.setTextOption(option);
        measure.beginLayout();
        qreal height = 0;
        int count    = 0;
        while (true)
        {
            auto line = measure.createLine();
            if (!line.isValid())
                break;
            line.setLineWidth(available);
            height += qCeil(line.height()) * m_lineHeight;
            if (height > maximumHeight && count > 0)
                break;
            ++count;
            if (maximumLines > 0 && count == maximumLines)
                break;
        }
        measure.endLayout();
        maximumLines = maximumLines > 0 ? qMin(maximumLines, count) : count;
    }
    layout.beginLayout();
    qreal y            = 0;
    qreal naturalWidth = 0;
    int count          = 0;
    while (true)
    {
        auto line = layout.createLine();
        if (!line.isValid())
            break;
        const bool last = maximumLines > 0 && ++count == maximumLines;
        line.setLineWidth(lineWidth);
        const int wrappedLength = line.textLength();
        if (last && wordWrap())
        {
            auto lastOption = option;
            lastOption.setWrapMode(QTextOption::WrapAnywhere);
            layout.setTextOption(lastOption);
            line.setLineWidth(available);
            layout.setTextOption(option);
        }
        if (wholeLayout)
            line.setPosition(QPointF(0, y));
        const bool overflow = last && line.textStart() + line.textLength() < value.size();
        const bool elide    = overflow || m_truncated && line.naturalTextWidth() > available;
        if (painter && !wholeLayout)
        {
            if (elide)
            {
                const auto remainder = value.mid(line.textStart()).replace(QChar::LineSeparator, ' ');
                auto elided          = QFontMetrics(font()).elidedText(remainder, Qt::ElideRight, available);
                const int ellipsis      = elided.size() - 1;
                const bool continuation = line.textStart() > 0 && value[line.textStart() - 1].isLetterOrNumber() &&
                                          value[line.textStart()].isLetterOrNumber();
                if (overflow && wordWrap() && continuation && ellipsis == wrappedLength && ellipsis > 0 &&
                    elided.endsWith(QChar(0x2026)) && elided[ellipsis - 1].isSpace())
                    elided.remove(ellipsis - 1, 1);
                QTextLayout elidedLayout(elided, font());
                auto elidedOption = option;
                elidedOption.setWrapMode(QTextOption::NoWrap);
                elidedLayout.setTextOption(elidedOption);
                elidedLayout.beginLayout();
                auto elidedLine = elidedLayout.createLine();
                if (elidedLine.isValid())
                    elidedLine.setLineWidth(available);
                elidedLayout.endLayout();
                if (elidedLine.isValid())
                    EControlStyle::drawTextLine(*painter, elidedLine, QPointF(0, y));
            }
            else
                EControlStyle::drawTextLine(*painter, line, QPointF(0, y));
        }
        naturalWidth = qMax(naturalWidth, elide ? qreal(available) : line.naturalTextWidth());
        y += qCeil(line.height()) * m_lineHeight;
        if (last)
            break;
    }
    layout.endLayout();
    if (painter && wholeLayout)
        EControlStyle::drawTextLayout(*painter, layout, QPointF());
    // Qt Quick excludes the last line's extra spacing when aligning the painted text.
    const int offset =
        maximumHeight >= 0 && y > 0 ? int((1 - m_lineHeight) * qCeil(QFontMetricsF(font()).height())) : 0;
    return QSizeF(naturalWidth, y + offset);
}
bool EText::hasHeightForWidth() const
{
    return wordWrap();
}
int EText::heightForWidth(int width) const
{
    width              = qMin(width, maximumWidth());
    const auto margins = contentsMargins();
    return qRound(layoutText(nullptr, width - margins.left() - margins.right() - 2 * margin()).height()) +
           margins.top() + margins.bottom() + 2 * margin();
}
QSize EText::sizeHint() const
{
    const auto margins = contentsMargins();
    const auto hint    = layoutText(nullptr, 1000000);
    return QSize(qCeil(hint.width()) + margins.left() + margins.right() + 2 * margin(),
                 hasHeightForWidth() && testAttribute(Qt::WA_Resized)
                     ? heightForWidth(width())
                     : qRound(hint.height()) + margins.top() + margins.bottom() + 2 * margin());
}
QSize EText::minimumSizeHint() const
{
    const auto margins = contentsMargins();
    return QSize(0, qRound(layoutText(nullptr, 1000000).height()) + margins.top() + margins.bottom() + 2 * margin());
}
qreal EText::gradientAngle() const
{
    return m_gradientAngle;
}
QVariantList EText::gradientColors() const
{
    return m_gradientColors;
}
void EText::setGradientAngle(qreal degrees)
{
    if (!qIsFinite(degrees))
        return;
    m_gradientAngle = std::fmod(degrees, 360.);
    update();
}
void EText::setGradientColors(const QVariantList &colors)
{
    for (const auto &entry : colors)
        if (!entry.value<QColor>().isValid())
            return;
    m_gradientColors = colors;
    update();
}
void EText::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setFont(font());
    painter.setPen(m_color.isValid() || !m_type.isEmpty() ? color() : palette().color(QPalette::WindowText));
    const auto area        = contentsRect().adjusted(margin(), margin(), -margin(), -margin());
    const qreal textHeight = layoutText(nullptr, area.width(), area.height()).height();
    const qreal top        = alignment().testFlag(Qt::AlignBottom)    ? area.bottom() + 1 - textHeight
                             : alignment().testFlag(Qt::AlignVCenter) ? area.y() + (area.height() - textHeight) / 2
                                                                      : area.y();
    if (m_truncated || m_lineClamp > 0)
        painter.setClipRect(area);
    painter.translate(area.x() + property("euiTextOffsetX").toDouble(), top + property("euiTextOffsetY").toDouble());
    if (m_gradientColors.size() < 2 || area.isEmpty() || wordWrap() || text().contains('\n') ||
        textFormat() == Qt::RichText || (textFormat() == Qt::AutoText && Qt::mightBeRichText(text())))
    {
        layoutText(&painter, area.width(), area.height());
        return;
    }
    const qreal rad = qDegreesToRadians(m_gradientAngle);
    const qreal dx  = std::cos(rad);
    const qreal dy  = std::sin(rad);
    const QPointF center(area.width() * .5, textHeight * .5);
    const auto delta = QPointF(dx, dy) * (qAbs(dx) * center.x() + qAbs(dy) * center.y());
    QLinearGradient gradient(center - delta, center + delta);
    for (int i = 0; i < m_gradientColors.size(); ++i)
        gradient.setColorAt(qreal(i) / (m_gradientColors.size() - 1), m_gradientColors.at(i).value<QColor>());
    painter.setPen(QPen(gradient, 1));
    layoutText(&painter, area.width(), area.height());
}
EIcon::EIcon(QWidget *parent) : EText(parent)
{
    QFont glyph("EIcons");
    glyph.setPixelSize(m_iconSize);
    setFont(glyph);
    setAlignment(Qt::AlignCenter);
}
void EIcon::setIconSize(int size)
{
    const char *name       = QMetaEnum::fromType<EIcons::IconType>().valueToKey(m_iconSource);
    const bool graphic     = name && QFile::exists(QStringLiteral(":/eui/icons/%1.svg").arg(QString::fromLatin1(name)));
    const QString expected = graphic ? QString(" ") : m_iconSize > 0 ? QString(QChar(m_iconSource)) : QString();
    m_sourceText           = m_sourceText && text() == expected;
    m_iconSize             = size;
    auto glyph             = font();
    glyph.setPixelSize(qMax(1, size));
    const int source    = m_iconSource;
    const QString image = m_imageSource;
    QPointer<EIcon> guard(this);
    setFont(glyph);
    if (!guard || m_iconSize != size || m_iconSource != source || m_imageSource != image)
        return;
    if (m_sourceText)
        EText::setText(graphic ? QString(" ") : size > 0 ? QString(QChar(m_iconSource)) : QString());
    updateGeometry();
    update();
}
void EIcon::setText(const QString &text)
{
    m_sourceText = false;
    EText::setText(text);
}
QSize EIcon::sizeHint() const
{
    auto hint          = EText::sizeHint();
    const auto margins = contentsMargins();
    const char *name   = QMetaEnum::fromType<EIcons::IconType>().valueToKey(m_iconSource);
    const bool graphic = name && QFile::exists(QStringLiteral(":/eui/icons/%1.svg").arg(QString::fromLatin1(name)));
    if (graphic && text() == " " || !m_imageSource.isEmpty() && !QPixmap(m_imageSource).isNull())
        hint = hint.expandedTo(QSize(qMax(0, m_iconSize) + margins.left() + margins.right() + 2 * margin(),
                                     qMax(0, m_iconSize) + margins.top() + margins.bottom() + 2 * margin()));
    return hint;
}
QSize EIcon::minimumSizeHint() const
{
    return sizeHint();
}
void EIcon::setColor(const QColor &color)
{
    EText::setColor(color);
}
void EIcon::setIconSource(int source)
{
    m_iconSource = source;
    m_imageSource.clear();
    const char *name   = QMetaEnum::fromType<EIcons::IconType>().valueToKey(source);
    const bool graphic = name && QFile::exists(QStringLiteral(":/eui/icons/%1.svg").arg(QString::fromLatin1(name)));
    m_sourceText       = true;
    EText::setText(graphic ? QString(" ") : m_iconSize > 0 ? QString(QChar(source)) : QString());
    updateGeometry();
    update();
}
void EIcon::setIconSource(const QString &source)
{
    m_iconSource  = 0;
    m_imageSource = source;
    m_sourceText  = false;
    EText::setText(QPixmap(source).isNull() ? source : QString());
    updateGeometry();
    update();
}
void EIcon::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    paintIcon(painter);
}
void EIcon::paintIcon(QPainter &painter) const
{
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    painter.translate(property("euiTextOffsetX").toDouble(), property("euiTextOffsetY").toDouble());
    const auto area           = contentsRect().adjusted(margin(), margin(), -margin(), -margin());
    const char *name          = QMetaEnum::fromType<EIcons::IconType>().valueToKey(m_iconSource);
    const QString graphic     = name ? QStringLiteral(":/eui/icons/%1.svg").arg(QString::fromLatin1(name)) : QString();
    const QString imageSource = text() == " " && QFile::exists(graphic) ? graphic : m_imageSource;
    if (!imageSource.isEmpty() && m_iconSize > 0)
    {
        painter.save();
        painter.setRenderHint(QPainter::Antialiasing, false);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        QImageReader reader(imageSource);
        if (imageSource == graphic)
            reader.setScaledSize(QSize(qRound(m_iconSize * painter.device()->devicePixelRatioF()),
                                       qRound(m_iconSize * painter.device()->devicePixelRatioF())));
        const auto image = reader.read();
        if (!image.isNull())
        {
            const QSizeF size(m_iconSize, m_iconSize);
            const qreal x     = alignment() & Qt::AlignLeft    ? area.x()
                                : alignment() & Qt::AlignRight ? area.right() + 1 - size.width()
                                                               : area.x() + (area.width() - size.width()) / 2.;
            const qreal y     = alignment() & Qt::AlignTop      ? area.y()
                                : alignment() & Qt::AlignBottom ? area.bottom() + 1 - size.height()
                                                                : area.y() + (area.height() - size.height()) / 2.;
            const auto scaled = imageSource == graphic
                                    ? image
                                    : image.scaled(size.toSize(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            if (imageSource == graphic)
                painter.drawImage(QRectF(QPointF(x, y), size), scaled);
            else
                painter.drawImage(
                    QPointF(x + (size.width() - scaled.width()) / 2., y + (size.height() - scaled.height()) / 2.),
                    scaled);
        }
        painter.restore();
    }
    painter.setFont(font());
    painter.setPen(EText::color());
    const qreal height = layoutText(nullptr, area.width(), area.height()).height();
    const qreal top    = alignment() & Qt::AlignBottom    ? area.bottom() + 1 - height
                         : alignment() & Qt::AlignVCenter ? area.y() + (area.height() - height) / 2
                                                          : area.y();
    if (truncated() || lineClamp() > 0)
        painter.setClipRect(area, Qt::IntersectClip);
    painter.translate(area.x(), top);
    layoutText(&painter, area.width(), area.height());
    if (m_iconSize > 0 && text() == QString(QChar(m_iconSource)) &&
        (m_iconSource == int(EIcons::IconType::BELL_DOT) ||
         m_iconSource == int(EIcons::IconType::CIRCLE_QUESTION_DOT) || m_iconSource == int(EIcons::IconType::GEAR_DOT)))
        EControlStyle::drawText(painter,
                                QRectF(0, 0, area.width(), height),
                                alignment() & Qt::AlignHorizontal_Mask | Qt::AlignTop,
                                QString(QChar(m_iconSource + 1)));
    painter.restore();
}
ELink::ELink(QWidget *parent) : ETextButton(parent)
{
    setProperty("euiLink", true);
    setLink(true);
    setUnderline(true);
    setProperty("euiOwnUnderline", false);
    connect(this,
            &QPushButton::clicked,
            this,
            [this]
            {
                const QUrl activatedUrl = m_url;
                QPointer<ELink> guard(this);
                emit activated(activatedUrl);
                if (!guard)
                    return;
                const QUrl target = m_url;
                if (target.isValid() && !target.isEmpty())
                    QDesktopServices::openUrl(target);
            });
}
void ELink::setUrl(const QUrl &url)
{
    m_url = url;
}
void ELink::setUnderline(const QVariant &underline)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnUnderline", true);
    setProperty("underline", underline);
    update();
}
ECopyableText::ECopyableText(QWidget *parent) : QTextEdit(parent)
{
    setReadOnly(true);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    setFrameShape(QFrame::NoFrame);
    document()->setDocumentMargin(0);
    document()->setUseDesignMetrics(true);
    setWordWrapMode(QTextOption::WrapAnywhere);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    connect(horizontalScrollBar(), &QScrollBar::valueChanged, this, [this] { horizontalScrollBar()->setValue(0); });
    connect(verticalScrollBar(), &QScrollBar::valueChanged, this, [this] { verticalScrollBar()->setValue(0); });
    connect(ETheme::instance(), &ETheme::changed, this, &ECopyableText::refreshColor);
    refreshColor();
}
void ECopyableText::refreshColor()
{
    const auto tokens = EControlStyle::tokens();
    const auto color  = isEnabled() ? m_color.isValid() && m_color.alpha() > 0 ? m_color : tokens.textRegular
                                    : EControlStyle::mix(tokens.textDisabled, ETheme::instance()->background(), .5);
    setStyleSheet(QStringLiteral("border:0;padding:0;min-height:0;background:transparent;color:%1;").arg(color.name(QColor::HexArgb)));
}
void ECopyableText::changeEvent(QEvent *event)
{
    QTextEdit::changeEvent(event);
    if (event->type() == QEvent::EnabledChange)
        refreshColor();
}
QString ECopyableText::text() const
{
    return toPlainText();
}
void ECopyableText::setText(const QString &text)
{
    setPlainText(text);
    updateGeometry();
}
QSize ECopyableText::sizeHint() const
{
    qreal width = 0;
    for (const auto &line : text().split('\n'))
        width = qMax(width, qreal(EControlStyle::textSize(line, font()).width()));
    return QSize(qCeil(width), heightForWidth(qCeil(width)));
}
QSize ECopyableText::minimumSizeHint() const
{
    return QSize(0, QFontMetrics(font()).height());
}
bool ECopyableText::hasHeightForWidth() const
{
    return true;
}
int ECopyableText::heightForWidth(int width) const
{
    QTextDocument document;
    document.setDocumentMargin(0);
    document.setUseDesignMetrics(true);
    document.setDefaultFont(font());
    document.setPlainText(text());
    auto option = document.defaultTextOption();
    option.setWrapMode(wordWrapMode());
    document.setDefaultTextOption(option);
    document.setTextWidth(qMax(1, width));
    return qRound(document.size().height());
}
void ECopyableText::drawDocument(QPainter &painter) const
{
    const auto cursor = textCursor();
    QList<QRectF> selections;
    document()->documentLayout()->documentSize();
    for (auto block = document()->begin(); block.isValid(); block = block.next())
    {
        const auto *layout = block.layout();
        selections += EControlStyle::drawTextSelection(painter, *layout, layout->position(),
                                                       cursor.selectionStart() - block.position(),
                                                       cursor.selectionEnd() - block.position(), palette(),
                                                       QT_VERSION < QT_VERSION_CHECK(6, 0, 0));
    }
    if (!font().underline() && !font().overline() && !font().strikeOut())
        return;
    for (auto block = document()->begin(); block.isValid(); block = block.next())
    {
        for (int index = 0; index < block.layout()->lineCount(); ++index)
        {
            const auto line = block.layout()->lineAt(index);
            const auto origin = block.layout()->position();
            for (const auto &run : line.glyphRuns())
            {
                const auto raw = run.rawFont();
                const auto ink = run.boundingRect();
                const auto draw = [&](qreal offset)
                {
                    const QRectF rect(origin.x() + ink.x(),
                                      qRound(origin.y() + line.y() + line.ascent()
                                             + (line.leadingIncluded() ? line.leading() : 0) + offset),
                                      ink.width(), raw.lineThickness());
                    painter.fillRect(rect, palette().color(QPalette::Text));
                    for (const auto &selection : selections)
                    {
                        if (selection.top() != origin.y() + line.y())
                            continue;
                        auto bounds = selection;
                        bounds.setTop(rect.top());
                        bounds.setBottom(rect.bottom());
                        painter.fillRect(rect.intersected(bounds), palette().highlightedText());
                    }
                };
                if (font().underline())
                    draw(raw.underlinePosition());
                if (font().overline())
                    draw(-raw.ascent());
                if (font().strikeOut())
                    draw(raw.ascent() / -3.);
            }
        }
    }
}
void ECopyableText::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(viewport());
    drawDocument(painter);
}
void ECopyableText::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (!isVisibleTo(host))
        return;
    auto *child = static_cast<const QWidget *>(this);
    while (child->parentWidget() != host)
    {
        child = child->parentWidget();
        if (!qobject_cast<const EContainer *>(child))
            return;
    }
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    painter.translate(viewport()->mapTo(host, QPoint()) -
                      QPoint(horizontalScrollBar()->value(), verticalScrollBar()->value()));
    drawDocument(painter);
    painter.restore();
}
void ECopyableText::setColor(const QColor &color)
{
    m_color = color;
    refreshColor();
}
void ECopyableText::copy()
{
    if (!textCursor().hasSelection())
        return;
    QTextEdit::copy();
    emit copied(textCursor().selectedText());
}
ERectangle::ERectangle(QWidget *parent) : QFrame(parent)
{
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
}
void ERectangle::scheduleOverflow()
{
    if (m_overflowPending)
        return;
    m_overflowPending = true;
    QTimer::singleShot(0, this, &ERectangle::refreshOverflow);
    if (auto *parent = qobject_cast<ERectangle *>(parentWidget()))
        parent->scheduleOverflow();
}
QRect ERectangle::overflowRect() const
{
    return rectangleContentRect(this);
}
void ERectangle::renderOverflow(QPainter *painter)
{
    renderRectangle(painter, this, true);
}
void ERectangle::releaseOverflow()
{
    const auto effect = m_overflowEffect;
    m_overflowEffect  = nullptr;
    if (effect && graphicsEffect() == effect)
    {
        effect->setParent(nullptr);
        delete effect.data();
    }
}
void ERectangle::refreshOverflow()
{
    m_overflowPending   = false;
    const auto children = findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly);
    if (!m_overflowInput && !children.isEmpty() && !qobject_cast<ERectangle *>(parentWidget()))
        m_overflowInput = new RectangleInput(this);
    for (auto *child : children)
        child->installEventFilter(this);
    const auto effect = graphicsEffect();
    if (effect && effect != m_watchedEffect)
    {
        m_watchedEffect = effect;
        connect(effect, &QObject::destroyed, this, &ERectangle::scheduleOverflow, Qt::QueuedConnection);
    }
    if (effect && effect != m_overflowEffect)
        return;
    if (qobject_cast<ERectangle *>(parentWidget()) || rect().contains(rectangleContentRect(this)))
    {
        releaseOverflow();
        return;
    }
    if (!m_overflowEffect)
    {
        m_overflowEffect = new RectangleOverflow(this);
        setGraphicsEffect(m_overflowEffect);
    }
    else
        static_cast<RectangleOverflow *>(m_overflowEffect.data())->refresh();
}
bool ERectangle::event(QEvent *event)
{
    const auto type = event->type();
    const QPointer<ERectangle> guard(this);
    const bool result = QFrame::event(event);
    if (guard && (type == QEvent::Show || type == QEvent::Resize || type == QEvent::ChildAdded ||
                  type == QEvent::ChildRemoved || type == QEvent::ChildPolished))
        scheduleOverflow();
    return result;
}
bool ERectangle::eventFilter(QObject *, QEvent *event)
{
    const auto type = event->type();
    if (type == QEvent::Show || type == QEvent::Hide || type == QEvent::Move || type == QEvent::Resize ||
        type == QEvent::ParentChange)
        scheduleOverflow();
    return false;
}
bool ERectangle::hasOpaqueChildren() const
{
    for (auto *child : findChildren<ERectangle *>())
    {
        if (!child->isVisibleTo(this) || child->isWindow() || qobject_cast<EAdvancedRectangle *>(child) ||
            child->m_radius > 0 ||
            (child->graphicsEffect() && !dynamic_cast<RectangleOverflow *>(child->graphicsEffect())))
            continue;
        bool unclipped = true;
        for (auto *parent = child->parentWidget(); parent && parent != this; parent = parent->parentWidget())
            if (!qobject_cast<ERectangle *>(parent) ||
                (parent->graphicsEffect() && !dynamic_cast<RectangleOverflow *>(parent->graphicsEffect())))
                unclipped = false;
        if (!unclipped || !rect().intersects(QRect(child->mapTo(this, QPoint()), child->size())))
            continue;
        const QColor color  = child->m_color.isValid() ? child->m_color : ETheme::instance()->background();
        const QColor border = child->m_border.isValid() ? child->m_border : EControlStyle::seed(1);
        if (color.alpha() == 255 && (child->m_borderWidth <= 0 || border.alpha() == 255) &&
            (!child->m_gradientStart.isValid() ||
             (child->m_gradientStart.alpha() == 255 && child->m_gradientEnd.alpha() == 255)))
            return true;
    }
    return false;
}
QSize ERectangle::sizeHint() const
{
    return QSize(0, 0);
}
void ERectangle::setRadius(int radius)
{
    m_radius = qMax(0, radius);
    update();
}
void ERectangle::setColor(const QColor &color)
{
    if (color.isValid())
    {
        m_color = color;
        update();
    }
}
void ERectangle::setBorderColor(const QColor &color)
{
    if (color.isValid())
    {
        m_border = color;
        update();
    }
}
void ERectangle::setBorderWidth(qreal width)
{
    if (qIsFinite(width))
    {
        m_borderWidth = qMax(qreal(0), width);
        update();
    }
}
void ERectangle::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const QColor border = m_border.isValid() ? m_border : EControlStyle::seed(1);
    EControlStyle::drawSurface(painter,
                               rect(),
                               m_radius,
                               m_gradientStart.isValid() ? QColor(Qt::transparent)
                               : m_color.isValid()       ? m_color
                                                         : ETheme::instance()->background(),
                               border,
                               m_borderWidth);
    if (m_gradientStart.isValid() && m_gradientEnd.isValid())
    {
        qreal stroke = border.alpha() > 0 ? m_borderWidth : 0;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        stroke = qRound(stroke * devicePixelRatioF()) / devicePixelRatioF();
#endif
        stroke             = qBound(qreal(0), stroke, qMin(width(), height()) / 2.);
        const qreal radius = qMax(qreal(0), qFloor(qMin(qreal(m_radius), qMin(width(), height()) / 2.)) - stroke);
        const QRectF area  = QRectF(rect()).adjusted(stroke, stroke, -stroke, -stroke);
        painter.setRenderHint(QPainter::Antialiasing, false);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        QLinearGradient gradient(0, 0, 0, 1);
        gradient.setCoordinateMode(QGradient::ObjectBoundingMode);
#else
        QLinearGradient gradient(0, 0, 0, height());
#endif
        gradient.setColorAt(0, m_gradientStart);
        gradient.setColorAt(1, m_gradientEnd);
        painter.setPen(Qt::NoPen);
        painter.setBrush(gradient);
        if (radius > 0)
            painter.drawRoundedRect(area, radius, radius);
        else
            painter.fillRect(area, gradient);
    }
}
EAdvancedRectangle::EAdvancedRectangle(QWidget *parent) : ERectangle(parent)
{
    m_color  = ETheme::instance()->background();
    m_border = EControlStyle::seed(1);
}
void ERectangle::setGradient(const QColor &start, const QColor &end)
{
    if (!start.isValid() || !end.isValid())
        return;
    m_gradientStart = start;
    m_gradientEnd   = end;
    update();
}
void EAdvancedRectangle::setRadius(const QList<int> &radii)
{
    if (radii.isEmpty())
        m_radius = 0;
    m_radii = radii.mid(0, 4);
    update();
}
void EAdvancedRectangle::setBorderStyle(Qt::PenStyle style)
{
    m_borderStyle = style;
    update();
}
void EAdvancedRectangle::setDashPattern(const QVector<qreal> &pattern)
{
    m_dashPattern = pattern;
    update();
}
void EAdvancedRectangle::paintEvent(QPaintEvent *)
{
    if (width() <= 0 || height() <= 0)
        return;
    QRectF box         = rect();
    const qreal stroke = m_border.isValid() && m_border.alpha() > 0
                             ? qBound(qreal(0), m_borderWidth, qreal(qMin(width(), height())))
                             : 0;
    if (stroke > 0)
        box.adjust(stroke / 2, stroke / 2, -stroke / 2, -stroke / 2);
    qreal radii[4];
    for (int index = 0; index < 4; ++index)
        radii[index] = qMax(0, m_radii.isEmpty() ? m_radius : m_radii.value(index));
    qreal scale    = 1;
    const auto fit = [&](qreal length, qreal a, qreal b)
    {
        if (a + b > 0)
            scale = qMin(scale, length / (a + b));
    };
    fit(box.width(), radii[0], radii[1]);
    fit(box.width(), radii[3], radii[2]);
    fit(box.height(), radii[0], radii[3]);
    fit(box.height(), radii[1], radii[2]);
    for (qreal &radius : radii)
        radius *= scale;
    QPainterPath path;
    path.moveTo(box.left() + radii[0], box.top());
    path.lineTo(box.right() - radii[1], box.top());
    if (radii[1] > 0)
        path.arcTo(QRectF(box.right() - 2 * radii[1], box.top(), 2 * radii[1], 2 * radii[1]), 90, -90);
    path.lineTo(box.right(), box.bottom() - radii[2]);
    if (radii[2] > 0)
        path.arcTo(QRectF(box.right() - 2 * radii[2], box.bottom() - 2 * radii[2], 2 * radii[2], 2 * radii[2]), 0, -90);
    path.lineTo(box.left() + radii[3], box.bottom());
    if (radii[3] > 0)
        path.arcTo(QRectF(box.left(), box.bottom() - 2 * radii[3], 2 * radii[3], 2 * radii[3]), 270, -90);
    path.lineTo(box.left(), box.top() + radii[0]);
    if (radii[0] > 0)
        path.arcTo(QRectF(box.left(), box.top(), 2 * radii[0], 2 * radii[0]), 180, -90);
    path.closeSubpath();
    QPixmap canvas(size() * devicePixelRatioF());
    canvas.fill(Qt::transparent);
    QPainter painter(&canvas);
    painter.scale(qreal(canvas.width()) / width(), qreal(canvas.height()) / height());
    painter.setRenderHint(QPainter::Antialiasing);
    if (m_gradientStart.isValid() && m_gradientEnd.isValid())
    {
        QLinearGradient gradient(box.topLeft(), box.bottomRight());
        gradient.setColorAt(0, m_gradientStart);
        gradient.setColorAt(1, m_gradientEnd);
        painter.fillPath(path, gradient);
    }
    else
        painter.fillPath(path, m_color.isValid() ? m_color : ETheme::instance()->background());
    if (stroke > 0)
    {
        QPen pen(m_border.isValid() ? m_border : EControlStyle::seed(1), stroke, m_borderStyle);
        if (!m_dashPattern.isEmpty() && (m_borderStyle == Qt::DashLine || m_borderStyle == Qt::CustomDashLine))
            pen.setDashPattern(m_dashPattern);
        painter.strokePath(path, pen);
    }
    painter.end();
    QPainter output(this);
    EControlStyle::drawPaintedTexture(output, rect(), canvas, hasOpaqueChildren());
}
ETypography::ETypography(QWidget *parent) : EText(parent)
{
    setWordWrap(true);
    setHeading(0);
}
void ETypography::setHeading(int level)
{
    setLevel(level);
}
int ETypography::level() const
{
    return m_level;
}
void ETypography::setLevel(int level)
{
    m_level        = level;
    const int size = level > 0 ? qMax(16, 36 - qMin(6, level) * 4) : 14;
    QFont value    = font();
    value.setPixelSize(size);
    value.setBold(level > 0);
    setFont(value);
}
ERotatingIcon::ERotatingIcon(QWidget *parent) : EIcon(parent), m_rotation(this)
{
    setAlignment(Qt::AlignCenter);
    m_rotation.setStartValue(0.);
    m_rotation.setEndValue(360.);
    m_rotation.setLoopCount(-1);
    connect(&m_rotation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_angle = value.toReal();
                refreshRotation();
            });
    refreshRotation();
}
RotatingIconEffect::RotatingIconEffect(ERotatingIcon *target) : QGraphicsEffect(target)
{
    qApp->installEventFilter(this);
}
RotatingIconEffect::~RotatingIconEffect()
{
    setParent(nullptr);
}
void RotatingIconEffect::refresh()
{
    updateBoundingRect();
    update();
}
bool RotatingIconEffect::eventFilter(QObject *watched, QEvent *event)
{
    if (m_grab && (!m_grab->isVisible() || !m_grab->isEnabled()))
        m_grab.clear();
    if (m_forwarding || event == routedInputEvent || !isEnabled())
        return false;
    const auto type = event->type();
    if (type != QEvent::MouseMove && type != QEvent::MouseButtonPress && type != QEvent::MouseButtonRelease &&
        type != QEvent::MouseButtonDblClick)
        return false;
    const QPointer<ERotatingIcon> owner = qobject_cast<ERotatingIcon *>(parent());
    auto *widget                        = qobject_cast<QWidget *>(watched);
    if (!owner || !widget || !owner->isVisible() || !owner->isEnabled() || widget->window() != owner->window())
        return false;
    auto *source = static_cast<QMouseEvent *>(event);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const QPoint global = source->globalPosition().toPoint();
#else
    const QPoint global = source->globalPos();
#endif
    auto *window = widget->window();
    QPointF local;
    QPointer<QWidget> target = m_grab ? m_grab.data() : rotatingTargetAt(window, window->mapFromGlobal(global), &local);
    const bool targetInside  = target && (target == owner || owner->isAncestorOf(target));
    if (!target || (!targetInside && widget != owner && !owner->isAncestorOf(widget)))
        return false;
    if (m_grab)
        local = rotatingPosition(target, global);
    const QPointer<RotatingIconEffect> guard(this);
    m_forwarding = true;
    if (type == QEvent::MouseButtonPress || type == QEvent::MouseButtonDblClick)
    {
        m_grab = target;
        if (target->focusPolicy() & Qt::ClickFocus)
            target->setFocus(Qt::MouseFocusReason);
    }
    if (guard && target)
    {
        QMouseEvent forwarded(type,
                              local,
                              window->mapFromGlobal(global),
                              global,
                              source->button(),
                              source->buttons(),
                              source->modifiers(),
                              source->source());
        QScopedValueRollback<QEvent *> forwarding(routedInputEvent, &forwarded);
        QApplication::sendEvent(target, &forwarded);
    }
    if (guard)
    {
        m_forwarding = false;
        if (type == QEvent::MouseButtonRelease && !source->buttons())
            m_grab.clear();
    }
    event->accept();
    return true;
}
QTransform RotatingIconEffect::inverse() const
{
    const auto *owner = static_cast<ERotatingIcon *>(parent());
    QMatrix4x4 matrix;
    matrix.translate(owner->origin().x(), owner->origin().y());
    matrix.rotate(owner->m_angle, 0, 0, 1);
    matrix.translate(-owner->origin().x(), -owner->origin().y());
    return matrix.toTransform().inverted();
}
QRectF RotatingIconEffect::boundingRectFor(const QRectF &rect) const
{
    const auto *target = static_cast<ERotatingIcon *>(parent());
    const auto ink     = target->sizeHint();
    QRectF area(QPointF(), rect.size());
    area = area.adjusted(-ink.width(), -ink.height(), ink.width(), ink.height()).united(target->childrenRect());
    QMatrix4x4 matrix;
    matrix.translate(target->origin().x(), target->origin().y());
    matrix.rotate(target->m_angle, 0, 0, 1);
    matrix.translate(-target->origin().x(), -target->origin().y());
    return rect.united(matrix.toTransform().mapRect(area).translated(rect.topLeft())).adjusted(-1, -1, 1, 1);
}
void RotatingIconEffect::draw(QPainter *painter)
{
    const QPointer<ERotatingIcon> target = static_cast<ERotatingIcon *>(parent());
    QMatrix4x4 matrix;
    matrix.translate(target->origin().x(), target->origin().y());
    matrix.rotate(target->m_angle, 0, 0, 1);
    matrix.translate(-target->origin().x(), -target->origin().y());
    painter->save();
    painter->setWorldTransform(matrix.toTransform(), true);
    painter->setWorldTransform(QMatrix4x4(painter->worldTransform()).toTransform());
    painter->setRenderHint(QPainter::Antialiasing, matrix.toTransform().isRotating());
    target->paintIcon(*painter);
    EWidgetPaintDevice device(*painter);
    QPainter forwarded(&device);
    forwarded.setWorldTransform(painter->worldTransform());
    QList<QPointer<QWidget>> children;
    for (auto *child : target->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
        children.append(child);
    for (const auto &child : children)
    {
        if (!target)
            break;
        if (child && !child->isHidden() && !child->isWindow())
            child->render(&forwarded, child->pos(), QRegion(child->rect()), QWidget::DrawChildren);
    }
    forwarded.end();
    painter->restore();
}
void ERotatingIcon::scheduleRotation()
{
    if (m_rotationPending)
        return;
    m_rotationPending = true;
    QTimer::singleShot(0, this, &ERotatingIcon::refreshRotation);
}
void ERotatingIcon::refreshRotation()
{
    m_rotationPending = false;
    const QPointer<ERotatingIcon> guard(this);
    QList<QPointer<QWidget>> children;
    for (auto *child : findChildren<QWidget *>())
        children.append(child);
    for (const auto &child : children)
    {
        if (!child)
            continue;
        child->installEventFilter(this);
        // QWidget otherwise omits the untransformed opaque child from its ancestors' background.
        if (!child->graphicsEffect() &&
            (child->testAttribute(Qt::WA_OpaquePaintEvent) ||
             (child->autoFillBackground() && child->palette().brush(child->backgroundRole()).isOpaque())))
            child->setGraphicsEffect(new RotatingChildEffect(child, this));
        if (!guard)
            return;
    }
    if (!graphicsEffect())
        setGraphicsEffect(new RotatingIconEffect(this));
    if (!guard)
        return;
    if (auto *effect = dynamic_cast<RotatingIconEffect *>(graphicsEffect()))
        effect->refresh();
    else
        update();
}
bool ERotatingIcon::event(QEvent *event)
{
    const auto type = event->type();
    const QPointer<ERotatingIcon> guard(this);
    const bool result = EIcon::event(event);
    if (guard && (type == QEvent::Resize || type == QEvent::FontChange || type == QEvent::ContentsRectChange ||
                  type == QEvent::ChildAdded || type == QEvent::ChildRemoved || type == QEvent::ChildPolished))
        scheduleRotation();
    return result;
}
bool ERotatingIcon::eventFilter(QObject *, QEvent *event)
{
    if (event->type() == QEvent::Show || event->type() == QEvent::Hide || event->type() == QEvent::Move ||
        event->type() == QEvent::Resize || event->type() == QEvent::ParentChange ||
        event->type() == QEvent::ChildPolished || event->type() == QEvent::ChildRemoved ||
        event->type() == QEvent::PaletteChange)
        scheduleRotation();
    return false;
}
bool ERotatingIcon::running() const
{
    return m_rotation.state() != QAbstractAnimation::Stopped;
}
int ERotatingIcon::duration() const
{
    return m_duration;
}
QPointF ERotatingIcon::origin() const
{
    return m_customOrigin ? m_origin : QPointF(width() / 2., height() / 2.);
}
void ERotatingIcon::setDuration(int duration)
{
    m_duration = duration;
}
void ERotatingIcon::setRunning(bool running)
{
    if (running == this->running())
        return;
    if (running)
    {
        // QML applies duration changes when the next animation instance starts.
        m_rotation.setDuration(qMax(1, m_duration));
        m_rotation.start();
    }
    else
        m_rotation.stop();
}
void ERotatingIcon::setOrigin(const QPointF &origin)
{
    if (!qIsFinite(origin.x()) || !qIsFinite(origin.y()))
        return;
    m_origin       = origin;
    m_customOrigin = true;
    refreshRotation();
}
void ERotatingIcon::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.translate(origin());
    painter.rotate(m_angle);
    painter.translate(-origin());
    paintIcon(painter);
}

EFloatButton::EFloatButton(QWidget *parent) : EButton(parent)
{
    setMinHeight(48);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setStyleType(EStyle::Default);
    setCircle(true);
    m_shadow = new EShadow(this);
    m_shadow->setRadius(height() / 2.);
    m_shadow->attach(this);
    connect(this, &EButton::circleChanged, m_shadow, [this] { m_shadow->setRadius(circle() ? height() / 2. : 4); });
}
EFloatButton::~EFloatButton()
{
    delete m_badge;
}
QSize EFloatButton::sizeHint() const
{
    const auto hint = EButton::sizeHint();
    return QSize(qMax(minHeight(), hint.width()), hint.height());
}
QString EFloatButton::shape() const
{
    return m_shape;
}
void EFloatButton::setShape(const QString &shape)
{
    if (m_shape == shape)
        return;
    m_shape = shape;
    const QPointer<EFloatButton> guard(this);
    setCircle(shape != "square");
    if (!guard || m_shape != shape)
        return;
    if (guard && m_shape == shape)
        emit shapeChanged();
}
QVariant EFloatButton::badge() const
{
    return m_badgeValue;
}
QString EFloatButton::tooltip() const
{
    const auto *tip = findChild<EToolTip *>("euiAttachedToolTip", Qt::FindDirectChildrenOnly);
    return tip ? tip->text() : QString();
}
void EFloatButton::setTooltip(const QString &tooltip)
{
    if (this->tooltip() == tooltip)
        return;
    const QPointer<EFloatButton> guard(this);
    EToolTip::attach(this, tooltip);
    if (guard)
        emit tooltipChanged();
}
void EFloatButton::setBadge(const QVariant &badge)
{
    m_badgeValue = badge;
    const QPointer<EFloatButton> guard(this);
    if (!m_badge)
    {
        m_badge = new EBadge(parentWidget() ? parentWidget() : this);
        m_badge->setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    if (!guard)
        return;
    const auto options = badge.toMap();
    const bool object  = badge.userType() == QMetaType::QVariantMap;
    m_badge->setValue(object ? options.value("value") : badge);
    if (!guard)
        return;
    m_badge->setDot(options.value("isDot").toBool());
    if (!guard)
        return;
    m_badge->setShowZero(options.value("showZero").toBool());
    if (!guard)
        return;
    m_badge->setBadgeHidden(options.value("hidden").toBool());
    if (!guard)
        return;
    const auto maximum = options.value("max");
    m_badge->setMaximum(object && maximum.isValid() && qIsFinite(maximum.toDouble()) ? qMax(0, maximum.toInt()) : 99);
    if (!guard)
        return;
    m_badge->setOffset(options.value("offset", QPointF()).toPointF());
    if (!guard)
        return;
    m_badge->setColor(options.value("color").value<QColor>());
    if (!guard)
        return;
    refreshBadge();
    if (guard)
        emit badgeChanged();
}
void EFloatButton::refreshBadge()
{
    if (!m_badge)
        return;
    const QPointer<EFloatButton> guard(this);
    const QPointer<EBadge> badge(m_badge);
    auto *host =
        parentWidget() ? parentWidget()->parentWidget() ? parentWidget()->parentWidget() : parentWidget() : this;
    if (badge->parentWidget() != host)
        badge->setParent(host);
    if (!guard || !badge || badge != m_badge)
        return;
    for (auto *ancestor = parentWidget(); ancestor && ancestor != host->parentWidget();
         ancestor       = ancestor->parentWidget())
        ancestor->installEventFilter(this);
    badge->setGeometry(QRect(host == this ? QPoint() : mapTo(host, QPoint()), size()));
    if (!guard || !badge || badge != m_badge)
        return;
    badge->setEnabled(isEnabled());
    if (!guard || !badge || badge != m_badge)
        return;
    badge->setVisible(isVisible());
    if (guard && badge && badge == m_badge)
        badge->raise();
}
bool EFloatButton::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::Move || event->type() == QEvent::Resize || event->type() == QEvent::Show ||
        event->type() == QEvent::Hide)
        refreshBadge();
    return EButton::eventFilter(watched, event);
}
bool EFloatButton::event(QEvent *event)
{
    const QPointer<EFloatButton> guard(this);
    const bool result = EButton::event(event);
    if (guard && m_shadow && event->type() == QEvent::Resize)
        m_shadow->setRadius(circle() ? height() / 2. : 4);
    if (guard && (event->type() == QEvent::Resize || event->type() == QEvent::Move || event->type() == QEvent::Show ||
                  event->type() == QEvent::Hide || event->type() == QEvent::ParentChange ||
                  event->type() == QEvent::EnabledChange))
        refreshBadge();
    return result;
}

}
