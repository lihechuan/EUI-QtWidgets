#include <QTimer>
#include <QtMath>
#include <QPainter>
#include <QPointer>
#include <QScrollBar>
#include <QHBoxLayout>
#include <QTextLayout>

#include "ENavigation.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
int stepText(
    QPainter *painter, const QString &text, const QFont &font, qreal width, const QPointF &position, bool center)
{
    QTextLayout layout(text, font);
    QTextOption option;
    option.setWrapMode(QTextOption::WordWrap);
    option.setUseDesignMetrics(true);
    option.setAlignment(center ? Qt::AlignHCenter : Qt::AlignLeft);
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
        layout.draw(painter, position);
    return qMax(lineHeight, height);
}
int stepSlotHeight(QWidget *widget, int width)
{
    return widget ? qMax(0, widget->hasHeightForWidth() ? widget->heightForWidth(width) : widget->sizeHint().height())
                  : 0;
}
QString stepTitle(const QVariant &entry)
{
    const auto map = entry.toMap();
    return entry.userType() == QMetaType::QString ? entry.toString() : map.value("title", map.value("text")).toString();
}
class EStepMarker : public QPushButton
{
public:
    explicit EStepMarker(QWidget *parent);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
};
EStepMarker::EStepMarker(QWidget *parent) : QPushButton(parent)
{
}
bool EStepMarker::event(QEvent *event)
{
    if (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
        parentWidget()->update();
    return QPushButton::event(event);
}
void EStepMarker::paintEvent(QPaintEvent *)
{
}
}
ESteps::ESteps(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
}
int ESteps::current() const
{
    return m_current;
}
bool ESteps::simple() const
{
    return m_simple;
}
bool ESteps::vertical() const
{
    return !m_simple && m_direction == Qt::Vertical;
}
void ESteps::setModel(const QVariantList &model)
{
    m_model = model;
    QPointer<ESteps> guard(this);
    setActive(m_current);
    if (guard)
        refresh();
}
void ESteps::setSteps(const QStringList &steps)
{
    QVariantList model;
    for (const auto &step : steps)
        model.append(step);
    setModel(model);
}
void ESteps::setActive(int active)
{
    active = qBound(0, active, int(m_model.size()));
    if (active == m_current)
        return;
    m_current = active;
    positionMarkers();
    updateGeometry();
    update();
    emit changed(active);
}
bool ESteps::setCurrent(int current)
{
    if (!isEnabled() || current < 0 || current > m_model.size() || current == m_current)
        return false;
    setActive(current);
    return true;
}
void ESteps::advance()
{
    setActive(m_current + 1);
}
void ESteps::setSimple(bool simple)
{
    m_simple = simple;
    refresh();
}
void ESteps::setClickable(bool clickable)
{
    m_clickable = clickable;
    refresh();
}
void ESteps::setAlignCenter(bool center)
{
    m_alignCenter = center;
    refresh();
}
void ESteps::setSpace(const QVariant &space)
{
    m_space = space;
    refresh();
}
void ESteps::setDirection(Qt::Orientation direction)
{
    m_direction = direction;
    refresh();
}
void ESteps::setFinishStatus(const QString &status)
{
    m_finishStatus = status;
    update();
}
void ESteps::setProcessStatus(const QString &status)
{
    m_processStatus = status;
    update();
}
QString ESteps::statusAt(int index) const
{
    if (index < 0 || index >= m_model.size())
        return QStringLiteral("wait");
    const auto status = m_model[index].toMap().value("status").toString();
    return !status.isEmpty()    ? status
           : index < m_current  ? m_finishStatus
           : index == m_current ? m_processStatus
                                : QStringLiteral("wait");
}
bool ESteps::select(int index)
{
    if (!isEnabled() || !m_clickable || index < 0 || index >= m_model.size() ||
        m_model[index].toMap().value("disabled").toBool())
        return false;
    const QVariant item = m_model[index];
    QPointer<ESteps> guard(this);
    setActive(index);
    if (guard)
        emit stepClicked(index, item);
    return true;
}
qreal ESteps::resolvedSpace(int width, int height) const
{
    if (m_simple)
        return 0;
    const QString text  = m_space.toString().trimmed();
    const bool relative = m_space.userType() == QMetaType::QString && text.endsWith('%');
    bool valid;
    const qreal space = (relative ? text.left(text.size() - 1) : text).toDouble(&valid);
    return valid && qIsFinite(space) && space > 0 ? relative ? space * (vertical() ? height : width) / 100 : space : 0;
}
QList<QRectF> ESteps::stepRects(int width, int height) const
{
    QList<QRectF> rects;
    qreal y               = m_simple ? 16 : 0;
    const qreal space     = resolvedSpace(width, height);
    const qreal stepWidth = vertical()  ? width
                            : space > 0 ? space
                                        : qMax(0, width - (m_simple ? 32 : 0)) / qreal(qMax(1, int(m_model.size())));
    for (int i = 0; i < m_model.size(); ++i)
    {
        const auto map         = m_model[i].toMap();
        const qreal labelX     = vertical() || m_simple ? 40 : 0;
        const qreal labelWidth = m_alignCenter && !vertical() && !m_simple
                                     ? stepWidth
                                     : qMax(qreal(0), stepWidth - labelX - (m_simple ? 24 : 12));
        QFont titleFont        = EControlStyle::font(1, statusAt(i) == "process");
        titleFont.setPixelSize(16);
        const int titleHeight     = m_titles.value(i)
                                        ? stepSlotHeight(m_titles.value(i), qCeil(labelWidth))
                                        : stepText(nullptr, stepTitle(m_model[i]), titleFont, labelWidth, QPointF(), false);
        QFont descriptionFont     = EControlStyle::font(0);
        const QString description = map.value("description").toString();
        const int labelsHeight =
            titleHeight +
            (!m_simple && (m_descriptions.value(i) || !description.isEmpty())
                 ? 6 + (m_descriptions.value(i)
                            ? stepSlotHeight(m_descriptions.value(i), qCeil(labelWidth))
                            : stepText(nullptr, description, descriptionFont, labelWidth, QPointF(), false))
                 : 0);
        const qreal stepHeight = m_simple     ? 32
                                 : vertical() ? qMax(space > 0 ? space : qreal(86), qreal(labelsHeight + 24))
                                              : 36 + labelsHeight + 12;
        rects.append(QRectF(vertical() ? 0 : (m_simple ? 16 : 0) + i * stepWidth, y, stepWidth, stepHeight));
        if (vertical())
            y += stepHeight;
    }
    return rects;
}
bool ESteps::hasHeightForWidth() const
{
    return true;
}
int ESteps::heightForWidth(int width) const
{
    if (m_simple)
        return 64;
    const auto rects = stepRects(width, vertical() ? m_model.size() * 86 : 0);
    qreal height     = 0;
    for (const auto &rect : rects)
        height = qMax(height, rect.bottom());
    return qCeil(height);
}
QSize ESteps::sizeHint() const
{
    const int width = vertical() ? 240 : 480;
    return QSize(width, heightForWidth(testAttribute(Qt::WA_Resized) ? this->width() : width));
}
void ESteps::replaceSlot(QHash<int, QPointer<QWidget>> &widgets, int index, QWidget *widget)
{
    if (index < 0 || index >= m_model.size() || (widget && (widget == this || widget->isAncestorOf(this))))
        return;
    if (widgets.value(index) && widgets.value(index) != widget)
        delete widgets.value(index);
    if (widget)
    {
        if (widgets.value(index) != widget)
            connect(widget, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &ESteps::refresh); });
        widget->setParent(this);
        widgets.insert(index, widget);
    }
    else
        widgets.remove(index);
    refresh();
}
void ESteps::setIconWidget(int index, QWidget *widget)
{
    replaceSlot(m_icons, index, widget);
}
void ESteps::setTitleWidget(int index, QWidget *widget)
{
    replaceSlot(m_titles, index, widget);
}
void ESteps::setDescriptionWidget(int index, QWidget *widget)
{
    replaceSlot(m_descriptions, index, widget);
}
void ESteps::refresh()
{
    while (m_markers.size() > m_model.size())
    {
        const int index = m_markers.size() - 1;
        if (m_icons.value(index))
            m_icons.value(index)->setParent(this);
        auto *marker = m_markers.takeLast();
        marker->hide();
        marker->deleteLater();
    }
    while (m_markers.size() < m_model.size())
    {
        const int index = m_markers.size();
        auto *marker    = new EStepMarker(this);
        connect(marker, &QPushButton::clicked, this, [this, index] { select(index); });
        connect(marker, &QPushButton::pressed, this, QOverload<>::of(&QWidget::update));
        m_markers.append(marker);
        marker->show();
    }
    for (int i = 0; i < m_markers.size(); ++i)
    {
        auto *marker = m_markers[i];
        marker->setText(stepTitle(m_model[i]));
        marker->setAccessibleName(stepTitle(m_model[i]));
        marker->setEnabled(m_clickable && !m_model[i].toMap().value("disabled").toBool());
        marker->setFocusPolicy(m_clickable ? Qt::StrongFocus : Qt::NoFocus);
    }
    for (const auto *widgets : {&m_icons, &m_titles, &m_descriptions})
        for (auto index = widgets->constBegin(); index != widgets->constEnd(); ++index)
            if (index.value() && index.key() >= m_model.size())
                index.value()->hide();
    positionMarkers();
    updateGeometry();
    update();
}
bool ESteps::event(QEvent *event)
{
    const bool handled = QWidget::event(event);
    if (event->type() == QEvent::LayoutRequest)
    {
        positionMarkers();
        updateGeometry();
        update();
    }
    return handled;
}
void ESteps::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    positionMarkers();
    updateGeometry();
}
void ESteps::positionMarkers()
{
    const auto rects = stepRects(width(), height());
    for (int i = 0; i < qMin(m_markers.size(), rects.size()); ++i)
    {
        const auto step = rects[i];
        const qreal x   = step.x() + (m_alignCenter && !vertical() && !m_simple ? (step.width() - 28) / 2 : 0);
        m_markers[i]->setGeometry(qRound(x), qRound(step.y()), 28, 28);
        if (auto *icon = m_icons.value(i).data())
        {
            icon->setParent(m_markers[i]);
            icon->setGeometry(0, 0, 28, 28);
            icon->show();
        }
        const qreal labelX   = vertical() || m_simple ? 40 : 0;
        const qreal labelY   = vertical() || m_simple ? 4 : 36;
        const int labelWidth = qCeil(m_alignCenter && !vertical() && !m_simple
                                         ? step.width()
                                         : qMax(qreal(0), step.width() - labelX - (m_simple ? 24 : 12)));
        QFont titleFont      = EControlStyle::font(1, statusAt(i) == "process");
        titleFont.setPixelSize(16);
        const int titleHeight = m_titles.value(i)
                                    ? stepSlotHeight(m_titles.value(i), labelWidth)
                                    : stepText(nullptr, stepTitle(m_model[i]), titleFont, labelWidth, QPointF(), false);
        if (auto *title = m_titles.value(i).data())
        {
            title->setGeometry(qRound(step.x() + labelX), qRound(step.y() + labelY), labelWidth, titleHeight);
            title->show();
        }
        if (auto *description = m_descriptions.value(i).data())
        {
            description->setGeometry(qRound(step.x() + labelX),
                                     qRound(step.y() + labelY + titleHeight + 6),
                                     labelWidth,
                                     stepSlotHeight(description, labelWidth));
            description->setVisible(!m_simple);
        }
    }
}
void ESteps::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    if (m_simple)
        EControlStyle::drawSurface(painter, rect(), 4, tokens.surfaceHover);
    const auto rects = stepRects(width(), height());
    for (int i = 0; i < m_model.size(); ++i)
    {
        const auto map       = m_model[i].toMap();
        const QString status = statusAt(i);
        const bool completed = status == "finish" || status == "success";
        const bool failed    = status == "error";
        const bool enabled   = isEnabled() && !map.value("disabled").toBool();
        const int style      = failed ? 5 : status == "success" ? 2 : status == "finish" ? 1 : 0;
        const auto color     = status == "wait" ? tokens.textDisabled
                                                : EControlStyle::colors(style, true, false, false, false, enabled).text;
        const auto step      = rects[i];
        // Preserve each item's scene-graph translation before combining fractional step positions.
        const qreal markerX = qreal(float(step.x())) +
                              qreal(float(m_alignCenter && !vertical() && !m_simple ? (step.width() - 28) / 2 : 0));
        const QRectF marker(markerX, step.y(), 28, 28);
        if (i < m_model.size() - 1 && !m_simple)
            painter.fillRect(vertical()
                                 ? QRectF(step.x() + 13, step.y() + 28, 2, qMax(qreal(0), step.height() - 28))
                                 : QRectF(markerX + 28, step.y() + 13, qCeil(qMax(qreal(0), step.width() - 28)), 2),
                             completed ? color : tokens.border);
        if (!m_simple)
            EControlStyle::drawSurface(
                painter, marker, 14, tokens.surface, m_markers[i]->hasFocus() ? EControlStyle::seed(1) : color, 2);
        const int icon = map.value("iconSource").toInt() ? map.value("iconSource").toInt()
                         : completed                     ? int(EIcons::IconType::CHECK)
                         : failed                        ? int(EIcons::IconType::XMARK)
                                                         : 0;
        if (icon && !m_icons.value(i))
            EControlStyle::drawIcon(painter, marker, icon, color, 16);
        else if (!m_icons.value(i))
        {
            painter.setPen(color);
            const auto font = EControlStyle::font(1, true);
            const auto top  = marker.y() + (marker.height() - qCeil(QFontMetricsF(font).height())) / 2;
            stepText(&painter, QString::number(i + 1), font, marker.width(), QPointF(marker.x(), top), true);
        }
        const qreal labelX     = vertical() || m_simple ? 40 : 0;
        const qreal labelY     = vertical() || m_simple ? 4 : 36;
        const qreal labelWidth = m_alignCenter && !vertical() && !m_simple
                                     ? step.width()
                                     : qMax(qreal(0), step.width() - labelX - (m_simple ? 24 : 12));
        QFont titleFont        = EControlStyle::font(1, status == "process");
        titleFont.setPixelSize(16);
        painter.setPen(color);
        const int titleHeight = m_titles.value(i) ? stepSlotHeight(m_titles.value(i), qCeil(labelWidth))
                                                  : stepText(&painter,
                                                             stepTitle(m_model[i]),
                                                             titleFont,
                                                             labelWidth,
                                                             step.topLeft() + QPointF(labelX, labelY),
                                                             m_alignCenter && !vertical() && !m_simple);
        if (!m_simple && !m_descriptions.value(i) && !map.value("description").toString().isEmpty())
        {
            painter.setPen(tokens.textSecondary);
            stepText(&painter,
                     map.value("description").toString(),
                     EControlStyle::font(0),
                     labelWidth,
                     step.topLeft() + QPointF(labelX, labelY + titleHeight + 6),
                     m_alignCenter && !vertical());
        }
        if (m_simple && i < m_model.size() - 1)
            EControlStyle::drawIcon(painter,
                                    QRectF(step.right() - 16, step.y() + (step.height() - 16) / 2, 16, 16),
                                    int(EIcons::IconType::CHEVRON_RIGHT),
                                    tokens.textDisabled,
                                    16);
    }
}
class ECrumbButton : public ETextButton
{
public:
    explicit ECrumbButton(const QString &text, QWidget *parent);

