#include <cmath>
#include <QtMath>
#include <memory>
#include <QDialog>
#include <QPainter>
#include <QKeyEvent>
#include <QLineEdit>
#include <algorithm>
#include <QJsonValue>
#include <QScrollBar>
#include <QHeaderView>
#include <QMouseEvent>
#include <QTextLayout>
#include <QApplication>
#include <QButtonGroup>
#include <QPainterPath>
#include <QTextDocument>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QRegularExpression>
#include <QGraphicsOpacityEffect>
#include <QGraphicsDropShadowEffect>
#include <QAbstractTextDocumentLayout>

#include "EData.h"
#include "../../EIcons.h"
#include "EItemViewEmpty_p.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class TagCloseButton : public ETextButton
{
public:
    explicit TagCloseButton(QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;
};
TagCloseButton::TagCloseButton(QWidget *parent) : ETextButton(parent)
{
}
void TagCloseButton::paintEvent(QPaintEvent *event)
{
    // Qt Quick's close button inherits the tag's disabled hover tracking.
    const bool hovered = underMouse();
    setAttribute(Qt::WA_UnderMouse, false);
    ETextButton::paintEvent(event);
    setAttribute(Qt::WA_UnderMouse, hovered);
}
}
ETag::ETag(QWidget *parent) : EText(parent), m_label(new EText(this)), m_close(new TagCloseButton(this))
{
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    setCursor(Qt::PointingHandCursor);
    m_label->setTruncated(true);
    m_label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_label->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_close->setCircle(true);
    m_close->setIconSize(12);
    m_close->setFixedSize(16, 16);
    m_close->setIconSource(int(EIcons::IconType::XMARK));
    m_close->setAccessibleName(EConfigProvider::textFor(this, "Close"));
    m_close->hide();
    connect(m_close, &EButton::clicked, this, &ETag::closed);
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
}
bool ETag::hit() const
{
    return m_hit;
}
int ETag::iconSource() const
{
    return m_iconSource;
}
QString ETag::avatarSource() const
{
    return m_avatarSource;
}
void ETag::setHit(bool hit)
{
    m_hit = hit;
    update();
}
void ETag::setIconSource(int source)
{
    m_iconSource = source;
    updateGeometry();
    update();
}
void ETag::setAvatarSource(const QString &source)
{
    m_avatarSource = source;
    if (!m_avatar && !source.isEmpty())
    {
        m_avatar = new EAvatar(this);
        m_avatar->setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    if (m_avatar)
    {
        m_avatar->setSource(source);
        m_avatar->setVisible(!source.isEmpty());
    }
    updateGeometry();
    update();
}
void ETag::setColor(const QColor &color)
{
    if (!color.isValid())
        return;
    m_color = color;
    update();
}
bool ETag::round() const
{
    return m_round;
}
bool ETag::checked() const
{
    return m_checked;
}
bool ETag::closable() const
{
    return m_closable;
}
bool ETag::checkable() const
{
    return m_checkable;
}
QString ETag::effect() const
{
    return m_effect;
}
void ETag::setRound(bool round)
{
    m_round = round;
    update();
}
void ETag::setChecked(bool checked)
{
    m_checked = checked;
    update();
}
void ETag::setClosable(bool closable)
{
    m_closable = closable;
    m_close->setVisible(closable);
    updateGeometry();
    update();
}
void ETag::setCheckable(bool checkable)
{
    m_checkable = checkable;
}
void ETag::setEffect(const QString &effect)
{
    if (effect == "light" || effect == "dark" || effect == "plain")
    {
        m_effect = effect;
        update();
    }
}
void ETag::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    EText::setSize(size);
    updateGeometry();
    update();
}
void ETag::setStyleType(EStyle style)
{
    m_style = style;
    update();
}
QSize ETag::sizeHint() const
{
    const auto size = implicitSize();
    return QSize(qCeil(size.width()), int(size.height()));
}
QSizeF ETag::implicitSize() const
{
    const int height    = m_size == ESize::Small ? 20 : m_size == ESize::Large ? 32 : 24;
    const auto textFont = EControlStyle::font(int(m_size));
    qreal width         = 0;
    if (textFormat() == Qt::RichText || textFormat() == Qt::AutoText && Qt::mightBeRichText(text()))
    {
        QTextDocument document;
        document.setDocumentMargin(0);
        document.setDefaultFont(textFont);
        document.setUseDesignMetrics(true);
        document.setHtml(text());
        width = document.idealWidth();
    }
    else
        for (const auto &line : text().split('\n'))
            width = qMax(width, EControlStyle::textSizeF(line, textFont).width());
    return QSizeF(width + 16 + (m_closable ? 20 : 0) + (!m_avatarSource.isEmpty() || m_iconSource > 0 ? height : 0),
                  height);
}
void ETag::paintEvent(QPaintEvent *)
{
    const bool darkEffect = m_effect == "dark" || m_checkable && m_checked;
    auto colors           = EControlStyle::colors(int(m_style), !darkEffect, false, false, false, isEnabled());
    if (m_close->color() != colors.text)
        m_close->setColor(colors.text);
    m_close->setGeometry(width() - 24, qRound(height() / 2.) - 8, 16, 16);
    colors.text         = QColor::fromRgb(colors.text.rgb());
    const auto textFont = EControlStyle::font(int(m_size));
    if (m_label->font() != textFont)
        m_label->setFont(textFont);
    if (m_label->text() != text())
        m_label->setText(text());
    if (m_label->color() != colors.text)
        m_label->setColor(colors.text);
    m_label->setTextFormat(textFormat());
    const int lines = text().contains('\n') ? qMax(1, height() / QFontMetrics(textFont).height()) : 0;
    if (m_label->lineClamp() != lines)
    {
        m_label->setLineClamp(lines);
        m_label->setWordWrap(false);
    }
    const int leading   = !m_avatarSource.isEmpty() || m_iconSource > 0 ? m_size == ESize::Small   ? 20
                                                                          : m_size == ESize::Large ? 32
                                                                                                   : 24
                                                                        : 0;
    const int textWidth = qMax(0, width() - 16 - leading - (m_closable ? 20 : 0));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    m_label->setTruncated(textWidth > 0);
#endif
    m_label->setGeometry(8 + leading, 0, textWidth, height());
    if (m_effect == "plain")
        colors.background = EControlStyle::tokens().surface;
    if (m_color.isValid() && m_color.alpha() > 0)
        colors.background = m_color;
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const qreal radius = m_round ? height() / 2. : 4;
    EControlStyle::drawSurface(painter, rect(), radius, colors.background, colors.border, m_hit ? 2 : 1);
    const int implicitHeight = m_size == ESize::Small ? 20 : m_size == ESize::Large ? 32 : 24;
    if (m_avatar && !m_avatarSource.isEmpty())
    {
        m_avatar->setAvatarSize(qMax(1, implicitHeight - 4));
        m_avatar->move(8, qRound(height() / 2.) - qRound((implicitHeight - 4) / 2.));
    }
    else if (m_iconSource > 0)
    {
        QFont iconFont("EIcons");
        iconFont.setPixelSize(implicitHeight - 8);
        const int iconHeight = QFontMetrics(iconFont).height();
        EControlStyle::drawIcon(
            painter,
            QRectF(8, qRound(height() / 2.) - qRound(iconHeight / 2.), implicitHeight - 8, iconHeight),
            m_iconSource,
            colors.text,
            implicitHeight - 8);
    }
    EControlStyle::drawTextOverflow(painter, m_label, this);
}
void ETag::mouseReleaseEvent(QMouseEvent *event)
{
    if (!isEnabled() || event->button() != Qt::LeftButton || !rect().contains(event->pos()))
        return;
    const QPointer<ETag> guard(this);
    emit clicked();
    if (guard && m_checkable)
    {
        m_checked = !m_checked;
        update();
        emit changed(m_checked);
    }
}
EBadge::EBadge(QWidget *parent) : QWidget(parent), m_indicator(new QWidget(parent ? parent : this))
{
    m_badgeHost    = new QWidget(m_indicator);
    m_badgeOpacity = new QGraphicsOpacityEffect(m_badgeHost);
    m_badgeOpacity->setOpacity(.5);
    m_badgeHost->setGraphicsEffect(m_badgeOpacity);
    m_badgeHost->installEventFilter(this);
    m_badgeHost->hide();
    m_indicator->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_indicator->setObjectName(QStringLiteral("badgeIndicator"));
    m_indicator->installEventFilter(this);
    connect(ETheme::instance(), &ETheme::changed, this, &EBadge::refreshIndicator);
    refreshIndicator();
}
EBadge::~EBadge()
{
    delete m_indicator;
}
bool EBadge::badgeVisible() const
{
    const bool hasValue = m_value.isValid() && !m_value.isNull() && m_value.toString() != "";
    const bool number   = m_value.userType() != QMetaType::Bool && m_value.userType() != QMetaType::QString &&
                        m_value.canConvert<double>();
    return !m_hidden && (m_dot || hasValue && (!number || m_value.toDouble() != 0 || m_showZero));
}
QString EBadge::displayValue() const
{
    const bool number = m_value.userType() != QMetaType::Bool && m_value.userType() != QMetaType::QString &&
                        m_value.canConvert<double>();
    return number && m_value.toDouble() > m_maximum ? EConfigProvider::textFor(this, "BadgeOverflow").arg(m_maximum)
                                                    : m_value.toString();
}
QSize EBadge::sizeHint() const
{
    return m_content ? m_content->sizeHint().expandedTo(m_content->minimumSize()).expandedTo(QSize(0, 0)) : QSize(0, 0);
}
void EBadge::setValue(const QVariant &value)
{
    m_value = value;
    refreshIndicator();
}
void EBadge::setDot(bool dot)
{
    m_dot = dot;
    refreshIndicator();
}
void EBadge::setMaximum(int maximum)
{
    m_maximum = qMax(0, maximum);
    refreshIndicator();
}
void EBadge::setShowZero(bool show)
{
    m_showZero = show;
    refreshIndicator();
}
void EBadge::setBadgeHidden(bool hidden)
{
    m_hidden = hidden;
    refreshIndicator();
}
void EBadge::setStyleType(EStyle style)
{
    m_style = style;
    refreshIndicator();
}
void EBadge::setColor(const QColor &color)
{
    m_color = color;
    refreshIndicator();
}
void EBadge::setOffset(const QPointF &offset)
{
    m_offset = offset;
    refreshIndicator();
}
void EBadge::setContent(QWidget *content)
{
    replaceContent(m_content, content);
}
void EBadge::setBadgeWidget(QWidget *widget)
{
    replaceContent(m_badgeWidget, widget);
}
void EBadge::replaceContent(QPointer<QWidget> &slot, QWidget *widget)
{
    if (slot == widget || widget && (widget == this || widget == m_content || widget == m_badgeWidget ||
                                     widget == m_indicator || widget == m_badgeHost || widget->isAncestorOf(this)))
        return;
    const QPointer<EBadge> guard(this);
    const QPointer<QWidget> previous(slot);
    const QPointer<QWidget> replacement(widget);
    slot = widget;
    if (widget)
    {
        connect(widget,
                &QObject::destroyed,
                this,
                [this]
                {
                    QTimer::singleShot(0,
                                       this,
                                       [this]
                                       {
                                           updateGeometry();
                                           refreshIndicator();
                                       });
                });
        widget->setParent(&slot == &m_content ? this : m_badgeHost);
        if (!guard || !replacement || slot != replacement)
            return;
        widget->show();
        if (!guard || slot != replacement)
            return;
    }
    if (previous)
        previous->setParent(nullptr);
    delete previous.data();
    if (!guard || slot != replacement)
        return;
    if (&slot == &m_content && widget)
        widget->setGeometry(rect());
    if (!guard)
        return;
    updateGeometry();
    refreshIndicator();
}
void EBadge::refreshIndicator()
{
    if (!m_indicator)
        return;
    const QPointer<EBadge> guard(this);
    const int height = m_dot ? 10 : 20;
    QFont textFont   = EControlStyle::font(1);
    textFont.setPixelSize(12);
    const qreal width   = m_dot ? 10 : qMax(qreal(20), EControlStyle::textSizeF(displayValue(), textFont).width() + 12);
    const QPoint origin = m_indicator->parentWidget() == this ? QPoint() : pos();
    const qreal x       = this->width() - width / 2. + m_offset.x();
    const qreal y       = -height / 2. + m_offset.y();
    m_indicatorSize     = QSizeF(width, height);
    const QSize contentSize =
        m_badgeWidget ? m_badgeWidget->sizeHint().expandedTo(m_badgeWidget->minimumSize()) : QSize();
    const QPoint contentOrigin(qRound(EControlStyle::anchorCenter(width) - qRound(contentSize.width() / 2.)),
                               qRound(height / 2.) - qRound(contentSize.height() / 2.));
    QRect bounds(QPoint(), QSize(qCeil(width), height));
    if (m_badgeWidget)
        bounds = bounds.united(QRect(contentOrigin, contentSize));
    m_indicatorOffset = QPointF(x - qFloor(x), y - qFloor(y)) - bounds.topLeft();
    m_indicator->setGeometry(origin.x() + qFloor(x) + bounds.x(),
                             origin.y() + qFloor(y) + bounds.y(),
                             bounds.width() + qCeil(x - qFloor(x)),
                             bounds.height() + qCeil(y - qFloor(y)));
    m_badgeOpacity->setEnabled(!isEnabled());
    m_badgeHost->setVisible(m_badgeWidget);
    if (m_badgeWidget)
    {
        const QPointer<QWidget> content(m_badgeWidget);
        content->setProperty("value", m_value);
        if (!guard || !content || content != m_badgeWidget)
            return;
        content->setProperty("displayValue", displayValue());
        if (!guard || !content || content != m_badgeWidget)
            return;
        m_badgeHost->setGeometry(
            QRect(QPoint(qRound(m_indicatorOffset.x()), qRound(m_indicatorOffset.y())) + contentOrigin, contentSize));
        m_badgeWidget->setGeometry(m_badgeHost->rect());
        if (!guard || !content || content != m_badgeWidget)
            return;
        content->show();
        if (!guard)
            return;
    }
    m_indicator->setVisible(isVisible() && badgeVisible());
    m_indicator->raise();
    m_indicator->update();
    for (auto *host = parentWidget(); host; host = host->parentWidget())
        host->update();
}
bool EBadge::event(QEvent *event)
{
    const QPointer<EBadge> guard(this);
    const bool result = QWidget::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::Resize && m_content)
        m_content->setGeometry(rect());
    if (!guard)
        return result;
    if (event->type() == QEvent::ParentChange && m_indicator)
        m_indicator->setParent(parentWidget() ? parentWidget() : this);
    if (event->type() == QEvent::Move || event->type() == QEvent::Resize || event->type() == QEvent::Show ||
        event->type() == QEvent::Hide || event->type() == QEvent::ParentChange ||
        event->type() == QEvent::EnabledChange || event->type() == QEvent::LayoutRequest ||
        event->type() == QEvent::LocaleChange)
    {
        updateGeometry();
        refreshIndicator();
    }
    return result;
}
bool EBadge::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_badgeHost && event->type() == QEvent::LayoutRequest)
    {
        const QPointer<EBadge> guard(this);
        refreshIndicator();
        if (!guard)
            return true;
    }
    if (object == m_indicator && event->type() == QEvent::Paint)
    {
        QPainter painter(m_indicator);
        painter.translate(m_indicatorOffset);
        drawIndicator(painter);
        return true;
    }
    return QWidget::eventFilter(object, event);
}
void EBadge::drawIndicator(QPainter &painter) const
{
    painter.setOpacity(isEnabled() ? 1 : .5);
    const QColor fill = m_color.isValid() && m_color.alpha() > 0 ? m_color : EControlStyle::seed(int(m_style));
    EControlStyle::drawSurface(painter,
                               QRectF(QPointF(), m_indicatorSize),
                               m_indicatorSize.height() / 2.,
                               fill,
                               EControlStyle::tokens().surface);
    if (!m_dot && !m_badgeWidget)
    {
        QFont textFont = EControlStyle::font(1);
        textFont.setPixelSize(12);
        painter.setFont(textFont);
        painter.setPen(Qt::white);
        EControlStyle::drawCenteredText(painter, QRectF(QPointF(), m_indicatorSize), displayValue());
    }
}
void EBadge::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (!isVisibleTo(host) || !badgeVisible() || !m_indicator)
        return;
    const QWidget *child = m_indicator;
    while (child->parentWidget() != host && qobject_cast<const EContainer *>(child->parentWidget()))
        child = child->parentWidget();
    if (child->parentWidget() != host)
        return;
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    painter.translate(m_indicator->mapTo(host, QPoint()) + m_indicatorOffset);
    drawIndicator(painter);
    if (m_badgeWidget)
        m_badgeWidget->render(&painter, m_badgeHost->pos() - m_indicatorOffset.toPoint());
    painter.restore();
}
EChip::EChip(QWidget *parent) : ETag(parent)
{
    setRound(true);
    connect(this, &ETag::closed, this, &EChip::removed);
}
ECard::ECard(QWidget *parent)
    : EContainer(parent), m_title(new EText(this)), m_footer(new EText(this)), m_body(new EContainer(this))
{
    setStyleSheet(QStringLiteral("EUI--ECard {border:0;background:transparent;}"));
    contentLayout()->setContentsMargins(20, 20, 20, 20);
    contentLayout()->setSpacing(0);
    contentLayout()->setAlignment(Qt::AlignTop);
    m_title->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    m_footer->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    m_body->contentLayout()->setContentsMargins(0, 0, 0, 0);
    m_body->contentLayout()->setSpacing(0);
    m_body->hide();
    m_title->setWordWrap(true);
    m_footer->setWordWrap(true);
    EContainer::addWidget(m_title);
    contentLayout()->addSpacing(17);
    EContainer::addWidget(m_body);
    contentLayout()->addSpacing(17);
    EContainer::addWidget(m_footer);
    setHeader(QString());
    setFooter(QString());
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this]
            {
                setHeader(m_title->text());
                setFooter(m_footer->text());
                update();
            });
}
QString ECard::shadow() const
{
    return m_shadow;
}
void ECard::setShadow(const QString &shadow)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnShadow", shadow);
    m_shadow = shadow == "always" || shadow == "hover" ? shadow : QStringLiteral("never");
    refreshShadow();
}
void ECard::refreshShadow()
{
    auto *shadow = findChild<EShadow *>("euiCardShadow", Qt::FindDirectChildrenOnly);
    if (!shadow && m_shadow != "never")
    {
        shadow = new EShadow(this);
        shadow->setObjectName("euiCardShadow");
        shadow->attach(this);
    }
    if (shadow && graphicsEffect())
        graphicsEffect()->setEnabled(m_shadow == "always" || m_shadow == "hover" && underMouse());
    for (auto *parent = parentWidget(); qobject_cast<EContainer *>(parent); parent = parent->parentWidget())
        parent->update();
}
bool ECard::event(QEvent *event)
{
    const bool result = EContainer::event(event);
    if (event->type() == QEvent::Enter || event->type() == QEvent::Leave)
        refreshShadow();
    if (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest)
        refreshSections();
    return result;
}
void ECard::setTitle(const QString &title)
{
    setHeader(title);
}
void ECard::setHeader(const QString &header)
{
    m_title->setText(header);
    auto font = EControlStyle::font(1, true);
    font.setPixelSize(16);
    m_title->setFont(font);
    static_cast<EText *>(m_title)->setColor(EControlStyle::tokens().textPrimary);
    refreshSections();
}
void ECard::setFooter(const QString &footer)
{
    m_footer->setText(footer);
    m_footer->setFont(EControlStyle::font(1));
    static_cast<EText *>(m_footer)->setColor(EControlStyle::tokens().textSecondary);
    refreshSections();
}
void ECard::setHeaderWidget(QWidget *widget)
{
    if (m_headerWidget == widget || widget && (widget == this || widget->isAncestorOf(this)))
        return;
    if (m_headerWidget)
    {
        contentLayout()->removeWidget(m_headerWidget);
        delete m_headerWidget;
    }
    m_headerWidget = widget;
    if (widget)
    {
        widget->setParent(this);
        contentLayout()->insertWidget(contentLayout()->indexOf(m_title) + 1, widget);
        widget->show();
    }
    refreshSections();
}
void ECard::setFooterWidget(QWidget *widget)
{
    if (m_footerWidget == widget || widget && (widget == this || widget->isAncestorOf(this)))
        return;
    if (m_footerWidget)
    {
        contentLayout()->removeWidget(m_footerWidget);
        delete m_footerWidget;
    }
    m_footerWidget = widget;
    if (widget)
    {
        widget->setParent(this);
        contentLayout()->addWidget(widget);
        widget->show();
    }
    refreshSections();
}
void ECard::refreshSections()
{
    const bool header   = m_headerWidget || !m_title->text().isEmpty(),
               footer   = m_footerWidget || !m_footer->text().isEmpty();
    const int available = qMax(0, width() - 40);
    m_title->setFixedHeight(m_title->heightForWidth(available));
    m_footer->setFixedHeight(m_footer->heightForWidth(available));
    m_body->setMinimumHeight(qMax(0, m_body->heightForWidth(available)));
    m_title->setVisible(!m_headerWidget && !m_title->text().isEmpty());
    m_footer->setVisible(!m_footerWidget && !m_footer->text().isEmpty());
    // QML Column skips zero-height slots but retains their section separators.
    const int headerHeight = header ? (m_headerWidget ? m_headerWidget->sizeHint().height() : m_title->height()) : 0;
    const int footerHeight = footer ? (m_footerWidget ? m_footerWidget->sizeHint().height() : m_footer->height()) : 0;
    const int bodyHeight   = m_body->isHidden() ? 0 : m_body->sizeHint().height();
    const int headerGap    = header ? 1 + (headerHeight > 0 ? 16 : 0) + (bodyHeight > 0 || footer ? 16 : 0) : 0;
    const int footerGap    = footer ? 1 + (bodyHeight > 0 ? 16 : 0) + (footerHeight > 0 ? 16 : 0) : 0;
    bool changed           = false;
    const int body         = contentLayout()->indexOf(m_body);
    for (const auto &section : {qMakePair(body - 1, headerGap), qMakePair(body + 1, footerGap)})
        if (auto *spacer = contentLayout()->itemAt(section.first)->spacerItem())
        {
            if (spacer->sizeHint().height() != section.second)
            {
                spacer->changeSize(0, section.second);
                changed = true;
            }
        }
    if (changed)
        contentLayout()->invalidate();
    contentLayout()->activate();
    updateGeometry();
    update();
}
void ECard::addWidget(QWidget *widget, int stretch)
{
    m_body->addWidget(widget, stretch);
    m_body->show();
    updateGeometry();
}
QSize ECard::sizeHint() const
{
    return QSize(320, contentLayout()->sizeHint().height());
}
void ECard::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(painter, rect(), 4, tokens.surface, tokens.border);
    const int body = contentLayout()->indexOf(m_body);
    auto *header   = m_headerWidget ? m_headerWidget.data() : m_title;
    if (m_headerWidget || !m_title->text().isEmpty())
    {
        const int top = contentLayout()->itemAt(body - 1)->geometry().top() + (header->height() > 0 ? 16 : 0);
        painter.fillRect(QRect(0, top, width(), 1), tokens.border);
    }
    if (m_footerWidget || !m_footer->text().isEmpty())
    {
        const int top = contentLayout()->itemAt(body + 1)->geometry().top() +
                        (!m_body->isHidden() && m_body->height() > 0 ? 16 : 0);
        painter.fillRect(QRect(0, top, width(), 1), tokens.border);
    }
    for (auto *text : findChildren<EText *>())
        EControlStyle::drawTextOverflow(painter, text, this);
}
namespace
{
class EmptyImage : public EIcon
{
public:
    explicit EmptyImage(QWidget *parent);

