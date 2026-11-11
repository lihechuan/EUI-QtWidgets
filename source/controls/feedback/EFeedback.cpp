#include <QUuid>
#include <cmath>
#include <QEvent>
#include <QTimer>
#include <QScreen>
#include <QPainter>
#include <QPicture>
#include <QMouseEvent>
#include <QApplication>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QParallelAnimationGroup>
#include <QAbstractTextDocumentLayout>

#include "EFeedback.h"
#include "../data/EData.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class ToastCard;
QList<QPointer<ToastCard>> cards;
class ToastMotion : public QPropertyAnimation
{
public:
    explicit ToastMotion(QWidget *target);

    void configure(int horizontal, int vertical, QEasingCurve::Type curve);

protected:
    QVariant interpolated(const QVariant &from, const QVariant &to, qreal progress) const override;

private:
    int m_vertical = 0;
    QEasingCurve m_curve;
    int m_horizontal = 0;
};
ToastMotion::ToastMotion(QWidget *target) : QPropertyAnimation(target, "pos", target)
{
}
void ToastMotion::configure(int horizontal, int vertical, QEasingCurve::Type curve)
{
    m_vertical   = vertical;
    m_horizontal = horizontal;
    m_curve      = QEasingCurve(curve);
    setDuration(qMax(horizontal, vertical));
    setEasingCurve(QEasingCurve::Linear);
}
QVariant ToastMotion::interpolated(const QVariant &from, const QVariant &to, qreal) const
{
    const auto start = from.toPoint();
    const auto end   = to.toPoint();
    const qreal x    = m_curve.valueForProgress(m_horizontal > 0 ? qMin(1., currentTime() / qreal(m_horizontal)) : 1);
    const qreal y    = m_curve.valueForProgress(m_vertical > 0 ? qMin(1., currentTime() / qreal(m_vertical)) : 1);
    return QPoint(qRound(start.x() + (end.x() - start.x()) * x), qRound(start.y() + (end.y() - start.y()) * y));
}
class ToastBadge : public QWidget
{
public:
    explicit ToastBadge(QWidget *parent);

    bool isActive() const;
    void configure(int repeats, const QColor &foreground, const QColor &background);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QColor m_color;
    QString m_text;
    QColor m_background;
    bool m_active = false;
};
ToastBadge::ToastBadge(QWidget *parent) : QWidget(parent)
{
    auto labelFont = EControlStyle::font(1);
    labelFont.setPixelSize(11);
    setFont(labelFont);
    hide();
}
bool ToastBadge::isActive() const
{
    return m_active;
}
void ToastBadge::configure(int repeats, const QColor &foreground, const QColor &background)
{
    m_text       = QString::number(repeats);
    m_color      = QColor::fromRgba(background.rgba());
    m_background = foreground;
    resize(EControlStyle::textSize(m_text, font()).width() + 10, 18);
    m_active = repeats > 1;
    update();
}
void ToastBadge::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    EControlStyle::drawSurface(painter, rect(), 8, m_background);
    painter.setPen(m_color);
    EControlStyle::drawCenteredText(painter, rect(), m_text);
}
class ToastButtonEffect : public QGraphicsEffect
{
public:
    explicit ToastButtonEffect(QObject *parent);

    bool suppressed = false;

protected:
    void draw(QPainter *painter) override;
};
ToastButtonEffect::ToastButtonEffect(QObject *parent) : QGraphicsEffect(parent)
{
}
void ToastButtonEffect::draw(QPainter *painter)
{
    if (!suppressed)
        drawSource(painter);
}
class ToastOpacityEffect : public QGraphicsOpacityEffect
{
public:
    explicit ToastOpacityEffect(QObject *parent);

