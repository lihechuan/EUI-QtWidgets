#include <cmath>
#include <QtMath>
#include <QPainter>
#include <QPainterPath>
#include <QGraphicsEffect>
#include <QVariantAnimation>

#include "EFeedback.h"
#include "../../EIcons.h"
#include "../data/EData.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
int statusIcon(EStyle style)
{
    return int(style == EStyle::Success   ? EIcons::IconType::CIRCLE_CHECK_FILL
               : style == EStyle::Warning ? EIcons::IconType::TRIANGLE_EXCLAMATION_FILL
               : style == EStyle::Danger  ? EIcons::IconType::CIRCLE_XMARK_FILL
                                          : EIcons::IconType::CIRCLE_Info_FILL);
}
class AlertIcon : public QWidget
{
public:
    explicit AlertIcon(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};
AlertIcon::AlertIcon(QWidget *parent) : QWidget(parent)
{
    setFixedSize(20, 20);
}
void AlertIcon::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    EControlStyle::drawIcon(painter, rect(), property("iconSource").toInt(), property("color").value<QColor>(), 20);
}
class AlertDismiss : public ETextButton
{
public:
    explicit AlertDismiss(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *) override;
};
AlertDismiss::AlertDismiss(QWidget *parent) : ETextButton(parent)
{
}
void AlertDismiss::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto colors = EControlStyle::colors(0, true, true, underMouse(), isDown(), isEnabled());
    if (underMouse())
        EControlStyle::drawSurface(painter, rect(), 4, EControlStyle::tokens().surfaceHover);
    painter.translate(0, property("euiTextOffsetY").toReal());
    if (iconSource())
        EControlStyle::drawIcon(
            painter, QRectF((width() - 12) / 2., (height() - 12) / 2., 12, 12), iconSource(), colors.text, 12);
    else
    {
        const int textWidth = EControlStyle::textSize(displayText(), font()).width();
        painter.setFont(font());
        painter.setPen(colors.text);
        EControlStyle::drawText(painter,
                                QRectF(qRound(width() / 2.) - qRound(textWidth / 2.),
                                       -qreal((height() - qCeil(QFontMetricsF(font()).height())) % 2) / 2.,
                                       textWidth,
                                       height()),
                                Qt::AlignCenter,
                                displayText());
    }
}
class LoadingSurface : public QWidget
{
public:
    explicit LoadingSurface(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;

public:
    std::function<void(QPainter &, const QRect &)> draw;
};
LoadingSurface::LoadingSurface(QWidget *parent) : QWidget(parent)
{
}
void LoadingSurface::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    if (draw)
        draw(painter, rect());
}
class LoadingEffect : public QGraphicsEffect
{
public:
    std::function<void(QPainter &)> paint;

protected:
    void draw(QPainter *painter) override;
    QRectF boundingRectFor(const QRectF &rect) const override;
};
void LoadingEffect::draw(QPainter *painter)
{
    if (paint)
        paint(*painter);
}
QRectF LoadingEffect::boundingRectFor(const QRectF &rect) const
{
    const qreal side = std::hypot(rect.width(), rect.height());
    return QRectF(rect.center() - QPointF(side / 2, side / 2), QSizeF(side, side));
}
}
class EAlert::State
{
public:
    EText *title;
    AlertIcon *icon;
    int iconSource = 0;
    bool center    = false;
    QWidget *iconSlot;
    bool closable = true;
    EContainer *column;
    EText *description;
    bool showIcon = true;
    QWidget *titleSlot;
    ETextButton *dismiss;
    QWidget *descriptionSlot;
    EStyle style   = EStyle::Info;
    QString effect = QStringLiteral("light");
};
EAlert::EAlert(QWidget *parent) : EContainer(parent), m_state(new State)
{
    setOrientation(Qt::Horizontal);
    contentLayout()->setContentsMargins(16, 16, 44, 16);
    setSpacing(10);
    m_state->icon            = new AlertIcon(this);
    m_state->iconSlot        = new QWidget(this);
    m_state->titleSlot       = new QWidget(this);
    m_state->descriptionSlot = new QWidget(this);
    for (auto *host : {m_state->iconSlot, m_state->titleSlot, m_state->descriptionSlot})
    {
        auto *box = new QVBoxLayout(host);
        box->setContentsMargins(0, 0, 0, 0);
        host->hide();
    }
    m_state->iconSlot->setFixedSize(20, 20);
    m_state->column = new EContainer(this);
    m_state->column->contentLayout()->setContentsMargins(0, 0, 0, 0);
    m_state->column->setSpacing(6);
    m_state->title = new EText(m_state->column);
    m_state->title->setWordWrap(true);
    m_state->description = new EText(m_state->column);
    m_state->description->setWordWrap(true);
    auto font = EControlStyle::font(0);
    font.setPixelSize(12);
    m_state->description->setFont(font);
    m_state->column->addWidget(m_state->titleSlot);
    m_state->column->addWidget(m_state->title);
    m_state->column->addWidget(m_state->descriptionSlot);
    m_state->column->addWidget(m_state->description);
    addWidget(m_state->column, 1);
    m_state->dismiss = new AlertDismiss(this);
    m_state->dismiss->setIconSource(int(EIcons::IconType::XMARK));
    m_state->dismiss->setIconSize(12);
    m_state->dismiss->setCircle(true);
    m_state->dismiss->setFixedSize(24, 24);
    m_state->dismiss->setAccessibleName(EConfigProvider::textFor(this, "DismissAlert"));
    connect(m_state->dismiss, &QPushButton::clicked, this, [this] { close(); });
    connect(ETheme::instance(), &ETheme::changed, this, &EAlert::refresh);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    refresh();
}
bool EAlert::center() const
{
    return m_state->center;
}
bool EAlert::closable() const
{
    return m_state->closable;
}
bool EAlert::showIcon() const
{
    return m_state->showIcon;
}
int EAlert::iconSource() const
{
    return m_state->iconSource;
}
QString EAlert::title() const
{
    return m_state->title->text();
}
QString EAlert::description() const
{
    return m_state->description->text();
}
QString EAlert::effect() const
{
    return m_state->effect;
}
QString EAlert::closeText() const
{
    return m_state->dismiss->text();
}
EStyle EAlert::styleType() const
{
    return m_state->style;
}
void EAlert::setCenter(bool value)
{
    m_state->center = value;
    refresh();
}
void EAlert::setClosable(bool value)
{
    m_state->closable = value;
    refresh();
}
void EAlert::setShowIcon(bool value)
{
    m_state->showIcon = value;
    refresh();
}
void EAlert::setIconSource(int value)
{
    m_state->iconSource = value;
    refresh();
}
void EAlert::setTitle(const QString &value)
{
    m_state->title->setText(value);
    refresh();
}
void EAlert::setText(const QString &value)
{
    setTitle(value);
}
void EAlert::setDescription(const QString &value)
{
    m_state->description->setText(value);
    refresh();
}
void EAlert::setEffect(const QString &value)
{
    m_state->effect = value;
    refresh();
}
void EAlert::setCloseText(const QString &value)
{
    m_state->dismiss->setText(value);
    m_state->dismiss->setIconSource(value.isEmpty() ? int(EIcons::IconType::XMARK) : 0);
    m_state->dismiss->setFixedWidth(value.isEmpty() ? 24 : m_state->dismiss->sizeHint().width());
    refresh();
}
void EAlert::setSeverity(EStyle value)
{
    setStyleType(value);
}
void EAlert::setStyleType(EStyle value)
{
    m_state->style = value;
    refresh();
}
void EAlert::replaceSlot(QWidget *host, QWidget *widget)
{
    if (widget == this || widget && (widget->isAncestorOf(this) || widget->isAncestorOf(host)))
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
    refresh();
}
void EAlert::setTitleWidget(QWidget *widget)
{
    replaceSlot(m_state->titleSlot, widget);
}
void EAlert::setDescriptionWidget(QWidget *widget)
{
    replaceSlot(m_state->descriptionSlot, widget);
}
void EAlert::setIconWidget(QWidget *widget)
{
    replaceSlot(m_state->iconSlot, widget);
}
bool EAlert::close()
{
    if (!isEnabled() || !closable())
        return false;
    hide();
    emit closed();
    return true;
}
QSize EAlert::sizeHint() const
{
    return QSize(400, heightForWidth(400));
}
bool EAlert::hasHeightForWidth() const
{
    return true;
}
int EAlert::heightForWidth(int width) const
{
    const auto margins  = contentLayout()->contentsMargins();
    const int textWidth = qMax(0, width - margins.left() - margins.right());
    int height          = 0;
    for (auto *host : {m_state->titleSlot,
                       static_cast<QWidget *>(m_state->title),
                       m_state->descriptionSlot,
                       static_cast<QWidget *>(m_state->description)})
        if (!host->isHidden())
        {
            if (height)
                height += 6;
            height += host->hasHeightForWidth() ? host->heightForWidth(textWidth) : host->sizeHint().height();
        }
    return qMax(40, height + 32);
}
void EAlert::refresh()
{
    const bool dark   = effect() == "dark";
    const auto accent = EControlStyle::colors(int(styleType()), !dark, false, false, false, isEnabled()).text;
    m_state->title->setColor(accent);
    auto font = EControlStyle::font(1, !description().isEmpty());
    m_state->title->setFont(font);
    m_state->description->setColor(dark ? accent
                                        : EControlStyle::colors(0, true, false, false, false, isEnabled()).text);
    m_state->title->setAlignment(center() ? Qt::AlignHCenter : Qt::AlignLeft);
    m_state->description->setAlignment(center() ? Qt::AlignHCenter : Qt::AlignLeft);
    const bool titleSlot       = m_state->titleSlot->layout()->count() > 0,
               descriptionSlot = m_state->descriptionSlot->layout()->count() > 0,
               iconSlot        = m_state->iconSlot->layout()->count() > 0;
    m_state->titleSlot->setVisible(titleSlot);
    m_state->descriptionSlot->setVisible(descriptionSlot);
    m_state->iconSlot->setVisible(iconSlot);
    m_state->title->setVisible(!titleSlot && !title().isEmpty());
    m_state->description->setVisible(!descriptionSlot && !description().isEmpty());
    m_state->icon->setVisible(showIcon() && !iconSlot);
    m_state->icon->setProperty("iconSource", iconSource() > 0 ? iconSource() : statusIcon(styleType()));
    m_state->icon->setProperty("color", accent);
    m_state->icon->update();
    m_state->dismiss->setVisible(closable());
    const bool iconVisible = showIcon() || iconSlot;
    contentLayout()->setContentsMargins(
        iconVisible ? 46 : 16, 16, closable() ? qMax(44, m_state->dismiss->sizeHint().width() + 20) : 16, 16);
    const int iconY = qRound((height() - 20) / 2.);
    m_state->icon->move(16, iconY);
    m_state->iconSlot->move(16, iconY);
    const qreal dismissY = qMax(0, (!description().isEmpty() ? 40 : height()) - 24) / 2.;
    m_state->dismiss->move(width() - m_state->dismiss->width() - 10, qRound(dismissY));
    m_state->dismiss->setProperty("euiTextOffsetY", qFloor(dismissY) - qRound(dismissY));
    m_state->dismiss->raise();
    updateGeometry();
    update();
}
void EAlert::changeEvent(QEvent *event)
{
    EContainer::changeEvent(event);
    if (event->type() == QEvent::EnabledChange)
        refresh();
}
void EAlert::resizeEvent(QResizeEvent *event)
{
    EContainer::resizeEvent(event);
    refresh();
}
void EAlert::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto colors = EControlStyle::colors(int(styleType()), effect() != "dark", false, false, false, isEnabled());
    EControlStyle::drawSurface(painter, rect(), 4, colors.background);
    for (auto *text : findChildren<EText *>())
        EControlStyle::drawTextOverflow(painter, text, this);
    if (closable() && !closeText().isEmpty())
    {
        const auto *button  = m_state->dismiss;
        const auto font     = button->font();
        const int textWidth = EControlStyle::textSize(button->displayText(), font).width();
        painter.setClipRegion(QRegion(rect()).subtracted(QRegion(button->geometry())));
        painter.setFont(font);
        painter.setPen(
            EControlStyle::colors(
                int(button->styleType()), true, true, button->underMouse(), button->isDown(), button->isEnabled())
                .text);
        painter.translate(button->pos());
        painter.translate(0, button->property("euiTextOffsetY").toReal());
        EControlStyle::drawText(painter,
                                QRectF((button->width() - textWidth) / 2.,
                                       -qreal((button->height() - qCeil(QFontMetricsF(font).height())) % 2) / 2.,
                                       textWidth,
                                       button->height()),
                                Qt::AlignCenter,
                                button->displayText());
    }
}
class ELoading::State
{
public:
    QUrl svg;
    QString text;
    int angle = 0;
    QPixmap image;
    qreal phase = 0;
    bool lock   = true;
    QColor background;
    EImage *svgLoader;
    EText *defaultText;
    int duration      = 1000;
    qreal lastPhase   = 0;
    bool running      = true;
    int strokeWidth   = 6;
    int sweepAngle    = 180;
    bool clockwise    = true;
    qreal cycleOffset = 0;
    bool material     = false;
    QPointer<QWidget> host;
    bool fullscreen = false;
    bool refreshing = false;
    QVariantAnimation *sweep;
    QPointer<QWidget> target;
    bool showBackground = true;
    QVariantAnimation *rotation;
    QPointer<QWidget> textWidget;
    QColor color = Qt::transparent;
    EStyle style = EStyle::Primary;
    QPointer<QWidget> spinnerWidget;
    QPointer<LoadingSurface> overlay;
    std::function<bool()> beforeClose;
};
ELoading::ELoading(QWidget *parent) : QWidget(parent), m_state(new State)
{
    auto *effect  = new LoadingEffect;
    effect->paint = [this](QPainter &painter) { paintSpinner(painter, rect()); };
    setGraphicsEffect(effect);
    m_state->defaultText = new EText(this);
    m_state->defaultText->setWordWrap(true);
    m_state->defaultText->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    m_state->defaultText->hide();
    m_state->svgLoader = new EImage(this);
    m_state->svgLoader->hide();
    connect(m_state->svgLoader,
            &EImage::statusChanged,
            this,
            [this]
            {
                m_state->image = QPixmap::fromImage(m_state->svgLoader->image());
                refresh();
            });
    m_state->rotation = new QVariantAnimation(this);
    m_state->rotation->setObjectName("loadingRotation");
    m_state->rotation->setStartValue(qreal(0));
    m_state->rotation->setEndValue(qreal(360));
    m_state->rotation->setDuration(duration());
    m_state->rotation->setLoopCount(-1);
    m_state->sweep = new QVariantAnimation(this);
    m_state->sweep->setObjectName("loadingSweep");
    m_state->sweep->setStartValue(qreal(0));
    m_state->sweep->setEndValue(qreal(1));
    m_state->sweep->setDuration(duration());
    m_state->sweep->setLoopCount(-1);
    m_state->sweep->setEasingCurve(QEasingCurve::OutQuad);
    const auto repaint = [this]
    {
        if (m_state->overlay)
            m_state->overlay->update();
        update();
    };
    connect(m_state->rotation,
            &QVariantAnimation::valueChanged,
            this,
            [this, repaint](const QVariant &value)
            {
                m_state->angle = qRound(value.toReal());
                repaint();
            });
    connect(m_state->sweep,
            &QVariantAnimation::valueChanged,
            this,
            [this, repaint](const QVariant &value)
            {
                const qreal phase = value.toReal();
                if (phase < m_state->lastPhase)
                    m_state->cycleOffset = std::fmod(m_state->cycleOffset + (clockwise() ? 255 : -255), 360.);
                m_state->phase     = phase;
                m_state->lastPhase = phase;
                repaint();
            });
    connect(ETheme::instance(), &ETheme::changed, this, &ELoading::refresh);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}