    bool ready() const;
    void setSource(const QString &source);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    EImage *m_loader;
    QPixmap m_pixmap;
};
EmptyImage::EmptyImage(QWidget *parent) : EIcon(parent), m_loader(new EImage(this))
{
    m_loader->hide();
    connect(m_loader,
            &EImage::statusChanged,
            this,
            [this]
            {
                m_pixmap = QPixmap::fromImage(m_loader->image());
                update();
                if (parentWidget())
                    parentWidget()->update();
            });
}
bool EmptyImage::ready() const
{
    return !m_pixmap.isNull();
}
void EmptyImage::setSource(const QString &source)
{
    m_loader->setSource(source);
}
void EmptyImage::paintEvent(QPaintEvent *event)
{
    if (m_pixmap.isNull())
    {
        EIcon::paintEvent(event);
        return;
    }
    const QSizeF fitted = QSizeF(m_pixmap.size()).scaled(QSizeF(size()), Qt::KeepAspectRatio);
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    // Preserve the reference pixmap sampling and integer image offset.
    painter.drawPixmap(
        QRectF(QPointF(int((width() - fitted.width()) / 2.), int((height() - fitted.height()) / 2.)), fitted),
        m_pixmap,
        QRectF(m_pixmap.rect()));
}
bool replaceStatusWidget(
    QVBoxLayout *column, QPointer<QWidget> &slot, QWidget *widget, int index, Qt::Alignment alignment = {})
{
    const QPointer<QWidget> owner(column->parentWidget());
    const QPointer<QWidget> replacement(widget);
    if (!widget || slot == widget || widget == owner || widget->isAncestorOf(owner) || column->indexOf(widget) >= 0)
        return false;
    auto *previous = slot.data();
    widget->setParent(owner);
    if (previous && column->indexOf(previous) >= 0)
        delete column->replaceWidget(previous, widget);
    else
        column->insertWidget(index, widget, 0, alignment);
    slot = widget;
    delete previous;
    if (!owner || !replacement || slot != replacement)
        return false;
    replacement->show();
    if (owner)
        owner->updateGeometry();
    return owner && replacement && slot == replacement;
}
int statusItemHeight(QLayoutItem *item, int width)
{
    if (item->isEmpty())
        return 0;
    if (auto *text = qobject_cast<EText *>(item->widget()); text && text->wordWrap())
        return text->heightForWidth(width);
    return item->hasHeightForWidth() ? item->heightForWidth(width) : item->sizeHint().height();
}
QSize statusColumnHint(QVBoxLayout *column, int width)
{
    const auto margins  = column->contentsMargins();
    const int available = qMax(0, width - margins.left() - margins.right());
    int height          = 0;
    for (int index = 0; index < column->count(); ++index)
    {
        auto *item = column->itemAt(index);
        if (item->spacerItem())
            continue;
        const int itemHeight = statusItemHeight(item, available);
        if (itemHeight > 0)
            height += (height ? 16 : 0) + itemHeight;
    }
    return QSize(width, margins.top() + height + margins.bottom());
}
void arrangeStatusColumn(QVBoxLayout *column, QWidget *centered)
{
    const int available =
        qMax(0, column->parentWidget()->width() - column->contentsMargins().left() - column->contentsMargins().right());
    bool previous    = false;
    bool changed     = false;
    QSpacerItem *gap = nullptr;
    for (int index = 0; index < column->count(); ++index)
    {
        auto *item = column->itemAt(index);
        if (item->spacerItem())
        {
            gap = item->spacerItem();
            continue;
        }
        if (auto *text = qobject_cast<EText *>(item->widget()); text && text->wordWrap())
            text->setFixedHeight(text->heightForWidth(available));
        // Qt Quick Column omits zero-height items when applying spacing.
        const int height = statusItemHeight(item, available);
        if (gap)
        {
            const int spacing = previous && height > 0 ? 16 : 0;
            if (gap->sizeHint().height() != spacing)
            {
                gap->changeSize(0, spacing);
                changed = true;
            }
        }
        previous = previous || height > 0;
        gap      = nullptr;
    }
    if (changed)
        column->invalidate();
    column->activate();
    if (auto *actions = column->itemAt(column->count() - 1)->layout())
        actions->setGeometry(
            QRect(0, actions->geometry().top(), column->parentWidget()->width(), actions->sizeHint().height()));
    if (centered)
        centered->move(qRound(column->parentWidget()->width() / 2.) - qRound(centered->width() / 2.), centered->y());
    column->parentWidget()->updateGeometry();
}
}
EEmpty::EEmpty(QWidget *parent)
    : QWidget(parent), m_actions(EControlStyle::buttonRow(nullptr, 8)), m_column(new QVBoxLayout(this)),
      m_image(new EmptyImage(this)), m_description(new EText(EConfigProvider::textFor(this, "NoData"), this))
{
    m_image->setProperty("euiDefaultContent", true);
    m_description->setProperty("euiDefaultContent", true);
    m_descriptionText = qobject_cast<QLabel *>(m_description.data())->text();
    m_column->setContentsMargins(20, 20, 20, 20);
    m_column->setSpacing(0);
    m_column->setAlignment(Qt::AlignTop);
    m_column->addWidget(m_image, 0, Qt::AlignHCenter);
    m_column->addSpacing(16);
    m_column->addWidget(m_description);
    m_column->addSpacing(16);
    m_column->addLayout(m_actions);
    m_actions->setAlignment(Qt::AlignHCenter);
    auto *icon = qobject_cast<EIcon *>(m_image);
    icon->setIconSource(int(EIcons::IconType::FOLDER_OPEN));
    setImageSize(88);
    auto *label = qobject_cast<EText *>(m_description);
    label->setWordWrap(true);
    label->setAlignment(Qt::AlignHCenter);
    connect(ETheme::instance(), &ETheme::changed, this, &EEmpty::refreshStyle);
    refreshStyle();
}
QString EEmpty::description() const
{
    return m_descriptionText;
}
void updateItemViewEmpty(QPointer<EEmpty> &empty, QWidget *viewport, bool visible, const QString &description)
{
    if (!visible)
    {
        if (empty)
            empty->hide();
        return;
    }
    if (!empty || empty->parentWidget() != viewport)
    {
        empty = new EEmpty(viewport);
        empty->setAttribute(Qt::WA_TransparentForMouseEvents);
        empty->setImageSize(40);
    }
    if (empty->description() != description)
        empty->setDescription(description);
    const QSize size = empty->sizeHint();
    empty->setGeometry(qRound(viewport->width() / 2.0) - qRound(size.width() / 2.0),
                       qRound(viewport->height() / 2.0) - qRound(size.height() / 2.0),
                       size.width(),
                       size.height());
    empty->show();
}
QSize EEmpty::sizeHint() const
{
    return statusColumnHint(m_column, 240);
}
void EEmpty::setText(const QString &text)
{
    setDescription(text);
}
void EEmpty::setDescription(const QString &text)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnDescription", text);
    m_descriptionText = text;
    if (auto *label = qobject_cast<QLabel *>(m_description); label && label->property("euiDefaultContent").toBool())
    {
        label->setText(text);
        label->show();
        updateGeometry();
    }
}
void EEmpty::setImageSize(int size)
{
    m_imageSize = qMax(0, size);
    if (!m_image)
        return;
    m_image->setFixedSize(m_imageSize, m_imageSize);
    if (auto *icon = qobject_cast<EIcon *>(m_image); icon && icon->property("euiDefaultContent").toBool())
        icon->setIconSize(m_imageSize);
    m_image->setVisible(m_imageSize > 0);
    updateGeometry();
}
void EEmpty::setImage(const QString &source)
{
    if (auto *image = dynamic_cast<EmptyImage *>(m_image.data()))
        image->setSource(source);
}
void EEmpty::addAction(QWidget *action)
{
    if (action)
        m_actions->addWidget(action, 0, Qt::AlignTop);
    updateGeometry();
}
void EEmpty::setImageWidget(QWidget *widget)
{
    if (replaceStatusWidget(m_column, m_image, widget, 0, Qt::AlignHCenter))
        m_image->setFixedSize(m_imageSize, m_imageSize);
}
void EEmpty::setDescriptionWidget(QWidget *widget)
{
    replaceStatusWidget(m_column, m_description, widget, m_column->count() - 2);
}
bool EEmpty::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest || event->type() == QEvent::Show)
        arrangeStatusColumn(m_column, m_image);
    return result;
}
void EEmpty::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);
    QPainter painter(this);
    for (auto *text : findChildren<EText *>())
        EControlStyle::drawTextOverflow(painter, text, this);
    const auto *image = dynamic_cast<const EmptyImage *>(m_image.data());
    if (const auto *icon = qobject_cast<EIcon *>(m_image);
        icon && icon->isVisibleTo(this) && (!image || !image->ready()))
    {
        painter.setClipRegion(QRegion(rect()).subtracted(QRegion(icon->geometry())));
        painter.translate(icon->pos());
        icon->paintIcon(painter);
    }
}
void EEmpty::refreshStyle()
{
    const auto tokens = EControlStyle::tokens();
    if (auto *icon = qobject_cast<EIcon *>(m_image); icon && icon->property("euiDefaultContent").toBool())
        icon->setColor(tokens.borderDisabled);
    if (auto *label = qobject_cast<EText *>(m_description); label && label->property("euiDefaultContent").toBool())
    {
        label->setFont(EControlStyle::font(1));
        label->setColor(tokens.textSecondary);
    }
}
EResult::EResult(QWidget *parent)
    : QWidget(parent), m_actions(EControlStyle::buttonRow(nullptr, 8)), m_column(new QVBoxLayout(this)),
      m_icon(new EIcon(this)), m_title(new EText(this)), m_description(new EText(this))
{
    for (auto *widget : {m_icon.data(), m_title.data(), m_description.data()})
        widget->setProperty("euiDefaultContent", true);
    m_column->setContentsMargins(24, 24, 24, 24);
    m_column->setSpacing(0);
    m_column->setAlignment(Qt::AlignTop);
    m_column->addWidget(m_icon, 0, Qt::AlignHCenter);
    m_column->addSpacing(16);
    m_column->addWidget(m_title);
    m_column->addSpacing(16);
    m_column->addWidget(m_description);
    m_column->addSpacing(16);
    m_column->addLayout(m_actions);
    m_actions->setAlignment(Qt::AlignHCenter);
    auto *icon = qobject_cast<EIcon *>(m_icon);
    icon->setIconSize(64);
    for (auto *label : {qobject_cast<EText *>(m_title), qobject_cast<EText *>(m_description)})
    {
        label->setWordWrap(true);
        label->setAlignment(Qt::AlignHCenter);
        label->show();
    }
    connect(ETheme::instance(), &ETheme::changed, this, &EResult::refreshStyle);
    refreshStyle();
    icon->setFixedSize(icon->sizeHint());
}
QSize EResult::sizeHint() const
{
    return statusColumnHint(m_column, 360);
}
void EResult::setTitle(const QString &title)
{
    if (auto *label = qobject_cast<QLabel *>(m_title); label && label->property("euiDefaultContent").toBool())
    {
        label->setText(title);
        label->show();
        updateGeometry();
    }
}
void EResult::setSubTitle(const QString &text)
{
    if (auto *label = qobject_cast<QLabel *>(m_description); label && label->property("euiDefaultContent").toBool())
    {
        label->setText(text);
        label->show();
        updateGeometry();
    }
}
void EResult::setResult(const QString &title, const QString &description, bool success)
{
    setStyleType(success ? EStyle::Success : EStyle::Danger);
    setTitle(title);
    setSubTitle(description);
}
void EResult::setStyleType(EStyle style)
{
    m_style = style;
    refreshStyle();
}
void EResult::addAction(QWidget *action)
{
    if (action)
        m_actions->addWidget(action, 0, Qt::AlignTop);
    updateGeometry();
}
void EResult::setIconWidget(QWidget *widget)
{
    replaceStatusWidget(m_column, m_icon, widget, 0, Qt::AlignHCenter);
}
void EResult::setTitleWidget(QWidget *widget)
{
    replaceStatusWidget(m_column, m_title, widget, m_icon ? m_column->indexOf(m_icon) + 2 : 1);
}
void EResult::setSubTitleWidget(QWidget *widget)
{
    replaceStatusWidget(m_column, m_description, widget, m_column->count() - 2);
}
bool EResult::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (event->type() == QEvent::Show || event->type() == QEvent::Polish)
        refreshStyle();
    if (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest || event->type() == QEvent::Show)
        arrangeStatusColumn(m_column, m_icon);
    return result;
}
void EResult::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);
    QPainter painter(this);
    for (auto *text : findChildren<EText *>())
        EControlStyle::drawTextOverflow(painter, text, this);
}
void EResult::refreshStyle()
{
    const auto tokens = EControlStyle::tokens();
    if (auto *icon = qobject_cast<EIcon *>(m_icon); icon && icon->property("euiDefaultContent").toBool())
    {
        icon->setIconSource(int(m_style == EStyle::Success   ? EIcons::IconType::CIRCLE_CHECK
                                : m_style == EStyle::Danger  ? EIcons::IconType::CIRCLE_XMARK
                                : m_style == EStyle::Warning ? EIcons::IconType::TRIANGLE_EXCLAMATION
                                                             : EIcons::IconType::CIRCLE_Info));
        icon->setColor(EControlStyle::seed(int(m_style)));
    }
    if (auto *label = qobject_cast<EText *>(m_title); label && label->property("euiDefaultContent").toBool())
    {
        auto font = EControlStyle::font(1);
        font.setPixelSize(20);
        label->setFont(font);
        label->setColor(tokens.textPrimary);
    }
    if (auto *label = qobject_cast<EText *>(m_description); label && label->property("euiDefaultContent").toBool())
    {
        label->setFont(EControlStyle::font(1));
        label->setColor(tokens.textRegular);
    }
    updateGeometry();
}
ESkeletonItem::ESkeletonItem(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    m_animation.setParent(this);
    m_animation.setObjectName("skeletonOpacity");
    m_animation.setDuration(1400);
    m_animation.setLoopCount(-1);
    m_animation.setKeyValueAt(0, 1.);
    m_animation.setKeyValueAt(.5, .4);
    m_animation.setKeyValueAt(1, 1.);
    connect(&m_animation,
            &QVariantAnimation::currentLoopChanged,
            this,
            [this](int loop)
            {
                if (loop > 0)
                    m_animation.setKeyValueAt(0, 1.);
            });
    connect(&m_animation, &QVariantAnimation::valueChanged, this, qOverload<>(&QWidget::update));
    connect(ETheme::instance(), &ETheme::changed, this, qOverload<>(&QWidget::update));
}
void ESkeletonItem::setAnimated(bool animated)
{
    m_animated = animated;
    refreshAnimation();
}
void ESkeletonItem::refreshAnimation()
{
    if (m_animated && isVisible() && isEnabled())
    {
        if (m_animation.state() != QAbstractAnimation::Running)
        {
            m_animation.setKeyValueAt(0, m_animation.currentValue());
            m_animation.start();
        }
    }
    else
        m_animation.stop();
    update();
}
bool ESkeletonItem::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (event->type() == QEvent::Show || event->type() == QEvent::Hide || event->type() == QEvent::EnabledChange)
        refreshAnimation();
    return result;
}
void ESkeletonItem::setVariant(const QString &variant)
{
    m_variant = variant;
    updateGeometry();
    update();
}
QSize ESkeletonItem::sizeHint() const
{
    return m_variant == "circle"   ? QSize(40, 40)
           : m_variant == "image"  ? QSize(160, 100)
           : m_variant == "button" ? QSize(64, 32)
                                   : QSize(100,
                                           m_variant == "caption" ? 12
                                           : m_variant == "h1"    ? 28
                                           : m_variant == "h3"    ? 20
                                                                  : 16);
}
void ESkeletonItem::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setOpacity(m_animation.currentValue().toReal());
    EControlStyle::drawSurface(p,
                               rect(),
                               m_variant == "circle"   ? qMin(width(), height()) / 2.
                               : m_variant == "button" ? 4
                                                       : 2,
                               EControlStyle::tokens().border);
    if (m_variant == "image")
    {
        const int iconSize = qMin(48, qRound(height() * .4));
        QFont font("EIcons");
        font.setPixelSize(qMax(1, iconSize));
        const auto size = EControlStyle::textSize(QString(QChar(int(EIcons::IconType::PICTURE))), font);
        const QRect target(qRound(width() / 2.) - qRound(size.width() / 2.),
                           qRound(height() / 2.) - qRound(size.height() / 2.),
                           size.width(),
                           size.height());
        EControlStyle::drawIcon(
            p, target, int(EIcons::IconType::PICTURE), EControlStyle::tokens().textDisabled, iconSize);
    }
}
ESkeleton::ESkeleton(QWidget *parent) : QWidget(parent)
{
    m_delay.setSingleShot(true);
    m_animation.setParent(this);
    m_animation.setObjectName("skeletonOpacity");
    m_animation.setDuration(1400);
    m_animation.setLoopCount(-1);
    m_animation.setKeyValueAt(0, 1.);
    m_animation.setKeyValueAt(.5, .4);
    m_animation.setKeyValueAt(1, 1.);
    connect(&m_animation,
            &QVariantAnimation::currentLoopChanged,
            this,
            [this](int loop)
            {
                if (loop > 0)
                    m_animation.setKeyValueAt(0, 1.);
            });
    connect(&m_delay, &QTimer::timeout, this, &ESkeleton::updateDisplayedLoading);
    connect(&m_animation, &QVariantAnimation::valueChanged, this, qOverload<>(&QWidget::update));
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
}
bool ESkeleton::loading() const
{
    return m_loading;
}
bool ESkeleton::displayedLoading() const
{
    return m_displayedLoading;
}
void ESkeleton::setRows(int rows)
{
    m_rows = qMax(0, rows);
    updateGeometry();
    update();
}
void ESkeleton::setCount(int count)
{
    count = qMax(0, count);
    if (m_count == count)
        return;
    m_count = count;
    ++m_templateRevision;
    refreshContent();
}
void ESkeleton::setAnimated(bool animated)
{
    m_animated = animated;
    refreshContent();
}
void ESkeleton::setLoading(bool loading)
{
    if (m_loading == loading)
        return;
    m_loading = loading;
    scheduleLoading();
}
void ESkeleton::scheduleLoading()
{
    m_delay.stop();
    const int delay = m_loading ? m_leading : m_trailing;
    if (delay > 0)
        m_delay.start(delay);
    else
        updateDisplayedLoading();
}
void ESkeleton::setThrottle(int leading, int trailing, bool initialValue)
{
    m_leading  = qMax(0, leading);
    m_trailing = qMax(0, trailing);
    if (!m_throttleInitialized)
    {
        m_displayedLoading    = initialValue;
        m_throttleInitialized = true;
    }
    const QPointer<ESkeleton> guard(this);
    scheduleLoading();
    if (guard)
        refreshContent();
}
void ESkeleton::updateDisplayedLoading()
{
    const bool changed = m_displayedLoading != m_loading;
    m_displayedLoading = m_loading;
    const QPointer<ESkeleton> guard(this);
    refreshContent();
    if (guard && changed)
        emit displayedLoadingChanged(m_displayedLoading);
}
void ESkeleton::setContent(QWidget *content)
{
    if (m_content == content ||
        content && (content == this || content->isAncestorOf(this) || m_templates.contains(content)))
        return;
    const QPointer<ESkeleton> guard(this);
    const QPointer<QWidget> previous(m_content);
    const QPointer<QWidget> replacement(content);
    m_content = content;
    if (content)
    {
        connect(
            content, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &ESkeleton::refreshContent); });
        content->setParent(this);
    }
    if (previous)
        previous->setParent(nullptr);
    delete previous.data();
    if (guard && m_content == replacement)
        refreshContent();
}
void ESkeleton::setTemplate(std::function<QWidget *(int, QWidget *)> factory)
{
    const QPointer<ESkeleton> guard(this);
    const auto revision = ++m_templateRevision;
    const auto previous = m_templates;
    m_templates.clear();
    m_factory = std::move(factory);
    for (const auto &widget : previous)
    {
        if (widget)
            widget->setParent(nullptr);
        delete widget.data();
        if (!guard)
            return;
    }
    if (revision == m_templateRevision)
        refreshContent();
}
QSize ESkeleton::sizeHint() const
{
    if (!m_displayedLoading)
        return QSize(320, m_content ? qMax(m_content->minimumHeight(), qMax(0, m_content->sizeHint().height())) : 0);
    int height = m_count > 0 ? (m_rows + 1) * 16 + m_rows * 16 : 0;
    if (m_factory)
    {
        height    = 0;
        int count = 0;
        for (const auto &widget : m_templates)
            if (widget)
            {
                const int itemHeight = qMax(widget->minimumHeight(), qMax(0, widget->sizeHint().height()));
                if (itemHeight > 0)
                {
                    height += itemHeight;
                    ++count;
                }
            }
        height += qMax(0, count - 1) * 24;
    }
    else
        height = height * m_count + qMax(0, m_count - 1) * 24;
    return QSize(320, height);
}
void ESkeleton::refreshContent()
{
    if (m_creatingTemplate)
        return;
    const QPointer<ESkeleton> guard(this);
    const auto revision = m_templateRevision;
    if (m_factory)
    {
        while (m_templates.size() > m_count)
        {
            const auto widget = m_templates.takeLast();
            if (widget)
                widget->setParent(nullptr);
            delete widget.data();
            if (!guard || revision != m_templateRevision)
                return;
        }
        while (m_templates.size() < m_count)
        {
            const auto factory = m_factory;
            m_creatingTemplate = true;
            auto *widget       = factory(m_templates.size(), this);
            if (!guard)
                return;
            m_creatingTemplate = false;
            if (widget &&
                (widget == this || widget == m_content || widget->isAncestorOf(this) || m_templates.contains(widget)))
                return;
            if (revision != m_templateRevision)
            {
                delete widget;
                if (guard)
                    refreshContent();
                return;
            }
            if (!widget)
                break;
            widget->setParent(this);
            connect(
                widget, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &ESkeleton::refreshContent); });
            m_templates.append(widget);
        }
        int y                = 0;
        const auto templates = m_templates;
        for (const auto &widget : templates)
        {
            if (!widget)
                continue;
            const int height = qMax(widget->minimumHeight(), qMax(0, widget->sizeHint().height()));
            widget->setGeometry(0, y, width(), height);
            if (!guard || revision != m_templateRevision || !widget)
                return;
            widget->setVisible(m_displayedLoading);
            if (!guard || revision != m_templateRevision)
                return;
            if (height > 0)
                y += height + 24;
        }
    }
    if (m_content)
    {
        const auto content = m_content;
        content->setVisible(!m_displayedLoading);
        if (!guard || !content)
            return;
        content->setGeometry(0, 0, width(), qMax(content->minimumHeight(), qMax(0, content->sizeHint().height())));
        if (!guard)
            return;
    }
    if (m_animated && m_displayedLoading && isVisible() && isEnabled())
    {
        if (m_animation.state() != QAbstractAnimation::Running)
        {
            m_animation.setKeyValueAt(0, m_animation.currentValue());
            m_animation.start();
        }
    }
    else
        m_animation.stop();
    updateGeometry();
    update();
}
bool ESkeleton::event(QEvent *event)
{
    const QPointer<ESkeleton> guard(this);
    const bool result = QWidget::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::Resize || event->type() == QEvent::Show || event->type() == QEvent::Hide ||
        event->type() == QEvent::EnabledChange || event->type() == QEvent::LayoutRequest)
        refreshContent();
    return result;
}
void ESkeleton::paintEvent(QPaintEvent *)
{
    if (!m_displayedLoading || m_factory)
        return;
    QPainter painter(this);
    painter.setOpacity(m_animation.currentValue().toReal());
    const int groupHeight = (m_rows + 1) * 16 + m_rows * 16;
    for (int group = 0; group < m_count; ++group)
        for (int row = 0; row <= m_rows; ++row)
            EControlStyle::drawSurface(painter,
                                       QRectF(0,
                                              group * (groupHeight + 24) + row * 32,
                                              width() * (row == 0        ? .33
                                                         : row == m_rows ? .61
                                                                         : 1),
                                              16),
                                       4,
                                       EControlStyle::tokens().border);
}
namespace
{
QSize statisticContentSize(const QWidget *widget)
{
    return widget ? widget->sizeHint().expandedTo(widget->minimumSize()).expandedTo(QSize(0, 0)) : QSize(0, 0);
}
}
EStatistic::EStatistic(QWidget *parent)
    : QWidget(parent), m_label(new EText(this)), m_now(QDateTime::currentMSecsSinceEpoch()),
      m_valueLabel(new EText(this))
{
    m_label->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_valueLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_label->setSize(ESize::Medium);
    m_valueLabel->setSize(ESize::Medium);
    m_animation.setEasingCurve(QEasingCurve::OutCubic);
    connect(&m_animation, &QVariantAnimation::valueChanged, this, &EStatistic::refreshLayout);
    connect(&m_timer, &QTimer::timeout, this, &EStatistic::tick);
    connect(ETheme::instance(), &ETheme::changed, this, &EStatistic::refreshLayout);
    refreshLayout();
}
bool EStatistic::animated() const
{
    return m_animated;
}
bool EStatistic::animating() const
{
    return m_animation.state() == QAbstractAnimation::Running;
}
int EStatistic::duration() const
{
    return m_duration;
}
qreal EStatistic::startValue() const
{
    return m_startValue;
}
qreal EStatistic::displayNumber() const
{
    return animating() ? m_animation.currentValue().toDouble() : m_value.toDouble();
}
void EStatistic::setDuration(int duration)
{
    m_duration = qMax(0, duration);
    if (animating())
        restart();
}
void EStatistic::setStartValue(qreal start)
{
    if (!qIsFinite(start))
        return;
    m_startValue = start;
    if (m_animated)
        restart();
}
void EStatistic::setAnimated(bool enabled)
{
    if (m_animated == enabled)
        return;
    m_animated = enabled;
    restart();
}
void EStatistic::restart()
{
    m_animation.stop();
    bool ok           = false;
    const auto target = m_value.toDouble(&ok);
    if (m_animated && !m_countdown && m_duration > 0 && ok && qIsFinite(target) && target != m_startValue)
    {
        const QSignalBlocker block(&m_animation);
        m_animation.setStartValue(m_startValue);
        m_animation.setEndValue(target);
        m_animation.setDuration(m_duration);
        m_animation.start();
    }
    refreshLayout();
}
QVariant EStatistic::value() const
{
    return m_value;
}
qreal EStatistic::remaining() const
{
    return qMax(qreal(0), m_value.toDouble() - m_now);
}
void EStatistic::setValue(const QVariant &value)
{
    ++m_revision;
    m_value    = value;
    m_finished = false;
    m_now      = QDateTime::currentMSecsSinceEpoch();
    const QPointer<EStatistic> guard(this);
    const auto revision = m_revision;
    if (m_countdown)
        QTimer::singleShot(0,
                           this,
                           [this, revision]
                           {
                               if (revision == m_revision)
                                   tick();
                           });
    restart();
    if (guard && revision == m_revision)
        refreshTimer();
}
void EStatistic::setPrecision(int precision)
{
    m_precision = qBound(0, precision, 20);
    refreshLayout();
}
void EStatistic::setTitle(const QString &title)
{
    m_title = title;
    m_label->setText(title);
    refreshLayout();
}
void EStatistic::setPrefix(const QString &prefix)
{
    m_prefix = prefix;
    refreshLayout();
}
void EStatistic::setSuffix(const QString &suffix)
{
    m_suffix = suffix;
    refreshLayout();
}
void EStatistic::setSeparators(const QString &group, const QString &decimal)
{
    setProperty("euiOwnSeparators", true);
    m_groupSeparator   = group;
    m_decimalSeparator = decimal;
    refreshLayout();
}
void EStatistic::setFormat(const QString &format)
{
    m_format = format;
    const QPointer<EStatistic> guard(this);
    refreshLayout();
    if (guard)
        refreshTimer();
}
void EStatistic::setCountdown(bool countdown)
{
    ++m_revision;
    m_countdown = countdown;
    m_finished  = false;
    const QPointer<EStatistic> guard(this);
    const auto revision = m_revision;
    if (countdown)
        tick();
    if (!guard || revision != m_revision)
        return;
    restart();
    if (guard && revision == m_revision)
        refreshTimer();
}
void EStatistic::setFormatter(std::function<QString(const QVariant &)> formatter)
{
    m_formatter = std::move(formatter);
    refreshLayout();
}
QString EStatistic::displayValue() const
{
    const QVariant displayed = animating() ? QVariant(displayNumber()) : m_value;
    if (m_formatter)
        return m_formatter(m_countdown ? QVariant(remaining()) : displayed);
    if (m_countdown)
        return formatCountdown();
    bool valid          = false;
    const double number = displayed.isNull()                         ? 0
                          : displayed.toString().trimmed().isEmpty() ? 0
                                                                     : displayed.toDouble(&valid);
    valid               = valid || displayed.isNull() || displayed.toString().trimmed().isEmpty();
    if (!valid || !std::isfinite(number))
        return EConfigProvider::textFor(this, "MissingValue");
    QStringList parts     = QString::number(number, 'f', m_precision).split('.');
    const int start       = parts[0].startsWith('-') ? 1 : 0;
    const QString group   = property("euiOwnSeparators").toBool()
                                ? m_groupSeparator
                                : EConfigProvider::textFor(this, "NumberGroupSeparator");
    const QString decimal = property("euiOwnSeparators").toBool()
                                ? m_decimalSeparator
                                : EConfigProvider::textFor(this, "NumberDecimalSeparator");
    for (int index = parts[0].size() - 3; index > start; index -= 3)
        parts[0].insert(index, group);
    return parts[0] + (parts.size() > 1 ? decimal + parts[1] : QString());
}
QString EStatistic::formatCountdown() const
{
    QString tokens = m_format;
    tokens.remove(QRegularExpression(QStringLiteral("\\[[^\\]]*\\]")));
    const bool days    = tokens.contains('D');
    const bool hours   = tokens.contains('H');
    const bool minutes = tokens.contains('m');
    const qint64 ms    = qint64(remaining());
    const QMap<QChar, qint64> units{{'D', ms / 86400000},
                                    {'H', ms / 3600000 % (days ? 24 : 1000000000)},
                                    {'m', ms / 60000 % (days || hours ? 60 : 1000000000)},
                                    {'s', ms / 1000 % (days || hours || minutes ? 60 : 1000000000)},
                                    {'S', ms % 1000}};
    const QRegularExpression pattern(QStringLiteral("\\[([^\\]]*)\\]|D{1,2}|H{1,2}|m{1,2}|s{1,2}|S{1,3}"));
    auto matches = pattern.globalMatch(m_format);
    QString result;
    int offset = 0;
    while (matches.hasNext())
    {
        const auto match = matches.next();
        result += m_format.mid(offset, match.capturedStart() - offset);
        const auto token = match.captured();
        if (token.startsWith('['))
            result += match.captured(1);
        else
        {
            qint64 value = units.value(token[0]);
            if (token[0] == 'S')
                value /= token.size() == 1 ? 100 : token.size() == 2 ? 10 : 1;
            result += QString::number(value).rightJustified(token.size(), '0');
        }
        offset = match.capturedEnd();
    }
    return result + m_format.mid(offset);
}
void EStatistic::tick()
{
    m_now               = QDateTime::currentMSecsSinceEpoch();
    const qreal left    = remaining();
    const auto revision = m_revision;
    const QPointer<EStatistic> guard(this);
    emit changed(left);
    if (!guard || revision != m_revision)
        return;
    if (left == 0 && !m_finished)
    {
        m_finished = true;
        emit finished();
    }
    if (!guard || revision != m_revision)
        return;
    refreshLayout();
    if (guard && revision == m_revision)
        refreshTimer();
}
void EStatistic::stop()
{
    m_timer.stop();
}
void EStatistic::refreshTimer()
{
    if (m_countdown && isVisible() && isEnabled() && !m_finished)
    {
        QString tokens = m_format;
        tokens.remove(QRegularExpression(QStringLiteral("\\[[^\\]]*\\]")));
        const int interval = QRegularExpression("S{2,3}").match(tokens).hasMatch() ? 30
                             : tokens.contains('S')                                ? 100
                                                                                   : 250;
        if (!m_timer.isActive() || m_timer.interval() != interval)
            m_timer.start(interval);
    }
    else
        m_timer.stop();
}
QSize EStatistic::sizeHint() const
{
    const QSize title    = m_titleWidget       ? statisticContentSize(m_titleWidget)
                           : m_title.isEmpty() ? QSize(0, 0)
                                               : m_label->sizeHint();
    const QSize value    = m_valueLabel->text().isEmpty() ? QSize(0, 0) : m_valueLabel->sizeHint();
    const QSize prefix   = m_prefixWidget ? statisticContentSize(m_prefixWidget) : QSize(0, 0);
    const QSize suffix   = m_suffixWidget ? statisticContentSize(m_suffixWidget) : QSize(0, 0);
    const bool hasPrefix = prefix.width() > 0 && prefix.height() > 0;
    const bool hasSuffix = suffix.width() > 0 && suffix.height() > 0;
    const int count      = int(hasPrefix) + int(hasSuffix) + int(value.width() > 0 && value.height() > 0);
    const int rowWidth =
        value.width() + (hasPrefix ? prefix.width() : 0) + (hasSuffix ? suffix.width() : 0) + qMax(0, count - 1) * 4;
    const int rowHeight = qMax(value.height(), qMax(hasPrefix ? prefix.height() : 0, hasSuffix ? suffix.height() : 0));
    const bool hasTitle = title.width() > 0 && title.height() > 0;
    return QSize(qMax(hasTitle ? title.width() : 0, rowWidth),
                 (hasTitle ? title.height() : 0) + (hasTitle && rowHeight > 0 ? 8 : 0) + rowHeight);
}
void EStatistic::setTitleWidget(QWidget *widget)
{
    replaceContent(m_titleWidget, widget);
}
void EStatistic::setPrefixWidget(QWidget *widget)
{
    replaceContent(m_prefixWidget, widget);
}
void EStatistic::setSuffixWidget(QWidget *widget)
{
    replaceContent(m_suffixWidget, widget);
}
void EStatistic::replaceContent(QPointer<QWidget> &slot, QWidget *widget)
{
    if (slot == widget ||
        widget && (widget == this || widget == m_label || widget == m_valueLabel || widget == m_titleWidget ||
                   widget == m_prefixWidget || widget == m_suffixWidget || widget->isAncestorOf(this)))
        return;
    const QPointer<EStatistic> guard(this);
    const QPointer<QWidget> previous(slot);
    const QPointer<QWidget> replacement(widget);
    slot = widget;
    if (widget)
    {
        connect(widget, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &EStatistic::refreshLayout); });
        widget->setParent(this);
    }
    if (previous)
        previous->setParent(nullptr);
    delete previous.data();
    if (guard && slot == replacement)
        refreshLayout();
}
void EStatistic::refreshLayout()
{
    const QPointer<EStatistic> guard(this);
    const auto revision = m_revision;
    const auto value    = displayValue();
    if (!guard || revision != m_revision)
        return;
    m_label->setFont(EControlStyle::font(1));
    m_label->setColor(EControlStyle::tokens().textRegular);
    auto valueFont = EControlStyle::font(1);
    valueFont.setPixelSize(28);
    m_valueLabel->setFont(valueFont);
    m_valueLabel->setColor(EControlStyle::tokens().textPrimary);
    m_valueLabel->setText((m_prefixWidget ? QString() : m_prefix) + value + (m_suffixWidget ? QString() : m_suffix));
    const QSize title = m_titleWidget       ? statisticContentSize(m_titleWidget)
                        : m_title.isEmpty() ? QSize(0, 0)
                                            : m_label->sizeHint();
    const int y       = title.width() > 0 && title.height() > 0 ? title.height() + 8 : 0;
    m_label->setGeometry(QRect(QPoint(), m_label->sizeHint()));
    m_label->setVisible(!m_titleWidget && !m_title.isEmpty());
    if (m_titleWidget)
    {
        const auto content = m_titleWidget;
        content->setGeometry(QRect(QPoint(), title));
        if (!guard || !content || content != m_titleWidget)
            return;
        content->show();
        if (!guard)
            return;
    }
    int x = 0;
    for (int index : {0, 1})
    {
        const auto content = index == 0 ? m_prefixWidget : m_suffixWidget;
        if (index == 1)
        {
            const auto size = m_valueLabel->sizeHint();
            m_valueLabel->setGeometry(QRect(QPoint(x, y), size));
            if (!m_valueLabel->text().isEmpty() && size.width() > 0 && size.height() > 0)
                x += size.width() + 4;
        }
        if (!content)
            continue;
        const auto size = statisticContentSize(content);
        content->setGeometry(QRect(QPoint(x, y), size));
        if (!guard || !content)
            return;
        content->show();
        if (!guard)
            return;
        if (size.width() > 0 && size.height() > 0)
            x += size.width() + 4;
    }
    updateGeometry();
    update();
}
bool EStatistic::event(QEvent *event)
{
    const QPointer<EStatistic> guard(this);
    const bool result = QWidget::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::Show && m_countdown)
        tick();
    else if (event->type() == QEvent::Hide || event->type() == QEvent::EnabledChange)
        refreshTimer();
    else if (event->type() == QEvent::LayoutRequest || event->type() == QEvent::Resize ||
             event->type() == QEvent::LocaleChange)
        refreshLayout();
    return result;
}
void EStatistic::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    EControlStyle::drawTextOverflow(painter, m_label, this);
    EControlStyle::drawTextOverflow(painter, m_valueLabel, this);
}
ECountdown::ECountdown(QWidget *parent) : EStatistic(parent)
{
    connect(this, &EStatistic::finished, this, &ECountdown::finish);
    setCountdown(true);
}
void ECountdown::setDeadline(const QDateTime &deadline)
{
    if (deadline.isValid())
        setValue(deadline.toMSecsSinceEpoch());
}
class ESegmentButton : public ETextButton
{
public:
    ~ESegmentButton() override;
    ESegmentButton(EContainer *labels, QWidget *parent);

