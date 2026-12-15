#include <cmath>
#include <QEvent>
#include <QLineF>
#include <limits>
#include <climits>
#include <QPainter>
#include <QToolTip>
#include <QKeyEvent>
#include <algorithm>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QSignalBlocker>

#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
ESlider::ESlider(QWidget *parent) : QSlider(Qt::Horizontal, parent)
{
    setRange(0, 100);
    setMouseTracking(true);
    setAttribute(Qt::WA_Hover);
    setCursor(Qt::PointingHandCursor);
    m_hoverAnimation.setDuration(120);
    m_hoverAnimation.setEasingCurve(QEasingCurve::OutCubic);
    connect(&m_hoverAnimation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_handleScale = value.toReal();
                update();
            });
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
    connect(this,
            &QSlider::valueChanged,
            this,
            [this](int value)
            {
                if (m_syncing)
                    return;
                if (m_realMode)
                    setNumberValue(m_from + (m_to - m_from) * value / 1000000.);
                else
                    emit numberValueChanged(value);
                refreshInput();
                update();
            });
    connect(this,
            &QSlider::rangeChanged,
            this,
            [this]
            {
                if (!m_syncing)
                {
                    refreshInput();
                    emit settingsChanged();
                }
            });
}
void ESlider::setValue(int value)
{
    setNumberValue(value);
}
double ESlider::numberValue() const
{
    return m_realMode ? m_numberValue : value();
}
double ESlider::numberMinimum() const
{
    return m_realMode ? qMin(m_from, m_to) : minimum();
}
double ESlider::numberMaximum() const
{
    return m_realMode ? qMax(m_from, m_to) : maximum();
}
double ESlider::numberStep() const
{
    return m_realMode ? m_step : singleStep();
}
QVariantMap ESlider::marks() const
{
    return m_marks;
}
QList<double> ESlider::markValues() const
{
    QList<double> values;
    for (auto it = m_marks.cbegin(); it != m_marks.cend(); ++it)
    {
        bool ok            = false;
        const double value = it.key().toDouble(&ok);
        if (ok && std::isfinite(value) && value >= numberMinimum() && value <= numberMaximum())
            values.append(value);
    }
    std::sort(values.begin(), values.end());
    return values;
}
void ESlider::setNumberRange(double from, double to)
{
    if (!std::isfinite(from) || !std::isfinite(to) || !std::isfinite(to - from))
        return;
    const double current = numberValue();
    m_from               = from;
    m_to                 = to;
    m_realMode           = true;
    m_syncing            = true;
    QSlider::setRange(0, 1000000);
    m_syncing     = false;
    m_numberValue = current;
    setNumberValue(current);
    refreshInput();
    updateGeometry();
    update();
    emit settingsChanged();
}
void ESlider::setNumberValue(double next)
{
    if (!std::isfinite(next))
        return;
    next = qBound(numberMinimum(), next, numberMaximum());
    if (m_markStep)
        next = normalized(next, numberMinimum(), numberMaximum());
    if (!m_realMode)
    {
        QSlider::setValue(qRound(next));
        return;
    }
    const bool different = m_numberValue != next;
    m_numberValue        = next;
    m_syncing            = true;
    QSlider::setValue(qFuzzyCompare(m_from, m_to) ? 0 : qRound((next - m_from) / (m_to - m_from) * 1000000));
    m_syncing = false;
    refreshInput();
    update();
    if (different)
        emit numberValueChanged(next);
}
void ESlider::setNumberStep(double step)
{
    if (!std::isfinite(step) || step <= 0)
        return;
    if (!m_realMode && std::floor(step) != step)
        setNumberRange(minimum(), maximum());
    m_step = step;
    if (!m_realMode)
        setSingleStep(qMax(1, int(qMin(step, double(INT_MAX)))));
    refreshInput();
    update();
    emit settingsChanged();
}
void ESlider::setStep(const QVariant &step)
{
    m_markStep = step.userType() == QMetaType::QString && step.toString() == "mark";
    if (!m_markStep)
    {
        bool ok             = false;
        const double number = step.toDouble(&ok);
        if (ok)
            setNumberStep(number);
    }
    setNumberValue(numberValue());
    refreshInput();
    update();
    emit settingsChanged();
}
void ESlider::setMarks(const QVariantMap &marks)
{
    m_marks = marks;
    if (!m_realMode)
        for (double mark : markValues())
            if (std::floor(mark) != mark)
            {
                setNumberRange(minimum(), maximum());
                break;
            }
    setNumberValue(numberValue());
    updateGeometry();
    refreshInput();
    update();
    emit settingsChanged();
}
void ESlider::setShowStops(bool visible)
{
    m_showStops = visible;
    update();
}
void ESlider::setShowTooltip(bool visible)
{
    m_showTooltip = visible;
    if (!visible)
        QToolTip::hideText();
}
void ESlider::setShowInput(bool visible)
{
    m_showInput = visible;
    refreshInput();
    updateGeometry();
    update();
}
void ESlider::setShowInputControls(bool visible)
{
    m_inputControls = visible;
    refreshInput();
}
void ESlider::setInputPrecision(int precision)
{
    m_inputPrecision = qBound(0, precision, 6);
    refreshInput();
}
void ESlider::setTrackSize(int size)
{
    m_trackSize = qMax(0, size);
    update();
}
void ESlider::setHandleSize(int size)
{
    m_handleSize = qMax(0, size);
    updateGeometry();
    update();
}
void ESlider::setFormatTooltip(std::function<QString(double)> formatter)
{
    m_formatter = std::move(formatter);
}
void ESlider::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    refreshInput();
    updateGeometry();
    update();
}
void ESlider::setColor(const QColor &color)
{
    m_color = color;
    update();
}
void ESlider::setStyleType(EStyle style)
{
    m_style = style;
    update();
}
QSize ESlider::sizeHint() const
{
    const int diameter = m_handleSize >= 0        ? m_handleSize
                         : m_size == ESize::Small ? 12
                         : m_size == ESize::Large ? 20
                                                  : 16;
    const bool labels  = !markValues().isEmpty();
    return orientation() == Qt::Horizontal
               ? QSize(160,
                       qMax(diameter, m_showInput ? EControlStyle::height(int(m_size)) : 0) + (qobject_cast<const ERangeSlider *>(this) ? 0 : 6) + (labels ? 24 : 0))
               : QSize(diameter + (labels ? 64 : 0), 160);
}
QSize ESlider::minimumSizeHint() const
{
    return sizeHint();
}
QRectF ESlider::contentRect() const
{
    const bool horizontal = orientation() == Qt::Horizontal;
    const bool labels     = !markValues().isEmpty();
    return QRectF(0,
                  0,
                  qMax(0,
                       width() - (horizontal && m_showInput ? qMax(96, m_input ? m_input->sizeHint().width() : 140) + 8
                                  : !horizontal && labels   ? 64
                                                            : 0)),
                  qMax(0, height() - (horizontal && labels ? 24 : 0)));
}
double ESlider::position(double value) const
{
    const double from = m_realMode ? m_from : minimum(), to = m_realMode ? m_to : maximum();
    const double raw   = from == to ? 0 : (value - from) / (to - from);
    const bool reverse = orientation() == Qt::Horizontal
                             ? (layoutDirection() == Qt::RightToLeft) != invertedAppearance()
                             : !invertedAppearance();
    return reverse ? 1 - raw : raw;
}
QRectF ESlider::handleRectFor(double value, double scale) const
{
    const qreal diameter = (m_handleSize >= 0        ? m_handleSize
                            : m_size == ESize::Small ? 12
                            : m_size == ESize::Large ? 20
                                                     : 16) *
                           scale;
    const QRectF area = contentRect();
    return orientation() == Qt::Horizontal ? QRectF(6 + (area.width() - 6 - diameter) * position(value),
                                                    6 + (area.height() - 6 - diameter) / 2.,
                                                    diameter,
                                                    diameter)
                                           : QRectF(6 + (area.width() - 6 - diameter) / 2.,
                                                    6 + (area.height() - 6 - diameter) * position(value),
                                                    diameter,
                                                    diameter);
}
QRectF ESlider::handleRect() const
{
    return handleRectFor(numberValue(), m_handleScale);
}
QRectF ESlider::trackRect() const
{
    const qreal thickness = m_trackSize >= 0         ? m_trackSize
                            : m_size == ESize::Small ? 4
                            : m_size == ESize::Large ? 8
                                                     : 6;
    const QRectF area     = contentRect();
    return orientation() == Qt::Horizontal
               ? QRectF(6, 6 + (area.height() - 6 - thickness) / 2., qMax(0., area.width() - 6), thickness)
               : QRectF(6 + (area.width() - 6 - thickness) / 2., 6, thickness, qMax(0., area.height() - 6));
}
void ESlider::drawTrack(QPainter &painter, double from, double to) const
{
    const bool horizontal = orientation() == Qt::Horizontal;
    const QRectF track    = trackRect();
    const qreal thickness = horizontal ? track.height() : track.width();
    const auto colors     = EControlStyle::colors(int(m_style), false, false, false, false, isEnabled(), m_color);
    EControlStyle::drawSurface(painter, track, thickness / 2., EControlStyle::tokens().surfacePressed);
    const qreal start = qMin(position(from), position(to)), span = std::abs(position(to) - position(from));
    const QRectF fill = horizontal
                            ? QRectF(track.x() + track.width() * start, track.y(), track.width() * span, thickness)
                            : QRectF(track.x(), track.y() + track.height() * start, thickness, track.height() * span);
    EControlStyle::drawSurface(painter, fill, thickness / 2., colors.background);
}
void ESlider::drawHandle(QPainter &painter, double value, double scale) const
{
    const auto handle = handleRectFor(value, scale);
    const auto colors = EControlStyle::colors(int(m_style), false, false, false, false, isEnabled(), m_color);
    EControlStyle::drawSurface(painter, handle, handle.width() / 2., EControlStyle::tokens().surface, colors.border, 2);
}
void ESlider::drawMarks(QPainter &painter) const
{
    const auto tokens     = EControlStyle::tokens();
    const auto track      = trackRect();
    const bool horizontal = orientation() == Qt::Horizontal;
    const auto point      = [&](double value)
    {
        return horizontal ? QPointF(track.x() + track.width() * position(value), track.center().y())
                          : QPointF(track.center().x(), track.y() + track.height() * position(value));
    };
    const double step = numberStep(), span = numberMaximum() - numberMinimum();
    if (m_showStops && step > 0 && span / step <= 2000)
        for (int index = 1; index < span / step; ++index)
        {
            const auto center = point(numberMinimum() + index * step);
            EControlStyle::drawSurface(painter, QRectF(center - QPointF(2, 2), QSizeF(4, 4)), 2, tokens.surface);
        }
    for (double value : markValues())
    {
        QVariant label;
        for (auto it = m_marks.cbegin(); it != m_marks.cend(); ++it)
            if (it.key().toDouble() == value)
            {
                label = it.value();
                break;
            }
        const auto style = label.toMap().value("style").toMap();
        QFont font       = EControlStyle::font(int(m_size));
        font.setPixelSize(style.value("fontSize", 12).toInt());
        painter.setFont(font);
        const QColor color = style.value("color").value<QColor>();
        painter.setPen(color.isValid() ? color : tokens.textSecondary);
        const QString text =
            label.userType() == QMetaType::QVariantMap ? label.toMap().value("label").toString() : label.toString();
        const qreal textWidth = QFontMetricsF(font).horizontalAdvance(text), textHeight = QFontMetricsF(font).height();
        const auto center = point(value);
        const QRectF rect =
            horizontal ? QRectF(qBound(0., center.x() - textWidth / 2., qMax(0., contentRect().width() - textWidth)),
                                height() - 24 + 4,
                                textWidth,
                                textHeight)
                       : QRectF(contentRect().width() + 8,
                                center.y() - textHeight / 2.,
                                qMax(0., width() - contentRect().width() - 8),
                                textHeight);
        EControlStyle::drawText(painter, rect, Qt::AlignLeft | Qt::AlignVCenter, text);
    }
}
double ESlider::normalized(double value, double minimum, double maximum) const
{
    value = qBound(minimum, value, maximum);
    if (m_markStep)
    {
        double closest = value, distance = std::numeric_limits<double>::infinity();
        for (double mark : markValues())
            if (mark >= minimum && mark <= maximum && std::abs(mark - value) < distance)
            {
                closest  = mark;
                distance = std::abs(mark - value);
            }
        return closest;
    }
    const double step = numberStep();
    return step > 0 ? qBound(minimum, numberMinimum() + std::round((value - numberMinimum()) / step) * step, maximum)
                    : value;
}
double ESlider::numberAt(const QPoint &point) const
{
    const bool horizontal = orientation() == Qt::Horizontal;
    const auto handle     = handleRect();
    const auto area       = contentRect();
    const qreal diameter  = handle.width(),
                extent    = horizontal ? area.width() - 6 - diameter : area.height() - 6 - diameter;
    qreal visual          = extent > 0 ? ((horizontal ? point.x() : point.y()) - 6 - diameter / 2.) / extent : 0;
    if (horizontal ? (layoutDirection() == Qt::RightToLeft) != invertedAppearance() : !invertedAppearance())
        visual = 1 - visual;
    const double from = m_realMode ? m_from : minimum(), to = m_realMode ? m_to : maximum();
    return from + qBound(0., visual, 1.) * (to - from);
}
double ESlider::keyValue(int key, double value, double minimum, double maximum) const
{
    if (key == Qt::Key_Home)
        return m_realMode && m_to < m_from ? maximum : minimum;
    if (key == Qt::Key_End)
        return m_realMode && m_to < m_from ? minimum : maximum;
    int direction = key == Qt::Key_Right || key == Qt::Key_Up || key == Qt::Key_PageUp      ? 1
                    : key == Qt::Key_Left || key == Qt::Key_Down || key == Qt::Key_PageDown ? -1
                                                                                            : 0;
    if (!direction)
        return value;
    if (m_realMode && m_to < m_from)
        direction = -direction;
    if (orientation() == Qt::Horizontal && layoutDirection() == Qt::RightToLeft &&
        (key == Qt::Key_Left || key == Qt::Key_Right))
        direction = -direction;
    if (invertedControls())
        direction = -direction;
    if (m_markStep)
    {
        const auto marks = markValues();
        if (direction > 0)
        {
            for (double mark : marks)
                if (mark > value && mark >= minimum && mark <= maximum)
                    return mark;
        }
        else
        {
            for (auto it = marks.crbegin(); it != marks.crend(); ++it)
                if (*it < value && *it >= minimum && *it <= maximum)
                    return *it;
        }
        return value;
    }
    return normalized(value + direction * numberStep() * (key == Qt::Key_PageUp || key == Qt::Key_PageDown ? 10 : 1),
                      minimum,
                      maximum);
}
QString ESlider::tooltipText(double value) const
{
    if (m_formatter)
        try
        {
            return m_formatter(value);
        }
        catch (...)
        {
            emit const_cast<ESlider *>(this)->formattingFailed(tr("Unable to format the slider value"));
        }
    return QString::number(value, 'g', 12);
}
void ESlider::showValueTooltip(double value, const QPoint &point)
{
    if (m_showTooltip && isEnabled())
    {
        const auto text = tooltipText(value);
        if (!text.trimmed().isEmpty())
            QToolTip::showText(mapToGlobal(point), text, this);
    }
}
void ESlider::refreshInput()
{
    if (m_showInput && !m_input)
    {
        m_input = new ESpinBox(this);
        m_input->setEditable(true);
        m_input->setObjectName("sliderInput");
        connect(m_input,
                &ESpinBox::numberModified,
                this,
                [this](double value)
                {
                    setNumberValue(value);
                    emit moved(numberValue());
                });
    }
    if (!m_input)
        return;
    const QSignalBlocker blocker(m_input);
    m_input->setVisible(m_showInput && orientation() == Qt::Horizontal);
    int precision = m_inputPrecision;
    if (precision < 0)
    {
        const QString step = QString::number(numberStep(), 'f', 6);
        precision          = 6;
        while (precision > 0 && step.at(step.size() - (6 - precision) - 1) == '0')
            --precision;
    }
    m_input->setPrecision(precision);
    m_input->setSize(m_size);
    m_input->setRange(numberMinimum(), numberMaximum());
    m_input->setNumberStep(numberStep());
    m_input->setControls(m_inputControls && !m_markStep);
    m_input->setNumberValue(numberValue());
    const int height = EControlStyle::height(int(m_size));
    const int inputWidth = qMax(96, m_input->sizeHint().width());
    m_input->setGeometry(width() - inputWidth, qMax(0, 6 + int((contentRect().height() - 6 - height) / 2)), inputWidth, height);
}
void ESlider::setHandleHovered(bool hovered)
{
    if (m_handleHovered == hovered)
        return;
    m_handleHovered = hovered;
    m_hoverAnimation.stop();
    m_hoverAnimation.setStartValue(m_handleScale);
    m_hoverAnimation.setEndValue(hovered && isEnabled() ? 1.25 : 1.);
    m_hoverAnimation.start();
}
bool ESlider::event(QEvent *event)
{
    if (event->type() == QEvent::Leave || event->type() == QEvent::EnabledChange)
    {
        setHandleHovered(false);
        QToolTip::hideText();
    }
    const bool result = QSlider::event(event);
    if (event->type() == QEvent::LayoutDirectionChange || event->type() == QEvent::StyleChange)
    {
        refreshInput();
        updateGeometry();
        update();
    }
    return result;
}
void ESlider::moveTo(const QPoint &point)
{
    setNumberValue(normalized(numberAt(point), numberMinimum(), numberMaximum()));
    emit sliderMoved(value());
    emit moved(numberValue());
    showValueTooltip(numberValue(), point);
}
void ESlider::mousePressEvent(QMouseEvent *event)
{
    if (!isEnabled() || event->button() != Qt::LeftButton)
        return;
    setFocus(Qt::MouseFocusReason);
    setSliderDown(true);
    setHandleHovered(true);
    moveTo(event->pos());
}
void ESlider::mouseMoveEvent(QMouseEvent *event)
{
    if (!isEnabled())
        return;
    if (isSliderDown())
        moveTo(event->pos());
    else
    {
        setHandleHovered(handleRect().contains(event->pos()));
        showValueTooltip(numberValue(), event->pos());
    }
}
void ESlider::mouseReleaseEvent(QMouseEvent *event)
{
    if (isEnabled() && event->button() == Qt::LeftButton && isSliderDown())
    {
        moveTo(event->pos());
        setSliderDown(false);
        setHandleHovered(handleRect().contains(event->pos()));
    }
}
void ESlider::keyPressEvent(QKeyEvent *event)
{
    if (!isEnabled())
        return;
    const double next = keyValue(event->key(), numberValue(), numberMinimum(), numberMaximum());
    if (next != numberValue())
    {
        setNumberValue(next);
        emit sliderMoved(value());
        emit moved(numberValue());
        showValueTooltip(numberValue(), handleRect().center().toPoint());
    }
    if (event->key() == Qt::Key_Home || event->key() == Qt::Key_End || event->key() == Qt::Key_Left ||
        event->key() == Qt::Key_Right || event->key() == Qt::Key_Up || event->key() == Qt::Key_Down ||
        event->key() == Qt::Key_PageUp || event->key() == Qt::Key_PageDown)
        event->accept();
    else
        QSlider::keyPressEvent(event);
}
void ESlider::wheelEvent(QWheelEvent *event)
{
    if (!isEnabled() || event->angleDelta().y() == 0)
        return;
    const double next = keyValue(
        event->angleDelta().y() > 0 ? Qt::Key_Up : Qt::Key_Down, numberValue(), numberMinimum(), numberMaximum());
    setNumberValue(next);
    emit moved(numberValue());
    event->accept();
}
void ESlider::resizeEvent(QResizeEvent *event)
{
    QSlider::resizeEvent(event);
    refreshInput();
}
void ESlider::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (!isVisibleTo(host))
        return;
    const QWidget *child = this;
    while (child->parentWidget() != host && qobject_cast<const EContainer *>(child->parentWidget()))
        child = child->parentWidget();
    if (child->parentWidget() != host)
        return;
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    painter.translate(mapTo(host, QPoint()));
    drawMarks(painter);
    if (const auto *range = qobject_cast<const ERangeSlider *>(this))
    {
        drawHandle(painter, range->firstValue());
        drawHandle(painter, range->secondValue());
    }
    else
        drawHandle(painter, numberValue(), m_handleScale);
    painter.restore();
}
void ESlider::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    drawTrack(painter, m_realMode ? m_from : minimum(), numberValue());
    drawMarks(painter);
    drawHandle(painter, numberValue(), m_handleScale);
}