    void setBadge(ToastBadge *badge);
    void setOffset(const QPointF &offset);
    void setProgress(EProgress *progress);

protected:
    void draw(QPainter *painter) override;
    QRectF boundingRectFor(const QRectF &rect) const override;

private:
    QPointF m_offset;
    QPointer<ToastBadge> m_badge;
    QPointer<EProgress> m_progress;
};
ToastOpacityEffect::ToastOpacityEffect(QObject *parent) : QGraphicsOpacityEffect(parent)
{
}
void ToastOpacityEffect::setOffset(const QPointF &offset)
{
    m_offset = offset;
    if (m_badge)
    {
        m_badge->setVisible(m_badge->isActive() && qFuzzyIsNull(offset.x()));
        if (auto *dismiss = m_badge->parentWidget()->findChild<ETextButton *>("toastCloseButton"))
            dismiss->graphicsEffect()->setEnabled(m_badge->isActive() && !qFuzzyIsNull(offset.x()));
    }
    update();
}
void ToastOpacityEffect::setBadge(ToastBadge *badge)
{
    m_badge = badge;
    if (m_badge)
    {
        m_badge->setVisible(m_badge->isActive() && qFuzzyIsNull(m_offset.x()));
        if (auto *dismiss = m_badge->parentWidget()->findChild<ETextButton *>("toastCloseButton"))
            dismiss->graphicsEffect()->setEnabled(m_badge->isActive() && !qFuzzyIsNull(m_offset.x()));
    }
    updateBoundingRect();
    update();
}
void ToastOpacityEffect::setProgress(EProgress *progress)
{
    m_progress = progress;
    updateBoundingRect();
    update();
}
QRectF ToastOpacityEffect::boundingRectFor(const QRectF &rect) const
{
    auto bounds =
        m_badge && m_badge->isActive() ? rect.united(QRectF(m_badge->geometry()).translated(rect.topLeft())) : rect;
    if (m_progress && !m_progress->isHidden() && m_progress->isTextVisible())
    {
        auto font = EControlStyle::font(1);
        font.setPixelSize(13);
        const int overflow = (qMax(0, QFontMetrics(font).height() - m_progress->height()) + 1) / 2;
        bounds             = bounds.united(
            QRectF(m_progress->geometry().adjusted(0, -overflow, 0, overflow)).translated(rect.topLeft()));
    }
    return bounds;
}
void ToastOpacityEffect::draw(QPainter *painter)
{
    painter->save();
    painter->translate(m_offset);
    painter->setOpacity(opacity());
    const bool badgeVisible = m_badge && m_badge->isActive();
    auto *dismiss           = badgeVisible && m_badge->isHidden()
                                  ? m_badge->parentWidget()->findChild<ETextButton *>("toastCloseButton")
                                  : nullptr;
    auto *dismissEffect     = dismiss ? static_cast<ToastButtonEffect *>(dismiss->graphicsEffect()) : nullptr;
    if (dismissEffect)
        dismissEffect->suppressed = true;
    if (m_progress && m_progress->isVisible() || badgeVisible && qFuzzyIsNull(m_offset.x()))
    {
        // 原生缓存保留子控件的系统裁剪，避免录制后重复合成溢出的内容。
        QPoint origin;
        const auto pixmap = sourcePixmap(Qt::LogicalCoordinates, &origin, QGraphicsEffect::NoPad);
        painter->drawPixmap(origin, pixmap);
    }
    else
    {
        QPicture picture;
        QPainter recording(&picture);
        drawSource(&recording);
        recording.end();
        painter->drawPicture(0, 0, picture);
    }
    if (dismissEffect)
        dismissEffect->suppressed = false;
    if (badgeVisible)
    {
        painter->save();
        if (m_badge->isVisible())
            painter->setClipRegion(
                QRegion(boundingRect().toAlignedRect()).subtracted(QRegion(sourceBoundingRect().toAlignedRect())));
        painter->translate(m_badge->pos());
        m_badge->render(painter, QPoint(), QRegion(), QWidget::DrawChildren);
        painter->restore();
    }
    if (dismiss && dismiss->isVisible())
    {
        painter->save();
        painter->translate(dismiss->pos());
        dismiss->render(painter, QPoint(), QRegion(), QWidget::DrawChildren);
        painter->restore();
    }
    painter->setClipRegion(
        QRegion(boundingRect().toAlignedRect()).subtracted(QRegion(sourceBoundingRect().toAlignedRect())));
    if (m_progress)
        m_progress->drawOverflow(*painter, m_progress->parentWidget());
    painter->restore();
}
int toastIcon(EStyle style, bool notification)
{
    return int(style == EStyle::Success                 ? EIcons::IconType::CIRCLE_CHECK_FILL
               : style == EStyle::Warning               ? EIcons::IconType::TRIANGLE_EXCLAMATION_FILL
               : style == EStyle::Danger                ? EIcons::IconType::CIRCLE_XMARK_FILL
               : style == EStyle::Info || !notification ? EIcons::IconType::CIRCLE_Info_FILL
                                                        : EIcons::IconType::BELL);
}
QColor customColor(const QVariantMap &options, const QString &key, const QColor &fallback)
{
    const auto value = options.value(key).value<QColor>();
    return value.isValid() && value.alpha() > 0 ? value : fallback;
}
class ToastCard : public QWidget
{
public:
    ~ToastCard() override;
    ToastCard(QWidget *parent, const QVariantMap &options, bool notification);

    void refresh();
    void startClose();
    void restartTimer();
    QSize sizeHint() const override;
    void setOffset(const QPointF &offset);
    void place(const QPoint &position, bool entering);

    QVariantMap options;
    bool closing = false;
    bool hovered = false;
    QPointer<QWidget> custom;
    bool notification = false;
    std::function<void()> onClick;
    std::function<void()> onClose;

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void layoutContent();

