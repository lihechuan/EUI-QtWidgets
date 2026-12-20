#include <cmath>
#include <QtMath>
#include <limits>
#include <memory>
#include <QVector>
#include <QPainter>
#include <iterator>
#include <QMatrix4x4>
#include <QScrollBar>
#include <QCloseEvent>
#include <QScrollArea>
#include <QApplication>
#include <QGraphicsEffect>
#include <QPropertyAnimation>
#include <QAbstractScrollArea>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
enum TourNotifyFlag
{
    NotifyGap     = 1,
    NotifySteps   = 2,
    NotifyCurrent = 4,
    NotifyOptions = 8
};
bool tourTruthy(const QVariant &value)
{
    if (!value.isValid() || value.isNull())
        return false;
    if (value.userType() == QMetaType::Bool)
        return value.toBool();
    if (value.userType() == QMetaType::QString)
        return !value.toString().isEmpty();
    switch (value.userType())
    {
    case QMetaType::Int:
    case QMetaType::UInt:
    case QMetaType::Long:
    case QMetaType::ULong:
    case QMetaType::Short:
    case QMetaType::UShort:
    case QMetaType::LongLong:
    case QMetaType::ULongLong:
    case QMetaType::Float:
    case QMetaType::Double:
    case QMetaType::Char:
    case QMetaType::SChar:
    case QMetaType::UChar:
    {
        const auto number = value.toDouble();
        return number != 0 && !std::isnan(number);
    }
    default:
        return true;
    }
}
QString tourString(const QVariant &value)
{
    if (value.userType() == QMetaType::QVariantList || value.userType() == QMetaType::QStringList)
    {
        QStringList parts;
        for (const auto &part : value.toList())
            parts.append(!part.isValid() || part.isNull() ? QString() : tourString(part));
        return parts.join(QLatin1Char(','));
    }
    if (value.userType() == QMetaType::QVariantMap || value.userType() == QMetaType::QVariantHash)
        return QStringLiteral("[object Object]");
    return value.toString();
}
qreal tourNumber(const QVariant &value)
{
    if (!value.isValid() || value.isNull())
        return 0;
    if (value.userType() != QMetaType::QString && value.userType() != QMetaType::QVariantList &&
        value.userType() != QMetaType::QStringList)
    {
        bool ok           = false;
        const auto number = value.toDouble(&ok);
        return ok ? number : std::numeric_limits<qreal>::quiet_NaN();
    }
    const auto text = tourString(value).trimmed();
    if (text.isEmpty())
        return 0;
    bool ok           = false;
    const auto number = text.toDouble(&ok);
    if (ok)
        return number;
    int base = 0;
    if (text.startsWith(QStringLiteral("0x"), Qt::CaseInsensitive))
        base = 16;
    else if (text.startsWith(QStringLiteral("0o"), Qt::CaseInsensitive))
        base = 8;
    else if (text.startsWith(QStringLiteral("0b"), Qt::CaseInsensitive))
        base = 2;
    if (base)
    {
        const auto integer = text.mid(2).toULongLong(&ok, base);
        if (ok)
            return qreal(integer);
    }
    return std::numeric_limits<qreal>::quiet_NaN();
}
QString tourOption(const QVariantMap &entry, const QString &name, const QString &fallback)
{
    const auto value = entry.value(name);
    return tourTruthy(value) ? tourString(value) : fallback;
}
QString tourAssignedString(const QVariant &value, const QString &previous)
{
    if (value.userType() == QMetaType::QVariantList || value.userType() == QMetaType::QStringList)
    {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        QString result;
        for (const auto &part : value.toList())
        {
            const auto string = part.toString();
            result.append(part.userType() == QMetaType::QString && !string.isEmpty() ? string.front() : part.toChar());
        }
        return result;
#else
        return previous;
#endif
    }
    return value.canConvert<QString>() ? value.toString() : previous;
}
class TourOutline : public QWidget
{
public:
    explicit TourOutline(ETour *tour) : QWidget(tour->parentWidget()), m_tour(tour)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }

    static void draw(QPainter &painter, const QRectF &highlight, qreal radius)
    {
        EControlStyle::drawSurface(painter,
                                   QRectF(QPointF(float(highlight.x()), float(highlight.y())), highlight.size()),
                                   radius,
                                   Qt::transparent,
                                   ETheme::instance()->primary(),
                                   3);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        if (!m_tour)
            return;
        QPainter painter(this);
        draw(painter, m_tour->highlight(), m_tour->gapRadius());
    }

private:
    QPointer<ETour> m_tour;
};
struct TourProperty
{
    QVariant value;
    bool forced = false;
};
struct TourState
{
    int total   = 0;
    int current = 0;
    QVariantMap entry;
    bool primary     = false;
    bool headerDirty = true;
    bool initialized = false;
    QPointer<QWidget> previous;
    bool revealPending    = false;
    bool indicatorsDirty  = true;
    bool descriptionDirty = true;
    QPointer<TourOutline> outline;
    QString type      = QStringLiteral("default");
    QString placement = QStringLiteral("bottom");

    int pending      = 0;
    quint64 revision = 0;
    QVector<TourProperty> properties;
};
class TourCard : public ECard
{
public:
    explicit TourCard(QWidget *parent) : ECard(parent), m_divider(new QWidget(this))
    {
        const auto margins = contentLayout()->contentsMargins();
        m_renderedHeight   = margins.top() + margins.bottom();
        m_divider->setAttribute(Qt::WA_TransparentForMouseEvents);
        refreshDivider();
    }
    ~TourCard() override { delete m_state.outline.data(); }

    TourState &state() { return m_state; }
    QWidget *divider() const { return m_divider; }
    int renderedHeight() const { return m_renderedHeight; }
    QPointF paintOffset() const { return m_paintOffset; }
    void setPaintOffset(const QPointF &offset) { m_paintOffset = offset; }
    void paintDivider(QPainter &painter) { painter.fillRect(m_divider->geometry(), EControlStyle::tokens().border); }
    void setPrimary(bool primary)
    {
        m_primary = primary;
        refreshDivider();
        update();
    }
    void setHeaderWidget(QWidget *widget)
    {
        m_header = widget;
        ECard::setHeaderWidget(widget);
    }

