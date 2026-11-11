#include <cmath>
#include <limits>
#include <memory>
#include <QPainter>
#include <QScrollBar>
#include <QCloseEvent>
#include <QScrollArea>
#include <QApplication>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <QAbstractScrollArea>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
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
}
ETour::ETour(QWidget *parent) : QDialog(parent, Qt::Widget)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setFocusPolicy(Qt::StrongFocus);
    hide();
    m_card = new QWidget(this);
    m_card->setObjectName(QStringLiteral("tourCard"));
    auto *layout = new QVBoxLayout(m_card);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->setSpacing(20);
    m_title        = new EText(m_card);
    auto titleFont = m_title->font();
    titleFont.setBold(true);
    m_title->setFont(titleFont);
    m_title->setWordWrap(true);
    m_description = new EText(m_card);
    m_description->setWordWrap(true);
    m_count   = new EText(m_card);
    m_buttons = new ESpace(m_card);
    m_buttons->setSize(8);
    m_previous = new EButton(m_buttons);
    m_next     = new EButton(m_buttons);
    m_close    = new EButton(m_buttons);
    m_previous->setObjectName(QStringLiteral("tourPrevious"));
    m_next->setObjectName(QStringLiteral("tourNext"));
    m_close->setObjectName(QStringLiteral("tourClose"));
    m_buttons->addWidget(m_count);
    m_buttons->addWidget(m_previous);
    m_buttons->addWidget(m_next);
    m_buttons->addWidget(m_close);
    layout->addWidget(m_title);
    layout->addWidget(m_description);
    layout->addWidget(m_buttons);
    connect(m_next, &EButton::clicked, this, &ETour::next);
    connect(m_previous, &EButton::clicked, this, &ETour::previous);
    connect(m_close, &EButton::clicked, this, &ETour::close);
    connect(ETheme::instance(), &ETheme::changed, this, &ETour::refresh);
    m_gap           = {{QStringLiteral("offset"), 6}, {QStringLiteral("radius"), 4}};
    m_scrollOptions = {{QStringLiteral("block"), QStringLiteral("center")},
                       {QStringLiteral("inline"), QStringLiteral("nearest")}};
}
ETour::~ETour()
{
    qApp->removeEventFilter(this);
    stopAnimations();
}
qreal ETour::gapOffset() const
{
    const auto value = m_gap.value(QStringLiteral("offset"));
    if (!m_gap.contains(QStringLiteral("offset")))
        return 6;
    const auto number = tourNumber(value);
    return std::isfinite(number) ? qMax(qreal(0), number) : 6;
}
qreal ETour::gapRadius() const
{
    const auto value = m_gap.value(QStringLiteral("radius"));
    if (!m_gap.contains(QStringLiteral("radius")))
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
    return tourOption(step(), QStringLiteral("type"), m_type);
}
bool ETour::effectiveMask() const
{
    const auto entry = step();
    return entry.contains(QStringLiteral("mask")) ? tourTruthy(entry.value(QStringLiteral("mask"))) : m_mask;
}
QString ETour::effectivePlacement() const
{
    return tourOption(step(), QStringLiteral("placement"), m_placement);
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
    const auto entry = step();
    return entry.contains(QStringLiteral("scrollIntoViewOptions"))
               ? entry.value(QStringLiteral("scrollIntoViewOptions"))
               : QVariant(m_scrollOptions);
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
    const int height = m_card->heightForWidth(width) > 0 ? m_card->heightForWidth(width) : m_card->sizeHint().height();
    qreal x          = (extent.width() - width) / 2.;
    qreal y          = (extent.height() - height) / 2.;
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
    return m_current >= 0 && m_current + 1 == stepCount();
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
    return value.isValid() ? value.toBool() : fallback;
}
void ETour::setMask(bool value)
{
    m_mask = value;
    arrange();
}
void ETour::setType(const QString &value)
{
    m_type = value;
    refresh();
}
void ETour::setCurrentStep(int value)
{
    goTo(value);
}
void ETour::setGap(const QVariantMap &value)
{
    m_gap = value;
    arrange();
}
void ETour::setShowArrow(bool value)
{
    m_arrow = value;
    update();
}
void ETour::setShowClose(bool value)
{
    m_closeVisible = value;
    refresh();
}
void ETour::setMaskColor(const QColor &value)
{
    m_maskColor = value;
    update();
}
void ETour::setPlacement(const QString &value)
{
    m_placement = value;
    arrange();
}
void ETour::setScrollIntoView(bool value)
{
    m_scroll = value;
    if (isVisible())
        revealTarget();
}
void ETour::setCloseOnPressEscape(bool value)
{
    m_escape = value;
}
void ETour::setTargetAreaClickable(bool value)
{
    m_clickable = value;
    arrange();
}
void ETour::setScrollIntoViewOptions(const QVariantMap &value)
{
    m_scrollOptions = value;
    if (isVisible())
        revealTarget();
}
void ETour::setTargetResolver(std::function<QWidget *(const QVariantMap &)> value)
{
    m_resolver = std::move(value);
    refresh();
}
void ETour::setHeaderFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> value)
{
    m_headerFactory = std::move(value);
    refresh();
}
void ETour::setDescriptionFactory(std::function<QWidget *(const QVariantMap &, QWidget *)> value)
{
    m_descriptionFactory = std::move(value);
    refresh();
}
void ETour::setIndicatorsFactory(std::function<QWidget *(int, int, QWidget *)> value)
{
    m_indicatorsFactory = std::move(value);
    refresh();
}
void ETour::setSteps(const QVariantList &value)
{
    stopAnimations();
    m_steps = value;
    m_targets.clear();
    for (const auto &entry : value)
        m_targets.append(qobject_cast<QWidget *>(entry.toMap().value(QStringLiteral("target")).value<QObject *>()));
    m_current = value.isEmpty() ? -1 : qBound(0, m_current, value.size() - 1);
    if (value.isEmpty())
        close();
    refresh();
}
void ETour::addStep(QWidget *target, const QString &title, const QString &description)
{
    m_steps.append(QVariantMap{{QStringLiteral("title"), title}, {QStringLiteral("description"), description}});
    m_targets.append(target);
    if (isVisible())
        refresh();
}
QWidget *ETour::resolveTarget() const
{
    if (m_resolver)
    {
        try
        {
            return m_resolver(step());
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
    m_owner = owner;
    setParent(owner, Qt::Widget);
    setGeometry(owner->rect());
    m_current = 0;
    qApp->installEventFilter(this);
    QPointer<ETour> guard(this);
    refresh();
    if (!guard)
        return false;
    show();
    raise();
    revealTarget();
    if (guard)
        arrange();
    return bool(guard);
}
bool ETour::goTo(int index)
{
    if (!isEnabled() || index < 0 || index >= stepCount())
        return false;
    m_current = index;
    QPointer<ETour> guard(this);
    refresh();
    if (!guard)
        return true;
    if (isVisible())
        revealTarget();
    if (guard)
        emit changed(index);
    return true;
}
bool ETour::previous()
{
    return goTo(m_current - 1);
}
bool ETour::next()
{
    if (!isEnabled() || m_current < 0 || m_steps.isEmpty())
        return false;
    if (!finalStep())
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
    m_refreshing     = true;
    const auto entry = step();
    QPointer<ETour> guard(this);
    m_target = resolveTarget();
    if (!guard)
        return;
    m_title->setText(entry.value(QStringLiteral("title")).toString());
    m_description->setText(entry.value(QStringLiteral("description")).toString());
    m_count->setText(QStringLiteral("%1 / %2").arg(m_current + 1).arg(stepCount()));
    auto replace = [&](QPointer<QWidget> &slot,
                       const std::function<QWidget *()> &factory,
                       QWidget *fallback,
                       QBoxLayout *layout,
                       int index)
    {
        if (slot)
        {
            layout->removeWidget(slot);
            slot->hide();
            slot->deleteLater();
            slot = nullptr;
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
        if (widget && widget != this && widget != fallback && !widget->isAncestorOf(m_card))
        {
            slot = widget;
            layout->insertWidget(index, widget);
            widget->show();
        }
        fallback->setVisible(!slot);
    };
    auto *layout = qobject_cast<QBoxLayout *>(m_card->layout());
    replace(m_headerSlot,
            m_headerFactory ? std::function<QWidget *()>([&] { return m_headerFactory(entry, m_card); })
                            : std::function<QWidget *()>(),
            m_title,
            layout,
            0);
    if (!guard)
        return;
    replace(m_descriptionSlot,
            m_descriptionFactory ? std::function<QWidget *()>([&] { return m_descriptionFactory(entry, m_card); })
                                 : std::function<QWidget *()>(),
            m_description,
            layout,
            layout->indexOf(m_description));
    if (!guard)
        return;
    replace(m_indicatorSlot,
            m_indicatorsFactory
                ? std::function<QWidget *()>([&] { return m_indicatorsFactory(m_current, stepCount(), m_buttons); })
                : std::function<QWidget *()>(),
            m_count,
            qobject_cast<QBoxLayout *>(m_buttons->layout()),
            0);
    if (!guard)
        return;
    const bool primary = entry.value(QStringLiteral("type"), m_type).toString() == QStringLiteral("primary");
    const auto tokens  = EControlStyle::tokens();
    m_title->setColor(primary ? QColor(Qt::white) : tokens.textPrimary);
    m_description->setColor(primary ? QColor(Qt::white) : tokens.textRegular);
    m_count->setColor(primary ? QColor(Qt::white) : tokens.textRegular);
    const bool chinese = locale().language() == QLocale::Chinese;
    auto configure     = [&](EButton *button, const QString &key, const QString &text, bool enabled, int style)
    {
        const auto props = entry.value(key).toMap();
        button->setText(props.value(QStringLiteral("text"), text).toString());
        button->setVisible(props.value(QStringLiteral("visible"), true).toBool());
        button->setEnabled(enabled && !props.value(QStringLiteral("disabled"), false).toBool());
        button->setSize(ESize(qBound(0, props.value(QStringLiteral("size"), 1).toInt(), 2)));
        button->setStyleType(EStyle(qBound(0, props.value(QStringLiteral("styleType"), style).toInt(), 5)));
    };
    configure(m_previous,
              QStringLiteral("prevButtonProps"),
              chinese ? QStringLiteral("上一步") : QStringLiteral("Previous"),
              m_current > 0,
              0);
    configure(m_next,
              QStringLiteral("nextButtonProps"),
              finalStep() ? (chinese ? QStringLiteral("完成") : QStringLiteral("Done"))
                          : (chinese ? QStringLiteral("下一步") : QStringLiteral("Next")),
              true,
              1);
    m_close->setText(chinese ? QStringLiteral("关闭") : QStringLiteral("Close"));
    m_close->setVisible(effectiveFlag(QStringLiteral("showClose"), m_closeVisible));
    m_refreshing = false;
    if (m_refreshPending)
    {
        m_refreshPending = false;
        QTimer::singleShot(0, this, &ETour::refresh);
    }
    arrange();
}
void ETour::arrange()
{
    if (!m_card)
        return;
    if (m_owner && geometry() != m_owner->rect())
        setGeometry(m_owner->rect());
    const double raw = m_gap.value(QStringLiteral("offset"), 6).toDouble();
    const int offset = std::isfinite(raw) ? qBound(0, int(qMin(raw, 100000.)), 100000) : 6;
    m_highlight      = QRect();
    if (m_target && m_owner && m_target->window() == m_owner->window())
        m_highlight = QRect(mapFromGlobal(m_target->mapToGlobal(QPoint())), m_target->size())
                          .adjusted(-offset, -offset, offset, offset)
                          .intersected(rect());
    const int cardWidth = qMin(360, qMax(0, width() - 32));
    m_card->setFixedWidth(cardWidth);
    m_card->layout()->activate();
    const int cardHeight =
        m_card->heightForWidth(cardWidth) > 0 ? m_card->heightForWidth(cardWidth) : m_card->sizeHint().height();
    m_card->resize(cardWidth, cardHeight);
    const QString position = step().value(QStringLiteral("placement"), m_placement).toString();
    int x = (width() - cardWidth) / 2, y = (height() - cardHeight) / 2;
    if (!m_highlight.isEmpty())
    {
        x               = m_highlight.center().x() - cardWidth / 2;
        y               = m_highlight.bottom() + 15;
        const bool side = position.startsWith(QStringLiteral("left")) || position.startsWith(QStringLiteral("right"));
        if (position.startsWith(QStringLiteral("top")))
            y = m_highlight.top() - cardHeight - 14;
        if (side)
        {
            x = position.startsWith(QStringLiteral("left")) ? m_highlight.left() - cardWidth - 14
                                                            : m_highlight.right() + 15;
            y = m_highlight.center().y() - cardHeight / 2;
        }
        if (position.contains(QStringLiteral("start")))
        {
            if (side)
                y = m_highlight.top();
            else
                x = m_highlight.left();
        }
        if (position.contains(QStringLiteral("end")))
        {
            if (side)
                y = m_highlight.bottom() + 1 - cardHeight;
            else
                x = m_highlight.right() + 1 - cardWidth;
        }
    }
    m_card->move(qMax(16, qMin(width() - cardWidth - 16, x)), qMax(16, qMin(height() - cardHeight - 16, y)));
    if (m_clickable && !m_highlight.isEmpty())
        QWidget::setMask(QRegion(rect()).subtracted(QRegion(m_highlight)).united(QRegion(m_card->geometry())));
    else
        clearMask();
    m_card->raise();
    update();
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
    stopAnimations();
    if (!m_scroll || !m_target)
        return;
    const auto raw = step().value(QStringLiteral("scrollIntoViewOptions"));
    if (raw.userType() == QMetaType::Bool && !raw.toBool())
        return;
    const auto options = raw.isValid() ? raw.toMap() : m_scrollOptions;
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
    auto *viewport               = area->viewport();
    const auto point             = m_target->mapTo(viewport, QPoint());
    const bool smooth            = options.value(QStringLiteral("behavior")).toString() == QStringLiteral("smooth");
    auto pending                 = std::make_shared<int>(0);
    QPointer<QWidget> nextParent = area->parentWidget();
    auto scroll                  = [&](QScrollBar *bar, int start, int extent, int available, const QString &alignment)
    {
        int delta = 0;
        if (alignment == QStringLiteral("start"))
            delta = start;
        else if (alignment == QStringLiteral("end"))
            delta = start + extent - available;
        else if (alignment == QStringLiteral("center"))
            delta = start + (extent - available) / 2;
        else if (start < 0 && start + extent > available)
            return;
        else if (start < 0)
            delta = extent > available ? start + extent - available : start;
        else if (start + extent > available)
            delta = extent > available ? start : start + extent - available;
        const int value = qBound(bar->minimum(), bar->value() + delta, bar->maximum());
        if (smooth && value != bar->value())
        {
            auto *animation = new QPropertyAnimation(bar, "value", this);
            animation->setDuration(180);
            animation->setEndValue(value);
            animation->setEasingCurve(QEasingCurve::InOutQuad);
            m_animations.append(animation);
            ++*pending;
            connect(animation, &QPropertyAnimation::valueChanged, this, [this] { scheduleArrange(); });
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
            bar->setValue(value);
    };
    scroll(area->horizontalScrollBar(),
           point.x(),
           m_target->width(),
           viewport->width(),
           options.value(QStringLiteral("inline"), QStringLiteral("nearest")).toString());
    scroll(area->verticalScrollBar(),
           point.y(),
           m_target->height(),
           viewport->height(),
           options.value(QStringLiteral("block"), QStringLiteral("start")).toString());
    if (*pending == 0 && nextParent)
        revealAncestor(nextParent, options, revision);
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
                           arrange();
                       });
}
bool ETour::eventFilter(QObject *object, QEvent *event)
{
    if (!isVisible())
        return QDialog::eventFilter(object, event);
    auto *source = qobject_cast<QWidget *>(object);
    if (event->type() == QEvent::KeyPress && source &&
        (source == this || isAncestorOf(source) || (m_owner && source->window() == m_owner)) &&
        static_cast<QKeyEvent *>(event)->key() == Qt::Key_Escape)
    {
        if (m_escape)
            close();
        return true;
    }
    if (object == m_target && event->type() == QEvent::Destroy)
        scheduleArrange();
    if (event->type() == QEvent::Resize || event->type() == QEvent::Move || event->type() == QEvent::Show ||
        event->type() == QEvent::Hide || event->type() == QEvent::LayoutRequest)
    {
        auto *widget = qobject_cast<QWidget *>(object);
        if (widget && widget != this &&
            (widget == m_owner || widget == m_target || (m_target && widget->isAncestorOf(m_target))))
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
    QDialog::hideEvent(event);
}
void ETour::resizeEvent(QResizeEvent *event)
{
    QDialog::resizeEvent(event);
    arrange();
}
void ETour::paintEvent(QPaintEvent *)
{
    const auto tokens    = EControlStyle::tokens();
    const bool primary   = step().value(QStringLiteral("type"), m_type).toString() == QStringLiteral("primary");
    const QColor surface = primary ? EControlStyle::seed(1) : tokens.surface;
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    if (effectiveFlag(QStringLiteral("mask"), m_mask))
    {
        QPainterPath mask;
        mask.addRect(rect());
        QPainterPath hole;
        const double raw    = m_gap.value(QStringLiteral("radius"), 4).toDouble();
        const double radius = std::isfinite(raw) ? qBound(0., raw, 10000.) : 4.;
        if (!m_highlight.isEmpty())
            hole.addRoundedRect(m_highlight, radius, radius);
        painter.fillPath(mask.subtracted(hole), maskColor());
        if (!m_highlight.isEmpty())
        {
            painter.setBrush(Qt::NoBrush);
            painter.setPen(QPen(EControlStyle::seed(1), 3));
            painter.drawRoundedRect(m_highlight, radius, radius);
        }
    }
    const auto card = m_card->geometry();
    if (!m_highlight.isEmpty() && effectiveFlag(QStringLiteral("showArrow"), m_arrow))
    {
        const QString position = step().value(QStringLiteral("placement"), m_placement).toString();
        QPoint center(qBound(card.left() + 20, m_highlight.center().x(), card.right() - 20), card.top());
        if (position.startsWith(QStringLiteral("top")))
            center.setY(card.bottom());
        else if (position.startsWith(QStringLiteral("left")))
            center = QPoint(card.right(), qBound(card.top() + 20, m_highlight.center().y(), card.bottom() - 20));
        else if (position.startsWith(QStringLiteral("right")))
            center = QPoint(card.left(), qBound(card.top() + 20, m_highlight.center().y(), card.bottom() - 20));
        painter.save();
        painter.translate(center);
        painter.rotate(45);
        painter.fillRect(QRect(-6, -6, 12, 12), surface);
        painter.restore();
    }
    EControlStyle::drawSurface(painter, card, 6, surface, tokens.border);
}
}
