#include <QtMath>
#include <QLocale>
#include <QPainter>
#include <QMouseEvent>
#include <QPainterPath>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EChart::EChart(QWidget *parent) : QWidget(parent)
{
    refreshColors();
    connect(ETheme::instance(), &ETheme::changed, this, &EChart::refreshColors);
}

EChart::Type EChart::type() const
{
    return m_type;
}
QColor EChart::color() const
{
    return m_color;
}
QVariantList EChart::model() const
{
    return m_model;
}
QColor EChart::textColor() const
{
    return m_textColor;
}
QColor EChart::gridColor() const
{
    return m_gridColor;
}

void EChart::setType(int type)
{
    type = qBound(0, type, 2);
    if (m_type == type)
        return;
    m_type = Type(type);
    update();
    emit changed();
}

void EChart::setModel(const QVariantList &model)
{
    if (m_model == model)
        return;
    m_model = model;
    updatePoints();
    update();
    emit changed();
}

void EChart::setColor(const QColor &color)
{
    m_colorSet = true;
    if (m_color == color)
        return;
    m_color = color;
    update();
    emit changed();
}

void EChart::setTextColor(const QColor &color)
{
    m_textColorSet = true;
    if (m_textColor == color)
        return;
    m_textColor = color;
    update();
    emit changed();
}

void EChart::setGridColor(const QColor &color)
{
    m_gridColorSet = true;
    if (m_gridColor == color)
        return;
    m_gridColor = color;
    update();
    emit changed();
}

void EChart::updatePoints()
{
    m_values.clear();
    m_labels.clear();
    m_minimum = 0;
    m_maximum = 0;
    for (int index = 0; index < m_model.size(); ++index)
    {
        const QVariant &entry    = m_model[index];
        const QVariantMap record = entry.toMap();
        bool valid               = false;
        const qreal value        = (record.isEmpty() ? entry : record.value(QStringLiteral("value"))).toDouble(&valid);
        if (!valid || !qIsFinite(value))
            continue;
        m_values.append(QPointF(index, value));
        m_labels.append(record.value(QStringLiteral("label"), QString::number(index + 1)).toString());
        m_minimum = qMin(m_minimum, value);
        m_maximum = qMax(m_maximum, value);
    }
    if (qFuzzyCompare(m_minimum, m_maximum))
        m_maximum = m_minimum + 1;
}