    void paintCard(QPainter &painter)
    {
        m_renderedHeight  = height();
        const auto tokens = EControlStyle::tokens();
        painter.save();
        const auto transform = painter.worldTransform();
        const QRectF divider = transform.mapRect(QRectF(m_divider->geometry()));
        const QRect opaque(qCeil(divider.left()),
                           qCeil(divider.top()),
                           qFloor(divider.right()) - qCeil(divider.left()),
                           qFloor(divider.bottom()) - qCeil(divider.top()));
        if (!m_divider->isHidden() && !opaque.isEmpty())
        {
            painter.resetTransform();
            const QRegion background(transform.mapRect(QRectF(rect())).toAlignedRect());
            painter.setClipRegion(background.subtracted(QRegion(opaque)), Qt::IntersectClip);
            painter.setWorldTransform(transform);
        }
        EControlStyle::drawSurface(
            painter, rect(), 6, m_primary ? ETheme::instance()->primary() : tokens.surface, tokens.border);
        painter.restore();
        if (!m_divider->isHidden())
            paintDivider(painter);
        for (auto *text : findChildren<EText *>())
            EControlStyle::drawTextOverflow(painter, text, this);
    }

protected:
    bool event(QEvent *event) override
    {
        const bool handled = ECard::event(event);
        if (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest || event->type() == QEvent::Show)
            refreshDivider();
        return handled;
    }
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        paintCard(painter);
    }

private:
    void refreshDivider()
    {
        const auto texts  = findChildren<EText *>(QString(), Qt::FindDirectChildrenOnly);
        const auto bodies = findChildren<EContainer *>(QString(), Qt::FindDirectChildrenOnly);
        const bool shown  = !texts.isEmpty() && !bodies.isEmpty() && (m_header || !texts.first()->text().isEmpty());
        m_divider->setVisible(shown);
        if (!shown)
            return;
        auto *header   = m_header ? m_header.data() : texts.first();
        const int body = contentLayout()->indexOf(bodies.first());
        if (body < 1)
            return;
        const int top = contentLayout()->itemAt(body - 1)->geometry().top() + (header->height() > 0 ? 16 : 0);
        m_divider->setGeometry(0, top, width(), 1);
    }

    TourState m_state;
    QWidget *m_divider;
    int m_renderedHeight;
    QPointF m_paintOffset;
    bool m_primary = false;
    QPointer<QWidget> m_header;
};
TourState &tourState(QWidget *card)
{
    return static_cast<TourCard *>(card)->state();
}
class TourCardEffect : public QGraphicsEffect
{
public:
    explicit TourCardEffect(TourCard *card) : QGraphicsEffect(card) {}

protected:
    QRectF boundingRectFor(const QRectF &rect) const override
    {
        const auto offset = static_cast<TourCard *>(parent())->paintOffset();
        return rect.united(rect.translated(offset));
    }
    void draw(QPainter *painter) override
    {
        const QPointer<TourCard> card = static_cast<TourCard *>(parent());
        painter->save();
        const auto offset = card->paintOffset();
        painter->translate(offset);
        painter->setWorldTransform(QMatrix4x4(painter->worldTransform()).toTransform());
        card->paintCard(*painter);
        QList<QPointer<QWidget>> children;
        for (auto *child : card->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
            children.append(child);
        for (const auto &child : children)
        {
            if (!card)
                break;
            if (child && !child->isHidden() && !child->isWindow())
            {
                if (child != card->divider())
                    child->render(painter, child->pos(), QRegion(child->rect()), QWidget::DrawChildren);
            }
        }
        painter->restore();
    }
};
class TourScrollLayer : public QGraphicsEffect
{
public:
    explicit TourScrollLayer(QWidget *content) : QGraphicsEffect(content) {}

    void setOffset(const QPointF &offset) { m_offset = offset; }
    void refresh()
    {
        QPointer<TourScrollLayer> guard(this);
        updateBoundingRect();
        if (guard)
            update();
    }

protected:
    QRectF boundingRectFor(const QRectF &rect) const override { return rect.united(rect.translated(m_offset)); }
    void draw(QPainter *painter) override
    {
        painter->save();
        painter->translate(m_offset);
        painter->setWorldTransform(QMatrix4x4(painter->worldTransform()).toTransform());
        auto *content = static_cast<QWidget *>(parent());
        content->render(painter, QPoint(), QRegion(content->rect()), QWidget::DrawChildren);
        painter->restore();
    }

private:
    QPointF m_offset;
};
class TourScroll : public QObject
{
public:
    TourScroll(QAbstractScrollArea *area, QObject *parent) : QObject(parent), m_area(area)
    {
        setObjectName(QStringLiteral("tourScrollState"));
        if (auto *scroll = qobject_cast<QScrollArea *>(area))
            m_content = scroll->widget();
        for (auto *source : {area->horizontalScrollBar(), area->verticalScrollBar()})
            connect(source,
                    &QScrollBar::valueChanged,
                    this,
                    [this]
                    {
                        if (!m_updating)
                            reset();
                    });
    }

    void reset()
    {
        if (!m_valid)
            return;
        m_valid         = false;
        const auto area = m_area;
        if (m_content && m_layer && m_content->graphicsEffect() == m_layer)
            m_content->setGraphicsEffect(nullptr);
        if (area)
            area->setProperty("tourScrollPosition", QVariant());
    }
    bool belongsTo(QAbstractScrollArea *area) const { return m_area == area; }
    qreal position(int axis) const
    {
        if (m_valid)
            return axis ? m_position.y() : m_position.x();
        return m_area ? (axis ? m_area->verticalScrollBar() : m_area->horizontalScrollBar())->value() : 0;
    }
    QPointF correction(QWidget *widget) const
    {
        if (!m_area || !m_valid || !m_area->viewport()->isAncestorOf(widget))
            return QPointF();
        return QPointF(m_area->horizontalScrollBar()->value(), m_area->verticalScrollBar()->value()) - m_position;
    }
    void setPosition(int axis, qreal value)
    {
        if (!m_area)
            return;
        QPointer<TourScroll> guard(this);
        if (!m_valid)
            m_position = QPointF(position(0), position(1));
        m_valid                                    = true;
        (axis ? m_position.ry() : m_position.rx()) = value;
        m_updating                                 = true;
        auto *source                               = axis ? m_area->verticalScrollBar() : m_area->horizontalScrollBar();
        source->setValue(qRound(value));
        if (!guard || !m_area)
            return;
        m_updating = false;
        refreshLayer();
        if (guard && m_area)
            m_area->setProperty("tourScrollPosition", m_position);
    }

private:
    void refreshLayer()
    {
        if (!m_content || !m_area)
            return;
        // A scroll bar stores integers. Only compensate for the fractional remainder while the tour is active.
        const QPointF offset =
            QPointF(m_area->horizontalScrollBar()->value(), m_area->verticalScrollBar()->value()) - m_position;
        if (!m_layer && !m_content->graphicsEffect() && !offset.isNull())
        {
            QPointer<TourScroll> guard(this);
            m_layer = new TourScrollLayer(m_content);
            m_content->setGraphicsEffect(m_layer);
            if (!guard)
                return;
        }
        if (auto effect = m_layer)
        {
            effect->setOffset(offset);
            effect->setEnabled(!offset.isNull());
            if (effect)
                effect->refresh();
        }
    }