ERangeSlider::ERangeSlider(QWidget *parent) : ESlider(parent), m_lower(numberMinimum()), m_upper(numberMaximum())
{
    connect(this, &ESlider::settingsChanged, this, [this] { setNumberValues(m_lower, m_upper); });
}
int ERangeSlider::lowerValue() const
{
    return int(qBound(double(INT_MIN), std::round(m_lower), double(INT_MAX)));
}
int ERangeSlider::upperValue() const
{
    return int(qBound(double(INT_MIN), std::round(m_upper), double(INT_MAX)));
}
double ERangeSlider::firstValue() const
{
    return m_lower;
}
double ERangeSlider::secondValue() const
{
    return m_upper;
}
QVariantList ERangeSlider::modelValue() const
{
    return {m_lower, m_upper};
}
void ERangeSlider::setValues(int lower, int upper)
{
    setNumberValues(lower, upper);
}
void ERangeSlider::setModelValue(const QVariantList &values)
{
    if (values.size() != 2)
        return;
    bool first = false, second = false;
    const double lower = values.at(0).toDouble(&first), upper = values.at(1).toDouble(&second);
    if (first && second)
        setNumberValues(lower, upper);
}
void ERangeSlider::setNumberValues(double lower, double upper)
{
    if (!std::isfinite(lower) || !std::isfinite(upper))
        return;
    if (lower > upper)
        std::swap(lower, upper);
    lower = normalized(lower, numberMinimum(), numberMaximum());
    upper = normalized(upper, lower, numberMaximum());
    if (m_lower == lower && m_upper == upper)
        return;
    m_lower = lower;
    m_upper = upper;
    update();
    emit valuesChanged(lowerValue(), upperValue());
    emit numberValuesChanged(lower, upper);
    emit modelValueChanged(modelValue());
}
void ERangeSlider::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    drawTrack(painter, m_lower, m_upper);
    drawMarks(painter);
    drawHandle(painter, m_lower);
    drawHandle(painter, m_upper);
}
void ERangeSlider::moveHandle(const QPoint &point)
{
    const double next = normalized(
        numberAt(point), m_upperActive ? m_lower : numberMinimum(), m_upperActive ? numberMaximum() : m_upper);
    setNumberValues(m_upperActive ? m_lower : next, m_upperActive ? next : m_upper);
    emit rangeMoved(m_lower, m_upper);
    showValueTooltip(m_upperActive ? m_upper : m_lower, point);
}
void ERangeSlider::mousePressEvent(QMouseEvent *event)
{
    if (!isEnabled() || event->button() != Qt::LeftButton)
        return;
    setFocus(Qt::MouseFocusReason);
    const auto a = handleRectFor(m_lower).center(), b = handleRectFor(m_upper).center();
    m_upperActive = QLineF(event->pos(), b).length() < QLineF(event->pos(), a).length();
    setSliderDown(true);
    moveHandle(event->pos());
}
void ERangeSlider::mouseMoveEvent(QMouseEvent *event)
{
    if (isEnabled() && isSliderDown())
        moveHandle(event->pos());
}
void ERangeSlider::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isSliderDown())
    {
        if (isEnabled())
            moveHandle(event->pos());
        setSliderDown(false);
        QToolTip::hideText();
    }
}
void ERangeSlider::keyPressEvent(QKeyEvent *event)
{
    if (!isEnabled())
        return;
    const double value = m_upperActive ? m_upper : m_lower, next = keyValue(event->key(),
                                                                            value,
                                                                            m_upperActive ? m_lower : numberMinimum(),
                                                                            m_upperActive ? numberMaximum() : m_upper);
    if (next != value)
    {
        setNumberValues(m_upperActive ? m_lower : next, m_upperActive ? next : m_upper);
        emit rangeMoved(m_lower, m_upper);
    }
    if (event->key() == Qt::Key_Home || event->key() == Qt::Key_End || event->key() == Qt::Key_Left ||
        event->key() == Qt::Key_Right || event->key() == Qt::Key_Up || event->key() == Qt::Key_Down ||
        event->key() == Qt::Key_PageUp || event->key() == Qt::Key_PageDown)
        event->accept();
    else
        QSlider::keyPressEvent(event);
}
void ERangeSlider::wheelEvent(QWheelEvent *event)
{
    if (!isEnabled() || !event->angleDelta().y())
        return;
    const double next = keyValue(event->angleDelta().y() > 0 ? Qt::Key_Up : Qt::Key_Down,
                                 m_upperActive ? m_upper : m_lower,
                                 m_upperActive ? m_lower : numberMinimum(),
                                 m_upperActive ? numberMaximum() : m_upper);
    setNumberValues(m_upperActive ? m_lower : next, m_upperActive ? next : m_upper);
    emit rangeMoved(m_lower, m_upper);
    event->accept();
}
bool ERangeSlider::focusNextPrevChild(bool next)
{
    if (next != m_upperActive)
    {
        m_upperActive = next;
        update();
        return true;
    }
    m_upperActive = !next;
    return ESlider::focusNextPrevChild(next);
}
}