    QTimer m_timer;
    QLabel *m_title;
    ToastBadge *m_badge;
    EProgress *m_progress;
    ECopyableText *m_text;
    ETextButton *m_dismiss;
    QPoint m_pressPosition;
    bool m_entering     = false;
    bool m_childRelease = false;
    QPropertyAnimation *m_opacity;
    QVariantAnimation *m_countdown;
    QPropertyAnimation *m_position;
    QGraphicsOpacityEffect *m_effect;
};
ToastCard::ToastCard(QWidget *parent, const QVariantMap &values, bool isNotification)
    : QWidget(parent, parent ? Qt::Widget : Qt::Tool | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint),
      options(values), notification(isNotification), m_title(new EText(this)), m_badge(new ToastBadge(this)),
      m_progress(isNotification ? new EProgress(this) : nullptr), m_text(new ECopyableText(this)),
      m_dismiss(new ETextButton(this)), m_opacity(new QPropertyAnimation(this)),
      m_countdown(new QVariantAnimation(this)), m_position(new ToastMotion(this)),
      m_effect(new ToastOpacityEffect(this))
{
    setAttribute(Qt::WA_DeleteOnClose);
    setAttribute(Qt::WA_ShowWithoutActivating);
    setAttribute(Qt::WA_TranslucentBackground);
    setObjectName(notification ? "euiNotificationCard" : "euiMessageCard");
    if (parent && parent->window()->testAttribute(Qt::WA_DontShowOnScreen))
        setAttribute(Qt::WA_DontShowOnScreen);
    setGraphicsEffect(m_effect);
    static_cast<ToastOpacityEffect *>(m_effect)->setProgress(m_progress);
    m_opacity->setTargetObject(m_effect);
    m_opacity->setPropertyName("opacity");
    m_position->setEasingCurve(QEasingCurve::OutCubic);
    m_opacity->setEasingCurve(QEasingCurve::InOutCubic);
    m_title->setWordWrap(true);
    m_text->setWordWrapMode(QTextOption::WrapAnywhere);
    m_text->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_dismiss->setAccessibleName(EConfigProvider::textFor(this, "Close"));
    m_dismiss->setObjectName("toastCloseButton");
    m_dismiss->setGraphicsEffect(new ToastButtonEffect(m_dismiss));
    m_dismiss->setFixedSize(notification ? 24 : 20, notification ? 24 : 20);
    m_dismiss->setCircle(true);
    m_dismiss->setBg(true);
    m_dismiss->setIconSize(notification ? 12 : 14);
    connect(m_dismiss,
            &QPushButton::clicked,
            this,
            [this]
            {
                const auto callback = onClose;
                if (callback)
                    callback();
            });
    m_timer.setSingleShot(true);
    connect(&m_timer,
            &QTimer::timeout,
            this,
            [this]
            {
                const auto callback = onClose;
                if (callback)
                    callback();
            });
    m_countdown->setObjectName("notificationCountdown");
    m_countdown->setStartValue(1.);
    m_countdown->setEndValue(0.);
    connect(m_countdown,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                if (m_progress)
                    m_progress->setPercentage(value.toReal() * 100);
            });
    connect(ETheme::instance(), &ETheme::changed, this, &ToastCard::refresh);
    connect(m_opacity,
            &QPropertyAnimation::finished,
            this,
            [this]
            {
                if (closing)
                    deleteLater();
            });
    connect(m_position,
            &QPropertyAnimation::finished,
            this,
            [this]
            {
                if (m_entering)
                {
                    m_entering = false;
                    restartTimer();
                }
            });
    qApp->installEventFilter(this);
    cards.append(this);
    refresh();
}
ToastCard::~ToastCard()
{
    qApp->removeEventFilter(this);
    for (int index = cards.size() - 1; index >= 0; --index)
        if (!cards[index] || cards[index] == this)
            cards.removeAt(index);
}
QSize ToastCard::sizeHint() const
{
    const auto *owner    = parentWidget();
    const auto available = owner ? owner->size() : QSize(1920, 1080);
    const bool icon    = options.value("showIcon").toBool() || !notification && options.value("iconSource").toInt() > 0;
    const bool dismiss = options.value("showClose").toBool();
    const int left     = notification ? (icon ? 52 : 16) : (icon ? 32 : 8);
    const int right    = notification ? (dismiss ? 32 : 16) : (dismiss ? 36 : 8);
    int contentWidth   = custom ? custom->sizeHint().width() : m_text->sizeHint().width();
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    if (!custom)
        ++contentWidth;
#endif
    int width = notification ? qRound(qBound(options.value("minimumWidth", 280).toDouble(),
                                             options.value("widthHint", 360).toDouble(),
                                             qMax(options.value("minimumWidth", 280).toDouble(),
                                                  options.value("maximumWidth", 480).toDouble())))
                             : qMax(32, contentWidth + left + right);
    width     = qMin(
        width, qMax(0, available.width() - qRound(notification ? 2 * options.value("edgeMargin", 16).toDouble() : 32)));
    const int bodyWidth = qMax(0, width - left - right);
    const int contentHeight =
        custom ? custom->hasHeightForWidth() ? custom->heightForWidth(bodyWidth) : custom->sizeHint().height()
               : m_text->heightForWidth(bodyWidth);
    const int titleHeight = notification && !m_title->text().isEmpty() ? m_title->heightForWidth(bodyWidth) + 4 : 0;
    return QSize(width,
                 notification ? qMax(56, 28 + titleHeight + qMax(0, contentHeight))
                              : qMax(icon ? 20 : 0, qMax(0, contentHeight)) + 16);
}
void ToastCard::refresh()
{
    const auto tokens     = EControlStyle::tokens();
    const auto style      = EStyle(options.value("styleType", int(EStyle::Primary)).toInt());
    const auto seed       = EControlStyle::seed(int(style));
    const auto foreground = customColor(options, "textColor", notification ? tokens.textRegular : seed);
    m_badge->configure(notification ? 1 : options.value("repeatNum", 1).toInt(),
                       foreground,
                       customColor(options,
                                   "backgroundColor",
                                   options.value("plain").toBool()
                                       ? tokens.surface
                                       : EControlStyle::mix(seed, ETheme::instance()->background(), .9)));
    m_title->setText(options.value("title").toString());
    m_title->setFont(EControlStyle::font(14, true));
    m_title->setTextFormat(Qt::PlainText);
    m_title->setStyleSheet(QString("color:%1;background:transparent;border:0;")
                               .arg(customColor(options, "titleColor", tokens.textPrimary).name()));
    static_cast<EText *>(m_title)->setColor(customColor(options, "titleColor", tokens.textPrimary));
    auto textFont = EControlStyle::font(1);
    textFont.setPixelSize(13);
    m_text->setFont(textFont);
    if (options.value("dangerouslyUseHTMLString").toBool())
        m_text->setHtml(options.value("message").toString());
    else
        m_text->setText(options.value("message").toString());
    m_text->setAlignment(options.value("center").toBool() ? Qt::AlignHCenter : Qt::AlignLeft);
    m_text->setColor(foreground);
    m_title->setVisible(notification && !m_title->text().isEmpty());
    m_text->setVisible(!custom);
    m_dismiss->setVisible(options.value("showClose").toBool());
    m_dismiss->setIconSource(options.value("closeIcon", int(EIcons::IconType::XMARK)).toInt());
    m_dismiss->setColor(notification ? tokens.textRegular : foreground);
    if (m_progress)
    {
        const auto progress = options.value("progress");
        const auto settings = progress.toMap();
        m_progress->setStriped(settings.value("striped").toBool());
        m_progress->setStripedFlow(settings.value("stripedFlow").toBool());
        m_progress->setTextVisible(settings.value("showText").toBool());
        m_progress->setTextInside(settings.value("textInside").toBool());
        m_progress->setStatus(settings.value("status").toString());
        m_progress->setStrokeWidth(qMax(1, settings.value("strokeWidth", 2).toInt()));
        const auto color = settings.value("color");
        if (color.type() == QVariant::List)
            m_progress->setColorStops(color.toList());
        else
            m_progress->setColor(customColor(settings, "color", customColor(options, "iconColor", seed)));
        m_progress->setPercentage(m_countdown->currentValue().toReal() * 100);
        m_progress->setVisible(options.value("duration").toInt() > 0 &&
                               (progress.toBool() || progress.type() == QVariant::Map));
    }
    if (!notification)
    {
        auto *icon = qobject_cast<EIcon *>(m_dismiss->findChild<EIcon *>(QString(), Qt::FindDirectChildrenOnly));
        if (!icon)
        {
            icon = new EIcon(m_dismiss);
            icon->setIconSize(14);
            icon->setIconSource(int(EIcons::IconType::XMARK));
            m_dismiss->setIconContent(icon);
        }
        icon->setColor(foreground);
        icon->setProperty("euiTextOffsetY", QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? 1 : 0);
    }
    resize(sizeHint());
    layoutContent();
    update();
}
void ToastCard::layoutContent()
{
    const bool icon    = options.value("showIcon").toBool() || !notification && options.value("iconSource").toInt() > 0;
    const bool dismiss = options.value("showClose").toBool();
    const int left     = notification ? (icon ? 52 : 16) : (icon ? 32 : 8),
              right    = notification ? (dismiss ? 32 : 16) : (dismiss ? 36 : 8);
    const int width    = qMax(0, this->width() - left - right);
    const int titleHeight = notification && !m_title->text().isEmpty() ? qMax(0, m_title->heightForWidth(width)) : 0;
    m_title->setGeometry(left, 14, width, titleHeight);
    const int top = notification ? 14 + (titleHeight ? titleHeight + 4 : 0)
                                 : qRound(height() / 2.) - qRound(m_text->heightForWidth(width) / 2.);
    const QRect content(left, top, width, qMax(0, height() - top - (notification ? 14 : 8)));
    if (custom)
        custom->setGeometry(content);
    m_text->setGeometry(content);
    m_dismiss->move(this->width() - m_dismiss->width() - 8,
                    notification ? 8 : qRound(height() / 2.) - qRound(m_dismiss->height() / 2.));
    m_badge->move(this->width() - m_badge->width(), -8);
    m_badge->raise();
    m_dismiss->raise();
    static_cast<ToastOpacityEffect *>(m_effect)->setBadge(m_badge);
    if (m_progress)
    {
        const int extent = m_progress->sizeHint().height();
        m_progress->setGeometry(0, height() - extent, this->width(), extent);
        m_progress->raise();
        static_cast<ToastOpacityEffect *>(m_effect)->setProgress(m_progress);
    }
}
void ToastCard::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    layoutContent();
}
void ToastCard::setOffset(const QPointF &offset)
{
    static_cast<ToastOpacityEffect *>(m_effect)->setOffset(offset);
}
void ToastCard::restartTimer()
{
    m_timer.stop();
    m_countdown->stop();
    const int duration = options.value("duration").toInt();
    if (duration > 0 && (!hovered || !options.value("pauseOnHover").toBool()) && !closing && !m_entering)
    {
        m_timer.start(duration);
        if (notification)
        {
            m_countdown->setDuration(duration);
            m_countdown->start();
        }
    }
}
void ToastCard::place(const QPoint &point, bool entering)
{
    const int duration = qMax(0, options.value("animationDuration", 300).toInt());
    m_position->stop();
    static_cast<ToastMotion *>(m_position)
        ->configure(duration,
                    duration + (!entering && notification && !options.value("placement").toString().startsWith("bottom")
                                    ? 100
                                    : 0),
                    entering && !notification ? QEasingCurve::OutCubic : QEasingCurve::InOutCubic);
    if (entering)
    {
        const auto placement = options.value("placement").toString();
        move(notification
                 ? QPoint(placement.contains("left") ? -width()
                          : parentWidget()           ? parentWidget()->width()
                                                     : point.x() + width(),
                          point.y())
                 : point + QPoint(0, placement.startsWith("bottom") ? qMax(32, height()) : -qMax(32, height())));
        m_effect->setOpacity(notification ? 1 : 0);
        show();
        raise();
        m_opacity->setDuration(duration);
        m_opacity->setEasingCurve(QEasingCurve::OutCubic);
        m_opacity->setStartValue(m_effect->opacity());
        m_opacity->setEndValue(1.);
        m_opacity->start();
        m_entering = notification && duration > 0;
        restartTimer();
    }
    if (duration > 0)
    {
        m_position->setStartValue(pos());
        m_position->setEndValue(point);
        m_position->start();
    }
    else
    {
        move(point);
        m_effect->setOpacity(1);
        if (m_entering)
        {
            m_entering = false;
            restartTimer();
        }
    }
}
void ToastCard::startClose()
{
    if (closing)
        return;
    closing    = true;
    m_entering = false;
    m_timer.stop();
    m_countdown->stop();
    m_position->stop();
    m_opacity->stop();
    const int duration = qMax(0, options.value("animationDuration", 300).toInt());
    if (duration == 0)
    {
        hide();
        deleteLater();
        return;
    }
    if (!notification)
    {
        static_cast<ToastMotion *>(m_position)->configure(duration, duration, QEasingCurve::InCubic);
        m_position->setStartValue(pos());
        m_position->setEndValue(pos() + QPoint(0,
                                               options.value("placement").toString().startsWith("bottom")
                                                   ? qMax(32, height())
                                                   : -qMax(32, height())));
        m_position->start();
    }
    m_opacity->setDuration(duration);
    m_opacity->setEasingCurve(notification ? QEasingCurve::InOutCubic : QEasingCurve::InCubic);
    m_opacity->setStartValue(m_effect->opacity());
    m_opacity->setEndValue(0.);
    m_opacity->start();
}
bool ToastCard::event(QEvent *event)
{
    if (event->type() == QEvent::Enter)
    {
        hovered = true;
        if (options.value("pauseOnHover").toBool())
        {
            m_timer.stop();
            if (m_countdown->state() == QAbstractAnimation::Running)
                m_countdown->pause();
        }
    }
    if (event->type() == QEvent::Leave)
    {
        hovered = false;
        restartTimer();
    }
    return QWidget::event(event);
}
bool ToastCard::eventFilter(QObject *watched, QEvent *event)
{
    auto *widget = qobject_cast<QWidget *>(watched);
    if (widget && (widget == this || isAncestorOf(widget)))
    {
        if (event->type() == QEvent::MouseButtonPress)
        {
            m_childRelease  = false;
            m_pressPosition = static_cast<QMouseEvent *>(event)->globalPos();
        }
        if (widget != this && widget != m_dismiss && !m_dismiss->isAncestorOf(widget) &&
            event->type() == QEvent::MouseButtonRelease &&
            static_cast<QMouseEvent *>(event)->button() == Qt::LeftButton && !m_childRelease)
        {
            m_childRelease = true;
            QPointer<ToastCard> guard(this);
            QPointer<QWidget> target(widget);
            const auto callback = onClick;
            if (callback && (static_cast<QMouseEvent *>(event)->globalPos() - m_pressPosition).manhattanLength() <
                                QApplication::startDragDistance())
                callback();
            return !guard || !target;
        }
    }
    return QWidget::eventFilter(watched, event);
}
void ToastCard::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_childRelease)
    {
        event->accept();
        return;
    }
    if (event->button() == Qt::LeftButton && rect().contains(event->pos()) &&
        (event->globalPos() - m_pressPosition).manhattanLength() < QApplication::startDragDistance())
    {
        const auto callback = onClick;
        if (callback)
            callback();
        event->accept();
        return;
    }
    QWidget::mouseReleaseEvent(event);
}
void ToastCard::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setClipRect(rect());
    painter.setRenderHint(QPainter::Antialiasing);
    const auto tokens     = EControlStyle::tokens();
    const auto style      = EStyle(options.value("styleType").toInt());
    const auto seed       = EControlStyle::seed(int(style));
    const auto foreground = customColor(options, "textColor", seed);
    const auto background = customColor(options,
                                        "backgroundColor",
                                        notification || options.value("plain").toBool()
                                            ? tokens.surface
                                            : EControlStyle::mix(seed, ETheme::instance()->background(), .9));
    EControlStyle::drawSurface(painter,
                               rect(),
                               notification ? 6 : 4,
                               background,
                               notification ? customColor(options, "borderColor", tokens.border) : QColor());
    if (!custom)
    {
        painter.save();
        painter.setClipRegion(QRegion(rect()).subtracted(QRegion(m_text->geometry())));
        painter.translate(m_text->viewport()->mapTo(this, QPoint()));
        QAbstractTextDocumentLayout::PaintContext context;
        context.palette = m_text->palette();
        m_text->document()->documentLayout()->draw(&painter, context);
        painter.restore();
    }
    const bool icon = options.value("showIcon").toBool() || !notification && options.value("iconSource").toInt() > 0;
    if (icon)
        EControlStyle::drawIcon(painter,
                                notification ? QRect(16, 16, 24, 24) : QRect(8, (height() - 16) / 2, 16, 16),
                                options.value("iconSource").toInt() > 0 ? options.value("iconSource").toInt()
                                                                        : toastIcon(style, notification),
                                customColor(options, "iconColor", notification ? seed : foreground),
                                notification ? 20 : 16);
    if (m_progress)
        m_progress->drawOverflow(painter, this);
}
struct ToastRecord
{
    QString key;
    QVariantMap options;
    QPointer<ToastCard> card;
    std::function<void(const QString &)> onClose;
    std::function<void(const QString &)> onClick;
};
void layoutToasts(QWidget *owner, ToastCard *newCard = nullptr)
{
    QMap<QString, int> stacks;
    const QRect bounds = owner                              ? owner->rect()
                         : QGuiApplication::primaryScreen() ? QGuiApplication::primaryScreen()->availableGeometry()
                                                            : QRect(0, 0, 1920, 1080);
    for (int index = cards.size() - 1; index >= 0; --index)
        if (!cards[index])
            cards.removeAt(index);
    for (const auto &pointer : cards)
    {
        auto *card = pointer.data();
        if (card->parentWidget() != owner)
            continue;
        const auto place   = card->options.value("placement").toString();
        const bool bottom  = place.startsWith("bottom");
        const bool left    = place.contains("left") || place == "left",
                   right   = place.contains("right") || place == "right";
        const int edge     = 10;
        const int offset   = qMax(0, qRound(card->options.value("offset", 10).toDouble()));
        const qreal exactX = left    ? bounds.left() + edge
                             : right ? bounds.right() - edge - card->width() + 1
                                     : bounds.x() + (bounds.width() - card->width()) / 2.;
        const int x        = qRound(exactX);
        const int stack    = stacks.value(place);
        const int y        = bottom ? bounds.bottom() - offset - stack - card->height() + 1
                             : place == "left" || place == "right" || place == "center"
                                 ? bounds.y() + qRound((bounds.height() - card->height()) / 2.) + stack
                                 : bounds.top() + offset + stack;
        if (!card->closing)
        {
            card->setOffset(QPointF(exactX - x, 0));
            card->place(QPoint(x, y), card == newCard);
        }
        stacks[place] = stack + card->height() + 10;
        EConfigProvider::stackOverlay(card, card->options.value("zIndex").toInt());
    }
}
}
class EMessage::State
{
public:
    QPointer<QWidget> target;
    bool notification = false;
    QList<QSharedPointer<ToastRecord>> records;
    std::function<QWidget *(QWidget *)> factory;
    QVariantMap options{{"repeatNum", 1},
                        {"iconSource", 0},
                        {"center", false},
                        {"showIcon", false},
                        {"pauseOnHover", true},
                        {"closeOnClick", false},
                        {"type", int(EStyle::Default)},
                        {"styleType", int(EStyle::Primary)},
                        {"dangerouslyUseHTMLString", false},
                        {"max", 0},
                        {"offset", 10.},
                        {"plain", false},
                        {"duration", 3000},
                        {"grouping", false},
                        {"showClose", true},
                        {"placement", "top"},
                        {"animationDuration", 300}};
};
EMessage::EMessage(QObject *parent) : QObject(parent), m_queue(new State)
{
    auto *owner = qobject_cast<QWidget *>(parent);
    if (owner)
        setAppendTo(owner->window());
    setProperty("euiOwnAppendTo", false);
}
EMessage::~EMessage()
{
    const auto records = m_queue->records;
    m_queue->records.clear();
    if (m_queue->target)
        m_queue->target->removeEventFilter(this);
    for (const auto &record : records)
        if (record->card)
        {
            disconnect(record->card, nullptr, this, nullptr);
            delete record->card;
        }
}
void EMessage::setNotificationMode()
{
    m_queue->notification = true;
    setOptions({{"duration", 4500},
                {"showIcon", true},
                {"placement", "top-right"},
                {"edgeMargin", 16.},
                {"widthHint", 360.},
                {"maximumWidth", 480.},
                {"minimumWidth", 280.},
                {"progress", false},
                {"closeIcon", int(EIcons::IconType::XMARK)}});
}
int EMessage::count() const
{
    return m_queue->records.size();
}
QVariantMap EMessage::options() const
{
    auto result = m_queue->options;
    if (!m_queue->notification)
    {
        const auto owned = property("euiOwnMessageOptions").toStringList();
        const QStringList inherited{"max", "offset", "plain", "duration", "grouping", "showClose", "placement"};
        for (const auto &key : inherited)
            if (!owned.contains(key))
                result[key] = EConfigProvider::optionFor(this, "message", key, result.value(key));
    }
    return result;
}
QWidget *EMessage::appendTo() const
{
    return m_queue->target;
}
QStringList EMessage::keys() const
{
    QStringList values;
    for (const auto &record : m_queue->records)
        values.append(record->key);
    return values;
}
QWidget *EMessage::widgetFor(const QString &key) const
{
    for (const auto &record : m_queue->records)
        if (record->key == key)
            return record->card;
    return nullptr;
}
QVariantMap EMessage::optionsFor(const QString &key) const
{
    for (const auto &record : m_queue->records)
        if (record->key == key)
            return record->options;
    return {};
}
void EMessage::setOptions(const QVariantMap &values)
{
    auto owned = property("euiOwnMessageOptions").toStringList();
    for (auto entry = values.cbegin(); entry != values.cend(); ++entry)
    {
        m_queue->options.insert(entry.key(), entry.value());
        if (!owned.contains(entry.key()))
            owned.append(entry.key());
    }
    setProperty("euiOwnMessageOptions", owned);
}
void EMessage::setContentFactory(std::function<QWidget *(QWidget *)> factory)
{
    m_queue->factory = std::move(factory);
}
void EMessage::setAppendTo(QWidget *target)
{
    setProperty("euiOwnAppendTo", true);
    if (target == appendTo())
        return;
    if (appendTo())
        appendTo()->removeEventFilter(this);
    m_queue->target = target;
    if (target)
        target->installEventFilter(this);
    for (const auto &record : m_queue->records)
        if (record->card)
        {
            record->card->setParent(target, target ? Qt::Widget : Qt::Tool | Qt::FramelessWindowHint);
            record->card->refresh();
            record->card->show();
        }
    relayout();
}
void EMessage::relayout()
{
    layoutToasts(appendTo());
}
bool EMessage::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == appendTo() && (event->type() == QEvent::Resize || event->type() == QEvent::Show))
    {
        for (const auto &record : m_queue->records)
            if (record->card)
                record->card->refresh();
        relayout();
    }
    return QObject::eventFilter(watched, event);
}
QString EMessage::open(const QString &message, const QString &key, int duration)
{
    QVariantMap values{{"message", message}};
    if (!key.isEmpty())
        values.insert("key", key);
    if (duration >= 0)
        values.insert("duration", duration);
    return open(values);
}
QString EMessage::open(const QVariantMap &values,
                       std::function<void(const QString &)> onClose,
                       std::function<void(const QString &)> onClick,
                       std::function<QWidget *(QWidget *)> factory)
{
    const auto *owner = qobject_cast<QWidget *>(parent());
    if (owner && !owner->isEnabled())
        return {};
    if (!property("euiOwnAppendTo").toBool())
    {
        auto *target = qobject_cast<QWidget *>(parent());
        if (m_queue->notification && target)
            target = target->parentWidget();
        setAppendTo(target ? target->window() : nullptr);
        setProperty("euiOwnAppendTo", false);
    }
    auto resolved      = options();
    resolved["zIndex"] = EConfigProvider::valueFor(this, "zIndex", 0);
    for (auto entry = values.cbegin(); entry != values.cend(); ++entry)
        resolved.insert(entry.key(), entry.value());
    resolved["duration"]  = qMax(0, resolved.value("duration").toInt());
    resolved["repeatNum"] = qMax(1, resolved.value("repeatNum", 1).toInt());
    const auto type       = resolved.value("type").toInt();
    if (type != int(EStyle::Default))
        resolved["styleType"] = type;
    const auto placement = resolved.value("placement").toString();
    const QStringList placements{
        "top-left", "top", "top-right", "left", "center", "right", "bottom-left", "bottom", "bottom-right"};
    if (!placements.contains(placement))
        resolved["placement"] = m_queue->notification ? "top-right" : "top";
    if (!factory)
        factory = m_queue->factory;
    for (const auto &record : m_queue->records)
    {
        if (!record->card || record->card->closing)
            continue;
        if (resolved.value("grouping").toBool() && !factory && !record->card->custom &&
            record->options.value("message") == resolved.value("message") &&
            (m_queue->notification ? record->options.value("title") == resolved.value("title")
                                   : record->options.value("placement") == resolved.value("placement")))
        {
            if (!m_queue->notification)
            {
                record->options["repeatNum"] = record->options.value("repeatNum").toInt() + 1;
                record->options["styleType"] = resolved.value("styleType");
                record->card->options        = record->options;
                record->card->refresh();
                record->card->restartTimer();
            }
            return record->key;
        }
    }
    const int maximum = resolved.value("max").toInt();
    if (maximum > 0)
    {
        int amount = 0;
        for (const auto &record : m_queue->records)
            if (record->options.value("placement") == resolved.value("placement"))
                ++amount;
        if (amount >= maximum)
            return {};
    }
    auto key = resolved.value("key").toString();
    if (key.isEmpty() || keys().contains(key))
        key = QUuid::createUuid().toString(QUuid::WithoutBraces);
    resolved["key"] = key;
    QPointer<EMessage> guard(this);
    QPointer<ToastCard> card(new ToastCard(appendTo(), resolved, m_queue->notification));
    if (factory)
    {
        QWidget *content = nullptr;
        try
        {
            content = factory(card);
        }
        catch (...)
        {
            delete card;
            if (guard)
                emit callbackFailed(tr("Message content factory failed"));
            return {};
        }
        if (!guard)
        {
            delete card;
            return {};
        }
        if (!card || !content || content == card || content->isAncestorOf(card))
        {
            delete card;
            emit callbackFailed(tr("Invalid message content"));
            return {};
        }
        card->custom = content;
        content->setParent(card);
        content->show();
        card->refresh();
    }
    auto record     = QSharedPointer<ToastRecord>::create();
    record->key     = key;
    record->options = resolved;
    record->card    = card;
    record->onClose = std::move(onClose);
    record->onClick = std::move(onClick);
    m_queue->records.append(record);
    card->onClose = [guard, key]
    {
        if (guard)
            guard->close(key);
    };
    card->onClick = [guard, record]
    {
        if (!guard)
            return;
        const auto callback = record->onClick;
        try
        {
            if (callback)
                callback(record->key);
        }
        catch (...)
        {
            if (guard)
                emit guard->callbackFailed(tr("Message click callback failed"));
        }
        if (!guard)
            return;
        emit guard->clicked(record->key);
        if (guard && record->options.value("closeOnClick").toBool())
            guard->close(record->key);
    };
    connect(card,
            &QObject::destroyed,
            this,
            [this, record]
            {
                m_queue->records.removeAll(record);
                QPointer<EMessage> guard(this);
                const auto callback = record->onClose;
                emit countChanged();
                if (!guard)
                    return;
                try
                {
                    if (callback)
                        callback(record->key);
                }
                catch (...)
                {
                    if (guard)
                        emit callbackFailed(tr("Message close callback failed"));
                }
                if (!guard)
                    return;
                emit closed(record->key);
                if (guard)
                    relayout();
            });
    layoutToasts(appendTo(), card);
    emit countChanged();
    if (guard)
        emit opened(key);
    return key;
}
bool EMessage::close(const QString &key)
{
    for (const auto &record : m_queue->records)
        if (record->key == key && record->card && !record->card->closing)
        {
            record->card->startClose();
            return true;
        }
    return false;
}
int EMessage::clear()
{
    int amount         = 0;
    const auto records = m_queue->records;
    for (const auto &record : records)
        if (close(record->key))
            ++amount;
    return amount;
}
int EMessage::clear(EStyle style)
{
    int amount         = 0;
    const auto records = m_queue->records;
    for (const auto &record : records)
        if (record->options.value("styleType").toInt() == int(style) && close(record->key))
            ++amount;
    return amount;
}
int EMessage::closeAll()
{
    return clear();
}
QWidget *EMessage::show(QWidget *parent, const QString &text, int duration)
{
    auto *owner   = parent ? static_cast<QObject *>(parent->window()) : qApp;
    auto *manager = owner->findChild<EMessage *>("euiStaticMessages", Qt::FindDirectChildrenOnly);
    if (!manager)
    {
        manager = new EMessage(owner);
        manager->setObjectName("euiStaticMessages");
    }
    const auto key = manager->open(text, {}, duration);
    return manager->widgetFor(key);
}
ENotification::ENotification(QWidget *parent) : EDialog(parent), m_notifications(new EMessage(this))
{
    m_notifications->setNotificationMode();
    m_notifications->setAppendTo(parent ? parent->window() : nullptr);
    m_notifications->setProperty("euiOwnAppendTo", false);
    connect(m_notifications, &EMessage::countChanged, this, &ENotification::countChanged);
    connect(m_notifications, &EMessage::opened, this, &ENotification::opened);
    connect(m_notifications, &EMessage::closed, this, &ENotification::closed);
    connect(m_notifications, &EMessage::clicked, this, &ENotification::clicked);
    connect(m_notifications, &EMessage::callbackFailed, this, &ENotification::callbackFailed);
}
int ENotification::count() const
{
    return m_notifications->count();
}
QStringList ENotification::keys() const
{
    return m_notifications->keys();
}
QVariantMap ENotification::options() const
{
    return m_notifications->options();
}
QWidget *ENotification::appendTo() const
{
    return m_notifications->appendTo();
}
QWidget *ENotification::widgetFor(const QString &key) const
{
    return m_notifications->widgetFor(key);
}
QVariantMap ENotification::optionsFor(const QString &key) const
{
    return m_notifications->optionsFor(key);
}
void ENotification::setAppendTo(QWidget *target)
{
    m_notifications->setAppendTo(target);
}
void ENotification::setOptions(const QVariantMap &options)
{
    m_notifications->setOptions(options);
}
void ENotification::setContentFactory(std::function<QWidget *(QWidget *)> factory)
{
    m_notifications->setContentFactory(std::move(factory));
}
QString ENotification::open(const QVariantMap &options,
                            std::function<void(const QString &)> onClose,
                            std::function<void(const QString &)> onClick,
                            std::function<QWidget *(QWidget *)> factory)
{
    auto values = options;
    if (!values.contains("title"))
        values["title"] = title();
    if (!values.contains("message"))
        values["message"] = text();
    return m_notifications->open(values, std::move(onClose), std::move(onClick), std::move(factory));
}
QString ENotification::open(const QString &message)
{
    return open(QVariantMap{{"message", message}});
}
void ENotification::open()
{
    open(QVariantMap{});
}
bool ENotification::close(const QString &key)
{
    return m_notifications->close(key);
}
int ENotification::clear()
{
    return m_notifications->clear();
}
int ENotification::closeAll()
{
    return clear();
}
void ENotification::notify(const QString &title, const QString &text, int duration)
{
    open(QVariantMap{{"title", title}, {"message", text}, {"duration", duration}});
}
int EMessage::repeatNum() const
{
    return options().value("repeatNum").toInt();
}
void EMessage::setRepeatNum(int value)
{
    setOptions({{"repeatNum", value}});
}
int EMessage::iconSource() const
{
    return options().value("iconSource").toInt();
}
void EMessage::setIconSource(int value)
{
    setOptions({{"iconSource", value}});
}
bool EMessage::center() const
{
    return options().value("center").toBool();
}
void EMessage::setCenter(bool value)
{
    setOptions({{"center", value}});
}
bool EMessage::showIcon() const
{
    return options().value("showIcon").toBool();
}
void EMessage::setShowIcon(bool value)
{
    setOptions({{"showIcon", value}});
}
bool EMessage::pauseOnHover() const
{
    return options().value("pauseOnHover").toBool();
}
void EMessage::setPauseOnHover(bool value)
{
    setOptions({{"pauseOnHover", value}});
}
bool EMessage::closeOnClick() const
{
    return options().value("closeOnClick").toBool();
}
void EMessage::setCloseOnClick(bool value)
{
    setOptions({{"closeOnClick", value}});
}
EStyle EMessage::styleType() const
{
    return EStyle(options().value("styleType").toInt());
}
void EMessage::setStyleType(EStyle value)
{
    setOptions({{"styleType", int(value)}});
}
EStyle EMessage::type() const
{
    return EStyle(options().value("type").toInt());
}
void EMessage::setType(EStyle value)
{
    setOptions({{"type", int(value)}});
}
bool EMessage::dangerouslyUseHTMLString() const
{
    return options().value("dangerouslyUseHTMLString").toBool();
}
void EMessage::setDangerouslyUseHTMLString(bool value)
{
    setOptions({{"dangerouslyUseHTMLString", value}});
}
QColor EMessage::textColor() const
{
    return options().value("textColor").value<QColor>();
}
void EMessage::setTextColor(const QColor &value)
{
    setOptions({{"textColor", value}});
}
QColor EMessage::backgroundColor() const
{
    return options().value("backgroundColor").value<QColor>();
}
void EMessage::setBackgroundColor(const QColor &value)
{
    setOptions({{"backgroundColor", value}});
}
int EMessage::maximum() const
{
    return options().value("max").toInt();
}
void EMessage::setMaximum(int value)
{
    setOptions({{"max", value}});
}
qreal EMessage::offset() const
{
    return options().value("offset").toDouble();
}
void EMessage::setOffset(qreal value)
{
    setOptions({{"offset", value}});
}
bool EMessage::plain() const
{
    return options().value("plain").toBool();
}
void EMessage::setPlain(bool value)
{
    setOptions({{"plain", value}});
}
int EMessage::duration() const
{
    return options().value("duration").toInt();
}
void EMessage::setDuration(int value)
{
    setOptions({{"duration", value}});
}
bool EMessage::grouping() const
{
    return options().value("grouping").toBool();
}
void EMessage::setGrouping(bool value)
{
    setOptions({{"grouping", value}});
}
bool EMessage::showClose() const
{
    return options().value("showClose").toBool();
}
void EMessage::setShowClose(bool value)
{
    setOptions({{"showClose", value}});
}
QString EMessage::placement() const
{
    return options().value("placement").toString();
}
void EMessage::setPlacement(const QString &value)
{
    setOptions({{"placement", value}});
}
int EMessage::animationDuration() const
{
    return options().value("animationDuration").toInt();
}
void EMessage::setAnimationDuration(int value)
{
    setOptions({{"animationDuration", value}});
}
int ENotification::repeatNum() const
{
    return m_notifications->repeatNum();
}
void ENotification::setRepeatNum(int value)
{
    m_notifications->setRepeatNum(value);
}
int ENotification::iconSource() const
{
    return m_notifications->iconSource();
}
void ENotification::setIconSource(int value)
{
    m_notifications->setIconSource(value);
}
bool ENotification::center() const
{
    return m_notifications->center();
}
void ENotification::setCenter(bool value)
{
    m_notifications->setCenter(value);
}
bool ENotification::showIcon() const
{
    return m_notifications->showIcon();
}
void ENotification::setShowIcon(bool value)
{
    m_notifications->setShowIcon(value);
}
bool ENotification::pauseOnHover() const
{
    return m_notifications->pauseOnHover();
}
void ENotification::setPauseOnHover(bool value)
{
    m_notifications->setPauseOnHover(value);
}
bool ENotification::closeOnClick() const
{
    return m_notifications->closeOnClick();
}
void ENotification::setCloseOnClick(bool value)
{
    m_notifications->setCloseOnClick(value);
}
EStyle ENotification::styleType() const
{
    return m_notifications->styleType();
}
void ENotification::setStyleType(EStyle value)
{
    m_notifications->setStyleType(value);
}
EStyle ENotification::type() const
{
    return m_notifications->type();
}
void ENotification::setType(EStyle value)
{
    m_notifications->setType(value);
}
bool ENotification::dangerouslyUseHTMLString() const
{
    return m_notifications->dangerouslyUseHTMLString();
}
void ENotification::setDangerouslyUseHTMLString(bool value)
{
    m_notifications->setDangerouslyUseHTMLString(value);
}
QColor ENotification::textColor() const
{
    return m_notifications->textColor();
}
void ENotification::setTextColor(const QColor &value)
{
    m_notifications->setTextColor(value);
}
QColor ENotification::backgroundColor() const
{
    return m_notifications->backgroundColor();
}
void ENotification::setBackgroundColor(const QColor &value)
{
    m_notifications->setBackgroundColor(value);
}
int ENotification::maximum() const
{
    return m_notifications->maximum();
}
void ENotification::setMaximum(int value)
{
    m_notifications->setMaximum(value);
}
qreal ENotification::offset() const
{
    return m_notifications->offset();
}
void ENotification::setOffset(qreal value)
{
    m_notifications->setOffset(value);
}
bool ENotification::plain() const
{
    return m_notifications->plain();
}
void ENotification::setPlain(bool value)
{
    m_notifications->setPlain(value);
}
int ENotification::duration() const
{
    return m_notifications->duration();
}
void ENotification::setDuration(int value)
{
    m_notifications->setDuration(value);
}
bool ENotification::grouping() const
{
    return m_notifications->grouping();
}
void ENotification::setGrouping(bool value)
{
    m_notifications->setGrouping(value);
}
bool ENotification::showClose() const
{
    return m_notifications->showClose();
}
void ENotification::setShowClose(bool value)
{
    m_notifications->setShowClose(value);
}
QString ENotification::placement() const
{
    return m_notifications->placement();
}
void ENotification::setPlacement(const QString &value)
{
    m_notifications->setPlacement(value);
}
int ENotification::animationDuration() const
{
    return m_notifications->animationDuration();
}
void ENotification::setAnimationDuration(int value)
{
    m_notifications->setAnimationDuration(value);
}
qreal ENotification::edgeMargin() const
{
    return options().value("edgeMargin").toDouble();
}
void ENotification::setEdgeMargin(qreal value)
{
    setOptions({{"edgeMargin", value}});
}
qreal ENotification::widthHint() const
{
    return options().value("widthHint").toDouble();
}
void ENotification::setWidthHint(qreal value)
{
    setOptions({{"widthHint", value}});
}
qreal ENotification::maximumWidth() const
{
    return options().value("maximumWidth").toDouble();
}
void ENotification::setMaximumWidth(qreal value)
{
    setOptions({{"maximumWidth", value}});
}
qreal ENotification::minimumWidth() const
{
    return options().value("minimumWidth").toDouble();
}
void ENotification::setMinimumWidth(qreal value)
{
    setOptions({{"minimumWidth", value}});
}
int ENotification::closeIcon() const
{
    return options().value("closeIcon").toInt();
}
void ENotification::setCloseIcon(int value)
{
    setOptions({{"closeIcon", value}});
}
QColor ENotification::iconColor() const
{
    return options().value("iconColor").value<QColor>();
}
void ENotification::setIconColor(const QColor &value)
{
    setOptions({{"iconColor", value}});
}
QColor ENotification::titleColor() const
{
    return options().value("titleColor").value<QColor>();
}
void ENotification::setTitleColor(const QColor &value)
{
    setOptions({{"titleColor", value}});
}
QColor ENotification::borderColor() const
{
    return options().value("borderColor").value<QColor>();
}
void ENotification::setBorderColor(const QColor &value)
{
    setOptions({{"borderColor", value}});
}
QVariant ENotification::progress() const
{
    return options().value("progress");
}
void ENotification::setProgress(const QVariant &value)
{
    setOptions({{"progress", value}});
}

}