    QPointF m_position;
    bool m_valid    = false;
    bool m_updating = false;
    QPointer<QWidget> m_content;
    QPointer<TourScrollLayer> m_layer;
    QPointer<QAbstractScrollArea> m_area;
};
void clearScrollLayers(ETour *tour)
{
    for (auto *object : tour->findChildren<QObject *>(QStringLiteral("tourScrollState"), Qt::FindDirectChildrenOnly))
        if (auto *scroll = dynamic_cast<TourScroll *>(object))
            scroll->reset();
}
QPointF tourPosition(const QObject *tour, QWidget *target, QWidget *relative)
{
    QPointF point(relative->mapFromGlobal(target->mapToGlobal(QPoint())));
    for (auto *object : tour->findChildren<QObject *>(QStringLiteral("tourScrollState"), Qt::FindDirectChildrenOnly))
        if (auto *scroll = dynamic_cast<TourScroll *>(object))
            point += scroll->correction(target) - scroll->correction(relative);
    return point;
}
}
ETour::ETour(QWidget *parent) : QDialog(parent, Qt::Widget)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setFocusPolicy(Qt::StrongFocus);
    hide();
    m_type     = QStringLiteral("default");
    m_current  = 0;
    auto *card = new TourCard(this);
    m_card     = card;
    card->setGraphicsEffect(new TourCardEffect(card));
    card->graphicsEffect()->setEnabled(false);
    m_card->setObjectName(QStringLiteral("tourCard"));
    m_title       = card->findChildren<EText *>(QString(), Qt::FindDirectChildrenOnly).first();
    m_description = new EText(card);
    m_description->setWordWrap(true);
    m_count = new EText(card);
    m_count->setFixedHeight(32);
    m_count->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_buttons     = new QFrame(card);
    auto *buttons = EControlStyle::buttonRow(m_buttons, 8);
    buttons->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_previous = new EButton(m_buttons);
    m_next     = new EButton(m_buttons);
    m_close    = new EButton(m_buttons);
    m_previous->setObjectName(QStringLiteral("tourPrevious"));
    m_next->setObjectName(QStringLiteral("tourNext"));
    m_close->setObjectName(QStringLiteral("tourClose"));
    buttons->addWidget(m_count);
    buttons->addWidget(m_previous);
    buttons->addWidget(m_next);
    buttons->addWidget(m_close);
    card->addWidget(m_description);
    card->addWidget(m_buttons);
    auto *body = qobject_cast<EContainer *>(m_description->parentWidget());
    body->setSpacing(20);
    connect(m_next, &EButton::clicked, this, &ETour::next);
    connect(m_previous, &EButton::clicked, this, &ETour::previous);
    connect(m_close, &EButton::clicked, this, &ETour::close);
    connect(ETheme::instance(), &ETheme::changed, this, &ETour::refresh);
    m_gap           = {{QStringLiteral("offset"), 6}, {QStringLiteral("radius"), 4}};
    m_scrollOptions = {{QStringLiteral("block"), QStringLiteral("center")},
                       {QStringLiteral("inline"), QStringLiteral("nearest")}};
    refresh();
}
ETour::~ETour()
{
    qApp->removeEventFilter(this);
    stopAnimations();
    clearScrollLayers(this);
}
qreal ETour::gapOffset() const
{
    const auto value = m_gap.value(QStringLiteral("offset"));
    if (!value.isValid())
        return 6;
    const auto number = tourNumber(value);
    return std::isfinite(number) ? qMax(qreal(0), number) : 6;
}
qreal ETour::gapRadius() const
{
    const auto value = m_gap.value(QStringLiteral("radius"));
    if (!value.isValid())
        return 4;
    const auto number = tourNumber(value);
    return std::isfinite(number) ? qMax(qreal(0), number) : 4;
}
QVariant ETour::stepData() const
{
    return m_current >= 0 && m_current < m_steps.size() ? m_steps.at(m_current) : QVariant();
}
QString ETour::effectiveType() const
{
    const auto value = step().value(QStringLiteral("type"));
    auto &type       = tourState(m_card).type;
    type             = tourAssignedString(tourTruthy(value) ? value : QVariant(m_type), type);
    return type;
}
bool ETour::effectiveMask() const
{
    const auto value = step().value(QStringLiteral("mask"));
    return value.isValid() ? tourTruthy(value) : m_mask;
}
QString ETour::effectivePlacement() const
{
    const auto value = step().value(QStringLiteral("placement"));
    auto &placement  = tourState(m_card).placement;
    placement        = tourAssignedString(tourTruthy(value) ? value : QVariant(m_placement), placement);
    return placement;
}
QVariant ETour::nextButtonProps() const
{
    const auto value = step().value(QStringLiteral("nextButtonProps"));
    return tourTruthy(value) ? value : QVariant(QVariantMap());
}
QVariant ETour::previousButtonProps() const
{
    const auto value = step().value(QStringLiteral("prevButtonProps"));
    return tourTruthy(value) ? value : QVariant(QVariantMap());
}
QVariant ETour::effectiveScrollOptions() const
{
    const auto value = step().value(QStringLiteral("scrollIntoViewOptions"));
    return value.isValid() ? value : QVariant(m_scrollOptions);
}
QPointF ETour::targetPosition() const
{
    auto *owner        = m_owner ? m_owner.data() : parentWidget() ? parentWidget()->window() : nullptr;
    const QSize extent = owner ? owner->size() : size();
    if (!m_target || !owner || extent.width() <= 0 || extent.height() <= 0)
        return QPointF(extent.width() / 2., extent.height() / 3.);
    QPointF position(owner->mapFromGlobal(m_target->mapToGlobal(QPoint())));
    for (auto *parent = m_target->parentWidget(); parent; parent = parent->parentWidget())
        if (auto *area = qobject_cast<QScrollArea *>(parent))
        {
            const auto raw = area->property("tourScrollPosition");
            if (raw.isValid())
                position +=
                    QPointF(area->horizontalScrollBar()->value(), area->verticalScrollBar()->value()) - raw.toPointF();
        }
    return position;
}
QRectF ETour::highlight() const
{
    auto *owner        = m_owner ? m_owner.data() : parentWidget() ? parentWidget()->window() : nullptr;
    const QSize extent = owner ? owner->size() : size();
    if (!m_target)
        return QRectF(0, extent.height(), 0, 0);
    const auto point   = targetPosition();
    const auto offset  = gapOffset();
    const qreal left   = qMin(qreal(extent.width()), qMax(qreal(0), point.x() - offset));
    const qreal top    = qMin(qreal(extent.height()), qMax(qreal(0), point.y() - offset));
    const qreal right  = qMin(qreal(extent.width()), point.x() + m_target->width() + offset);
    const qreal bottom = qMin(qreal(extent.height()), point.y() + m_target->height() + offset);
    return QRectF(left, top, qMax(qreal(0), right - left), qMax(qreal(0), bottom - top));
}
QPointF ETour::cardPosition() const
{
    auto *owner          = m_owner ? m_owner.data() : parentWidget() ? parentWidget()->window() : nullptr;
    const QSize extent   = owner ? owner->size() : size();
    const auto highlight = this->highlight();
    const int width      = qMin(360, qMax(0, extent.width() - 32));
    const int height     = isVisible() ? m_card->height() : static_cast<TourCard *>(m_card)->renderedHeight();
    qreal x              = (extent.width() - width) / 2.;
    qreal y              = (extent.height() - height) / 2.;
    if (m_target)
    {
        const auto placement = effectivePlacement();
        const bool side = placement.startsWith(QStringLiteral("left")) || placement.startsWith(QStringLiteral("right"));
        x               = highlight.x() + (highlight.width() - width) / 2.;
        y               = highlight.y() + highlight.height() + 14;
        if (placement.startsWith(QStringLiteral("top")))
            y = highlight.y() - height - 14;
        else if (side)
        {
            x = placement.startsWith(QStringLiteral("left")) ? highlight.x() - width - 14
                                                             : highlight.x() + highlight.width() + 14;
            y = highlight.y() + (highlight.height() - height) / 2.;
        }
        if (placement.contains(QStringLiteral("start")))
        {
            if (side)
                y = highlight.y();
            else
                x = highlight.x();
        }
        else if (placement.contains(QStringLiteral("end")))
        {
            if (side)
                y = highlight.y() + highlight.height() - height;
            else
                x = highlight.x() + highlight.width() - width;
        }
    }
    return QPointF(qMax(qreal(16), qMin(qreal(extent.width() - width - 16), x)),
                   qMax(qreal(16), qMin(qreal(extent.height() - height - 16), y)));
}
bool ETour::mask() const
{
    return m_mask;
}
int ETour::current() const
{
    return m_current;
}
int ETour::stepCount() const
{
    return m_steps.size();
}
bool ETour::finalStep() const
{
    return qint64(m_current) + 1 == stepCount();
}
QWidget *ETour::target() const
{
    return m_target;
}
bool ETour::showArrow() const
{
    return m_arrow;
}
bool ETour::showClose() const
{
    return m_closeVisible;
}
QString ETour::type() const
{
    return m_type;
}
QVariantMap ETour::gap() const
{
    return m_gap;
}
QVariantList ETour::steps() const
{
    return m_steps;
}
QRect ETour::highlightRect() const
{
    return m_highlight;
}
QString ETour::placement() const
{
    return m_placement;
}
QColor ETour::maskColor() const
{
    return m_maskColor.isValid() ? m_maskColor : QColor(0, 0, 0, 128);
}
bool ETour::scrollIntoView() const
{
    return m_scroll;
}
bool ETour::closeOnPressEscape() const
{
    return m_escape;
}
bool ETour::targetAreaClickable() const
{
    return m_clickable;
}
QVariantMap ETour::scrollIntoViewOptions() const
{
    return m_scrollOptions;
}
QVariantMap ETour::step() const
{
    return m_steps.value(m_current).toMap();
}
bool ETour::effectiveFlag(const QString &name, bool fallback) const
{
    const auto value = step().value(name);
    return value.isValid() ? tourTruthy(value) : fallback;
}
void ETour::notifyChanges()
{
    if (m_refreshing || m_refreshPending)
        return;
    struct Property
    {
        const char *name;
        void (ETour::*signal)();
        int forced;
    };
    static const Property properties[] = {
        {"steps", &ETour::stepsChanged, NotifySteps},
        {"mask", &ETour::maskChanged, 0},
        {"currentStep", &ETour::currentStepChanged, 0},
        {"showArrow", &ETour::showArrowChanged, 0},
        {"showClose", &ETour::showCloseChanged, 0},
        {"type", &ETour::typeChanged, 0},
        {"scrollIntoView", &ETour::scrollIntoViewChanged, 0},
        {"placement", &ETour::placementChanged, 0},
        {"closeOnPressEscape", &ETour::closeOnPressEscapeChanged, 0},
        {"targetAreaClickable", &ETour::targetAreaClickableChanged, 0},
        {"gap", &ETour::gapChanged, NotifyGap},
        {"maskColor", &ETour::maskColorChanged, 0},
        {"scrollIntoViewOptions", &ETour::scrollIntoViewOptionsChanged, NotifyOptions},
        {"target", &ETour::targetChanged, 0},
        {"finalStep", &ETour::finalStepChanged, 0},
        {"stepCount", &ETour::stepCountChanged, 0},
        {"effectiveType", &ETour::effectiveTypeChanged, 0},
        {"effectiveMask", &ETour::effectiveMaskChanged, 0},
        {"effectivePlacement", &ETour::effectivePlacementChanged, 0},
        {"nextButtonProps", &ETour::nextButtonPropsChanged, NotifySteps | NotifyCurrent},
        {"gapOffset", &ETour::gapOffsetChanged, 0},
        {"gapRadius", &ETour::gapRadiusChanged, 0},
        {"previousButtonProps", &ETour::previousButtonPropsChanged, NotifySteps | NotifyCurrent},
        {"step", &ETour::stepChanged, NotifySteps | NotifyCurrent},
        {"effectiveScrollOptions", &ETour::effectiveScrollOptionsChanged, NotifySteps | NotifyOptions | NotifyCurrent},
        {"targetPosition", &ETour::targetPositionChanged, 0},
        {"highlight", &ETour::highlightChanged, 0},
        {"cardPosition", &ETour::cardPositionChanged, 0}};
    auto &state     = tourState(m_card);
    const int count = int(std::size(properties));
    if (state.properties.isEmpty())
    {
        state.properties.resize(count);
        for (int i = 0; i < count; ++i)
            state.properties[i].value = property(properties[i].name);
        return;
    }

    // Assigning a QML var invalidates its dependent properties even for an equal map or list.
    for (int i = 0; i < count; ++i)
        if (state.pending & properties[i].forced)
            state.properties[i].forced = true;
    state.pending = 0;

    QPointer<ETour> guard(this);
    const auto revision = ++state.revision;
    for (int i = 0; i < count; ++i)
    {
        auto &previous   = state.properties[i];
        const auto value = property(properties[i].name);
        if (!previous.forced && previous.value == value)
            continue;
        previous = {value};
        emit(this->*properties[i].signal)();
        if (!guard || state.revision != revision)
            return;
    }
}
void ETour::setMask(bool value)
{
    if (m_mask == value)
        return;
    m_mask = value;
    arrange();
}
void ETour::setType(const QString &value)
{
    if (m_type == value)
        return;
    m_type = value;
    refresh();
}
void ETour::setCurrentStep(int value)
{
    if (m_current == value)
        return;
    tourState(m_card).pending |= NotifyCurrent;
    m_current = value;
    QPointer<ETour> guard(this);
    refresh();
    if (guard && isVisible())
        revealTarget();
}
void ETour::setGap(const QVariantMap &value)
{
    tourState(m_card).pending |= NotifyGap;
    m_gap = value;
    arrange();
}
void ETour::setShowArrow(bool value)
{
    if (m_arrow == value)
        return;
    m_arrow = value;
    update();
    notifyChanges();
}
void ETour::setShowClose(bool value)
{
    if (m_closeVisible == value)
        return;
    m_closeVisible = value;
    refresh();
}
void ETour::setMaskColor(const QColor &value)
{
    if (m_maskColor == value)
        return;
    m_maskColor = value;
    update();
    notifyChanges();
}
void ETour::setPlacement(const QString &value)
{
    if (m_placement == value)
        return;
    m_placement = value;
    arrange();
}
void ETour::setScrollIntoView(bool value)
{
    if (m_scroll == value)
        return;
    m_scroll = value;
    QPointer<ETour> guard(this);
    if (isVisible())
        revealTarget();
    if (!guard)
        return;
    notifyChanges();
}
void ETour::setCloseOnPressEscape(bool value)
{
    if (m_escape == value)
        return;
    m_escape = value;
    notifyChanges();
}
void ETour::setTargetAreaClickable(bool value)
{
    if (m_clickable == value)
        return;
    m_clickable = value;
    arrange();
}
void ETour::setScrollIntoViewOptions(const QVariantMap &value)
{
    tourState(m_card).pending |= NotifyOptions;
    m_scrollOptions = value;
    QPointer<ETour> guard(this);
    if (isVisible())
        revealTarget();
    if (!guard)
        return;
    notifyChanges();
}
void ETour::setTargetResolver(std::function<QWidget *(const QVariantMap &)> value)
{
    m_resolver = std::move(value);
    refresh();
}
void ETour::setHeaderFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> value)
{
    tourState(m_card).headerDirty = true;
    m_headerFactory               = std::move(value);
    refresh();
}
void ETour::setDescriptionFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> value)
{
    tourState(m_card).descriptionDirty = true;
    m_descriptionFactory               = std::move(value);
    refresh();
}
void ETour::setIndicatorsFactory(std::function<QWidget *(int, int, QWidget *)> value)
{
    tourState(m_card).indicatorsDirty = true;
    m_indicatorsFactory               = std::move(value);
    refresh();
}
void ETour::setSteps(const QVariantList &value)
{
    tourState(m_card).pending |= NotifySteps;
    stopAnimations();
    m_steps = value;
    m_targets.clear();
    for (const auto &entry : value)
        m_targets.append(qobject_cast<QWidget *>(entry.toMap().value(QStringLiteral("target")).value<QObject *>()));
    refresh();
}
void ETour::addStep(QWidget *target, const QString &title, const QString &description)
{
    tourState(m_card).pending |= NotifySteps;
    m_steps.append(QVariantMap{{QStringLiteral("title"), title}, {QStringLiteral("description"), description}});
    m_targets.append(target);
    refresh();
}
QWidget *ETour::resolveTarget() const
{
    const auto resolver = m_resolver;
    if (resolver)
    {
        try
        {
            return resolver(step());
        }
        catch (...)
        {
            return nullptr;
        }
    }
    if (auto *item = m_targets.value(m_current).data())
        return item;
    const auto value = step().value(QStringLiteral("target"));
    if (value.userType() != QMetaType::QString)
        return nullptr;
    QString name = value.toString();
    if (name.startsWith(QLatin1Char('#')))
        name.remove(0, 1);
    QWidget *root = m_owner ? m_owner.data() : parentWidget();
    if (!root || name.isEmpty())
        return nullptr;
    if (root->objectName() == name)
        return root;
    return root->findChild<QWidget *>(name);
}
bool ETour::start()
{
    if (!isEnabled() || m_steps.isEmpty())
        return false;
    QWidget *owner = parentWidget() ? parentWidget()->window() : QApplication::activeWindow();
    if (!owner || owner == this)
        return false;
    if (!isVisible())
        tourState(m_card).previous = owner->focusWidget();
    m_owner = owner;
    setParent(owner, Qt::Widget);
    setGeometry(owner->rect());
    if (m_current != 0)
        tourState(m_card).pending |= NotifyCurrent;
    m_current = 0;
    qApp->installEventFilter(this);
    QPointer<ETour> guard(this);
    refresh();
    if (!guard)
        return false;
    show();
    if (!guard)
        return false;
    raise();
    if (!guard)
        return false;
    setFocus(Qt::PopupFocusReason);
    if (!guard)
        return false;
    revealTarget();
    if (guard)
        arrange();
    return bool(guard);
}
bool ETour::goTo(int index)
{
    if (!isEnabled() || index < 0 || index >= stepCount())
        return false;
    QPointer<ETour> guard(this);
    setCurrentStep(index);
    if (guard)
        emit changed(index);
    return true;
}
bool ETour::previous()
{
    return m_current > 0 && goTo(m_current - 1);
}
bool ETour::next()
{
    if (!isEnabled() || m_steps.isEmpty())
        return false;
    if (m_current < stepCount() - 1)
        return goTo(m_current + 1);
    QPointer<ETour> guard(this);
    close();
    if (guard)
        emit finished();
    return true;
}
void ETour::refresh()
{
    if (m_refreshing)
    {
        m_refreshPending = true;
        return;
    }
    m_refreshing                  = true;
    m_refreshPending              = false;
    const auto entry              = step();
    const auto descriptionFactory = m_descriptionFactory;
    const auto indicatorsFactory  = m_indicatorsFactory;
    QPointer<ETour> guard(this);
    auto *target = resolveTarget();
    if (!guard)
        return;
    if (m_refreshPending)
    {
        m_refreshing = false;
        QTimer::singleShot(0, this, &ETour::refresh);
        return;
    }
    auto *card = static_cast<TourCard *>(m_card);
    if (m_target != target && isVisible())
        card->state().revealPending = true;
    m_target = target;
    card->setHeader(tourOption(entry, QStringLiteral("title"), QString()));
    m_description->setText(tourOption(entry, QStringLiteral("description"), QString()));
    m_count->setText(QStringLiteral("%1 / %2").arg(qint64(m_current) + 1).arg(stepCount()));
    auto replace = [&](QPointer<QWidget> &slot,
                       const std::function<QWidget *()> &factory,
                       QWidget *fallback,
                       QBoxLayout *layout,
                       int index)
    {
        if (slot)
        {
            QPointer<QWidget> previous = slot;
            slot                       = nullptr;
            layout->removeWidget(previous);
            previous->hide();
            if (!guard)
                return;
            if (previous)
                previous->setParent(nullptr);
            if (!guard)
                return;
            if (previous)
                previous->deleteLater();
        }
        QWidget *widget = nullptr;
        try
        {
            if (factory)
                widget = factory();
        }
        catch (...)
        {
        }
        if (!guard)
            return;
        if (widget && widget != fallback && !widget->isAncestorOf(fallback) && !widget->isAncestorOf(m_card))
        {
            slot = widget;
            layout->insertWidget(index, widget);
            if (!guard)
                return;
            if (slot)
                slot->show();
        }
        if (guard)
            fallback->setVisible(!slot);
    };
    const bool primary            = effectiveType() == QStringLiteral("primary");
    const auto headerFactory      = m_headerFactory;
    auto &state                   = card->state();
    const bool entryChanged       = !state.initialized || state.entry != entry || state.current != m_current;
    const bool headerChanged      = state.headerDirty || entryChanged || (!headerFactory && state.primary != primary);
    const bool descriptionChanged = state.descriptionDirty || entryChanged;
    const bool indicatorsChanged  = state.indicatorsDirty || entryChanged || state.total != stepCount();
    state.entry                   = entry;
    state.current                 = m_current;
    state.total                   = stepCount();
    state.primary                 = primary;
    state.initialized             = true;
    state.headerDirty             = false;
    state.descriptionDirty        = false;
    state.indicatorsDirty         = false;
    if (headerChanged)
    {
        QPointer<QWidget> header;
        try
        {
            if (headerFactory)
                header = headerFactory(entry, card);
            else if (primary)
            {
                auto *label = new EText(tourOption(entry, QStringLiteral("title"), QString()), card);
                auto font   = label->font();
                font.setBold(true);
                label->setFont(font);
                label->setWordWrap(true);
                label->setColor(Qt::white);
                header = label;
            }
        }
        catch (...)
        {
        }
        if (!guard)
            return;
        if (header && (header == this || header == m_card || header == m_title || header->isAncestorOf(m_card)))
            header = nullptr;
        if (m_headerSlot && m_headerSlot != header)
        {
            QPointer<QWidget> previous = m_headerSlot;
            m_headerSlot               = nullptr;
            previous->hide();
            if (!guard)
                return;
            if (previous)
                previous->setParent(nullptr);
            if (!guard)
                return;
            delete previous.data();
            if (!guard)
                return;
        }
        card->setHeaderWidget(header);
        if (!guard)
            return;
        m_headerSlot = header;
    }
    auto *bodyLayout = qobject_cast<QBoxLayout *>(m_description->parentWidget()->layout());
    if (descriptionChanged)
        replace(m_descriptionSlot,
                descriptionFactory ? std::function<QWidget *()>(
                                         [&] { return descriptionFactory(entry, m_description->parentWidget()); })
                                   : std::function<QWidget *()>(),
                m_description,
                bodyLayout,
                bodyLayout->indexOf(m_description));
    if (!guard)
        return;
    if (indicatorsChanged)
        replace(m_indicatorSlot,
                indicatorsFactory
                    ? std::function<QWidget *()>([&] { return indicatorsFactory(m_current, stepCount(), m_buttons); })
                    : std::function<QWidget *()>(),
                m_count,
                qobject_cast<QBoxLayout *>(m_buttons->layout()),
                0);
    if (!guard)
        return;
    card->setPrimary(primary);
    const auto tokens = EControlStyle::tokens();
    m_title->setColor(primary ? QColor(Qt::white) : tokens.textPrimary);
    m_description->setColor(primary ? QColor(Qt::white) : tokens.textRegular);
    m_count->setColor(primary ? QColor(Qt::white) : tokens.textRegular);
    const bool chinese = locale().language() == QLocale::Chinese;
    auto configure     = [&](EButton *button, const QString &key, const QString &text, bool enabled, int style)
    {
        const auto props = entry.value(key).toMap();
        const auto label = props.value(QStringLiteral("text"));
        if (!tourTruthy(label))
            button->setText(text);
        else
            button->setText(tourAssignedString(label, button->text()));
        if (!guard)
            return;
        const auto visible  = props.value(QStringLiteral("visible"));
        const auto disabled = props.value(QStringLiteral("disabled"));
        button->setVisible(visible.userType() != QMetaType::Bool || visible.toBool());
        if (!guard)
            return;
        button->setEnabled(enabled && (disabled.userType() != QMetaType::Bool || !disabled.toBool()));
        if (!guard)
            return;
        button->setSize(ESize(props.value(QStringLiteral("size"), 1).toInt()));
        if (!guard)
            return;
        button->setStyleType(EStyle(props.value(QStringLiteral("styleType"), style).toInt()));
    };
    configure(m_previous,
              QStringLiteral("prevButtonProps"),
              chinese ? QStringLiteral("上一步") : QStringLiteral("Previous"),
              m_current > 0,
              0);
    if (!guard)
        return;
    configure(m_next,
              QStringLiteral("nextButtonProps"),
              finalStep() ? (chinese ? QStringLiteral("完成") : QStringLiteral("Done"))
                          : (chinese ? QStringLiteral("下一步") : QStringLiteral("Next")),
              true,
              1);
    if (!guard)
        return;
    m_close->setText(chinese ? QStringLiteral("关闭") : QStringLiteral("Close"));
    if (!guard)
        return;
    m_close->setVisible(effectiveFlag(QStringLiteral("showClose"), m_closeVisible));
    if (!guard)
        return;
    m_refreshing = false;
    if (m_refreshPending)
    {
        QTimer::singleShot(0, this, &ETour::refresh);
        return;
    }
    if (!isVisible())
    {
        arrange();
        return;
    }
    scheduleArrange();
    notifyChanges();
}
void ETour::arrange()
{
    if (!m_card)
        return;
    if (m_owner && geometry() != m_owner->rect())
        setGeometry(m_owner->rect());
    m_highlight         = highlight().toRect();
    const int cardWidth = qMin(360, qMax(0, width() - 32));
    m_card->setFixedWidth(cardWidth);
    const int available = qMax(0, cardWidth - 40);
    m_description->setFixedHeight(m_description->heightForWidth(available));
    if (m_descriptionSlot)
        m_descriptionSlot->setFixedHeight(qMax(0,
                                               m_descriptionSlot->hasHeightForWidth()
                                                   ? m_descriptionSlot->heightForWidth(available)
                                                   : m_descriptionSlot->sizeHint().height()));
    m_buttons->layout()->invalidate();
    m_buttons->setFixedHeight(m_buttons->sizeHint().height());
    auto *body = qobject_cast<EContainer *>(m_description->parentWidget());
    body->contentLayout()->invalidate();
    body->setFixedHeight(body->sizeHint().height());
    m_card->layout()->invalidate();
    m_card->layout()->activate();
    const int cardHeight =
        m_card->heightForWidth(cardWidth) > 0 ? m_card->heightForWidth(cardWidth) : m_card->sizeHint().height();
    m_card->resize(cardWidth, cardHeight);
    const QPointF rawPosition = cardPosition();
    const QPointF visualPosition(float(rawPosition.x()), float(rawPosition.y()));
    const QPoint point(qFloor(visualPosition.x()), qFloor(visualPosition.y()));
    m_card->move(point);
    const auto offset = visualPosition - QPointF(point);
    auto *card        = static_cast<TourCard *>(m_card);
    if (card->paintOffset().x() != offset.x())
    {
        // The card and its buttons must share one rounding step during smooth scrolling.
        m_buttons->layout()->setProperty("euiPaintOffsetX", offset.x());
        m_buttons->layout()->setGeometry(m_buttons->rect());
    }
    card->setPaintOffset(offset);
    if (m_card->graphicsEffect())
        m_card->graphicsEffect()->setEnabled(!offset.isNull());
    const bool passThrough = m_clickable && !m_highlight.isEmpty();
    auto &outline          = card->state().outline;
    // A QWidget mask clips both painting and input. Keep the outline below the hole without consuming clicks.
    if (passThrough && effectiveMask() && isVisible() && parentWidget())
    {
        if (!outline)
            outline = new TourOutline(this);
        if (outline->parentWidget() != parentWidget())
            outline->setParent(parentWidget());
        outline->setGeometry(geometry());
        outline->stackUnder(this);
        outline->show();
        outline->update();
    }
    else if (outline)
        outline->hide();
    if (passThrough)
        QWidget::setMask(QRegion(rect()).subtracted(QRegion(m_highlight)).united(QRegion(m_card->geometry())));
    else
        clearMask();
    m_card->raise();
    update();
    notifyChanges();
}
void ETour::stopAnimations()
{
    ++m_scrollRevision;
    const auto animations = m_animations;
    m_animations.clear();
    for (const auto &animation : animations)
        if (animation)
        {
            animation->stop();
            animation->deleteLater();
        }
}
void ETour::revealTarget()
{
    tourState(m_card).revealPending = false;
    stopAnimations();
    if (!m_scroll || !m_target)
        return;
    const auto raw = effectiveScrollOptions();
    if (raw.userType() == QMetaType::Bool && !raw.toBool())
        return;
    const auto options = raw.toMap();
    revealAncestor(m_target->parentWidget(), options, m_scrollRevision);
}
void ETour::revealAncestor(QWidget *ancestor, const QVariantMap &options, int revision)
{
    if (revision != m_scrollRevision || !m_target)
        return;
    while (ancestor && !qobject_cast<QAbstractScrollArea *>(ancestor))
        ancestor = ancestor->parentWidget();
    auto *area = qobject_cast<QAbstractScrollArea *>(ancestor);
    if (!area)
        return;
    QPointer<ETour> guard(this);
    QPointer<QAbstractScrollArea> areaGuard(area);
    TourScroll *state = nullptr;
    for (auto *object : findChildren<QObject *>(QStringLiteral("tourScrollState"), Qt::FindDirectChildrenOnly))
        if (auto *candidate = dynamic_cast<TourScroll *>(object))
            if (candidate->belongsTo(area))
                state = candidate;
    if (!state)
        state = new TourScroll(area, this);
    const auto point             = tourPosition(this, m_target, area->viewport());
    const bool smooth            = options.value(QStringLiteral("behavior")).toString() == QStringLiteral("smooth");
    auto pending                 = std::make_shared<int>(0);
    QPointer<QWidget> nextParent = area->parentWidget();
    for (int axis = 0; axis < 2; ++axis)
    {
        const auto *bar           = axis ? area->verticalScrollBar() : area->horizontalScrollBar();
        const qreal current       = state->position(axis);
        const qreal start         = (axis ? point.y() : point.x()) + current;
        const qreal extent        = axis ? m_target->height() : m_target->width();
        const qreal viewport      = axis ? area->viewport()->height() : area->viewport()->width();
        const auto alignmentValue = options.value(axis ? QStringLiteral("block") : QStringLiteral("inline"));
        const QString alignment   = !tourTruthy(alignmentValue)
                                        ? (axis ? QStringLiteral("start") : QStringLiteral("nearest"))
                                    : alignmentValue.userType() == QMetaType::QString ? alignmentValue.toString()
                                                                                      : QString();
        qreal value               = current;
        if (alignment == "start")
            value = start;
        else if (alignment == "end")
            value = start + extent - viewport;
        else if (alignment == "center")
            value = start + (extent - viewport) / 2;
        else if (!(start < current && start + extent > current + viewport))
        {
            if (start < current)
                value = extent > viewport ? start + extent - viewport : start;
            else if (start + extent > current + viewport)
                value = extent > viewport ? start : start + extent - viewport;
        }
        value = qBound(qreal(bar->minimum()), value, qreal(bar->maximum()));
        if (smooth && qAbs(value - current) > .5)
        {
            auto *carrier = new QObject(this);
            carrier->setProperty("position", current);
            auto *animation = new QPropertyAnimation(carrier, "position", this);
            carrier->setParent(animation);
            animation->setDuration(180);
            animation->setStartValue(current);
            animation->setEndValue(value);
            animation->setEasingCurve(QEasingCurve::InOutQuad);
            m_animations.append(animation);
            ++*pending;
            QPointer<TourScroll> stateGuard(state);
            connect(animation,
                    &QPropertyAnimation::valueChanged,
                    this,
                    [this, stateGuard, axis, revision](const QVariant &position)
                    {
                        if (revision != m_scrollRevision || !stateGuard)
                            return;
                        QPointer<ETour> guard(this);
                        stateGuard->setPosition(axis, position.toReal());
                        if (guard)
                            scheduleArrange();
                    });
            connect(animation,
                    &QPropertyAnimation::finished,
                    this,
                    [this, pending, nextParent, options, revision, animation]
                    {
                        m_animations.removeAll(animation);
                        animation->deleteLater();
                        if (--*pending == 0 && nextParent)
                            revealAncestor(nextParent, options, revision);
                    });
            animation->start();
        }
        else
            state->setPosition(axis, value);
        if (!guard || !areaGuard || !m_target || revision != m_scrollRevision)
            return;
    }
    if (*pending == 0 && nextParent)
        revealAncestor(nextParent, options, revision);
    if (guard)
        scheduleArrange();
}