    void hideLabel();
    QSizeF naturalSize() const;
    QSize sizeHint() const override;
    void setSelected(bool selected);
    void setContent(QWidget *content);

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    void syncLabel();

    QPointer<EText> m_label;
    bool m_selected = false;
    QPointer<QWidget> m_content;
};
ESegmentButton::ESegmentButton(EContainer *labels, QWidget *parent) : ETextButton(parent), m_label(new EText(labels))
{
    setProperty("euiCustomButtonPainting", true);
    setFocusPolicy(Qt::NoFocus);
    m_label->setAlignment(Qt::AlignCenter);
    m_label->setAttribute(Qt::WA_TransparentForMouseEvents);
}
ESegmentButton::~ESegmentButton()
{
    delete m_label.data();
}
void ESegmentButton::hideLabel()
{
    m_label->hide();
}
QSize ESegmentButton::sizeHint() const
{
    const auto size = naturalSize();
    return QSize(qCeil(size.width()), qRound(size.height()));
}
QSizeF ESegmentButton::naturalSize() const
{
    const int padding = EControlStyle::padding(int(controlSize()));
    const auto font   = EControlStyle::font(int(controlSize()), true);
    qreal width       = 0;
    if (Qt::mightBeRichText(text()))
    {
        QTextDocument document;
        document.setDocumentMargin(0);
        document.setDefaultFont(font);
        document.setUseDesignMetrics(true);
        document.setHtml(text());
        width = document.idealWidth();
    }
    else
        for (const auto &line : text().split('\n'))
            width = qMax(width, EControlStyle::textSizeF(line, font).width());
    if (m_content)
        width = m_content->sizeHint().expandedTo(m_content->minimumSize()).width();
    return QSizeF(width + padding * 2, EControlStyle::height(int(controlSize())));
}
void ESegmentButton::setSelected(bool selected)
{
    m_selected = selected;
    update();
}
void ESegmentButton::setContent(QWidget *content)
{
    m_content = content;
    if (content)
    {
        content->setParent(this);
        content->setAttribute(Qt::WA_TransparentForMouseEvents);
        content->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        auto *row         = new QHBoxLayout(this);
        const int padding = EControlStyle::padding(int(controlSize()));
        row->setContentsMargins(padding, 6, padding, 6);
        row->setSizeConstraint(QLayout::SetNoConstraint);
        row->addWidget(content);
    }
    m_label->setVisible(!content);
}
void ESegmentButton::keyPressEvent(QKeyEvent *event)
{
    if (event->key() >= Qt::Key_Left && event->key() <= Qt::Key_Down)
        QApplication::sendEvent(parentWidget(), event);
    else
        ETextButton::keyPressEvent(event);
}
void ESegmentButton::paintEvent(QPaintEvent *)
{
    syncLabel();
    QPainter painter(this);
    const auto layoutArea = property("euiLayoutRect").toRectF();
    if (m_selected)
        EControlStyle::drawSurface(painter,
                                   QRectF(0, 0, layoutArea.isValid() ? layoutArea.width() : width(), height()),
                                   3,
                                   EControlStyle::tokens().surface);
}
void ESegmentButton::syncLabel()
{
    const auto font       = EControlStyle::font(int(controlSize()), true);
    const auto area       = property("euiLayoutRect").toRectF();
    const int padding     = EControlStyle::padding(int(controlSize()));
    const qreal available = (area.isValid() ? area.width() : width()) - padding * 2;
    m_label->setFont(font);
    const auto lines = text().split('\n');
    m_label->setText(lines.size() > 1 ? QFontMetrics(font).elidedText(
                                            lines.first() + QChar(0x2026), Qt::ElideRight, qMax(0, qFloor(available)))
                                      : text());
    m_label->setColor(
        EControlStyle::colors(m_selected ? 1 : 0, true, false, !m_selected && underMouse(), false, isEnabled()).text);
    m_label->setTruncated(true);
    m_label->setLineClamp(0);
    m_label->setWordWrap(false);
    const auto *group  = qobject_cast<ESegmented *>(parentWidget());
    const bool natural = group && !group->block();
    const int extent   = qMax(0, natural ? qCeil(available) : qFloor(available));
    m_label->setGeometry(x() + padding, y() + 6, extent, qMax(0, height() - 12));
    m_label->setProperty("euiTextWidth", available);
    m_label->setProperty("euiTextOffsetX", area.x() - qRound(area.x()));
    m_label->setVisible(!m_content && available > 0);
}
ESegmented::ESegmented(QWidget *parent) : QWidget(parent), m_labels(new EContainer(this))
{
    delete m_labels->contentLayout();
    m_labels->setAttribute(Qt::WA_TransparentForMouseEvents);
    setFocusPolicy(Qt::StrongFocus);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
}
bool ESegmented::block() const
{
    return m_block;
}
int ESegmented::currentIndex() const
{
    return m_currentIndex;
}
QVariant ESegmented::currentItem() const
{
    return m_model.value(m_currentIndex);
}
QVariant ESegmented::currentValue() const
{
    return itemValue(m_currentIndex);
}
QString ESegmented::value() const
{
    return currentValue().toString();
}
QVariant ESegmented::itemValue(int index) const
{
    const QVariant item = m_model.value(index);
    return item.userType() == QMetaType::QVariantMap ? item.toMap().value(m_props.value("value", "value").toString())
                                                     : item;
}
QString ESegmented::itemLabel(int index) const
{
    const QVariant item = m_model.value(index);
    if (item.userType() != QMetaType::QVariantMap)
        return item.toString();
    const auto values = item.toMap();
    const auto key    = m_props.value("label", "label").toString();
    const auto label  = values.value(key, itemValue(index));
    return !values.contains(key) && !label.isValid() ? QStringLiteral("undefined")
           : label.isNull()                          ? QStringLiteral("null")
                                                     : label.toString();
}
bool ESegmented::itemDisabled(int index) const
{
    return m_model.value(index).toMap().value(m_props.value("disabled", "disabled").toString()).toBool();
}
void ESegmented::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    rebuild();
}
void ESegmented::setBlock(bool block)
{
    m_block = block;
    const QPointer<ESegmented> guard(this);
    positionOptions();
    if (guard)
        updateGeometry();
}
void ESegmented::setDirection(Qt::Orientation direction)
{
    m_direction = direction;
    const QPointer<ESegmented> guard(this);
    positionOptions();
    if (guard)
        updateGeometry();
}
void ESegmented::setModel(const QVariantList &model)
{
    m_model = model;
    if (m_currentIndex < 0 || m_currentIndex >= model.size() || itemDisabled(m_currentIndex))
    {
        m_currentIndex = -1;
        for (int i = 0; i < model.size(); ++i)
            if (!itemDisabled(i))
            {
                m_currentIndex = i;
                break;
            }
    }
    rebuild();
}
void ESegmented::setOptions(const QStringList &options)
{
    QVariantList model;
    for (const auto &option : options)
        model.append(option);
    setModel(model);
}
void ESegmented::setProps(const QVariantMap &props)
{
    m_props = props;
    setModel(m_model);
}
void ESegmented::setOptionFactory(std::function<QWidget *(const QVariant &, bool, QWidget *)> factory)
{
    m_optionFactory = std::move(factory);
    rebuild();
}
void ESegmented::setCurrentIndex(int index)
{
    if (m_currentIndex == index)
        return;
    m_currentIndex = index;
    const QPointer<ESegmented> guard(this);
    for (int i = 0; i < m_options.size(); ++i)
    {
        if (m_options[i])
            static_cast<ESegmentButton *>(m_options[i].data())->setSelected(i == index);
        if (m_optionFactory)
        {
            rebuild();
            break;
        }
    }
    if (guard)
        emit changed(value());
}
void ESegmented::setValue(const QString &value)
{
    for (int i = 0; i < m_model.size(); ++i)
        if (QJsonValue::fromVariant(itemValue(i)) == QJsonValue(value) && !itemDisabled(i))
        {
            setCurrentIndex(i);
            return;
        }
}
bool ESegmented::selectValue(const QVariant &value)
{
    for (int i = 0; i < m_model.size(); ++i)
        if (QJsonValue::fromVariant(itemValue(i)) == QJsonValue::fromVariant(value))
            return select(i);
    return false;
}
bool ESegmented::select(int index)
{
    if (!isEnabled() || index < 0 || index >= m_model.size() || itemDisabled(index))
        return false;
    const QPointer<ESegmented> guard(this);
    setCurrentIndex(index);
    if (guard)
        emit selected(currentValue(), index);
    return true;
}
bool ESegmented::moveSelection(int offset)
{
    if (m_model.isEmpty())
        return false;
    for (int step = 1; step <= m_model.size(); ++step)
    {
        const int index = int((qint64(m_currentIndex) + qint64(offset) * step % m_model.size() + m_model.size() * 2) %
                              m_model.size());
        if (!itemDisabled(index))
            return select(index);
    }
    return false;
}
QSize ESegmented::sizeHint() const
{
    qreal width = 0, height = 0;
    for (const auto &option : m_options)
    {
        if (!option)
            continue;
        const auto hint = static_cast<ESegmentButton *>(option.data())->naturalSize();
        if (m_direction == Qt::Vertical)
        {
            width = qMax(width, hint.width());
            height += hint.height();
        }
        else
        {
            width += hint.width();
            height = qMax(height, hint.height());
        }
    }
    const int gaps = qMax(0, int(m_options.size()) - 1) * 3;
    return QSize(m_block && !m_options.isEmpty() && testAttribute(Qt::WA_Resized)
                     ? this->width()
                     : qCeil(width) + 6 + (m_direction == Qt::Horizontal ? gaps : 0),
                 qRound(height) + 6 + (m_direction == Qt::Vertical ? gaps : 0));
}
void ESegmented::rebuild()
{
    const auto revision = ++m_revision;
    if (m_rebuilding)
        return;
    m_rebuilding = true;
    const QPointer<ESegmented> guard(this);
    const auto previous = m_options;
    m_options.clear();
    for (const auto &option : previous)
    {
        if (option)
        {
            option->hide();
            static_cast<ESegmentButton *>(option.data())->hideLabel();
            if (!guard)
                return;
            if (option)
                option->deleteLater();
        }
    }
    for (int i = 0; i < m_model.size(); ++i)
    {
        auto *button = new ESegmentButton(m_labels, this);
        button->setText(itemLabel(i));
        button->setSize(m_size);
        button->setSelected(i == m_currentIndex);
        button->setEnabled(!itemDisabled(i));
        if (m_optionFactory)
        {
            const auto factory = m_optionFactory;
            auto *content      = factory(m_model[i], i == m_currentIndex, button);
            if (!guard)
                return;
            if (content &&
                (content == this || content == button || content == m_labels || m_labels->isAncestorOf(content) ||
                 content->isAncestorOf(this) || m_options.contains(content)))
                content = nullptr;
            if (revision != m_revision)
            {
                if (content && !button->isAncestorOf(content))
                    delete content;
                if (!guard)
                    return;
                delete button;
                if (guard)
                {
                    m_rebuilding = false;
                    rebuild();
                }
                return;
            }
            button->setContent(content);
            if (!guard)
                return;
        }
        connect(button, &QPushButton::clicked, this, [this, i] { select(i); });
        m_options.append(button);
        button->show();
        if (!guard)
            return;
    }
    m_rebuilding = false;
    m_labels->raise();
    positionOptions();
    if (!guard)
        return;
    updateGeometry();
    update();
}
void ESegmented::positionOptions()
{
    const QPointer<ESegmented> guard(this);
    qreal main         = 3;
    qreal contentWidth = 0;
    const int count    = m_options.size();
    const auto options = m_options;
    m_labels->setGeometry(rect());
    for (const auto &option : options)
    {
        if (!option)
            continue;
        const auto hint   = static_cast<ESegmentButton *>(option.data())->naturalSize();
        const qreal width = m_block ? m_direction == Qt::Vertical
                                          ? qMax(0, this->width() - 6)
                                          : qMax(qreal(0), (this->width() - 6. - 3 * (count - 1)) / qMax(1, count))
                                    : hint.width();
        const qreal x     = m_direction == Qt::Horizontal ? main : 3;
        const qreal y     = m_direction == Qt::Vertical ? main : 3;
        option->setProperty("euiLayoutRect", QRectF(x, y, width, hint.height()));
        if (!guard || !option)
            return;
        option->setGeometry(qRound(x), qRound(y), qCeil(width), qRound(hint.height()));
        if (!guard)
            return;
        contentWidth = qMax(contentWidth, x + width + 3);
        main += (m_direction == Qt::Horizontal ? width : hint.height()) + 3;
    }
    m_contentWidth = contentWidth;
}
void ESegmented::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    positionOptions();
}
void ESegmented::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_Up)
        moveSelection(-1);
    else if (event->key() == Qt::Key_Right || event->key() == Qt::Key_Down)
        moveSelection(1);
    else
    {
        QWidget::keyPressEvent(event);
        return;
    }
    event->accept();
}
void ESegmented::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    // The viewport rounds to pixels, while a naturally sized background retains its fractional width.
    const qreal surface = qRound(m_contentWidth) == width() ? m_contentWidth : width();
    EControlStyle::drawSurface(painter, QRectF(0, 0, surface, height()), 4, EControlStyle::tokens().surfaceHover);
    for (auto *text : findChildren<EText *>())
        EControlStyle::drawTextOverflow(painter, text, this);
}
namespace
{
QString collapseKey(const QVariantMap &entry, int index)
{
    return !entry.contains("name")        ? QString::number(index)
           : entry.value("name").isNull() ? QStringLiteral("null")
                                          : entry.value("name").toString();
}
bool collapseTruthy(const QVariant &value)
{
    const auto json = QJsonValue::fromVariant(value);
    return json.isString()   ? !json.toString().isEmpty()
           : json.isBool()   ? json.toBool()
           : json.isDouble() ? json.toDouble() != 0
                             : json.isArray() || json.isObject();
}
}
class ECollapseHeading : public ETextButton
{
public:
    explicit ECollapseHeading(const QVariantMap &entry, QWidget *parent);

