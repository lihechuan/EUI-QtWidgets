#include <cmath>
#include <QTimer>
#include <QtMath>
#include <QPainter>
#include <QMatrix4x4>
#include <QScrollBar>
#include <QFocusEvent>
#include <QMouseEvent>
#include <QTextLayout>
#include <QVariantMap>
#include <QResizeEvent>
#include <QTextBoundaryFinder>

#include "ENavigation.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../feedback/EFeedback.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EPageHeader::EPageHeader(QWidget *parent)
    : EContainer(parent), m_title(new EText(this)), m_content(new EText(this)), m_body(new EContainer(this)),
      m_back(new ETextButton(this)), m_extra(new EContainer(this)), m_separator(new QFrame(this)),
      m_iconSlot(new EContainer(this)), m_titleSlot(new EContainer(this)), m_breadcrumb(new EContainer(this)),
      m_contentSlot(new EContainer(this))
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    setSpacing(0);
    contentLayout()->setAlignment(Qt::AlignTop);
    contentLayout()->setSizeConstraint(QLayout::SetNoConstraint);
    auto *heading = new EContainer(this);
    heading->setOrientation(Qt::Horizontal);
    heading->contentLayout()->setContentsMargins(0, 0, 0, 0);
    heading->setSpacing(16);
    heading->setFixedHeight(40);
    heading->installEventFilter(this);
    for (auto *host : {m_breadcrumb, m_body, m_extra, m_iconSlot, m_titleSlot, m_contentSlot})
    {
        host->contentLayout()->setContentsMargins(0, 0, 0, 0);
        host->setSpacing(0);
        host->hide();
    }
    m_breadcrumb->contentLayout()->setContentsMargins(0, 0, 0, 12);
    m_body->contentLayout()->setContentsMargins(0, 16, 0, 0);
    m_back->setText(QString());
    m_back->setToolTip(EConfigProvider::textFor(this, "Back"));
    m_back->setAccessibleName(EConfigProvider::textFor(this, "Back"));
    m_back->setIconSource(int(EIcons::IconType::ARROW_LEFT));
    m_back->setIconSize(16);
    m_title->setText(EConfigProvider::textFor(this, "Back"));
    m_title->setFont(EControlStyle::font(1, true));
    m_title->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_content->setTruncated(true);
    m_content->setContentsMargins(0, 0, 16, 0);
    m_content->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_title->installEventFilter(this);
    m_title->setCursor(Qt::PointingHandCursor);
    m_content->setStyleSheet(QStringLiteral("font-size:18px;"));
    m_separator->setFrameShape(QFrame::NoFrame);
    m_separator->setFixedSize(1, 16);
    auto *backContent = new EContainer(m_back);
    backContent->setOrientation(Qt::Horizontal);
    backContent->setSpacing(8);
    backContent->contentLayout()->setContentsMargins(0, 0, 0, 0);
    auto *icon = new EIcon(backContent);
    icon->setIconSource(int(EIcons::IconType::ARROW_LEFT));
    icon->setIconSize(16);
    icon->setObjectName(QStringLiteral("pageHeaderIcon"));
    backContent->addWidget(icon);
    backContent->addWidget(m_iconSlot);
    backContent->addWidget(m_title);
    backContent->addWidget(m_titleSlot);
    m_back->setIconContent(backContent);
    heading->contentLayout()->addWidget(m_back, 0, Qt::AlignTop);
    heading->contentLayout()->addWidget(m_separator, 0, Qt::AlignVCenter);
    heading->contentLayout()->addWidget(m_content, 1, Qt::AlignVCenter);
    heading->contentLayout()->addWidget(m_contentSlot, 1, Qt::AlignVCenter);
    heading->contentLayout()->addStretch();
    m_extra->contentLayout()->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_contentSlot->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    addWidget(m_breadcrumb);
    addWidget(heading);
    addWidget(m_body);
    connect(ETheme::instance(), &ETheme::changed, this, &EPageHeader::refreshStyle);
    refreshStyle();
    connect(m_back, &EButton::clicked, this, &EPageHeader::back);
}
QSize EPageHeader::sizeHint() const
{
    return QSize(400, contentLayout()->sizeHint().height());
}
void EPageHeader::refreshStyle()
{
    const auto tokens = EControlStyle::tokens();
    m_back->findChild<EIcon *>(QStringLiteral("pageHeaderIcon"))->setColor(tokens.textPrimary);
    m_title->setColor(tokens.textPrimary);
    m_content->setColor(tokens.textPrimary);
    m_separator->setStyleSheet(QStringLiteral("background:%1;").arg(tokens.border.name(QColor::HexArgb)));
    arrange();
}
void EPageHeader::arrange()
{
    auto *heading        = m_back->parentWidget();
    const int backWidth  = m_back->sizeHint().width();
    const int extraWidth = m_extra->isHidden() ? 0 : m_extra->sizeHint().width();
    m_back->setFixedWidth(backWidth);
    const int contentWidth = m_contentSlot->isHidden() ? 16 : m_contentSlot->sizeHint().width();
    heading->setMinimumWidth((showBack() ? backWidth + 33 : 0) + contentWidth);
    m_extra->setGeometry(width() - extraWidth, heading->y(), extraWidth, 40);
    m_extra->raise();
    m_content->setContentsMargins(0, 0, extraWidth + 16, 0);
}
bool EPageHeader::event(QEvent *event)
{
    const bool result = EContainer::event(event);
    if (event->type() == QEvent::Show || event->type() == QEvent::Polish)
        refreshStyle();
    else if (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest)
        arrange();
    return result;
}
QString EPageHeader::title() const
{
    return m_title->text();
}
QString EPageHeader::content() const
{
    return m_content->text();
}
bool EPageHeader::showBack() const
{
    return !property("euiShowBack").isValid() || property("euiShowBack").toBool();
}
int EPageHeader::iconSource() const
{
    return m_back->iconSource();
}
void EPageHeader::setTitle(const QString &title)
{
    m_title->setText(title);
    m_back->updateGeometry();
    arrange();
    m_back->update();
}
void EPageHeader::setContent(const QString &content)
{
    m_content->setText(content);
}
void EPageHeader::setSubtitle(const QString &subtitle)
{
    setContent(subtitle);
}
void EPageHeader::setIconSource(int icon)
{
    m_back->setIconSource(icon);
    m_back->findChild<EIcon *>(QStringLiteral("pageHeaderIcon"))->setIconSource(icon);
}
void EPageHeader::setShowBack(bool visible)
{
    m_back->setVisible(visible);
    m_back->findChild<EIcon *>(QStringLiteral("pageHeaderIcon"))->setVisible(m_iconSlot->contentLayout()->count() == 0);
    m_iconSlot->setVisible(visible && m_iconSlot->contentLayout()->count() > 0);
    m_title->setVisible(visible && m_titleSlot->contentLayout()->count() == 0);
    m_titleSlot->setVisible(visible && m_titleSlot->contentLayout()->count() > 0);
    m_separator->setVisible(visible);
    setProperty("euiShowBack", visible);
}
void EPageHeader::replaceSlot(EContainer *host, QWidget *widget)
{
    if (widget && (widget == this || widget->isAncestorOf(this) || widget == host || widget->isAncestorOf(host)))
        return;
    while (auto *item = host->contentLayout()->takeAt(0))
    {
        if (item->widget() && item->widget() != widget)
        {
            item->widget()->hide();
            item->widget()->deleteLater();
        }
        delete item;
    }
    if (widget)
        host->addWidget(widget);
    host->setVisible(widget != nullptr);
    if (widget)
        widget->show();
    m_back->updateGeometry();
    arrange();
}
bool EPageHeader::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_back->parentWidget())
    {
        if (event->type() == QEvent::Move || event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest)
            arrange();
        return EContainer::eventFilter(watched, event);
    }
    if (showBack() && isEnabled() && event->type() == QEvent::MouseButtonRelease &&
        static_cast<QMouseEvent *>(event)->button() == Qt::LeftButton)
    {
        m_back->setDown(false);
        emit back();
        return true;
    }
    return EContainer::eventFilter(watched, event);
}
void EPageHeader::setBodyWidget(QWidget *widget)
{
    replaceSlot(m_body, widget);
}
void EPageHeader::setExtraWidget(QWidget *widget)
{
    replaceSlot(m_extra, widget);
}
void EPageHeader::setBreadcrumbWidget(QWidget *widget)
{
    replaceSlot(m_breadcrumb, widget);
}
void EPageHeader::setIconWidget(QWidget *widget)
{
    replaceSlot(m_iconSlot, widget);
    if (widget)
        widget->installEventFilter(this);
    setShowBack(!property("euiShowBack").isValid() || property("euiShowBack").toBool());
}
void EPageHeader::setTitleWidget(QWidget *widget)
{
    replaceSlot(m_titleSlot, widget);
    if (widget)
        widget->installEventFilter(this);
    setShowBack(!property("euiShowBack").isValid() || property("euiShowBack").toBool());
}
void EPageHeader::setContentWidget(QWidget *widget)
{
    replaceSlot(m_contentSlot, widget);
    m_content->setVisible(!widget);
}