ELoading::~ELoading()
{
    if (m_state->target)
        m_state->target->removeEventFilter(this);
    if (m_state->host)
        m_state->host->removeEventFilter(this);
    delete m_state->overlay;
}
bool ELoading::running() const
{
    return m_state->running;
}
bool ELoading::lock() const
{
    return m_state->lock;
}
bool ELoading::fullscreen() const
{
    return m_state->fullscreen;
}
bool ELoading::material() const
{
    return m_state->material;
}
bool ELoading::clockwise() const
{
    return m_state->clockwise;
}
bool ELoading::showBackground() const
{
    return m_state->showBackground;
}
int ELoading::angle() const
{
    return m_state->angle;
}
int ELoading::duration() const
{
    return m_state->duration;
}
int ELoading::strokeWidth() const
{
    return m_state->strokeWidth;
}
int ELoading::sweepAngle() const
{
    return m_state->sweepAngle;
}
QString ELoading::text() const
{
    return m_state->text;
}
QUrl ELoading::svg() const
{
    return m_state->svg;
}
QColor ELoading::color() const
{
    return m_state->color;
}
QColor ELoading::backgroundColor() const
{
    auto color = m_state->background;
    if (!color.isValid())
    {
        color = ETheme::instance()->background();
        color.setAlphaF(0.8);
    }
    return color;
}
EStyle ELoading::styleType() const
{
    return m_state->style;
}
QWidget *ELoading::target() const
{
    return m_state->target;
}
QWidget *ELoading::overlayWidget() const
{
    return m_state->overlay;
}
QSize ELoading::sizeHint() const
{
    return QSize(32, 32);
}
void ELoading::setRunning(bool value)
{
    m_state->running = value;
    setVisible(value);
    refresh();
}
void ELoading::setLock(bool value)
{
    m_state->lock = value;
    refresh();
}
void ELoading::setFullscreen(bool value)
{
    m_state->fullscreen = value;
    refresh();
}
void ELoading::setMaterial(bool value)
{
    m_state->material = value;
    refresh();
}
void ELoading::setClockwise(bool value)
{
    if (m_state->clockwise == value)
        return;
    m_state->clockwise = value;
    m_state->rotation->stop();
    refresh();
}
void ELoading::setShowBackground(bool value)
{
    m_state->showBackground = value;
    refresh();
}
void ELoading::setDuration(int value)
{
    m_state->duration = qMax(1, value);
    m_state->rotation->setDuration(duration());
    m_state->sweep->setDuration(duration());
}
void ELoading::setStrokeWidth(int value)
{
    m_state->strokeWidth = qMax(0, value);
    refresh();
}
void ELoading::setSweepAngle(int value)
{
    m_state->sweepAngle = qBound(0, value, 270);
    refresh();
}
void ELoading::setText(const QString &value)
{
    m_state->text = value;
    refresh();
}
void ELoading::setColor(const QColor &value)
{
    m_state->color = value;
    update();
    if (m_state->overlay)
        m_state->overlay->update();
}
void ELoading::setBackgroundColor(const QColor &value)
{
    m_state->background = value;
    refresh();
}
void ELoading::setStyleType(EStyle value)
{
    m_state->style = value;
    refresh();
}
void ELoading::setSvg(const QUrl &value)
{
    m_state->svg = value;
    m_state->svgLoader->setSource(value.toString());
    m_state->image = QPixmap::fromImage(m_state->svgLoader->image());
    refresh();
}
void ELoading::setTarget(QWidget *target)
{
    if (target == this || target && isAncestorOf(target))
        return;
    if (m_state->target)
    {
        m_state->target->removeEventFilter(this);
        disconnect(m_state->target, nullptr, this, nullptr);
    }
    m_state->target = target;
    if (target)
    {
        target->installEventFilter(this);
        connect(target,
                &QObject::destroyed,
                this,
                [this]
                {
                    m_state->target.clear();
                    m_state->defaultText->setParent(this);
                    delete m_state->overlay;
                    m_state->host.clear();
                    m_state->running = false;
                    hide();
                });
    }
    refresh();
}
void ELoading::setTextWidget(QWidget *widget)
{
    if (widget == this || widget && widget->isAncestorOf(this))
        return;
    if (m_state->textWidget && m_state->textWidget != widget)
    {
        m_state->textWidget->hide();
        m_state->textWidget->setParent(this);
    }
    m_state->textWidget = widget;
    refresh();
}
void ELoading::setSpinnerWidget(QWidget *widget)
{
    if (widget == this || widget && widget->isAncestorOf(this))
        return;
    if (m_state->spinnerWidget && m_state->spinnerWidget != widget)
    {
        m_state->spinnerWidget->hide();
        m_state->spinnerWidget->setParent(this);
    }
    m_state->spinnerWidget = widget;
    refresh();
}
void ELoading::setBeforeClose(std::function<bool()> handler)
{
    m_state->beforeClose = std::move(handler);
}
bool ELoading::close()
{
    const auto handler = m_state->beforeClose;
    QPointer<ELoading> guard(this);
    try
    {
        if (handler && !handler())
        {
            if (guard)
                emit closeRejected();
            return false;
        }
    }
    catch (...)
    {
        if (guard)
            emit closeRejected();
        return false;
    }
    if (!guard)
        return true;
    setRunning(false);
    emit closed();
    return true;
}
void ELoading::refresh()
{
    if (m_state->refreshing)
        return;
    m_state->refreshing = true;
    auto *host          = fullscreen() ? (parentWidget() ? window() : nullptr) : target();
    if (host != m_state->host)
    {
        if (m_state->host)
            m_state->host->removeEventFilter(this);
        if (m_state->spinnerWidget)
            m_state->spinnerWidget->setParent(this);
        if (m_state->textWidget)
            m_state->textWidget->setParent(this);
        m_state->defaultText->setParent(this);
        delete m_state->overlay;
        m_state->host = host;
        if (host)
        {
            host->installEventFilter(this);
            m_state->overlay = new LoadingSurface(host);
            m_state->overlay->installEventFilter(this);
            m_state->overlay->draw = [this](QPainter &painter, const QRect &rect)
            {
                painter.fillRect(rect, backgroundColor());
                const qreal y = rect.height() / 2. - 16 - (text().isEmpty() ? 0 : 12);
                paintSpinner(painter, QRectF(rect.width() / 2. - 16, y, 32, 32));
            };
        }
    }
    if (m_state->overlay)
    {
        m_state->overlay->setGeometry(host->rect());
        m_state->overlay->setAttribute(Qt::WA_TransparentForMouseEvents, !lock());
        m_state->overlay->setVisible(running() && isVisible() && host->isVisible());
        if (m_state->overlay->isVisible())
            m_state->overlay->raise();
        m_state->overlay->update();
    }
    auto *parent    = m_state->overlay ? static_cast<QWidget *>(m_state->overlay.data()) : this;
    const auto area = parent->rect();
    auto *label     = m_state->defaultText;
    label->setParent(parent);
    label->setText(text());
    label->setColor(EControlStyle::tokens().textRegular);
    const qreal textY = area.height() / 2. + 28;
    label->setGeometry(0, qRound(textY), area.width(), label->heightForWidth(area.width()));
    label->setProperty("euiTextOffsetY", textY - qRound(textY));
    label->setVisible(running() && isVisible() && m_state->overlay && !m_state->textWidget);
    if (m_state->spinnerWidget)
    {
        m_state->spinnerWidget->setParent(parent);
        m_state->spinnerWidget->setGeometry(
            m_state->overlay
                ? QRect((area.width() - 32) / 2, (area.height() - 32) / 2 - (text().isEmpty() ? 0 : 12), 32, 32)
                : area);
        m_state->spinnerWidget->setVisible(running() && isVisible());
    }
    if (m_state->textWidget)
    {
        m_state->textWidget->setParent(parent);
        m_state->textWidget->setGeometry(
            0, area.height() / 2 + 28, area.width(), m_state->textWidget->sizeHint().height());
        m_state->textWidget->setVisible(running() && isVisible() && m_state->overlay);
    }
    const bool animate = running() && isVisible();
    if (auto *effect = dynamic_cast<LoadingEffect *>(graphicsEffect()))
        effect->setEnabled(!m_state->overlay && !m_state->spinnerWidget);
    if (animate && m_state->rotation->state() == QAbstractAnimation::Stopped)
    {
        m_state->rotation->setStartValue(qreal(angle()));
        m_state->rotation->setEndValue(qreal(angle() + (clockwise() ? 360 : -360)));
        m_state->rotation->start();
    }
    else if (!animate)
        m_state->rotation->stop();
    if (animate && material() && m_state->sweep->state() == QAbstractAnimation::Stopped)
        m_state->sweep->start();
    else if (!animate || !material())
        m_state->sweep->stop();
    m_state->refreshing = false;
    update();
}
void ELoading::paintSpinner(QPainter &painter, const QRectF &area)
{
    if (m_state->spinnerWidget)
        return;
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.translate(QRectF(area).center());
    painter.rotate(angle());
    if (!svg().isEmpty())
    {
        painter.setRenderHint(QPainter::Antialiasing, false);
        if (!m_state->image.isNull())
        {
            const auto size = m_state->image.size().scaled(area.size().toSize(), Qt::KeepAspectRatio);
            painter.drawPixmap(QRectF(-size.width() / 2., -size.height() / 2., size.width(), size.height()),
                               m_state->image,
                               QRectF(m_state->image.rect()));
        }
        painter.restore();
        return;
    }
    QImage canvas((area.size() * painter.device()->devicePixelRatioF()).toSize(), QImage::Format_ARGB32_Premultiplied);
    canvas.setDevicePixelRatio(painter.device()->devicePixelRatioF());
    canvas.fill(Qt::transparent);
    {
        QPainter ringPainter(&canvas);
        ringPainter.setRenderHint(QPainter::Antialiasing);
        const qreal radius = qMax(qreal(0), qMin(area.width(), area.height()) / 2. - strokeWidth() / 2.);
        const QRectF ring(area.width() / 2. - radius, area.height() / 2. - radius, radius * 2, radius * 2);
        const auto drawArc = [&](qreal start, qreal sweep, const QColor &color)
        {
            QPainterPath path;
            path.arcMoveTo(ring, -start);
            path.arcTo(ring, -start, -sweep);
            ringPainter.setPen(QPen(color, strokeWidth(), Qt::SolidLine, Qt::RoundCap));
            ringPainter.drawPath(path);
        };
        if (showBackground())
            drawArc(0,
                    360,
                    EControlStyle::mix(ETheme::instance()->dark() ? QColor("#ffffff") : QColor("#141414"),
                                       ETheme::instance()->background(),
                                       .9));
        const auto color = EControlStyle::colors(int(styleType()),
                                                 false,
                                                 false,
                                                 false,
                                                 false,
                                                 isEnabled(),
                                                 this->color().alpha() ? this->color() : QColor())
                               .background;
        qreal start = -90, sweep = sweepAngle();
        const int direction = clockwise() ? 1 : -1;
        if (material())
        {
            const qreal phase = m_state->phase;
            const qreal t     = phase <= .5 ? phase * 2 : (phase - .5) * 2;
            sweep             = phase <= .5 ? 15 + 255 * t : 270 - 255 * t;
            start += m_state->cycleOffset + direction * (phase <= .5 ? 0 : 255 * t);
        }
        drawArc(start, direction * sweep, color);
    }
    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.drawPixmap(QRectF(-area.width() / 2., -area.height() / 2., area.width(), area.height()),
                       QPixmap::fromImage(canvas),
                       QRectF(QPointF(), canvas.size()));
    painter.restore();
}
void ELoading::paintEvent(QPaintEvent *)
{
    if (!m_state->overlay)
    {
        QPainter painter(this);
        paintSpinner(painter, rect());
    }
}
bool ELoading::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (m_state && (event->type() == QEvent::Show || event->type() == QEvent::Hide || event->type() == QEvent::Resize ||
                    event->type() == QEvent::ParentChange || event->type() == QEvent::EnabledChange))
        refresh();
    return result;
}
bool ELoading::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_state->host &&
        (event->type() == QEvent::Resize || event->type() == QEvent::Show || event->type() == QEvent::Hide))
        refresh();
    if (watched == m_state->overlay && lock() &&
        (event->type() == QEvent::Wheel || event->type() == QEvent::MouseButtonPress ||
         event->type() == QEvent::MouseButtonRelease))
        return true;
    return QWidget::eventFilter(watched, event);
}
}