void ETour::scheduleArrange()
{
    if (m_arrangePending || !isVisible())
        return;
    m_arrangePending = true;
    QTimer::singleShot(0,
                       this,
                       [this]
                       {
                           m_arrangePending = false;
                           if (!isVisible())
                               return;
                           QPointer<ETour> guard(this);
                           if (tourState(m_card).revealPending)
                               revealTarget();
                           if (guard && isVisible())
                               arrange();
                       });
}
bool ETour::eventFilter(QObject *object, QEvent *event)
{
    if (!isVisible())
        return QDialog::eventFilter(object, event);
    auto *source = qobject_cast<QWidget *>(object);
    if (event->type() == QEvent::KeyPress && source &&
        (source == this || isAncestorOf(source) || (m_owner && source->window() == m_owner)))
    {
        const auto *key = static_cast<QKeyEvent *>(event);
        if (key->key() == Qt::Key_Escape)
        {
            if (m_escape)
                close();
            return true;
        }
        if (key->key() == Qt::Key_Tab || key->key() == Qt::Key_Backtab)
        {
            QList<QWidget *> targets;
            const auto append = [&](QWidget *scope)
            {
                if (!scope)
                    return;
                QWidget *candidate = scope;
                do
                {
                    if ((candidate == scope || scope->isAncestorOf(candidate)) && candidate->isVisibleTo(this) &&
                        candidate->isEnabled() && candidate->focusPolicy() & Qt::TabFocus)
                        targets.append(candidate);
                    candidate = candidate->nextInFocusChain();
                } while (candidate != scope);
            };
            append(m_headerSlot);
            append(m_descriptionSlot);
            append(m_indicatorSlot);
            append(m_previous);
            append(m_next);
            append(m_close);
            if (!targets.isEmpty())
            {
                const bool forward = key->key() == Qt::Key_Tab && !(key->modifiers() & Qt::ShiftModifier);
                const int count    = targets.size();
                const int current  = targets.indexOf(focusWidget());
                const int index    = forward ? (current + 1) % count : current <= 0 ? count - 1 : current - 1;
                targets[index]->setFocus(forward ? Qt::TabFocusReason : Qt::BacktabFocusReason);
            }
            return true;
        }
    }
    if (object == m_target && event->type() == QEvent::Destroy)
        scheduleArrange();
    if (event->type() == QEvent::Resize || event->type() == QEvent::Move || event->type() == QEvent::Show ||
        event->type() == QEvent::Hide || event->type() == QEvent::LayoutRequest ||
        event->type() == QEvent::ParentChange)
    {
        // QWidget still uses its receiver after dispatching Move and Resize. A signal may delete it.
        if (source && source != this &&
            (source == m_owner || source == m_target || (m_target && source->isAncestorOf(m_target))))
            scheduleArrange();
    }
    return QDialog::eventFilter(object, event);
}
void ETour::closeEvent(QCloseEvent *event)
{
    QDialog::done(QDialog::Rejected);
    event->accept();
}
void ETour::reject()
{
    if (m_escape)
        QDialog::reject();
}
void ETour::hideEvent(QHideEvent *event)
{
    stopAnimations();
    qApp->removeEventFilter(this);
    clearScrollLayers(this);
    if (auto *outline = tourState(m_card).outline.data())
        outline->hide();
    QDialog::hideEvent(event);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    const auto previous = m_owner;
#else
    const auto previous = tourState(m_card).previous;
#endif
    QTimer::singleShot(0,
                       this,
                       [this, previous]
                       {
                           if (!isVisible() && previous && previous->isVisible() && previous->isEnabled())
                               previous->setFocus(Qt::PopupFocusReason);
                       });
}
void ETour::resizeEvent(QResizeEvent *event)
{
    QDialog::resizeEvent(event);
    scheduleArrange();
}
void ETour::paintEvent(QPaintEvent *)
{
    const auto tokens    = EControlStyle::tokens();
    const bool primary   = effectiveType() == QStringLiteral("primary");
    const QColor surface = primary ? ETheme::instance()->primary() : tokens.surface;
    const auto highlight = this->highlight();
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);
    if (effectiveMask())
    {
        const auto mask = [&](const QRectF &rect)
        {
            EControlStyle::drawSurface(
                painter, QRectF(QPointF(float(rect.x()), float(rect.y())), rect.size()), 0, maskColor());
        };
        mask(QRectF(0, 0, width(), highlight.y()));
        mask(QRectF(0, highlight.bottom(), width(), qMax(qreal(0), height() - highlight.bottom())));
        mask(QRectF(0, highlight.y(), highlight.x(), highlight.height()));
        mask(QRectF(highlight.right(), highlight.y(), qMax(qreal(0), width() - highlight.right()), highlight.height()));
        if (m_target && !m_clickable)
            TourOutline::draw(painter, highlight, gapRadius());
    }
    const QRectF card(cardPosition(), m_card->size());
    if (m_target && effectiveFlag(QStringLiteral("showArrow"), m_arrow))
    {
        const QString position = effectivePlacement();
        const qreal x =
            position.startsWith("left") ? card.x() + card.width() - 6
            : position.startsWith("right")
                ? card.x() - 6
                : qMax(card.x() + 16, qMin(card.x() + card.width() - 28, highlight.x() + highlight.width() / 2 - 6));
        const qreal y =
            position.startsWith("top") ? card.y() + card.height() - 6
            : position.startsWith("left") || position.startsWith("right")
                ? qMax(card.y() + 16, qMin(card.y() + card.height() - 28, highlight.y() + highlight.height() / 2 - 6))
                : card.y() - 6;
        painter.save();
        QMatrix4x4 matrix;
        matrix.translate(x, y);
        matrix.translate(6, 6);
        matrix.rotate(45, 0, 0, 1);
        matrix.translate(-6, -6);
        painter.setWorldTransform(matrix.toTransform(), true);
        painter.setWorldTransform(QMatrix4x4(painter.worldTransform()).toTransform());
        const auto transform = painter.worldTransform();
        const auto bounds    = transform.mapRect(QRectF(0, 0, 12, 12)).toAlignedRect();
        painter.resetTransform();
        painter.setClipRegion(QRegion(bounds), Qt::IntersectClip);
        painter.setWorldTransform(transform);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        painter.setBrush(surface);
        painter.drawRect(QRect(0, 0, 12, 12));
        painter.restore();
    }
}
}