namespace
{
class DockButton : public ETextButton
{
public:
    explicit DockButton(QWidget *parent);

    void magnify(qreal scale);
    void place(const QRect &area, const QPoint &layoutOrigin, int iconSize);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *) override;

private:
    void updateBounds();

    QRect m_area;
    qreal m_scale  = 1;
    int m_iconSize = 24;
    QPoint m_layoutOrigin;
    bool m_visualFocus = false;
    QVariantAnimation m_animation;
};
DockButton::DockButton(QWidget *parent) : ETextButton(parent)
{
    m_animation.setDuration(120);
    m_animation.setParent(this);
    m_animation.setObjectName(QStringLiteral("dockScaleAnimation"));
    connect(&m_animation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_scale = value.toReal();
                updateBounds();
            });
}
void DockButton::place(const QRect &area, const QPoint &layoutOrigin, int iconSize)
{
    m_area         = area;
    m_layoutOrigin = layoutOrigin;
    m_iconSize     = iconSize;
    setProperty("euiPopupAnchorRect", QRectF(area));
    setIconSize(iconSize);
    updateBounds();
}
void DockButton::magnify(qreal scale)
{
    if (m_animation.state() != QAbstractAnimation::Stopped && qFuzzyCompare(m_animation.endValue().toReal(), scale))
        return;
    m_animation.stop();
    if (qFuzzyCompare(m_scale, scale))
        return;
    m_animation.setStartValue(m_scale);
    m_animation.setEndValue(scale);
    m_animation.start();
}
void DockButton::updateBounds()
{
    if (!m_area.isValid())
        return;
    const auto center = QRectF(m_area).center();
    const QSizeF extent(m_area.width() * m_scale, m_area.height() * m_scale);
    setGeometry(QRectF(center - QPointF(extent.width() / 2, extent.height() / 2), extent).toAlignedRect());
    update();
}
bool DockButton::event(QEvent *event)
{
    if (event->type() == QEvent::FocusOut)
        m_visualFocus = false;
    if (event->type() == QEvent::FocusIn)
    {
        const auto reason = static_cast<QFocusEvent *>(event)->reason();
        m_visualFocus =
            reason == Qt::TabFocusReason || reason == Qt::BacktabFocusReason || reason == Qt::ShortcutFocusReason;
    }
    return ETextButton::event(event);
}
void DockButton::paintEvent(QPaintEvent *)
{
    if (!m_area.isValid())
        return;
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    // Preserve each scene-graph item's float matrix before combining layout translations.
    QMatrix4x4 item;
    item.translate(m_area.x() - m_layoutOrigin.x() + m_area.width() / 2.,
                   m_area.y() - m_layoutOrigin.y() + m_area.height() / 2.);
    item.scale(m_scale);
    item.translate(-m_area.width() / 2., -m_area.height() / 2.);
    QTransform local;
    local.translate(m_layoutOrigin.x() - x(), m_layoutOrigin.y() - y());
    painter.setWorldTransform(item.toTransform() * local);
    const QRectF area(QPointF(), QSizeF(m_area.size()));
    const auto colors =
        EControlStyle::colors(int(styleType()), plain(), true, underMouse(), isDown(), isEnabled(), color());
    if (underMouse() || m_visualFocus)
        EControlStyle::drawSurface(painter, area, 8, EControlStyle::tokens().surfaceHover);
    painter.setFont(font());
    painter.setPen(QColor::fromRgb(colors.text.rgb()));
    if (iconSource())
        EControlStyle::drawIcon(
            painter,
            QRectF((area.width() - m_iconSize) / 2., (area.height() - m_iconSize) / 2., m_iconSize, m_iconSize),
            iconSource(),
            colors.text,
            m_iconSize);
    else
    {
        const int textWidth = EControlStyle::textSize(displayText(), font()).width();
        const qreal left    = qRound(area.width() / 2.) - qRound(textWidth / 2.);
        const qreal top     = -qreal((m_area.height() - qCeil(QFontMetricsF(font()).height())) % 2) / 2;
        EControlStyle::drawText(painter, QRectF(left, top, textWidth, area.height()), Qt::AlignCenter, displayText());
    }
}
}
EDock::EDock(QWidget *parent) : ESpace(parent)
{
    setWrap(false);
    setSpacing(8);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Maximum);
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
}
int EDock::iconSize() const
{
    return m_iconSize;
}
int EDock::itemSize() const
{
    return m_itemSize;
}
QString EDock::placement() const
{
    return m_placement;
}
QVariantList EDock::model() const
{
    return m_model;
}
qreal EDock::magnification() const
{
    return m_magnification;
}
bool EDock::vertical() const
{
    return m_placement == "left" || m_placement == "right";
}
void EDock::setIconSize(int size)
{
    m_iconSize = qMax(1, size);
    arrange();
}
void EDock::setItemSize(int size)
{
    m_itemSize = qMax(1, size);
    arrange();
    updateGeometry();
}
void EDock::setMagnification(qreal value)
{
    if (!qIsFinite(value))
        return;
    m_magnification = qMax(qreal(1), value);
    arrange();
    updateGeometry();
}
void EDock::setPlacement(const QString &placement)
{
    m_placement = placement == "top" || placement == "left" || placement == "right" ? placement : "bottom";
    arrange();
    updateGeometry();
}
void EDock::setModel(const QVariantList &model)
{
    m_model = model;
    rebuild();
}
void EDock::setItems(const QStringList &items)
{
    QVariantList model;
    for (const auto &item : items)
        model.append(QVariantMap{{"label", item}});
    setModel(model);
}
QSize EDock::sizeHint() const
{
    const int count   = m_model.size();
    const int padding = 16 + qCeil(m_itemSize * m_magnification) - m_itemSize;
    const int length  = count * m_itemSize + qMax(0, count - 1) * 8;
    return vertical() ? QSize(m_itemSize + padding, length + padding) : QSize(length + padding, m_itemSize + padding);
}
bool EDock::hasHeightForWidth() const
{
    // Dock buttons are positioned by arrange(), outside the inherited space layout.
    return false;
}
void EDock::rebuild()
{
    for (auto *button : m_actions)
    {
        button->hide();
        button->deleteLater();
    }
    m_actions.clear();
    for (int index = 0; index < m_model.size(); ++index)
    {
        const auto item  = m_model[index].toMap();
        auto *button     = new DockButton(this);
        const auto label = item.value("label", item.value("text")).toString();
        const int icon   = item.value("iconSource").toInt();
        button->setText(icon ? QString() : label);
        button->setAccessibleName(label);
        EToolTip::attach(button, label);
        button->setEnabled(!item.value("disabled").toBool());
        button->setIconSource(icon);
        button->setIconSize(m_iconSize);
        button->installEventFilter(this);
        connect(button, &EButton::clicked, this, [this, index] { trigger(index); });
        m_actions.append(button);
        button->show();
    }
    arrange();
    updateGeometry();
}
void EDock::arrange()
{
    const int count  = m_actions.size();
    const int length = count * m_itemSize + qMax(0, count - 1) * 8;
    const auto inset = [this](int available)
    {
        const qreal padding = 16 + m_itemSize * (m_magnification - 1);
        return qRound((available == qCeil(padding) ? padding : available) / 2.);
    };
    const int x = inset(width() - (vertical() ? m_itemSize : length));
    const int y = inset(height() - (vertical() ? length : m_itemSize));
    for (int index = 0; index < count; ++index)
    {
        auto *button = static_cast<DockButton *>(m_actions[index]);
        const QPoint origin(x + (vertical() ? 0 : index * (m_itemSize + 8)),
                            y + (vertical() ? index * (m_itemSize + 8) : 0));
        button->place(QRect(origin, QSize(m_itemSize, m_itemSize)), QPoint(x, y), m_iconSize);
        button->magnify(button->underMouse() && button->isEnabled() ? m_magnification : 1);
        if (button->underMouse())
            button->raise();
    }
}
bool EDock::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::Enter || event->type() == QEvent::Leave || event->type() == QEvent::EnabledChange)
        QTimer::singleShot(0, this, &EDock::arrange);
    return ESpace::eventFilter(watched, event);
}
void EDock::resizeEvent(QResizeEvent *event)
{
    ESpace::resizeEvent(event);
    arrange();
}
void EDock::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(painter, rect(), 12, tokens.surface, tokens.border);
}
bool EDock::trigger(int index)
{
    if (!isEnabled() || index < 0 || index >= m_model.size() || m_model[index].toMap().value("disabled").toBool())
        return false;
    const QVariant item = m_model[index];
    const auto map      = item.toMap();
    const auto value    = map.value("command", index);
    QPointer<EDock> guard(this);
    emit selected(index);
    if (guard)
        emit command(value, item);
    return true;
}