    void setLeftIcon(bool left);
    void setExpanded(bool expanded);
    void setIconWidget(QWidget *widget);
    void setTitleWidget(QWidget *widget);
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void positionSlots();

    EText *m_label;
    QVariantMap m_entry;
    bool m_left     = false;
    bool m_expanded = false;
    QPointer<QWidget> m_icon;
    QPointer<QWidget> m_title;
};
ECollapseHeading::ECollapseHeading(const QVariantMap &entry, QWidget *parent)
    : ETextButton(parent), m_label(new EText(this)), m_entry(entry)
{
    setProperty("euiCustomButtonPainting", true);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setText(collapseTruthy(entry.value("title")) ? entry.value("title").toString() : entry.value("name").toString());
    setEnabled(!collapseTruthy(entry.value("disabled")));
    setFixedHeight(48);
    const auto lines = text().split('\n');
    m_label->setText(lines.size() > 1 ? lines.first() + QChar(0x2026) : text());
    m_label->setFont(EControlStyle::font(1));
    m_label->setTruncated(true);
    m_label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_label->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_label->setProperty("euiCollapseSlot", true);
}
QSize ECollapseHeading::minimumSizeHint() const
{
    return QSize(0, 48);
}
void ECollapseHeading::setExpanded(bool expanded)
{
    m_expanded = expanded;
    QPointer<ECollapseHeading> safe(this);
    if (m_icon)
        m_icon->setProperty("expanded", expanded);
    if (safe)
        update();
}
void ECollapseHeading::setLeftIcon(bool left)
{
    m_left = left;
    QPointer<ECollapseHeading> safe(this);
    positionSlots();
    if (safe)
        update();
}
void ECollapseHeading::setTitleWidget(QWidget *widget)
{
    m_title = widget;
    m_label->setVisible(!widget);
    QPointer<ECollapseHeading> safe(this);
    if (widget)
        widget->setParent(this);
    if (safe)
        positionSlots();
}
void ECollapseHeading::setIconWidget(QWidget *widget)
{
    m_icon = widget;
    QPointer<ECollapseHeading> safe(this);
    if (widget)
        widget->setParent(this);
    if (safe)
        positionSlots();
}
void ECollapseHeading::positionSlots()
{
    QPointer<ECollapseHeading> safe(this);
    m_label->setGeometry(15 + (m_left ? 24 : 0), 0, qMax(0, width() - 54), 48);
    if (m_title)
        m_title->setGeometry(m_left ? 40 : 16, 0, qMax(0, width() - 56), height());
    if (!safe)
        return;
    if (m_icon)
        m_icon->setGeometry(m_left ? 16 : width() - 32, (height() - 16) / 2, 16, 16);
}
void ECollapseHeading::resizeEvent(QResizeEvent *event)
{
    ETextButton::resizeEvent(event);
    positionSlots();
}
void ECollapseHeading::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    const auto colors = EControlStyle::colors(0, false, true, underMouse(), isDown(), isEnabled());
    EControlStyle::drawSurface(painter, rect(), 4, colors.background, colors.background);
    m_label->setColor(isEnabled() ? tokens.textRegular : tokens.textDisabled);
    if (!m_icon)
    {
        const qreal x = m_left ? 16 : width() - 30;
        QFont iconFont("EIcons");
        iconFont.setPixelSize(14);
        const int glyphHeight = QFontMetrics(iconFont).height();
        painter.translate(x + 7, qRound(height() / 2.) - qRound(glyphHeight / 2.) + glyphHeight / 2.);
        if (m_expanded)
            painter.rotate(90);
        EControlStyle::drawIcon(painter,
                                QRectF(-7, -glyphHeight / 2., 14, glyphHeight),
                                m_entry.value("icon", int(EIcons::IconType::CHEVRON_RIGHT)).toInt(),
                                tokens.textRegular,
                                14);
    }
}
ECollapse::ECollapse(QWidget *parent) : EContainer(parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    contentLayout()->setSpacing(0);
    contentLayout()->setAlignment(Qt::AlignTop);
    connect(ETheme::instance(), &ETheme::changed, this, &ECollapse::refreshPanels);
    rebuild();
}
bool ECollapse::accordion() const
{
    return m_accordion;
}
QStringList ECollapse::activeNames() const
{
    return m_activeNames;
}
QStringList ECollapse::pendingNames() const
{
    return m_pendingNames;
}
int ECollapse::indexOf(const QString &name) const
{
    for (int i = 0; i < m_model.size(); ++i)
        if (collapseTruthy(m_model[i]) && collapseKey(m_model[i].toMap(), i) == name)
            return i;
    return -1;
}
bool ECollapse::isExpanded(const QString &name) const
{
    return m_activeNames.contains(name);
}
void ECollapse::normalizeActiveNames()
{
    QStringList active;
    for (const auto &name : m_activeNames)
        if (indexOf(name) >= 0 && !active.contains(name) && (!m_accordion || active.isEmpty()))
            active.append(name);
    m_activeNames = active;
}
void ECollapse::setActiveNames(const QStringList &names)
{
    m_activeNames = names;
    normalizeActiveNames();
    refreshPanels();
}
void ECollapse::setAccordion(bool accordion)
{
    m_accordion = accordion;
    normalizeActiveNames();
    refreshPanels();
}
void ECollapse::setModel(const QVariantList &model)
{
    ++m_revision;
    for (auto *collection : {&m_titles, &m_icons, &m_factoryContents})
    {
        const auto previous = *collection;
        collection->clear();
        for (auto content : previous)
            if (content)
                content->deleteLater();
    }
    m_model = model;
    normalizeActiveNames();
    for (auto it = m_contents.begin(); it != m_contents.end();)
    {
        if (indexOf(it.key()) < 0)
        {
            if (it.value())
                it.value()->deleteLater();
            it = m_contents.erase(it);
        }
        else
            ++it;
    }
    rebuild();
}
void ECollapse::setExpandIconPosition(const QString &position)
{
    m_iconPosition = position;
    refreshPanels();
}
void ECollapse::setBeforeCollapse(std::function<bool(const QString &, bool)> guard)
{
    m_guard      = std::move(guard);
    m_asyncGuard = {};
}
void ECollapse::setBeforeCollapseAsync(std::function<void(const QString &, bool, std::function<void(bool)>)> guard)
{
    m_asyncGuard = std::move(guard);
    m_guard      = {};
}
void ECollapse::setTitleFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory)
{
    m_titleFactory      = std::move(factory);
    const auto previous = m_titles;
    m_titles.clear();
    for (auto content : previous)
        if (content)
            content->deleteLater();
    rebuild();
}
void ECollapse::setIconFactory(std::function<QWidget *(const QVariantMap &, bool, QWidget *)> factory)
{
    m_iconFactory       = std::move(factory);
    const auto previous = m_icons;
    m_icons.clear();
    for (auto content : previous)
        if (content)
            content->deleteLater();
    rebuild();
}
void ECollapse::setContentFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory)
{
    m_contentFactory    = std::move(factory);
    const auto previous = m_factoryContents;
    m_factoryContents.clear();
    for (auto content : previous)
        if (content)
            content->deleteLater();
    rebuild();
}
bool ECollapse::applyToggle(const QString &name)
{
    const int index = indexOf(name);
    if (!isEnabled() || index < 0 || collapseTruthy(m_model[index].toMap().value("disabled")))
        return false;
    if (isExpanded(name))
        m_activeNames.removeAll(name);
    else
    {
        if (m_accordion)
            m_activeNames.clear();
        m_activeNames.append(name);
    }
    QPointer<ECollapse> safe(this);
    refreshPanels();
    if (safe)
        emit changed(m_activeNames);
    return true;
}
bool ECollapse::toggle(const QString &name)
{
    const int index = indexOf(name);
    if (!isEnabled() || index < 0 || collapseTruthy(m_model[index].toMap().value("disabled")) ||
        m_pendingNames.contains(name))
        return false;
    QPointer<ECollapse> owner(this);
    const auto guard      = m_guard;
    const auto asyncGuard = m_asyncGuard;
    try
    {
        if (asyncGuard)
        {
            const auto revision = m_revision;
            QPointer<ECollapse> safe(this);
            const auto settled = std::make_shared<bool>(false);
            m_pendingNames.append(name);
            asyncGuard(name,
                       !isExpanded(name),
                       [safe, name, revision, settled](bool accepted)
                       {
                           if (!safe)
                               return;
                           QMetaObject::invokeMethod(
                               safe,
                               [safe, name, revision, settled, accepted]
                               {
                                   if (!safe || *settled)
                                       return;
                                   *settled = true;
                                   if (!safe->m_pendingNames.removeAll(name))
                                       return;
                                   if (accepted && revision == safe->m_revision)
                                       safe->applyToggle(name);
                               },
                               Qt::AutoConnection);
                       });
            return true;
        }
        const bool accepted = !guard || guard(name, !isExpanded(name));
        return owner && accepted && applyToggle(name);
    }
    catch (...)
    {
        if (owner)
            m_pendingNames.removeAll(name);
        return false;
    }
}
void ECollapse::addPanel(const QString &title, QWidget *content, bool expanded)
{
    if (content && (content == this || content->isAncestorOf(this) || isAncestorOf(content)))
        return;
    const QString name = QString::number(m_model.size());
    m_model.append(QVariantMap{{"name", name}, {"title", title}});
    if (content)
    {
        content->setParent(this);
        m_contents.insert(name, content);
    }
    if (expanded)
        m_activeNames.append(name);
    normalizeActiveNames();
    ++m_revision;
    rebuild();
}
QSize ECollapse::sizeHint() const
{
    return QSize(480,
                 contentLayout()->hasHeightForWidth()
                     ? contentLayout()->heightForWidth(testAttribute(Qt::WA_Resized) ? width() : 480)
                     : contentLayout()->sizeHint().height());
}
void ECollapse::resizeBodies()
{
    for (auto *body : findChildren<EContainer *>(QString(), Qt::FindDirectChildrenOnly))
        if (body->property("euiCollapseBody").toBool() && !body->isHidden())
            body->setFixedHeight(body->contentLayout()->heightForWidth(width()));
    contentLayout()->invalidate();
    contentLayout()->activate();
}
void ECollapse::refreshPanels()
{
    QPointer<ECollapse> safe(this);
    QList<QPointer<QWidget>> entries;
    for (auto *entry : findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
        entries.append(entry);
    for (auto entry : entries)
    {
        if (!entry)
            continue;
        if (auto *heading = dynamic_cast<ECollapseHeading *>(entry.data()))
        {
            if (contentLayout()->indexOf(heading) < 0)
                continue;
            heading->setExpanded(isExpanded(heading->property("euiCollapseName").toString()));
            if (!safe)
                return;
            if (!entry)
                continue;
            heading->setLeftIcon(m_iconPosition == "left");
            if (!safe)
                return;
            if (entry)
                heading->update();
        }
        else if (contentLayout()->indexOf(entry) >= 0)
        {
            if (entry->property("euiCollapseName").isValid())
                entry->setVisible(isExpanded(entry->property("euiCollapseName").toString()));
            else if (qobject_cast<QFrame *>(entry.data()))
                entry->setStyleSheet(
                    QStringLiteral("background:%1;min-height:1px;").arg(EControlStyle::tokens().border.name()));
            if (!safe)
                return;
        }
    }
    for (auto *text : findChildren<EText *>())
        if (text->parentWidget()->property("euiCollapseBody").toBool())
            text->setColor(EControlStyle::tokens().textRegular);
    resizeBodies();
    updateGeometry();
}
void ECollapse::resizeEvent(QResizeEvent *event)
{
    EContainer::resizeEvent(event);
    resizeBodies();
    updateGeometry();
}
void ECollapse::rebuild()
{
    ++m_buildRevision;
    if (m_rebuilding)
        return;
    m_rebuilding = true;
    QPointer<ECollapse> safe(this);
    do
    {
        const auto revision       = m_buildRevision;
        const auto model          = m_model;
        const auto titleFactory   = m_titleFactory;
        const auto iconFactory    = m_iconFactory;
        const auto contentFactory = m_contentFactory;
        while (auto *item = contentLayout()->takeAt(0))
        {
            QPointer<QWidget> widget = item->widget();
            delete item;
            bool saved = false;
            for (auto content : m_contents)
                if (content == widget)
                    saved = true;
            for (auto content : m_factoryContents)
                if (content == widget)
                    saved = true;
            if (widget)
            {
                for (const auto *collection : {&m_titles, &m_icons})
                {
                    const auto products = *collection;
                    for (auto content : products)
                        if (content && widget && widget->isAncestorOf(content))
                        {
                            content->hide();
                            if (!safe)
                                return;
                            if (content)
                                content->setParent(this);
                            if (!safe)
                                return;
                        }
                }
                if (!widget)
                    continue;
                widget->hide();
                if (!safe)
                    return;
                if (!saved && widget)
                    widget->deleteLater();
            }
        }
        const auto border = [this]
        {
            auto *line = new QFrame(this);
            line->setFixedHeight(1);
            line->setStyleSheet(
                QStringLiteral("background:%1;min-height:1px;").arg(EControlStyle::tokens().border.name()));
            contentLayout()->addWidget(line);
            line->show();
        };
        for (int i = 0; i < model.size(); ++i)
        {
            auto entry         = model[i].toMap();
            const QString name = collapseKey(entry, i);
            entry.insert("name", name);
            border();
            auto *button = new ECollapseHeading(entry, this);
            button->setExpanded(isExpanded(name));
            button->setLeftIcon(m_iconPosition == "left");
            button->setProperty("euiCollapseName", name);
            const auto create = [&](auto factory) -> QPointer<QWidget>
            {
                QPointer<QWidget> content = factory();
                if (!content || !safe)
                {
                    if (content && !content->parentWidget())
                        delete content.data();
                    return nullptr;
                }
                if (content == this || content == button || content->isAncestorOf(this) ||
                    content->property("euiCollapseSlot").toBool() || contentLayout()->indexOf(content) >= 0 ||
                    button->isAncestorOf(content) && content->parentWidget() != button)
                    return nullptr;
                if (revision != m_buildRevision)
                {
                    content->deleteLater();
                    return nullptr;
                }
                content->setProperty("euiCollapseSlot", true);
                return content;
            };
            if (titleFactory)
            {
                auto content = m_titles.value(i);
                if (!content)
                    content = create([&] { return titleFactory(entry, button); });
                if (!safe)
                    return;
                if (revision != m_buildRevision)
                {
                    button->deleteLater();
                    break;
                }
                button->setTitleWidget(content);
                if (!safe)
                    return;
                if (content)
                {
                    m_titles.insert(i, content);
                    if (content)
                        content->show();
                    if (!safe)
                        return;
                }
            }
            if (iconFactory)
            {
                auto content = m_icons.value(i);
                if (!content)
                    content = create([&] { return iconFactory(entry, isExpanded(name), button); });
                if (!safe)
                    return;
                if (revision != m_buildRevision)
                {
                    button->deleteLater();
                    break;
                }
                button->setIconWidget(content);
                if (!safe)
                    return;
                if (content)
                {
                    m_icons.insert(i, content);
                    content->setProperty("expanded", isExpanded(name));
                    if (!safe)
                        return;
                    if (content)
                        content->show();
                    if (!safe)
                        return;
                }
            }
            contentLayout()->addWidget(button);
            connect(button, &QPushButton::clicked, this, [this, name] { toggle(name); });
            button->show();
            if (!safe)
                return;
            QPointer<QWidget> content = m_contents.value(name);
            if (!content)
                content = m_factoryContents.value(i);
            if (!content && contentFactory)
            {
                content = create([&] { return contentFactory(entry, this); });
                if (!safe)
                    return;
                if (revision != m_buildRevision)
                    break;
                if (content)
                    m_factoryContents.insert(i, content);
            }
            if (!content)
            {
                auto *body = new EContainer(this);
                body->setProperty("euiCollapseBody", true);
                body->contentLayout()->setContentsMargins(16, 16, 16, 16);
                body->contentLayout()->setSpacing(0);
                auto *text = new EText(
                    collapseTruthy(entry.value("content")) ? entry.value("content").toString() : QString(), body);
                text->setWordWrap(true);
                text->setAlignment(Qt::AlignLeft);
                text->setFont(EControlStyle::font(1));
                text->setColor(EControlStyle::tokens().textRegular);
                body->addWidget(text);
                content = body;
            }
            content->setProperty("euiCollapseName", name);
            if (!safe)
                return;
            if (!content)
                continue;
            contentLayout()->addWidget(content);
            if (!safe)
                return;
            if (!content)
                continue;
            content->setVisible(isExpanded(name));
            if (!safe)
                return;
            if (revision != m_buildRevision)
                break;
        }
        if (revision == m_buildRevision)
        {
            border();
            resizeBodies();
            updateGeometry();
            break;
        }
    } while (safe);
    if (safe)
        m_rebuilding = false;
}
namespace
{
int dataText(QPainter *painter,
             const QString &text,
             const QFont &font,
             qreal width,
             const QPointF &position,
             bool right,
             bool wrap)
{
    if (Qt::mightBeRichText(text))
    {
        QTextDocument document;
        document.setDocumentMargin(0);
        document.setDefaultFont(font);
        document.setUseDesignMetrics(true);
        auto option = document.defaultTextOption();
        option.setWrapMode(wrap ? QTextOption::WordWrap : QTextOption::NoWrap);
        option.setAlignment(right ? Qt::AlignRight : Qt::AlignLeft);
        document.setDefaultTextOption(option);
        document.setHtml(text);
        document.setTextWidth(qMax(qreal(0), width));
        if (painter)
        {
            painter->save();
            painter->translate(position);
            QAbstractTextDocumentLayout::PaintContext context;
            context.palette.setColor(QPalette::Text, painter->pen().color());
            document.documentLayout()->draw(painter, context);
            painter->restore();
        }
        return qRound(document.size().height());
    }
    auto value = text;
    value.replace('\n', QChar::LineSeparator);
    QTextLayout layout(value, font);
    QTextOption option;
    option.setWrapMode(wrap ? QTextOption::WordWrap : QTextOption::NoWrap);
    option.setUseDesignMetrics(true);
    option.setAlignment(right ? Qt::AlignRight : Qt::AlignLeft);
    layout.setTextOption(option);
    layout.beginLayout();
    int height           = 0;
    const int lineHeight = qCeil(QFontMetricsF(font).height());
    while (true)
    {
        auto line = layout.createLine();
        if (!line.isValid())
            break;
        line.setLineWidth(qMax(qreal(0), width));
        line.setPosition(QPointF(0, height));
        height += lineHeight;
    }
    layout.endLayout();
    if (painter)
    {
        painter->setFont(font);
        for (int i = 0; i < layout.lineCount(); ++i)
            EControlStyle::drawTextLine(*painter, layout.lineAt(i), position);
    }
    return qMax(height, lineHeight);
}
}
ETimeline::ETimeline(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
}
bool ETimeline::reverse() const
{
    return m_reverse;
}
QString ETimeline::mode() const
{
    return m_mode;
}
QVariantList ETimeline::displayEvents() const
{
    auto model = m_model;
    if (m_reverse)
        std::reverse(model.begin(), model.end());
    return model;
}
void ETimeline::setModel(const QVariantList &model)
{
    m_model = model;
    rebuild();
}
void ETimeline::setReverse(bool reverse)
{
    m_reverse = reverse;
    rebuild();
}
void ETimeline::setMode(const QString &mode)
{
    m_mode = mode;
    QPointer<ETimeline> safe(this);
    positionItems();
    if (!safe)
        return;
    updateGeometry();
    update();
}
void ETimeline::setItems(const QStringList &items)
{
    QVariantList model;
    for (const auto &item : items)
        model.append(QVariantMap{{"content", item}});
    setModel(model);
}
void ETimeline::setDotFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory)
{
    m_dotFactory = std::move(factory);
    rebuild(true, false);
}
void ETimeline::setContentFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> factory)
{
    m_contentFactory = std::move(factory);
    rebuild(false, true);
}
int ETimeline::itemHeight(int index, int width) const
{
    const auto entry        = displayEvents().value(index).toMap();
    const bool alternate    = m_mode == "alternate" || m_mode == "alternate-reverse";
    const qreal columnWidth = qMax(qreal(0), alternate ? width / 2. - 22 : width - 28);
    const auto content      = m_contents.value(index);
    QPointer<const ETimeline> safe(this);
    const int minimum = content ? content->minimumHeight() : 0;
    const int maximum = content ? content->maximumHeight() : 0;
    const int contentHeight =
        content ? qBound(minimum,
                         content->hasHeightForWidth() ? content->heightForWidth(qFloor(columnWidth))
                                                      : content->sizeHint().height(),
                         maximum)
                : dataText(nullptr,
                           collapseTruthy(entry.value("content")) ? entry.value("content").toString() : QString(),
                           font(),
                           columnWidth,
                           {},
                           false,
                           true);
    if (!safe)
        return 0;
    const int timestampHeight =
        entry.value("hideTimestamp").toBool()
            ? 0
            : dataText(nullptr,
                       collapseTruthy(entry.value("timestamp")) ? entry.value("timestamp").toString() : QString(),
                       EControlStyle::font(0),
                       columnWidth,
                       {},
                       false,
                       false);
    return contentHeight + timestampHeight + (contentHeight > 0 && timestampHeight > 0 ? 8 : 0) + 24;
}
bool ETimeline::hasHeightForWidth() const
{
    return true;
}
int ETimeline::heightForWidth(int width) const
{
    QPointer<const ETimeline> safe(this);
    const int count = m_model.size();
    int height      = 0;
    for (int i = 0; i < count; ++i)
    {
        height += itemHeight(i, width);
        if (!safe)
            return 0;
    }
    return height;
}
QSize ETimeline::sizeHint() const
{
    return QSize(360, heightForWidth(testAttribute(Qt::WA_Resized) ? width() : 360));
}
void ETimeline::rebuild(bool dots, bool contents)
{
    ++m_revision;
    if (m_rebuilding)
        return;
    m_rebuilding = true;
    QPointer<ETimeline> safe(this);
    do
    {
        const auto revision       = m_revision;
        const auto model          = displayEvents();
        const auto dotFactory     = m_dotFactory;
        const auto contentFactory = m_contentFactory;
        const auto clear          = [&](QList<QPointer<QWidget>> &items)
        {
            const auto previous = items;
            items.clear();
            for (auto item : previous)
                if (item)
                {
                    item->hide();
                    if (!safe)
                        return;
                    if (item)
                        item->deleteLater();
                }
        };
        if (dots)
            clear(m_dots);
        if (!safe)
            return;
        if (contents)
            clear(m_contents);
        if (!safe)
            return;
        for (int index = 0; index < model.size(); ++index)
        {
            const auto entry  = model[index].toMap();
            const auto create = [&](auto factory) -> QPointer<QWidget>
            {
                QPointer<QWidget> product = factory ? factory(entry, this) : nullptr;
                if (!product)
                    return nullptr;
                if (!safe)
                {
                    if (!product->parentWidget())
                        delete product.data();
                    return nullptr;
                }
                if (product == this || product->isAncestorOf(this) || m_dots.contains(product) ||
                    m_contents.contains(product))
                    return nullptr;
                if (revision != m_revision)
                {
                    product->deleteLater();
                    return nullptr;
                }
                product->setParent(this);
                if (!safe || !product)
                    return nullptr;
                product->show();
                return product;
            };
            if (dots)
            {
                auto product = create(dotFactory);
                if (!safe)
                    return;
                m_dots.append(product);
            }
            if (revision != m_revision)
                break;
            if (contents)
            {
                auto product = create(contentFactory);
                if (!safe)
                    return;
                m_contents.append(product);
            }
            if (revision != m_revision)
                break;
        }
        if (revision == m_revision)
            break;
        dots = contents = true;
    } while (safe);
    m_rebuilding = false;
    positionItems();
    if (!safe)
        return;
    updateGeometry();
    update();
}
void ETimeline::positionItems()
{
    QPointer<ETimeline> safe(this);
    const auto model     = displayEvents();
    qreal y              = 0;
    const bool alternate = m_mode == "alternate" || m_mode == "alternate-reverse";
    for (int i = 0; i < model.size(); ++i)
    {
        const auto entry = model[i].toMap();
        const int height = itemHeight(i, width());
        if (!safe)
            return;
        const bool left   = m_mode == "end" || alternate && i % 2 == (m_mode == "alternate" ? 1 : 0);
        const qreal lineX = alternate ? width() / 2. : m_mode == "end" ? width() - 6 : 6;
        const int dotSize = entry.value("size").toString() == "large" ? 20 : 12;
        const auto dot = m_dots.value(i), content = m_contents.value(i);
        if (dot)
        {
            const auto hint  = dot->sizeHint();
            if (!safe)
                return;
            if (!dot)
                continue;
            const qreal dotY = entry.value("center").toBool() ? (height - 24 - dotSize) / 2. : 4;
            dot->setGeometry(
                qFloor(lineX - hint.width() / 2. + .5), qFloor(y + dotY + .5), hint.width(), hint.height());
            if (!safe)
                return;
        }
        if (content)
        {
            const int columnWidth = qMax(0, alternate ? width() / 2 - 22 : width() - 28);
            const int timeHeight =
                entry.value("hideTimestamp").toBool()
                    ? 0
                    : dataText(nullptr,
                               collapseTruthy(entry.value("timestamp")) ? entry.value("timestamp").toString()
                                                                        : QString(),
                               EControlStyle::font(0),
                               columnWidth,
                               {},
                               false,
                               false);
            const int naturalHeight = content->sizeHint().height();
            if (!safe)
                return;
            if (!content)
                continue;
            const int gap           = naturalHeight > 0 && timeHeight > 0 ? 8 : 0;
            const int timestamp     = entry.value("placement").toString() == "top" ? timeHeight + gap : 0;
            const int contentHeight = height - 24 - timeHeight - gap;
            content->setGeometry(
                qFloor((left ? 0 : lineX + 22) + .5), qFloor(y + timestamp + .5), columnWidth, contentHeight);
            if (!safe)
                return;
        }
        y += height;
    }
}
bool ETimeline::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (event->type() == QEvent::LayoutRequest || event->type() == QEvent::FontChange)
    {
        QPointer<ETimeline> safe(this);
        positionItems();
        if (!safe)
            return result;
        updateGeometry();
        update();
    }
    return result;
}
void ETimeline::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    QPointer<ETimeline> safe(this);
    positionItems();
    if (!safe)
        return;
    updateGeometry();
}
void ETimeline::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);
    QPainter painter(this);
    painter.setClipRect(rect());
    paintTimeline(painter);
}
void ETimeline::drawOverflow(QPainter &painter, QWidget *host) const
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
    painter.translate(mapTo(host, QPoint()));
    paintTimeline(painter);
    painter.restore();
}
void ETimeline::paintTimeline(QPainter &painter) const
{
    const auto tokens    = EControlStyle::tokens();
    const auto model     = displayEvents();
    qreal y              = 0;
    const bool alternate = m_mode == "alternate" || m_mode == "alternate-reverse";
    for (int i = 0; i < model.size(); ++i)
    {
        const auto entry      = model[i].toMap();
        const int height      = itemHeight(i, width());
        const int dotSize     = entry.value("size").toString() == "large" ? 20 : 12;
        const qreal dotY      = entry.value("center").toBool() ? (height - 24 - dotSize) / 2. : 4;
        const qreal lineX     = alternate ? width() / 2. : m_mode == "end" ? width() - 6 : 6;
        const bool left       = m_mode == "end" || alternate && i % 2 == (m_mode == "alternate" ? 1 : 0);
        const int columnWidth = qMax(0, alternate ? width() / 2 - 22 : width() - 28);
        const qreal columnX   = left ? 0 : lineX + 22;
        if (i < model.size() - 1)
            painter.fillRect(
                QRectF(
                    lineX - 1, qRound(y + dotY + dotSize / 2.), 2, qCeil(qMax(qreal(0), height - dotY - dotSize / 2.))),
                tokens.border);
        const QColor custom = entry.value("color").value<QColor>();
        const QColor accent = custom.isValid() ? custom : EControlStyle::seed(entry.value("styleType", 1).toInt());
        if (!m_dots.value(i))
        {
            EControlStyle::drawSurface(painter,
                                       QRectF(lineX - dotSize / 2., y + dotY, dotSize, dotSize),
                                       dotSize / 2.,
                                       entry.value("hollow").toBool() ? tokens.surface : accent,
                                       accent,
                                       entry.value("hollow").toBool() ? 2 : 0);
            if (entry.contains("icon"))
                EControlStyle::drawIcon(painter,
                                        QRectF(lineX - dotSize / 2., y + dotY, dotSize, dotSize),
                                        entry.value("icon").toInt(),
                                        Qt::white,
                                        dotSize - 4);
        }
        const bool timestamp = !entry.value("hideTimestamp").toBool();
        const int timeHeight =
            timestamp
                ? dataText(nullptr,
                           collapseTruthy(entry.value("timestamp")) ? entry.value("timestamp").toString() : QString(),
                           EControlStyle::font(0),
                           columnWidth,
                           {},
                           false,
                           false)
                : 0;
        const int contentHeight = height - 24 - timeHeight - (height - 24 > timeHeight && timeHeight > 0 ? 8 : 0);
        const int gap           = contentHeight > 0 && timeHeight > 0 ? 8 : 0;
        qreal textY             = y;
        if (timestamp && entry.value("placement").toString() == "top")
        {
            painter.setPen(tokens.textSecondary);
            dataText(&painter,
                     collapseTruthy(entry.value("timestamp")) ? entry.value("timestamp").toString() : QString(),
                     EControlStyle::font(0),
                     columnWidth,
                     QPointF(columnX, textY),
                     left,
                     false);
            textY += timeHeight + gap;
        }
        if (!m_contents.value(i))
        {
            painter.setPen(tokens.textPrimary);
            dataText(&painter,
                     collapseTruthy(entry.value("content")) ? entry.value("content").toString() : QString(),
                     font(),
                     columnWidth,
                     QPointF(columnX, textY),
                     left,
                     true);
        }
        if (timestamp && entry.value("placement").toString() != "top")
        {
            painter.setPen(tokens.textSecondary);
            dataText(&painter,
                     collapseTruthy(entry.value("timestamp")) ? entry.value("timestamp").toString() : QString(),
                     EControlStyle::font(0),
                     columnWidth,
                     QPointF(columnX, textY + contentHeight + gap),
                     left,
                     false);
        }
        y += height;
    }
    for (auto dot : m_dots)
        if (const auto *icon = qobject_cast<EIcon *>(dot.data()))
        {
            painter.save();
            painter.setClipRegion(painter.clipRegion().subtracted(QRegion(icon->geometry().intersected(rect()))));
            painter.translate(icon->pos());
            icon->paintIcon(painter);
            painter.restore();
        }
        else if (dot && !rect().contains(dot->geometry()) && painter.device() != this)
        {
            painter.save();
            painter.setClipRegion(painter.clipRegion().subtracted(QRegion(dot->geometry().intersected(rect()))));
            dot->render(&painter, dot->pos(), {}, QWidget::DrawChildren);
            painter.restore();
        }
}

}