void EChart::paintEvent(QPaintEvent *)
{
    if (width() <= 0 || height() <= 0)
        return;
    QPixmap canvas(size() * devicePixelRatioF());
    canvas.fill(Qt::transparent);
    QPainter texture(&canvas);
    texture.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
    texture.scale(qreal(canvas.width()) / width(), qreal(canvas.height()) / height());
    paint(&texture);
    texture.end();
    QPainter painter(this);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    // Qt 6's software painter node enables filtering when composing its texture.
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
#endif
    painter.drawPixmap(0, 0, width(), height(), canvas);
}
void EChart::paint(QPainter *painter)
{
    const auto paintGridColor = gridColor();
    const auto paintTextColor = textColor();
    const auto paintColor     = color();
    const QRectF plot         = QRectF(rect()).adjusted(52, 12, -12, -32);
    if (plot.width() <= 0 || plot.height() <= 0)
        return;
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    QFont font = painter->font();
    font.setPixelSize(11);
    painter->setFont(font);
    const qreal magnitude = qMax<qreal>(1, qMax(qAbs(m_minimum), qAbs(m_maximum)));
    const qreal minimum   = m_minimum / magnitude;
    const qreal maximum   = m_maximum / magnitude;
    const qreal range     = maximum - minimum;
    for (int tick = 0; tick <= 4; ++tick)
    {
        const qreal y = plot.bottom() - plot.height() * tick / 4;
        painter->setPen(paintGridColor);
        painter->drawLine(QPointF(plot.left(), y), QPointF(plot.right(), y));
        painter->setPen(paintTextColor);
        const QString label = QLocale().toString((minimum + range * tick / 4) * magnitude, 'g', 4);
        painter->drawText(QRectF(0, y - 8, plot.left() - 8, 16), Qt::AlignRight | Qt::AlignVCenter, label);
    }
    if (m_values.isEmpty())
    {
        painter->restore();
        return;
    }

    const qreal spacing  = plot.width() / m_values.size();
    const qreal baseline = plot.bottom() + plot.height() * minimum / range;
    auto pointAt         = [&](int index)
    {
        return QPointF(plot.left() + spacing * (index + 0.5),
                       plot.bottom() - plot.height() * (m_values[index].y() / magnitude - minimum) / range);
    };
    const int stride = qMax(1, qCeil(m_values.size() / qMax<qreal>(1, plot.width())));
    QPainterPath path;
    for (int index = 0; index < m_values.size(); index += stride)
    {
        const int end = qMin(m_values.size(), index + stride);
        int lowest    = index;
        int highest   = index;
        for (int candidate = index + 1; candidate < end; ++candidate)
        {
            if (m_values[candidate].y() < m_values[lowest].y())
                lowest = candidate;
            if (m_values[candidate].y() > m_values[highest].y())
                highest = candidate;
        }
        const QPointF point = pointAt(highest);
        if (m_type == Bar)
        {
            const qreal barWidth = qMax<qreal>(1, spacing * stride * 0.6);
            const qreal top      = qMin(pointAt(highest).y(), baseline);
            const qreal bottom   = qMax(pointAt(lowest).y(), baseline);
            painter->fillRect(QRectF(point.x() - barWidth / 2, top, barWidth, bottom - top), paintColor);
        }
        else
        {
            if (index == 0)
                path.moveTo(pointAt(0));
            const int first  = qMin(lowest, highest);
            const int second = qMax(lowest, highest);
            path.lineTo(pointAt(first));
            if (second != first)
                path.lineTo(pointAt(second));
        }
    }
    if (m_type != Bar)
    {
        path.lineTo(pointAt(m_values.size() - 1));
        if (m_type == Area)
        {
            QPainterPath area(path);
            area.lineTo(pointAt(m_values.size() - 1).x(), baseline);
            area.lineTo(pointAt(0).x(), baseline);
            area.closeSubpath();
            QColor fill = paintColor;
            fill.setAlphaF(fill.alphaF() * 0.16);
            painter->fillPath(area, fill);
        }
        painter->setPen(QPen(paintColor, 2));
        painter->drawPath(path);
        if (m_values.size() == 1)
        {
            painter->setBrush(paintColor);
            painter->drawEllipse(pointAt(0), 3, 3);
        }
    }
    painter->setPen(paintTextColor);
    const int labelStride = qMax(1, qCeil(m_values.size() / qMax<qreal>(1, plot.width() / 70)));
    for (int index = 0; index < m_labels.size(); index += labelStride)
        painter->drawText(QRectF(pointAt(index).x() - 35, plot.bottom() + 8, 70, 20),
                          Qt::AlignHCenter | Qt::AlignTop,
                          m_labels[index]);
    painter->restore();
}

void EChart::setType(Type type)
{
    setType(int(type));
}
QSize EChart::sizeHint() const
{
    return QSize(480, 260);
}
void EChart::mousePressEvent(QMouseEvent *event)
{
    const auto plot = QRectF(rect()).adjusted(52, 12, -12, -32);
    if (!isEnabled() || event->button() != Qt::LeftButton || m_values.isEmpty() || !plot.contains(event->pos()))
        return;
    const int point =
        qBound(0, int((event->pos().x() - plot.left()) / plot.width() * m_values.size()), m_values.size() - 1);
    const int index = int(m_values[point].x());
    emit pointClicked(index, m_model[index]);
}
void EChart::refreshColors()
{
    if (!m_colorSet && m_color != ETheme::instance()->primary())
    {
        m_color = ETheme::instance()->primary();
        emit changed();
    }
    const auto tokens = EControlStyle::tokens();
    if (!m_gridColorSet && m_gridColor != tokens.border)
    {
        m_gridColor = tokens.border;
        emit changed();
    }
    if (!m_textColorSet && m_textColor != tokens.textSecondary)
    {
        m_textColor = tokens.textSecondary;
        emit changed();
    }
    update();
}
}