namespace
{
class AnchorButton : public ETextButton
{
public:
    explicit AnchorButton(QWidget *parent);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    void setMarker(bool visible, bool underline, const QColor &color);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QColor m_color;
    bool m_marker    = true;
    bool m_underline = false;
};
AnchorButton::AnchorButton(QWidget *parent) : ETextButton(parent)
{
    setProperty("euiCustomButtonPainting", true);
}
QSize AnchorButton::sizeHint() const
{
    const auto layout  = this->layout();
    const auto content = layout ? layout->sizeHint() : QSize();
    return QSize(qMax(EControlStyle::textSize(displayText(), font()).width() + 30, content.width()),
                 qMax(34, content.height()));
}
QSize AnchorButton::minimumSizeHint() const
{
    return sizePolicy().horizontalPolicy() == QSizePolicy::Fixed ? sizeHint() : QSize(0, sizeHint().height());
}
void AnchorButton::setMarker(bool visible, bool underline, const QColor &color)
{
    m_color     = color;
    m_marker    = visible;
    m_underline = underline;
    update();
}
void AnchorButton::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    const auto colors =
        EControlStyle::colors(int(styleType()), plain(), true, underMouse(), isDown(), isEnabled(), color());
    EControlStyle::drawSurface(painter, rect(), 4, colors.background, colors.background);
    painter.setFont(font());
    painter.setPen(QColor::fromRgb(colors.text.rgb()));
    if (!layout())
    {
        const int available = qMax(0, width() - 30);
        auto value          = displayText();
        if (EControlStyle::textSize(value, font()).width() > available)
        {
            auto metricFont = font();
            metricFont.setHintingPreference(QFont::PreferNoHinting);
            value = QFontMetricsF(metricFont).elidedText(value, Qt::ElideRight, available);
            while (value.size() > 1 && EControlStyle::textSize(value, font()).width() >= available)
            {
                QTextBoundaryFinder boundary(QTextBoundaryFinder::Grapheme, value);
                boundary.setPosition(value.size() - 1);
                const int previous = boundary.toPreviousBoundary();
                if (previous < 0)
                    break;
                value.remove(previous, value.size() - 1 - previous);
            }
            QTextLayout layout(value, font());
            QTextOption option;
            option.setUseDesignMetrics(true);
            option.setWrapMode(QTextOption::NoWrap);
            layout.setTextOption(option);
            layout.beginLayout();
            auto line = layout.createLine();
            if (line.isValid())
                line.setLineWidth(available);
            layout.endLayout();
            if (line.isValid())
                line.draw(&painter, QPointF(15, (height() - qCeil(line.height())) / 2.));
        }
        else
            EControlStyle::drawText(
                painter, QRectF(15, 0, available, height()), Qt::AlignLeft | Qt::AlignVCenter, value);
    }
    if (!m_marker)
        return;
    painter.fillRect(m_underline ? QRect(0, height() - 2, width(), 2) : QRect(0, 0, 2, height()), m_color);
}
}
EAnchor::EAnchor(QWidget *parent) : EContainer(parent), m_links(new EContainer(this))
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    m_links->contentLayout()->setContentsMargins(0, 0, 0, 0);
    m_links->setSpacing(0);
    m_links->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    contentLayout()->setSizeConstraint(QLayout::SetNoConstraint);
    m_links->contentLayout()->setSizeConstraint(QLayout::SetNoConstraint);
    m_links->contentLayout()->setAlignment(Qt::AlignTop);
    contentLayout()->setAlignment(Qt::AlignTop);
    addWidget(m_links);
    m_links->installEventFilter(this);
    connect(&m_scroll,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                if (m_target)
                    m_target->verticalScrollBar()->setValue(qRound(value.toReal()));
            });
    m_scroll.setEasingCurve(QEasingCurve::InOutCubic);
    connect(ETheme::instance(), &ETheme::changed, this, &EAnchor::refreshMarkers);
}
EAnchor::~EAnchor()
{
    if (m_target)
        disconnect(m_target, &QObject::destroyed, this, nullptr);
}
int EAnchor::currentIndex() const
{
    return m_current;
}
int EAnchor::duration() const
{
    return m_duration;
}
qreal EAnchor::offset() const
{
    return m_offset;
}
qreal EAnchor::bound() const
{
    return m_bound;
}
bool EAnchor::marker() const
{
    return m_marker;
}
QString EAnchor::type() const
{
    return m_type;
}
QVariantList EAnchor::items() const
{
    return m_items;
}
QScrollArea *EAnchor::target() const
{
    return m_target;
}
bool EAnchor::selectScrollTop() const
{
    return m_selectScrollTop;
}
void EAnchor::setDuration(int value)
{
    m_duration = qMax(0, value);
}
void EAnchor::setOffset(qreal value)
{
    if (qIsFinite(value))
    {
        m_offset = value;
        updateCurrent();
    }
}
void EAnchor::setBound(qreal value)
{
    if (qIsFinite(value))
    {
        m_bound = qMax(qreal(0), value);
        updateCurrent();
    }
}
void EAnchor::setMarker(bool value)
{
    m_marker = value;
    refreshMarkers();
}
void EAnchor::setType(const QString &value)
{
    m_type = value;
    refreshMarkers();
}
void EAnchor::setSelectScrollTop(bool value)
{
    m_selectScrollTop = value;
    updateCurrent();
}
void EAnchor::setDirection(Qt::Orientation direction)
{
    m_direction = direction;
    m_links->setOrientation(direction);
    m_links->contentLayout()->setAlignment(direction == Qt::Horizontal ? Qt::AlignTop | Qt::AlignLeft : Qt::AlignTop);
    for (auto *button : m_buttons)
        button->setSizePolicy(direction == Qt::Horizontal ? QSizePolicy::Fixed : QSizePolicy::Preferred,
                              QSizePolicy::Fixed);
    m_links->setMinimumSize(direction == Qt::Horizontal ? m_links->sizeHint().width() : 0,
                            m_links->sizeHint().height());
    updateGeometry();
    refreshMarkers();
}
void EAnchor::setTarget(QScrollArea *target)
{
    m_scroll.stop();
    if (m_target)
    {
        disconnect(m_target, nullptr, this, nullptr);
        disconnect(m_target->verticalScrollBar(), nullptr, this, nullptr);
        m_target->viewport()->removeEventFilter(this);
        if (m_target->widget())
            m_target->widget()->removeEventFilter(this);
    }
    m_target = target;
    if (target)
    {
        connect(target->verticalScrollBar(), &QScrollBar::valueChanged, this, &EAnchor::updateCurrent);
        connect(target->verticalScrollBar(), &QScrollBar::rangeChanged, this, &EAnchor::updateCurrent);
        connect(target,
                &QObject::destroyed,
                this,
                [this]
                {
                    m_target.clear();
                    m_scroll.stop();
                    setCurrent(-1);
                });
        target->viewport()->installEventFilter(this);
        if (target->widget())
            target->widget()->installEventFilter(this);
    }
    updateCurrent();
}
void EAnchor::setModel(const QVariantList &model)
{
    m_scroll.stop();
    for (const auto &target : m_targets)
        if (target)
            target->removeEventFilter(this);
    m_items.clear();
    m_targets.clear();
    QList<QVariant> pending;
    for (int i = model.size() - 1; i >= 0; --i)
        pending.append(model[i]);
    while (!pending.isEmpty())
    {
        const auto value = pending.takeLast();
        m_items.append(value);
        const auto item = value.toMap();
        auto *target    = qobject_cast<QWidget *>(item.value("target").value<QObject *>());
        m_targets.append(target);
        if (target)
        {
            target->installEventFilter(this);
            connect(
                target, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &EAnchor::updateCurrent); });
        }
        const auto children = item.value("children").toList();
        for (int i = children.size() - 1; i >= 0; --i)
            pending.append(children[i]);
    }
    rebuild();
    updateCurrent();
}
void EAnchor::addAnchor(const QString &label, QWidget *target, QScrollArea *area)
{
    auto model = m_items;
    model.append(QVariantMap{{"text", label}, {"target", QVariant::fromValue<QObject *>(target)}});
    setTarget(area);
    setModel(model);
}
void EAnchor::setItemWidget(int index, QWidget *widget)
{
    if (index < 0 || index >= m_items.size() ||
        (widget &&
         (widget == this || widget->isAncestorOf(this) || widget == m_links || widget->isAncestorOf(m_links))))
        return;
    if (m_customItems.value(index) && m_customItems.value(index) != widget)
    {
        m_customItems[index]->hide();
        m_customItems[index]->deleteLater();
    }
    m_customItems[index] = widget;
    rebuild();
}
void EAnchor::rebuild()
{
    for (const auto &widget : m_customItems)
        if (widget)
        {
            widget->hide();
            widget->setParent(this);
        }
    while (auto *item = m_links->contentLayout()->takeAt(0))
    {
        if (item->widget())
        {
            item->widget()->hide();
            item->widget()->deleteLater();
        }
        delete item;
    }
    m_buttons.clear();
    for (int index = 0; index < m_items.size(); ++index)
    {
        const auto entry = m_items[index];
        const auto map   = entry.toMap();
        auto *button     = new AnchorButton(m_links);
        button->setText(entry.userType() == QMetaType::QString ? entry.toString()
                                                               : map.value("text", map.value("title")).toString());
        button->setMinimumHeight(34);
        button->setEnabled(!map.value("disabled").toBool());
        button->setSizePolicy(m_direction == Qt::Horizontal ? QSizePolicy::Fixed : QSizePolicy::Preferred,
                              QSizePolicy::Fixed);
        if (m_customItems.value(index))
        {
            auto *layout = new QHBoxLayout(button);
            layout->setContentsMargins(15, 6, 15, 6);
            auto *widget = m_customItems.value(index).data();
            layout->addWidget(widget);
            widget->setAttribute(Qt::WA_TransparentForMouseEvents);
            widget->show();
        }
        m_links->contentLayout()->addWidget(button, 0, Qt::AlignTop);
        m_buttons.append(button);
        connect(button, &EButton::clicked, this, [this, index] { scrollTo(index); });
        button->show();
    }
    m_links->setMinimumSize(m_direction == Qt::Horizontal ? m_links->sizeHint().width() : 0,
                            m_links->sizeHint().height());
    updateGeometry();
    refreshMarkers();
}
QSize EAnchor::sizeHint() const
{
    return QSize(160, m_links->sizeHint().height());
}
QSize EAnchor::minimumSizeHint() const
{
    return QSize(0, 0);
}
void EAnchor::refreshMarkers()
{
    for (int index = 0; index < m_buttons.size(); ++index)
    {
        const bool active = index == m_current;
        auto *button      = m_buttons[index];
        button->setStyleType(active ? EStyle::Primary : EStyle::Default);
        static_cast<AnchorButton *>(button)->setMarker(m_marker,
                                                       m_direction == Qt::Horizontal || m_type == "underline",
                                                       active ? ETheme::instance()->primary()
                                                              : EControlStyle::tokens().border);
    }
}
void EAnchor::setCurrent(int index)
{
    if (m_current == index)
        return;
    m_current = index;
    refreshMarkers();
    const QVariant item = index >= 0 && index < m_items.size() ? m_items[index] : QVariant();
    QPointer<EAnchor> guard(this);
    emit currentIndexChanged(index);
    if (guard)
        emit changed(index, item);
}
void EAnchor::updateCurrent()
{
    if (!m_target || !m_target->widget())
    {
        setCurrent(-1);
        return;
    }
    int selected      = m_selectScrollTop && !m_items.isEmpty() ? 0 : -1;
    const auto origin = m_target->widget();
    for (int index = 0; index < m_targets.size(); ++index)
        if (auto *target = m_targets[index].data())
            if ((target == origin || origin->isAncestorOf(target)) &&
                origin->mapFromGlobal(target->mapToGlobal(QPoint())).y() <=
                    m_target->verticalScrollBar()->value() + m_offset + m_bound)
                selected = index;
    setCurrent(selected);
}
bool EAnchor::scrollTo(const QString &href)
{
    for (int i = 0; i < m_items.size(); ++i)
        if (m_items[i].toMap().value("href").toString() == href)
            return scrollTo(i);
    return false;
}
bool EAnchor::scrollTo(int index)
{
    if (!isEnabled() || !m_target || !m_target->widget() || index < 0 || index >= m_items.size() ||
        !m_targets.value(index) || m_items[index].toMap().value("disabled").toBool())
        return false;
    auto *target = m_targets[index].data();
    auto *origin = m_target->widget();
    if (target != origin && !origin->isAncestorOf(target))
        return false;
    auto *bar             = m_target->verticalScrollBar();
    const int destination = qBound(
        bar->minimum(), qRound(origin->mapFromGlobal(target->mapToGlobal(QPoint())).y() - m_offset), bar->maximum());
    const QVariant item = m_items[index];
    QPointer<EAnchor> guard(this);
    const qreal start =
        m_scroll.state() != QAbstractAnimation::Stopped && qRound(m_scroll.currentValue().toReal()) == bar->value()
            ? m_scroll.currentValue().toReal()
            : qreal(bar->value());
    m_scroll.stop();
    if (m_duration > 0)
    {
        m_scroll.setDuration(m_duration);
        m_scroll.setStartValue(start);
        m_scroll.setEndValue(qreal(destination));
        m_scroll.start();
    }
    else
        bar->setValue(destination);
    if (!guard)
        return true;
    setCurrent(index);
    if (guard)
        emit clicked(index, item);
    return true;
}
bool EAnchor::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_links && event->type() == QEvent::LayoutRequest)
    {
        m_links->setMinimumSize(m_direction == Qt::Horizontal ? m_links->sizeHint().width() : 0,
                                m_links->sizeHint().height());
        updateGeometry();
    }
    if (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest || event->type() == QEvent::Move)
        QTimer::singleShot(0, this, &EAnchor::updateCurrent);
    return EContainer::eventFilter(watched, event);
}

