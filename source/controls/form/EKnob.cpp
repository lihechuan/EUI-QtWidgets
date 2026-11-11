#include <cmath>
#include <climits>
#include <QLocale>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QPainterPath>

#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EKnob::EKnob(QWidget *parent) : QDial(parent)
{
    setRange(0, 100);
    setFocusPolicy(Qt::StrongFocus);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
    connect(this,
            &QDial::valueChanged,
            this,
            [this](int value)
            {
                if (m_syncing)
                    return;
                const QPointer<EKnob> guard(this);
                if (m_realMode)
                    setNumberValue(m_from + (m_to - m_from) * value / 1000000.);
                else
                    emit numberValueChanged(value);
                if (guard)
                    update();
            });
}
QSize EKnob::sizeHint() const
{
    return QSize(120, 120);
}
void EKnob::setReadOnly(bool readOnly)
{
    m_readOnly = readOnly;
}
void EKnob::setStrokeWidth(int width)
{
    m_strokeWidth = qMax(0, width);
    update();
}
void EKnob::setSuffix(const QString &suffix)
{
    m_suffix = suffix;
    update();
}
void EKnob::setColor(const QColor &color)
{
    m_color = color;
    update();
}
void EKnob::paintEvent(QPaintEvent *)
{
    const qreal radius = qMax(qreal(0), (qMin(width(), height()) - m_strokeWidth - 4) / 2.);
    const QRectF box(width() / 2. - radius, height() / 2. - radius, radius * 2, radius * 2);
    QImage canvas(size() * devicePixelRatioF(), QImage::Format_ARGB32_Premultiplied);
    canvas.setDevicePixelRatio(devicePixelRatioF());
    canvas.fill(Qt::transparent);
    const auto tokens = EControlStyle::tokens();
    {
        QPainter painter(&canvas);
        painter.setRenderHint(QPainter::Antialiasing);
        QPainterPath background;
        background.arcMoveTo(box, -135);
        background.arcTo(box, -135, -270);
        painter.setPen(QPen(tokens.border, qMax(1, m_strokeWidth), Qt::SolidLine, Qt::RoundCap));
        painter.drawPath(background);
        const qreal fraction = numberMaximum() > numberMinimum()
                                   ? (numberValue() - numberMinimum()) / (numberMaximum() - numberMinimum())
                                   : 0;
        if (fraction > 0)
        {
            QPainterPath fill;
            fill.arcMoveTo(box, -135);
            // Canvas calculates the arc span after converting endpoint angles to float.
            const float end = -135 - 270 * fraction;
            fill.arcTo(box, -135, end + 135.f);
            painter.setPen(
                QPen(isEnabled() ? m_color.isValid() ? m_color : EControlStyle::seed(1) : tokens.textDisabled,
                     qMax(1, m_strokeWidth),
                     Qt::SolidLine,
                     Qt::RoundCap));
            painter.drawPath(fill);
        }
    }
    QPainter painter(this);
    painter.drawImage(QPoint(), canvas);
    QFont textFont = EControlStyle::font(1, true);
    textFont.setPixelSize(26);
    painter.setFont(textFont);
    painter.setPen(isEnabled() ? tokens.textPrimary : tokens.textDisabled);
    EControlStyle::drawCenteredText(painter, rect(), displayText());
}
QString EKnob::displayText() const
{
    const double value = numberValue();
    QString text;
    if (std::abs(value) >= 1e21)
        text = QLocale::c().toString(value, 'e', QLocale::FloatingPointShortest);
    else
        text = QLocale::c().toString(QString::number(value, 'f', 6).toDouble(), 'f', QLocale::FloatingPointShortest);
    return text + m_suffix;
}
void EKnob::drawOverflow(QPainter &painter, QWidget *host) const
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
    auto font = EControlStyle::font(1, true);
    font.setPixelSize(26);
    painter.setFont(font);
    painter.setPen(isEnabled() ? EControlStyle::tokens().textPrimary : EControlStyle::tokens().textDisabled);
    EControlStyle::drawCenteredText(painter, rect(), displayText());
    painter.restore();
}
void EKnob::moveTo(const QPoint &point)
{
    if (!isEnabled() || m_readOnly)
        return;
    qreal angle = std::atan2(point.y() - height() / 2., point.x() - width() / 2.) * 180 / 3.141592653589793;
    angle       = std::fmod(angle - 135 + 360, 360);
    if (angle > 270)
        angle = angle > 315 ? 0 : 270;
    moveNumber(numberMinimum() + (numberMaximum() - numberMinimum()) * angle / 270);
}
void EKnob::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && !m_readOnly)
    {
        setFocus(Qt::MouseFocusReason);
        moveTo(event->pos());
    }
}
void EKnob::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton)
        moveTo(event->pos());
}
void EKnob::mouseReleaseEvent(QMouseEvent *event)
{
    event->accept();
}
void EKnob::keyPressEvent(QKeyEvent *event)
{
    if (m_readOnly || !isEnabled())
        return;
    if (event->key() == Qt::Key_Home)
        moveNumber(numberMinimum());
    else if (event->key() == Qt::Key_End)
        moveNumber(numberMaximum());
    else if (event->key() == Qt::Key_Right || event->key() == Qt::Key_Up)
        moveNumber(numberValue() + numberStep());
    else if (event->key() == Qt::Key_Left || event->key() == Qt::Key_Down)
        moveNumber(numberValue() - numberStep());
    else if (event->key() == Qt::Key_PageUp)
        moveNumber(numberValue() + numberStep() * 10);
    else if (event->key() == Qt::Key_PageDown)
        moveNumber(numberValue() - numberStep() * 10);
    else
    {
        QDial::keyPressEvent(event);
        return;
    }
    event->accept();
}
void EKnob::wheelEvent(QWheelEvent *event)
{
    if (m_readOnly || !isEnabled())
        return;
    if (event->angleDelta().y())
        moveNumber(numberValue() + (event->angleDelta().y() > 0 ? 1 : -1) * numberStep());
    event->accept();
}
bool EKnob::isReadOnly() const
{
    return m_readOnly;
}
double EKnob::numberValue() const
{
    return m_realMode ? m_numberValue : value();
}
double EKnob::numberMinimum() const
{
    return m_realMode ? m_from : minimum();
}
double EKnob::numberMaximum() const
{
    return m_realMode ? m_to : maximum();
}
double EKnob::numberStep() const
{
    return m_realMode ? m_step : singleStep();
}
void EKnob::setNumberRange(double from, double to)
{
    if (!std::isfinite(from) || !std::isfinite(to) || !std::isfinite(to - from))
        return;
    const double previous = numberValue();
    m_step                = numberStep();
    m_from                = qMin(from, to);
    m_to                  = qMax(from, to);
    m_realMode            = true;
    m_numberValue         = previous;
    const QPointer<EKnob> guard(this);
    const bool syncing = m_syncing;
    m_syncing          = true;
    QDial::setRange(0, 1000000);
    if (!guard)
        return;
    m_syncing = syncing;
    if (m_from != qMin(from, to) || m_to != qMax(from, to) || m_numberValue != previous)
        return;
    setNumberValue(previous);
    if (guard)
        update();
}
void EKnob::setNumberStep(double step)
{
    if (!std::isfinite(step) || step <= 0)
        return;
    const QPointer<EKnob> guard(this);
    if (!m_realMode && std::floor(step) != step)
        setNumberRange(minimum(), maximum());
    if (!guard)
        return;
    m_step = step;
    if (!m_realMode)
        setSingleStep(qMax(1, int(qMin(step, double(INT_MAX)))));
}
void EKnob::setNumberValue(double next)
{
    if (!std::isfinite(next))
        return;
    next = qBound(numberMinimum(), next, numberMaximum());
    const QPointer<EKnob> guard(this);
    if (!m_realMode && std::floor(next) != next)
        setNumberRange(minimum(), maximum());
    if (!guard)
        return;
    if (!m_realMode)
    {
        QDial::setValue(qRound(next));
        return;
    }
    const bool changed = m_numberValue != next;
    m_numberValue      = next;
    const bool syncing = m_syncing;
    m_syncing          = true;
    QDial::setValue(m_from == m_to ? 0 : qRound((next - m_from) / (m_to - m_from) * 1000000));
    if (!guard)
        return;
    m_syncing = syncing;
    if (m_numberValue != next)
        return;
    update();
    if (changed)
        emit numberValueChanged(next);
}
void EKnob::moveNumber(double next)
{
    if (!isEnabled() || m_readOnly || !std::isfinite(next))
        return;
    const double step = numberStep() > 0 ? numberStep() : 1;
    next =
        qBound(numberMinimum(), numberMinimum() + std::round((next - numberMinimum()) / step) * step, numberMaximum());
    if (next == numberValue())
        return;
    const QPointer<EKnob> guard(this);
    setNumberValue(next);
    if (!guard)
        return;
    emit moved(value());
    if (guard)
        emit numberMoved(numberValue());
}
}
