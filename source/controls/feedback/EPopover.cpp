#include <QEvent>
#include <QScreen>
#include <QPainter>
#include <QKeyEvent>
#include <QHideEvent>
#include <QShowEvent>
#include <QMouseEvent>
#include <QApplication>
#include <QAbstractButton>

#include "EFeedback.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
class EPopover::State
{
public:
    QLabel *text;
    QWidget *body;
    QLabel *title;
    QTimer autoTimer;
    QTimer hideTimer;
    qreal offset = 8;
    QTimer showTimer;
    QColor textColor;
    int autoClose    = 0;
    int showAfter    = 0;
    int hideAfter    = 120;
    bool compact     = false;
    quint64 revision = 0;
    bool session     = false;
    bool creating    = false;
    bool enterable   = true;
    QStringList fallbacks;
    qreal arrowOffset = 16;
    QColor backgroundColor;
    bool persistent = true;
    bool showArrow  = false;
    bool rawContent = false;
    QPointF arrowTranslation;
    QString effect = "light";
    QPointer<QWidget> loaded;
    bool popupHovered = false;
    QString trigger   = "click";
    QPointer<QWidget> reference;
    QString alignment     = "center";
    QString effective     = "bottom";
    QString placement     = "bottom";
    bool referenceHovered = false;
    QMetaObject::Connection clicked;
    QList<QPointer<QWidget>> custom;
    QMetaObject::Connection destroyed;
    std::function<QWidget *(QWidget *)> factory;
    QList<int> keys{Qt::Key_Return, Qt::Key_Enter, Qt::Key_Space};
};
EPopover::EPopover(QWidget *parent)
    : QDialog(parent, Qt::Tool | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint), m_popup(new State)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setObjectName("euiPopover");
    m_popup->body = new QWidget(this);
    auto *outer   = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->addWidget(m_popup->body);
    auto *column = new QVBoxLayout(m_popup->body);
    column->setSpacing(12);
    m_popup->title = new QLabel(m_popup->body);
    m_popup->title->setWordWrap(true);
    m_popup->text = new EText(m_popup->body);
    m_popup->text->setWordWrap(true);
    column->addWidget(m_popup->title);
    column->addWidget(m_popup->text);
    for (auto *timer : {&m_popup->showTimer, &m_popup->hideTimer, &m_popup->autoTimer})
        timer->setSingleShot(true);
    connect(&m_popup->showTimer, &QTimer::timeout, this, &EPopover::showNow);
    connect(&m_popup->autoTimer, &QTimer::timeout, this, &EPopover::close);
    connect(&m_popup->hideTimer,
            &QTimer::timeout,
            this,
            [this]
            {
                if (!m_popup->referenceHovered && (!enterable() || !m_popup->popupHovered))
                    hide();
            });
    connect(ETheme::instance(), &ETheme::changed, this, &EPopover::refreshPopup);
    qApp->installEventFilter(this);
    setReference(parent);
    refreshPopup();
}
EPopover::~EPopover()
{
    qApp->removeEventFilter(this);
    disconnect(m_popup->clicked);
    disconnect(m_popup->destroyed);
}
bool EPopover::enterable() const
{
    return m_popup->enterable;
}
bool EPopover::persistent() const
{
    return m_popup->persistent;
}
bool EPopover::rawContent() const
{
    return m_popup->rawContent;
}
bool EPopover::showArrow() const
{
    return m_popup->showArrow;
}
int EPopover::autoClose() const
{
    return m_popup->autoClose;
}
int EPopover::showAfter() const
{
    return m_popup->showAfter;
}
int EPopover::hideAfter() const
{
    return m_popup->hideAfter;
}
qreal EPopover::offset() const
{
    return m_popup->offset;
}
qreal EPopover::arrowOffset() const
{
    return m_popup->arrowOffset;
}
QString EPopover::text() const
{
    return m_popup->text->text();
}
QString EPopover::title() const
{
    return m_popup->title->text();
}
QString EPopover::effect() const
{
    return m_popup->effect;
}
QString EPopover::trigger() const
{
    return m_popup->trigger;
}
QString EPopover::alignment() const
{
    return m_popup->alignment;
}
QString EPopover::placement() const
{
    return m_popup->placement;
}
QString EPopover::effectivePlacement() const
{
    return m_popup->effective;
}
QStringList EPopover::fallbackPlacements() const
{
    return m_popup->fallbacks;
}
QList<int> EPopover::triggerKeys() const
{
    return m_popup->keys;
}
QWidget *EPopover::reference() const
{
    return m_popup->reference;
}
QWidget *EPopover::bodyWidget() const
{
    return m_popup->body;
}
QWidget *EPopover::loadedContent() const
{
    return m_popup->loaded;
}
void EPopover::setEnterable(bool value)
{
    m_popup->enterable = value;
}
void EPopover::setRawContent(bool value)
{
    m_popup->rawContent = value;
    refreshPopup();
}
void EPopover::setShowArrow(bool value)
{
    m_popup->showArrow = value;
    refreshPopup();
}
void EPopover::setOffset(qreal value)
{
    if (qIsFinite(value))
    {
        m_popup->offset = value;
        updatePopper();
    }
}
void EPopover::setArrowOffset(qreal value)
{
    if (qIsFinite(value))
    {
        m_popup->arrowOffset = qMax(0., value);
        update();
    }
}
void EPopover::setAutoClose(int value)
{
    m_popup->autoClose = qMax(0, value);
    if (isVisible())
    {
        m_popup->autoTimer.stop();
        if (autoClose())
            m_popup->autoTimer.start(autoClose());
    }
}
void EPopover::setShowAfter(int value)
{
    m_popup->showAfter = qMax(0, value);
}
void EPopover::setHideAfter(int value)
{
    m_popup->hideAfter = qMax(0, value);
}
void EPopover::setText(const QString &value)
{
    m_popup->text->setText(value);
    refreshPopup();
}
void EPopover::setTitle(const QString &value)
{
    m_popup->title->setText(value);
    refreshPopup();
}
void EPopover::setEffect(const QString &value)
{
    m_popup->effect = value == "dark" ? "dark" : "light";
    refreshPopup();
}
void EPopover::setTrigger(const QString &value)
{
    if (QStringList{"click", "hover", "focus", "contextmenu", "manual"}.contains(value))
        m_popup->trigger = value;
}
void EPopover::setAlignment(const QString &value)
{
    m_popup->alignment = value == "start" || value == "end" ? value : "center";
    updatePopper();
}
void EPopover::setPlacement(const QString &value)
{
    const auto normalized = value == "top-left"       ? QString("top-start")
                            : value == "top-right"    ? QString("top-end")
                            : value == "bottom-left"  ? QString("bottom-start")
                            : value == "bottom-right" ? QString("bottom-end")
                                                      : value;
    if (QStringList{"top",
                    "bottom",
                    "left",
                    "right",
                    "top-start",
                    "top-end",
                    "bottom-start",
                    "bottom-end",
                    "left-start",
                    "left-end",
                    "right-start",
                    "right-end"}
            .contains(normalized))
    {
        m_popup->placement = normalized;
        updatePopper();
    }
}
void EPopover::setFallbackPlacements(const QStringList &values)
{
    m_popup->fallbacks = values;
    updatePopper();
}
void EPopover::setTriggerKeys(const QList<int> &values)
{
    m_popup->keys = values;
}
void EPopover::setCompact(bool value)
{
    m_popup->compact = value;
    setAttribute(Qt::WA_ShowWithoutActivating, value);
    refreshPopup();
}
void EPopover::setPopupTextColor(const QColor &value)
{
    m_popup->textColor = value;
    refreshPopup();
}
void EPopover::setPopupBackgroundColor(const QColor &value)
{
    m_popup->backgroundColor = value;
    update();
}
void EPopover::setPersistent(bool value)
{
    if (m_popup->persistent == value)
        return;
    m_popup->persistent = value;
    if (value)
        ensureContent();
    else if (!isVisible() && m_popup->loaded)
    {
        delete m_popup->loaded;
    }
}
void EPopover::setReference(QWidget *value)
{
    if (value == this || value && isAncestorOf(value) || value == reference())
        return;
    disconnect(m_popup->clicked);
    disconnect(m_popup->destroyed);
    m_popup->reference        = value;
    m_popup->referenceHovered = false;
    if (value)
    {
        value->setAttribute(Qt::WA_Hover);
        if (auto *button = qobject_cast<QAbstractButton *>(value))
            m_popup->clicked = connect(button,
                                       &QAbstractButton::clicked,
                                       this,
                                       [this]
                                       {
                                           if (trigger() == "click")
                                               toggle();
                                       });
        m_popup->destroyed = connect(value,
                                     &QObject::destroyed,
                                     this,
                                     [this]
                                     {
                                         m_popup->reference.clear();
                                         hide();
                                     });
    }
    hide();
}
void EPopover::setContent(QWidget *value)
{
    if (!value || value == this || value->isAncestorOf(this) || m_popup->custom.contains(value))
        return;
    m_popup->custom.append(value);
    m_popup->body->layout()->addWidget(value);
    refreshPopup();
}
void EPopover::setContentFactory(std::function<QWidget *(QWidget *)> factory)
{
    ++m_popup->revision;
    m_popup->factory = std::move(factory);
    if (m_popup->loaded)
        delete m_popup->loaded;
    QPointer<EPopover> guard(this);
    if (persistent() || isVisible())
        ensureContent();
    if (guard)
        refreshPopup();
}
bool EPopover::hasContent() const
{
    if (m_popup->factory || !text().trimmed().isEmpty() || !title().trimmed().isEmpty())
        return true;
    for (const auto &widget : m_popup->custom)
        if (widget)
            return true;
    return false;
}
bool EPopover::referenceAvailable() const
{
    return !reference() || reference()->isEnabled() && reference()->isVisible();
}
bool EPopover::ensureContent()
{
    if (!m_popup->factory || m_popup->loaded || m_popup->creating)
        return bool(m_popup->loaded);
    QPointer<EPopover> guard(this);
    const auto revision = m_popup->revision;
    const auto factory  = m_popup->factory;
    m_popup->creating   = true;
    QWidget *created    = nullptr;
    try
    {
        created = factory(m_popup->body);
    }
    catch (...)
    {
        if (guard)
        {
            m_popup->creating = false;
            emit loadFailed(tr("Popover content factory failed"));
        }
        return false;
    }
    QPointer<QWidget> content(created);
    if (!guard)
        return false;
    m_popup->creating = false;
    if (revision != m_popup->revision || !created || created == this || created->isAncestorOf(this))
    {
        if (created && created != this && !created->isAncestorOf(this))
            delete created;
        emit loadFailed(tr("Invalid popover content"));
        return false;
    }
    m_popup->loaded = content;
    m_popup->body->layout()->addWidget(content);
    content->show();
    refreshPopup();
    return true;
}
bool EPopover::show()
{
    if (!isEnabled() || !hasContent() || !referenceAvailable())
        return false;
    m_popup->hideTimer.stop();
    if (showAfter() > 0)
        m_popup->showTimer.start(showAfter());
    else
        showNow();
    return true;
}
void EPopover::open()
{
    show();
}
void EPopover::openAt(QWidget *anchor)
{
    setReference(anchor);
    show();
}
bool EPopover::toggle()
{
    if (isVisible())
    {
        hide();
        return true;
    }
    return show();
}
bool EPopover::close()
{
    hide();
    return true;
}
void EPopover::hide()
{
    m_popup->showTimer.stop();
    m_popup->hideTimer.stop();
    m_popup->autoTimer.stop();
    QDialog::hide();
}
void EPopover::showNow()
{
    if (!isEnabled() || !hasContent() || !referenceAvailable())
        return;
    QPointer<EPopover> guard(this);
    ensureContent();
    if (!guard || !hasContent() || !referenceAvailable())
        return;
    refreshPopup();
    resize(sizeHint());
    updatePopper();
    QDialog::show();
}
void EPopover::scheduleHide()
{
    m_popup->hideTimer.start(hideAfter());
}
QSize EPopover::sizeHint() const
{
    if (!m_popup->compact)
    {
        const int width = qMax(240, minimumWidth());
        auto *column    = qobject_cast<QVBoxLayout *>(m_popup->body->layout());
        const int h     = column->heightForWidth(width);
        return QSize(width + (showArrow() ? 12 : 0), qMax(column->minimumSize().height(), h) + (showArrow() ? 12 : 0));
    }
    const auto content = m_popup->loaded ? m_popup->loaded->sizeHint() : m_popup->text->sizeHint();
    const int width    = qMin(340, qMax(20, content.width() + 20));
    const int height   = m_popup->loaded ? content.height() : m_popup->text->heightForWidth(width - 20);
    return QSize(width + (showArrow() ? 12 : 0), qMax(14, height) + 12 + (showArrow() ? 12 : 0));
}
void EPopover::refreshPopup()
{
    QPointer<EPopover> guard(this);
    const auto colors  = EControlStyle::tokens();
    const bool inverse = effect() == "dark";
    const auto primary = m_popup->textColor.isValid() ? m_popup->textColor
                         : m_popup->compact && inverse
                             ? ETheme::instance()->dark() ? QColor("#303133") : QColor("#ebeef5")
                         : inverse ? colors.surface
                                   : colors.textPrimary;
    const auto regular = m_popup->textColor.isValid() ? m_popup->textColor
                         : m_popup->compact && inverse
                             ? ETheme::instance()->dark() ? QColor("#303133") : QColor("#ebeef5")
                         : m_popup->compact ? colors.textPrimary
                         : inverse          ? colors.surface
                                            : colors.textRegular;
    auto titleFont     = EControlStyle::font(16, true);
    titleFont.setPixelSize(16);
    m_popup->title->setFont(titleFont);
    m_popup->title->setTextFormat(rawContent() ? Qt::RichText : Qt::PlainText);
    m_popup->title->setVisible(!title().isEmpty());
    m_popup->title->setStyleSheet(QString("color:%1;background:transparent;border:0;").arg(primary.name()));
    m_popup->text->setFont(EControlStyle::font(m_popup->compact ? 0 : 1));
    m_popup->text->setTextFormat(rawContent() ? Qt::RichText : Qt::PlainText);
    m_popup->text->setVisible(!text().isEmpty() && !(m_popup->compact && m_popup->factory));
    m_popup->text->setStyleSheet(QString("color:%1;background:transparent;border:0;").arg(regular.name()));
    static_cast<EText *>(m_popup->text)->setColor(regular);
    m_popup->body->layout()->setContentsMargins(
        m_popup->compact ? 10 : 16, m_popup->compact ? 6 : 16, m_popup->compact ? 10 : 16, m_popup->compact ? 6 : 16);
    layout()->setContentsMargins(showArrow() ? 6 : 0, showArrow() ? 6 : 0, showArrow() ? 6 : 0, showArrow() ? 6 : 0);
    if (!hasContent())
        hide();
    if (!guard)
        return;
    if (isVisible())
    {
        resize(sizeHint());
        updatePopper();
    }
    updateGeometry();
    update();
}
void EPopover::updatePopper()
{
    if (!m_popup->body)
        return;
    auto *anchor = reference() ? reference() : parentWidget();
    if (!anchor)
        return;
    const auto layoutArea   = anchor->property("euiPopupAnchorRect").toRectF();
    const bool layoutAnchor = layoutArea.isValid() && anchor->parentWidget();
    const QPointF origin = layoutAnchor ? QPointF(anchor->parentWidget()->mapToGlobal(QPoint())) + layoutArea.topLeft()
                                        : QPointF(anchor->mapToGlobal(QPoint()));
    const QSizeF anchorSize = layoutAnchor ? layoutArea.size() : QSizeF(anchor->size());
    const auto *screen      = QGuiApplication::screenAt(anchor->mapToGlobal(anchor->rect().center()));
    auto *owner             = anchor->window();
    const auto bounds       = owner    ? QRect(owner->mapToGlobal(QPoint()), owner->size()).adjusted(8, 8, -8, -8)
                              : screen ? screen->availableGeometry().adjusted(8, 8, -8, -8)
                                       : QRect(0, 0, 1920, 1080);
    const int inset         = showArrow() ? 6 : 0;
    const auto distance     = qRound(offset()) + inset;
    const int width         = this->width() - 2 * inset;
    const int height        = this->height() - 2 * inset;
    const auto coordinates  = [&](const QString &name)
    {
        const auto side     = name.section('-', 0, 0);
        const bool vertical = side == "top" || side == "bottom";
        const bool start    = name.endsWith("-start") || name.endsWith("-left");
        const bool end      = name.endsWith("-end") || name.endsWith("-right");
        return QPointF(origin) + QPointF(vertical         ? start ? 0
                                                            : end ? anchorSize.width() - width
                                                                  : (anchorSize.width() - width) / 2.
                                         : side == "left" ? -width - distance
                                                          : anchorSize.width() + distance,
                                         vertical ? side == "top" ? -height - distance : anchorSize.height() + distance
                                         : start || alignment() == "start" ? 0
                                         : end || alignment() == "end"     ? anchorSize.height() - height
                                                                           : (anchorSize.height() - height) / 2.);
    };
    QString chosen = placement();
    QPointF point  = coordinates(chosen);
    for (const auto &candidate : QStringList{placement()} + fallbackPlacements())
    {
        const auto position = coordinates(candidate);
        if (QRectF(bounds).contains(QRectF(position, QSize(width, height))))
        {
            chosen = candidate;
            point  = position;
            break;
        }
    }
    m_popup->effective = chosen;
    point.setX(qBound(qreal(bounds.left()), point.x(), qreal(qMax(bounds.left(), bounds.right() - width + 1))));
    point.setY(qBound(qreal(bounds.top()), point.y(), qreal(qMax(bounds.top(), bounds.bottom() - height + 1))));
    const QPoint rounded(qRound(point.x()), qRound(point.y()));
    m_popup->arrowTranslation = point - rounded;
    m_popup->text->setProperty("euiTextOffsetX", qRound(m_popup->arrowTranslation.x() + .5) - qRound(.5));
    move(rounded - QPoint(inset, inset));
    update();
}
void EPopover::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    if (m_popup->session)
        return;
    m_popup->session = true;
    if (autoClose() > 0)
        m_popup->autoTimer.start(autoClose());
    const auto revision = ++m_popup->revision;
    QTimer::singleShot(0,
                       this,
                       [this, revision]
                       {
                           if (isVisible() && revision == m_popup->revision)
                               emit opened();
                       });
}
void EPopover::hideEvent(QHideEvent *event)
{
    QDialog::hideEvent(event);
    if (!m_popup->session)
        return;
    m_popup->session = false;
    m_popup->showTimer.stop();
    m_popup->hideTimer.stop();
    m_popup->autoTimer.stop();
    if (!persistent() && m_popup->loaded)
        delete m_popup->loaded;
    ++m_popup->revision;
    QTimer::singleShot(0, this, [this] { emit closed(); });
}
void EPopover::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const auto tokens = EControlStyle::tokens();
    const auto color  = m_popup->backgroundColor.isValid() ? m_popup->backgroundColor
                        : m_popup->compact && effect() == "dark"
                            ? ETheme::instance()->dark() ? QColor("#ffffff") : QColor("#141414")
                        : effect() == "dark" ? tokens.textPrimary
                                             : tokens.surface;
    const QRectF box =
        rect().adjusted(showArrow() ? 6 : 0, showArrow() ? 6 : 0, showArrow() ? -6 : 0, showArrow() ? -6 : 0);
    EControlStyle::drawSurface(painter, box, 4, color, m_popup->compact ? QColor() : tokens.border);
    painter.save();
    painter.translate(m_popup->body->pos());
    EControlStyle::drawTextOverflow(painter, static_cast<EText *>(m_popup->text), m_popup->body);
    painter.restore();
    if (!showArrow())
        return;
    const auto side     = effectivePlacement().section('-', 0, 0);
    const bool vertical = side == "top" || side == "bottom";
    qreal center        = vertical ? box.center().x() : box.center().y();
    if (vertical && (effectivePlacement().endsWith("start") || effectivePlacement().endsWith("left")))
        center = qMin(box.center().x(), box.left() + arrowOffset() + (m_popup->compact ? 0 : 6));
    if (vertical && (effectivePlacement().endsWith("end") || effectivePlacement().endsWith("right")))
        center = qMax(box.center().x(), box.right() - arrowOffset() - (m_popup->compact ? 0 : 6));
    QPolygonF arrow;
    if (side == "top")
        arrow << QPointF(center - 6, box.bottom()) << QPointF(center, box.bottom() + 6)
              << QPointF(center + 6, box.bottom());
    else if (side == "bottom")
        arrow << QPointF(center - 6, box.top()) << QPointF(center, box.top() - 6) << QPointF(center + 6, box.top());
    else if (side == "left")
        arrow << QPointF(box.right(), center - 6) << QPointF(box.right() + 6, center)
              << QPointF(box.right(), center + 6);
    else
        arrow << QPointF(box.left(), center - 6) << QPointF(box.left() - 6, center) << QPointF(box.left(), center + 6);
    const auto bounds = arrow.boundingRect();
    QImage image(vertical ? QSize(12, 6) : QSize(6, 12), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter texture(&image);
    texture.setRenderHint(QPainter::Antialiasing);
    texture.setPen(Qt::NoPen);
    texture.setBrush(color);
    texture.drawPolygon(arrow.translated(-bounds.topLeft()));
    texture.end();
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawImage(bounds.translated(m_popup->arrowTranslation), image);
}
bool EPopover::eventFilter(QObject *watched, QEvent *event)
{
    QPointer<EPopover> guard(this);
    auto *widget      = qobject_cast<QWidget *>(watched);
    const bool anchor = widget && widget == reference();
    if (anchor)
    {
        if (event->type() == QEvent::ToolTip && m_popup->compact)
            return true;
        if (event->type() == QEvent::Enter)
        {
            m_popup->referenceHovered = true;
            if (trigger() == "hover")
                show();
        }
        if (event->type() == QEvent::Leave)
        {
            m_popup->referenceHovered = false;
            if (trigger() == "hover")
            {
                m_popup->showTimer.stop();
                scheduleHide();
            }
        }
        if (event->type() == QEvent::FocusIn && trigger() == "focus")
            show();
        if (event->type() == QEvent::FocusOut && trigger() == "focus")
            hide();
        if (event->type() == QEvent::Hide || event->type() == QEvent::EnabledChange && !widget->isEnabled())
            hide();
        if (event->type() == QEvent::Move || event->type() == QEvent::Resize)
            updatePopper();
        if (event->type() == QEvent::MouseButtonRelease)
        {
            auto *mouse = static_cast<QMouseEvent *>(event);
            if (trigger() == "contextmenu" && mouse->button() == Qt::RightButton)
            {
                show();
                return true;
            }
            if (trigger() == "click" && mouse->button() == Qt::LeftButton && !qobject_cast<QAbstractButton *>(widget))
            {
                toggle();
                return true;
            }
        }
        if (event->type() == QEvent::KeyPress && trigger() != "manual")
        {
            auto *key = static_cast<QKeyEvent *>(event);
            if (triggerKeys().contains(key->key()))
            {
                if (!key->isAutoRepeat())
                    toggle();
                return true;
            }
        }
    }
    if (!guard)
        return true;
    if (watched == this)
    {
        if (event->type() == QEvent::Enter)
        {
            m_popup->popupHovered = true;
            if (enterable())
                m_popup->hideTimer.stop();
        }
        if (event->type() == QEvent::Leave)
        {
            m_popup->popupHovered = false;
            if (trigger() == "hover")
                scheduleHide();
        }
        if (event->type() == QEvent::EnabledChange && !isEnabled())
            hide();
    }
    if (!guard)
        return true;
    if (isVisible() && widget)
    {
        if (event->type() == QEvent::KeyPress && static_cast<QKeyEvent *>(event)->key() == Qt::Key_Escape)
        {
            hide();
            return true;
        }
        if (event->type() == QEvent::MouseButtonPress && widget != this && !isAncestorOf(widget) &&
            widget != reference() && !(reference() && reference()->isAncestorOf(widget)))
            hide();
        if (reference() && widget->isAncestorOf(reference()))
        {
            if (event->type() == QEvent::Hide)
                hide();
            else if (event->type() == QEvent::Move || event->type() == QEvent::Resize)
                updatePopper();
        }
    }
    return guard ? QDialog::eventFilter(watched, event) : true;
}
class EPopconfirm::State
{
public:
    EIcon *icon;
    QWidget *row;
    EButton *cancel;
    QWidget *actions;
    EButton *confirm;
    QPointer<QWidget> custom;
    int source = int(EIcons::IconType::CIRCLE_QUESTION);
};
EPopconfirm::EPopconfirm(QWidget *parent) : EPopover(parent), m_actions(new State)
{
    setTitle(EConfigProvider::textFor(this, "ConfirmAction"));
    m_actions->row = new QWidget(this);
    auto *row      = new QHBoxLayout(m_actions->row);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(8);
    m_actions->icon = new EIcon(m_actions->row);
    m_actions->icon->setIconSize(20);
    m_actions->icon->setIconSource(int(EIcons::IconType::CIRCLE_QUESTION));
    m_actions->icon->setColor(EControlStyle::seed(int(EStyle::Warning)));
    m_actions->icon->setProperty("euiTextOffsetY", -1);
    row->addWidget(m_actions->icon);
    m_actions->actions = new QWidget(m_actions->row);
    auto *buttons      = new QHBoxLayout(m_actions->actions);
    buttons->setContentsMargins(0, 0, 0, 0);
    buttons->setSpacing(8);
    buttons->addStretch();
    m_actions->cancel = new EButton(EConfigProvider::textFor(this, "Cancel"), m_actions->actions);
    m_actions->cancel->setObjectName("cancelButton");
    m_actions->cancel->setSize(ESize::Small);
    m_actions->confirm = new EButton(EConfigProvider::textFor(this, "Confirm3"), m_actions->actions);
    m_actions->confirm->setObjectName("confirmButton");
    m_actions->confirm->setSize(ESize::Small);
    m_actions->confirm->setStyleType(EStyle::Primary);
    buttons->addWidget(m_actions->cancel);
    buttons->addWidget(m_actions->confirm);
    row->addWidget(m_actions->actions, 1);
    setContent(m_actions->row);
    connect(m_actions->cancel, &QPushButton::clicked, this, &EPopconfirm::reject);
    connect(m_actions->confirm, &QPushButton::clicked, this, &EPopconfirm::accept);
}
bool EPopconfirm::hideIcon() const
{
    return m_actions->icon->isHidden();
}
int EPopconfirm::iconSource() const
{
    return m_actions->source;
}
QColor EPopconfirm::iconColor() const
{
    return m_actions->icon->color();
}
QString EPopconfirm::cancelText() const
{
    return m_actions->cancel->text();
}
QString EPopconfirm::confirmText() const
{
    return m_actions->confirm->text();
}
bool EPopconfirm::cancelDisabled() const
{
    return !m_actions->cancel->isEnabled();
}
bool EPopconfirm::confirmDisabled() const
{
    return !m_actions->confirm->isEnabled();
}
EStyle EPopconfirm::cancelStyleType() const
{
    return m_actions->cancel->styleType();
}
EStyle EPopconfirm::confirmStyleType() const
{
    return m_actions->confirm->styleType();
}
EButton *EPopconfirm::cancelButton() const
{
    return m_actions->cancel;
}
EButton *EPopconfirm::confirmButton() const
{
    return m_actions->confirm;
}
void EPopconfirm::setHideIcon(bool value)
{
    m_actions->icon->setVisible(!value);
}
void EPopconfirm::setIconSource(int value)
{
    m_actions->source = value;
    m_actions->icon->setIconSource(value);
}
void EPopconfirm::setIconColor(const QColor &value)
{
    m_actions->icon->setColor(value);
}
void EPopconfirm::setCancelText(const QString &value)
{
    m_actions->cancel->setText(value);
}
void EPopconfirm::setConfirmText(const QString &value)
{
    m_actions->confirm->setText(value);
}
void EPopconfirm::setCancelDisabled(bool value)
{
    m_actions->cancel->setEnabled(!value);
}
void EPopconfirm::setConfirmDisabled(bool value)
{
    m_actions->confirm->setEnabled(!value);
}
void EPopconfirm::setCancelStyleType(EStyle value)
{
    m_actions->cancel->setStyleType(value);
}
void EPopconfirm::setConfirmStyleType(EStyle value)
{
    m_actions->confirm->setStyleType(value);
}
void EPopconfirm::setActionsWidget(QWidget *value)
{
    if (value == this || value && value->isAncestorOf(this) || value == m_actions->custom)
        return;
    if (m_actions->custom)
    {
        m_actions->custom->hide();
        m_actions->row->layout()->removeWidget(m_actions->custom);
        m_actions->custom->setParent(this);
    }
    m_actions->custom = value;
    if (value)
    {
        m_actions->row->layout()->addWidget(value);
        value->show();
    }
    refreshActions();
}
void EPopconfirm::refreshActions()
{
    m_actions->actions->setVisible(!m_actions->custom);
    refreshPopup();
}
bool EPopconfirm::tryAccept()
{
    if (!isEnabled() || confirmDisabled())
        return false;
    QPointer<EPopconfirm> guard(this);
    hide();
    if (guard)
        emit confirmed();
    return true;
}
bool EPopconfirm::tryReject()
{
    if (!isEnabled() || cancelDisabled())
        return false;
    QPointer<EPopconfirm> guard(this);
    hide();
    if (guard)
        emit canceled();
    if (guard)
        emit cancelled();
    return true;
}
void EPopconfirm::accept()
{
    tryAccept();
}
void EPopconfirm::reject()
{
    tryReject();
}
EToolTip::EToolTip(QObject *parent) : EPopover(qobject_cast<QWidget *>(parent))
{
    setCompact(true);
    setEffect("dark");
    setPlacement("top");
    setTrigger("hover");
    setShowArrow(true);
    setOffset(4);
    setHideAfter(0);
    if (parent && !qobject_cast<QWidget *>(parent))
        connect(parent, &QObject::destroyed, this, &QObject::deleteLater);
    connect(ETheme::instance(), &ETheme::changed, this, &EToolTip::refreshColors);
    refreshColors();
}
bool EToolTip::focusOnTarget() const
{
    return m_focusOnTarget;
}
EStyle EToolTip::styleType() const
{
    return m_style;
}
QColor EToolTip::textColor() const
{
    return m_textColor;
}
QColor EToolTip::backgroundColor() const
{
    return m_backgroundColor;
}
QWidget *EToolTip::contentRef() const
{
    return loadedContent() ? loadedContent() : bodyWidget();
}
void EToolTip::setFocusOnTarget(bool value)
{
    m_focusOnTarget = value;
}
void EToolTip::setStyleType(EStyle value)
{
    m_style = value;
    refreshColors();
}
void EToolTip::setTextColor(const QColor &value)
{
    m_textColor = value;
    refreshColors();
}
void EToolTip::setBackgroundColor(const QColor &value)
{
    m_backgroundColor = value;
    refreshColors();
}
void EToolTip::refreshColors()
{
    setPopupTextColor(m_textColor.isValid()        ? m_textColor
                      : m_style == EStyle::Default ? QColor()
                                                   : EControlStyle::seed(int(m_style)));
    setPopupBackgroundColor(m_backgroundColor);
}
bool EToolTip::show()
{
    if (focusOnTarget() && reference())
        reference()->setFocus(Qt::OtherFocusReason);
    return EPopover::show();
}
bool EToolTip::showForReference()
{
    return show();
}
void EToolTip::attach(QWidget *target, const QString &text)
{
    if (!target)
        return;
    auto *tip = target->findChild<EToolTip *>("euiAttachedToolTip", Qt::FindDirectChildrenOnly);
    if (!tip)
    {
        tip = new EToolTip(target);
        tip->setObjectName("euiAttachedToolTip");
    }
    target->setToolTip(QString());
    tip->setText(text);
}
void EToolTip::show(QWidget *target, const QString &text)
{
    if (!target)
        return;
    attach(target, text);
    auto *tip = target->findChild<EToolTip *>("euiAttachedToolTip", Qt::FindDirectChildrenOnly);
    if (tip)
        tip->showForReference();
}
}