    QSize sizeHint() const override;
    void setLast(bool last, bool disabled);
    void paintText(QPainter &painter) const;

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    bool m_last     = false;
    bool m_disabled = false;
};
ECrumbButton::ECrumbButton(const QString &text, QWidget *parent) : ETextButton(text, parent)
{
    setProperty("euiCustomButtonPainting", true);
    setFont(parent->font());
}
QSize ECrumbButton::sizeHint() const
{
    return QSize(EControlStyle::textSize(text(), font()).width(), 32);
}
void ECrumbButton::setLast(bool last, bool disabled)
{
    m_last     = last;
    m_disabled = disabled;
    setEnabled(!disabled && !last);
    setCursor(last ? Qt::ArrowCursor : Qt::PointingHandCursor);
}
bool ECrumbButton::event(QEvent *event)
{
    const bool handled = ETextButton::event(event);
    if (parentWidget() &&
        (event->type() == QEvent::Enter || event->type() == QEvent::Leave || event->type() == QEvent::EnabledChange ||
         event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonRelease))
        parentWidget()->update();
    return handled;
}
void ECrumbButton::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto colors = EControlStyle::colors(0, true, true, underMouse(), isDown(), isEnabled());
    if (!m_last)
        EControlStyle::drawSurface(painter, rect(), 4, colors.background, colors.background);
    paintText(painter);
}
void ECrumbButton::paintText(QPainter &painter) const
{
    const auto tokens = EControlStyle::tokens();
    const auto colors = EControlStyle::colors(0, true, true, underMouse(), isDown(), isEnabled());
    painter.translate(property("euiTextOffsetX").toDouble(), 0);
    painter.setPen(m_last ? (m_disabled ? tokens.textDisabled : tokens.textPrimary) : colors.text);
    painter.setFont(font());
    EControlStyle::drawText(painter,
                            QRectF(0, m_last ? 0 : -qreal((32 - QFontMetrics(font()).height()) % 2) / 2, width(), 32),
                            Qt::AlignVCenter | Qt::AlignLeft,
                            text());
}
class ECrumbSeparator : public EText
{
public:
    explicit ECrumbSeparator(const QString &text, QWidget *parent);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;
};
ECrumbSeparator::ECrumbSeparator(const QString &text, QWidget *parent) : EText(text, parent)
{
    setFont(parent->font());
}
QSize ECrumbSeparator::sizeHint() const
{
    const QFontMetricsF metrics(font());
    return QSize(qRound(qMax(metrics.horizontalAdvance(text()), metrics.boundingRect(text()).right())),
                 EText::sizeHint().height());
}
void ECrumbSeparator::paintEvent(QPaintEvent *)
{
}
EBreadcrumb::EBreadcrumb(QWidget *parent) : ESpace(parent)
{
    contentLayout()->setSpacing(8);
    setWrap(false);
    setAlignment(Qt::AlignLeft | Qt::AlignTop);
    connect(ETheme::instance(), &ETheme::changed, this, &EBreadcrumb::rebuild);
}
bool EBreadcrumb::clickableLast() const
{
    return m_clickableLast;
}
void EBreadcrumb::setClickableLast(bool clickable)
{
    m_clickableLast = clickable;
    rebuild();
}
void EBreadcrumb::setSeparatorIcon(int icon)
{
    m_separatorIcon = qMax(0, icon);
    rebuild();
}
void EBreadcrumb::setSeparator(const QString &separator)
{
    m_separator = separator;
    rebuild();
}
void EBreadcrumb::setModel(const QVariantList &model)
{
    m_model = model;
    rebuild();
}
void EBreadcrumb::setItems(const QStringList &items)
{
    QVariantList model;
    for (const auto &item : items)
        model.append(item);
    setModel(model);
}
void EBreadcrumb::setItemWidget(int index, QWidget *widget)
{
    if (index < 0 || index >= m_model.size() || (widget && (widget == this || widget->isAncestorOf(this))))
        return;
    if (m_customItems.value(index) && m_customItems.value(index) != widget)
        delete m_customItems.value(index);
    if (widget)
    {
        if (m_customItems.value(index) != widget)
            connect(widget, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &EBreadcrumb::rebuild); });
        widget->setParent(this);
        m_customItems.insert(index, widget);
    }
    else
        m_customItems.remove(index);
    rebuild();
}
static qreal layoutCrumbs(QLayout *row, bool apply)
{
    const auto margins = row->contentsMargins();
    qreal x            = margins.left();
    for (int i = 0; i < row->count(); ++i)
    {
        auto *group = row->itemAt(i)->widget();
        if (!group || !group->layout())
            continue;
        if (i > 0)
            x += row->spacing();
        if (apply)
        {
            group->move(qRound(x), group->y());
            group->layout()->activate();
        }
        auto *layout = group->layout();
        for (int j = 0; j < layout->count(); ++j)
        {
            auto *item  = layout->itemAt(j);
            auto *child = item->widget();
            if (j > 0)
                x += layout->spacing();
            const auto *link      = dynamic_cast<ECrumbButton *>(child);
            const auto *separator = dynamic_cast<ECrumbSeparator *>(child);
            if (apply && (link || separator || qobject_cast<EIcon *>(child)))
                child->setProperty("euiTextOffsetX", x - group->x() - child->x());
            if (link || separator)
                x += EControlStyle::textSizeF(link ? link->text() : separator->text(), child->font()).width();
            else
                x += item->sizeHint().width();
        }
    }
    return x + margins.right();
}
QSize EBreadcrumb::sizeHint() const
{
    const auto margins = contentLayout()->contentsMargins();
    return QSize(qCeil(layoutCrumbs(contentLayout(), false)), 32 + margins.top() + margins.bottom());
}
void EBreadcrumb::paintEvent(QPaintEvent *event)
{
    ESpace::paintEvent(event);
    QPainter painter(this);
    // Qt Quick permits glyph overhang beyond each crumb's advance width.
    for (auto *child : findChildren<QWidget *>())
        if (auto *button = dynamic_cast<ECrumbButton *>(child);
            button && button->parentWidget()->parentWidget() == this && button->isVisibleTo(this))
        {
            painter.save();
            const QPoint position = button->mapTo(this, QPoint());
            painter.setClipRegion(QRegion(rect()).subtracted(QRegion(QRect(position, button->size()))));
            painter.translate(position);
            button->paintText(painter);
            painter.restore();
        }
    painter.setPen(EControlStyle::tokens().textDisabled);
    for (auto *separator : findChildren<EText *>())
        if (dynamic_cast<ECrumbSeparator *>(separator) && separator->parentWidget()->parentWidget() == this &&
            separator->isVisibleTo(this))
        {
            painter.setFont(separator->font());
            const QRect area(separator->mapTo(this, QPoint()), separator->size());
            const int textHeight = EControlStyle::textSize(separator->text(), separator->font()).height();
            EControlStyle::drawText(painter,
                                    QRectF(area.x() + separator->property("euiTextOffsetX").toDouble(),
                                           area.y() + qRound(area.height() / 2.) - qRound(textHeight / 2.),
                                           area.width(),
                                           textHeight),
                                    Qt::AlignLeft | Qt::AlignTop,
                                    separator->text());
        }
}
void EBreadcrumb::arrange()
{
    const QSize natural = contentLayout()->sizeHint();
    contentLayout()->setGeometry(QRect(QPoint(), size().expandedTo(natural)));
    layoutCrumbs(contentLayout(), true);
}
bool EBreadcrumb::event(QEvent *event)
{
    const bool handled = ESpace::event(event);
    if (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest)
        arrange();
    return handled;
}
void EBreadcrumb::changeEvent(QEvent *event)
{
    ESpace::changeEvent(event);
    if (event->type() == QEvent::FontChange)
        rebuild();
}
void EBreadcrumb::rebuild()
{
    for (auto widget : m_customItems)
        if (widget)
        {
            widget->hide();
            widget->setParent(this);
        }
    while (auto *item = contentLayout()->takeAt(0))
    {
        if (auto *widget = item->widget())
        {
            widget->hide();
            widget->deleteLater();
        }
        delete item;
    }
    for (int i = 0; i < m_model.size(); ++i)
    {
        auto *group = new QWidget(this);
        group->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        auto *layout = new QHBoxLayout(group);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(8);
        group->setFont(font());
        if (m_customItems.value(i))
        {
            layout->addWidget(m_customItems.value(i), 0, Qt::AlignTop);
            m_customItems.value(i)->show();
        }
        else
        {
            const auto item = m_model[i];
            const auto map  = item.toMap();
            auto *button    = new ECrumbButton(
                item.userType() == QMetaType::QString ? item.toString() : map.value("text").toString(), group);
            button->setLast(i == m_model.size() - 1 && !m_clickableLast, map.value("disabled").toBool());
            layout->addWidget(button, 0, Qt::AlignTop);
            connect(button,
                    &QPushButton::clicked,
                    this,
                    [this, i, item]
                    {
                        QPointer<EBreadcrumb> guard(this);
                        emit selected(i);
                        if (guard)
                            emit clicked(i, item);
                    });
        }
        if (i + 1 < m_model.size())
        {
            if (m_separatorIcon)
            {
                auto *separator = new EIcon(group);
                separator->setIconSource(m_separatorIcon);
                separator->setIconSize(14);
                separator->setColor(EControlStyle::tokens().textDisabled);
                layout->addWidget(separator, 0, Qt::AlignVCenter);
            }
            else
            {
                auto *separator = new ECrumbSeparator(m_separator, group);
                separator->setColor(EControlStyle::tokens().textDisabled);
                layout->addWidget(separator, 0, Qt::AlignVCenter);
            }
        }
        contentLayout()->addWidget(group, 0, Qt::AlignTop);
        group->show();
    }
    arrange();
    updateGeometry();
    update();
}
EBacktop::EBacktop(QWidget *parent) : EButton(parent)
{
    setFixedSize(40, 40);
    setCircle(true);
    setStyleType(EStyle::Primary);
    setStyleSheet(QStringLiteral("min-width:40px;min-height:40px;"));
    setText(QString());
    setIconSize(16);
    setIconSource(int(EIcons::IconType::CHEVRON_UP));
    setAccessibleName(EConfigProvider::textFor(this, "BackToTop"));
    connect(&m_scroll,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                if (m_target)
                    m_target->verticalScrollBar()->setValue(qRound(value.toReal()));
            });
    m_scroll.setEasingCurve(QEasingCurve::OutCubic);
    connect(this, &QPushButton::clicked, this, &EBacktop::scrollToTop);
    refreshVisibility();
}
EBacktop::~EBacktop()
{
    if (m_target)
        disconnect(m_target, &QObject::destroyed, this, nullptr);
}
int EBacktop::duration() const
{
    return m_duration;
}
qreal EBacktop::visibilityHeight() const
{
    return m_visibilityHeight;
}
void EBacktop::setDuration(int duration)
{
    m_duration = qMax(0, duration);
}
void EBacktop::setVisibilityHeight(qreal height)
{
    if (!qIsFinite(height))
        return;
    m_visibilityHeight = qMax(qreal(0), height);
    refreshVisibility();
}
void EBacktop::refreshVisibility()
{
    setVisible(m_target &&
               m_target->verticalScrollBar()->value() - m_target->verticalScrollBar()->minimum() >= m_visibilityHeight);
}
void EBacktop::setTarget(QScrollArea *area)
{
    m_scroll.stop();
    if (m_target)
    {
        disconnect(m_target, nullptr, this, nullptr);
        disconnect(m_target->verticalScrollBar(), nullptr, this, nullptr);
    }
    m_target = area;
    if (area)
    {
        connect(area->verticalScrollBar(), &QScrollBar::valueChanged, this, &EBacktop::refreshVisibility);
        connect(area->verticalScrollBar(), &QScrollBar::rangeChanged, this, &EBacktop::refreshVisibility);
        connect(area,
                &QObject::destroyed,
                this,
                [this]
                {
                    m_scroll.stop();
                    m_target.clear();
                    refreshVisibility();
                });
    }
    refreshVisibility();
}
bool EBacktop::scrollToTop()
{
    if (!isEnabled() || !m_target)
        return false;
    auto *bar = m_target->verticalScrollBar();
    const qreal start =
        m_scroll.state() != QAbstractAnimation::Stopped && qRound(m_scroll.currentValue().toReal()) == bar->value()
            ? m_scroll.currentValue().toReal()
            : qreal(bar->value());
    m_scroll.stop();
    if (m_duration > 0)
    {
        m_scroll.setDuration(m_duration);
        m_scroll.setStartValue(start);
        m_scroll.setEndValue(qreal(bar->minimum()));
        m_scroll.start();
    }
    else
        bar->setValue(bar->minimum());
    return true;
}
}