EAffix::EAffix(QWidget *parent) : EContainer(parent), m_host(new EContainer(this))
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    m_host->contentLayout()->setContentsMargins(0, 0, 0, 0);
    m_host->contentLayout()->setAlignment(Qt::AlignTop);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
}
EAffix::~EAffix()
{
    disconnect(m_targetDestroyed);
    disconnect(m_appendToDestroyed);
    if (m_host)
        delete m_host;
}
bool EAffix::fixed() const
{
    return m_fixed;
}
qreal EAffix::offset() const
{
    return m_offset;
}
bool EAffix::teleported() const
{
    return m_teleported;
}
QScrollArea *EAffix::target() const
{
    return m_target;
}
Qt::Edge EAffix::position() const
{
    return m_position;
}
QSize EAffix::sizeHint() const
{
    return m_host ? m_host->sizeHint() : QSize();
}
void EAffix::addWidget(QWidget *widget, int stretch)
{
    if (widget && m_host && widget != this && widget != m_host && !widget->isAncestorOf(this) &&
        !widget->isAncestorOf(m_host))
    {
        m_host->addWidget(widget, stretch);
        updateGeometry();
        updatePosition();
    }
}
void EAffix::setOffset(qreal offset)
{
    if (qIsFinite(offset))
    {
        m_offset = qMax(qreal(0), offset);
        updatePosition();
    }
}
void EAffix::setPosition(Qt::Edge position)
{
    m_position = position == Qt::BottomEdge ? position : Qt::TopEdge;
    updatePosition();
}
void EAffix::setTeleported(bool value)
{
    m_teleported = value;
    updatePosition();
}
void EAffix::setAppendTo(QWidget *parent)
{
    if (parent == m_appendTo || (parent && m_host && (parent == m_host || m_host->isAncestorOf(parent))))
        return;
    m_appendTo = parent;
    watchAppendTo();
    updatePosition();
}
void EAffix::watchAppendTo()
{
    disconnect(m_appendToDestroyed);
    // A shared parent must clear both roles before any attempt to read its viewport.
    if (!m_appendTo || m_appendTo == m_target)
        return;
    m_appendToDestroyed = connect(m_appendTo,
                                  &QObject::destroyed,
                                  this,
                                  [this]
                                  {
                                      m_appendTo.clear();
                                      updatePosition();
                                  });
}
void EAffix::attach(QScrollArea *area, int top)
{
    setOffset(top);
    setTarget(area);
}
void EAffix::setTarget(QScrollArea *target)
{
    if (m_target)
    {
        disconnect(m_targetDestroyed);
        disconnect(m_target->verticalScrollBar(), nullptr, this, nullptr);
        disconnect(m_target->horizontalScrollBar(), nullptr, this, nullptr);
        m_target->viewport()->removeEventFilter(this);
    }
    m_target = target;
    if (target)
    {
        target->viewport()->installEventFilter(this);
        connect(target->verticalScrollBar(),
                &QScrollBar::valueChanged,
                this,
                [this](int value)
                {
                    QPointer<EAffix> guard(this);
                    updatePosition();
                    if (guard)
                        emit scrolled(value, m_fixed);
                });
        connect(target->horizontalScrollBar(), &QScrollBar::valueChanged, this, &EAffix::updatePosition);
        m_targetDestroyed = connect(target,
                                    &QObject::destroyed,
                                    this,
                                    [this, target]
                                    {
                                        m_target.clear();
                                        if (m_appendTo == target)
                                            m_appendTo.clear();
                                        updatePosition();
                                    });
    }
    watchAppendTo();
    updatePosition();
}
void EAffix::updateRoot()
{
    updatePosition();
}
void EAffix::updatePosition()
{
    if (m_updating || !m_host)
        return;
    m_updating = true;
    bool fixed = false;
    QPoint position;
    QWidget *parent = this;
    if (m_target)
    {
        auto *viewport    = m_target->viewport();
        const auto origin = viewport->mapFromGlobal(mapToGlobal(QPoint()));
        const int offset  = qRound(m_offset);
        fixed =
            m_position == Qt::BottomEdge ? origin.y() + height() > viewport->height() - offset : origin.y() < offset;
        if (fixed)
        {
            parent   = m_teleported && m_appendTo ? m_appendTo.data() : viewport;
            position = parent->mapFromGlobal(viewport->mapToGlobal(
                QPoint(origin.x(), m_position == Qt::BottomEdge ? viewport->height() - offset - height() : offset)));
        }
    }
    if (m_host->parentWidget() != parent)
        m_host->setParent(parent);
    m_host->setGeometry(QRect(position, size()));
    m_host->setVisible(isVisible());
    if (fixed)
        m_host->raise();
    m_updating = false;
    if (m_fixed != fixed)
    {
        m_fixed = fixed;
        emit changed(fixed);
    }
}
bool EAffix::event(QEvent *event)
{
    const bool result = EContainer::event(event);
    if (event->type() == QEvent::Move || event->type() == QEvent::Resize || event->type() == QEvent::Show ||
        event->type() == QEvent::Hide || event->type() == QEvent::LayoutRequest)
        updatePosition();
    return result;
}
bool EAffix::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::Resize || event->type() == QEvent::Move || event->type() == QEvent::Show)
        updatePosition();
    return EContainer::eventFilter(watched, event);
}
}
