#include <cmath>
#include <QtMath>
#include <QPainter>
#include <QJsonValue>
#include <QPainterPath>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
qreal meterNumber(const QVariant &value)
{
    if (value.isNull())
        return 0;
    if (value.userType() == QMetaType::QVariantList)
    {
        QStringList parts;
        for (const auto &item : value.toList())
            parts.append(item.toString());
        return meterNumber(parts.join(','));
    }
    if (value.userType() != QMetaType::QString)
    {
        bool valid        = false;
        const auto number = value.toDouble(&valid);
        return valid ? number : qQNaN();
    }
    const auto text = value.toString().trimmed();
    if (text.isEmpty())
        return 0;
    bool valid        = false;
    const auto number = text.startsWith("0x", Qt::CaseInsensitive)   ? text.mid(2).toULongLong(&valid, 16)
                        : text.startsWith("0b", Qt::CaseInsensitive) ? text.mid(2).toULongLong(&valid, 2)
                        : text.startsWith("0o", Qt::CaseInsensitive) ? text.mid(2).toULongLong(&valid, 8)
                                                                     : text.toDouble(&valid);
    return valid ? number : qQNaN();
}
QString meterLabel(const QVariant &value)
{
    const auto json   = QJsonValue::fromVariant(value);
    const bool truthy = json.isString()   ? !json.toString().isEmpty()
                        : json.isBool()   ? json.toBool()
                        : json.isDouble() ? json.toDouble() != 0
                                          : json.isArray() || json.isObject();
    return truthy ? value.toString() : QString();
}
QColor meterColor(const QVariantMap &item, int index)
{
    const QColor color(item.value("color").toString());
    const EStyle styles[]{EStyle::Primary, EStyle::Success, EStyle::Warning, EStyle::Info};
    return color.isValid() ? color : EControlStyle::seed(int(styles[index % 4]));
}
QSize meterText(
    QPainter *painter, const QString &value, const QFont &font, const QColor &color = {}, const QPointF &position = {})
{
    if (value.isEmpty())
        return QSize(0, 0);
    EText text;
    text.setText(value);
    text.setFont(font);
    const auto size = text.sizeHint();
    if (painter && !value.isEmpty())
    {
        text.setColor(color);
        text.setContentsMargins(4, 0, 4, 0);
        text.resize(size + QSize(8, 0));
        painter->save();
        painter->translate(position - QPointF(4, 0));
        text.render(painter, QPoint(), QRegion(), QWidget::DrawChildren);
        painter->restore();
    }
    return size;
}
}
EMeterGroup::EMeterGroup(QWidget *parent) : QWidget(parent)
{
    auto textFont = font();
    textFont.setPixelSize(14);
    setFont(textFont);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    connect(ETheme::instance(), &ETheme::changed, this, &EMeterGroup::refresh);
}
qreal EMeterGroup::maximum() const
{
    return m_maximum;
}
bool EMeterGroup::circular() const
{
    return m_circular;
}
bool EMeterGroup::vertical() const
{
    return m_vertical;
}
QVariantList EMeterGroup::values() const
{
    return m_values;
}
qreal EMeterGroup::total() const
{
    qreal result = 0;
    for (const auto &raw : m_items)
        result += meterNumber(raw.toMap().value("value"));
    return result;
}
qreal EMeterGroup::fractionAt(int index) const
{
    if (!std::isfinite(m_maximum) || m_maximum <= 0 || index < 0 || index >= m_items.size())
        return 0;
    qreal preceding = 0;
    for (int position = 0; position < index; ++position)
        preceding += meterNumber(m_items[position].toMap().value("value"));
    return qMax(qreal(0), qMin(meterNumber(m_items[index].toMap().value("value")), m_maximum - preceding)) / m_maximum;
}
void EMeterGroup::setMaximum(qreal maximum)
{
    m_maximum = maximum;
    refresh();
}
void EMeterGroup::setBarSize(int size)
{
    m_barSize = size;
    refresh();
}
void EMeterGroup::setDiameter(int diameter)
{
    m_diameter = diameter;
    refresh();
}
void EMeterGroup::setVertical(bool vertical)
{
    m_vertical = vertical;
    refresh();
}
void EMeterGroup::setCircular(bool circular)
{
    m_circular = circular;
    refresh();
}
void EMeterGroup::setLabelsOnTop(bool onTop)
{
    m_labelsOnTop = onTop;
    refresh();
}
bool EMeterGroup::setValues(const QVariantList &values)
{
    m_values = values;
    m_items.clear();
    for (const auto &raw : values)
    {
        const auto item   = raw.toMap();
        const qreal value = meterNumber(item.value("value"));
        if (raw.userType() == QMetaType::QVariantMap && item.contains("value") && std::isfinite(value) && value >= 0)
            m_items.append(raw);
    }
    refresh();
    return true;
}
QVariantList EMeterGroup::items() const
{
    return m_items;
}
int EMeterGroup::barSize() const
{
    return m_barSize;
}
int EMeterGroup::diameter() const
{
    return m_diameter;
}
bool EMeterGroup::labelsOnTop() const
{
    return m_labelsOnTop;
}
int EMeterGroup::legendHeight(int width) const
{
    auto bold = font();
    bold.setBold(true);
    int x = 0, y = 0, rowHeight = 0;
    for (const auto &raw : m_items)
    {
        const auto item  = raw.toMap();
        const auto label = meterText(nullptr, meterLabel(item.value("label")), font());
        const auto value = meterText(nullptr, item.value("value").toString(), bold);
        const int extent = 10 + (label.width() ? 6 + label.width() : 0) + (value.width() ? 6 + value.width() : 0);
        if (x > 0 && x + extent > width)
        {
            x = 0;
            y += rowHeight + 12;
            rowHeight = 0;
        }
        rowHeight = qMax(rowHeight, qMax(10, qMax(label.height(), value.height())));
        x += extent + 12;
    }
    return y + rowHeight;
}
QSize EMeterGroup::sizeHint() const
{
    const int naturalWidth = m_circular ? qMax(240, m_diameter) : m_vertical ? 240 : 360;
    const int available    = testAttribute(Qt::WA_Resized) ? width() : naturalWidth;
    const int legend       = legendHeight(qMax(0, available - (m_vertical && !m_circular ? m_barSize + 12 : 0)));
    return QSize(naturalWidth,
                 m_circular   ? qMax(0, qMin(available, m_diameter)) + legend + 12
                 : m_vertical ? 180
                              : m_barSize + legend + 12);
}
void EMeterGroup::drawLegend(QPainter &painter, const QRect &rect) const
{
    auto bold = font();
    bold.setBold(true);
    int x = rect.x(), y = rect.y(), rowHeight = 0;
    for (int index = 0; index < m_items.size(); ++index)
    {
        const auto item  = m_items[index].toMap();
        const auto label = meterLabel(item.value("label")), value = item.value("value").toString();
        const auto labelSize = meterText(nullptr, label, font());
        const auto valueSize = meterText(nullptr, value, bold);
        const int extent =
            10 + (labelSize.width() ? 6 + labelSize.width() : 0) + (valueSize.width() ? 6 + valueSize.width() : 0);
        const int height = qMax(10, qMax(labelSize.height(), valueSize.height()));
        if (x > rect.x() && x + extent > rect.right() + 1)
        {
            x = rect.x();
            y += rowHeight + 12;
            rowHeight = 0;
        }
        painter.setPen(Qt::NoPen);
        painter.setBrush(meterColor(item, index));
        const QPointF dotPosition(x, y + qRound(height / 2.) - 5);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        QImage dot(10, 10, QImage::Format_ARGB32_Premultiplied);
        dot.fill(Qt::transparent);
        QPainter mark(&dot);
        mark.setRenderHint(QPainter::Antialiasing);
        mark.setPen(Qt::NoPen);
        mark.setBrush(meterColor(item, index));
        mark.drawRoundedRect(QRectF(0, 0, 10, 10), 5, 5);
        mark.end();
        painter.drawImage(dotPosition, dot);
#else
        painter.drawRoundedRect(QRectF(dotPosition, QSizeF(10, 10)), 5, 5);
#endif
        meterText(&painter, label, font(), EControlStyle::tokens().textSecondary, QPointF(x + 16, y));
        meterText(&painter,
                  value,
                  bold,
                  EControlStyle::tokens().textRegular,
                  QPointF(x + 16 + (labelSize.width() ? 6 + labelSize.width() : 0), y));
        x += extent + 12;
        rowHeight = qMax(rowHeight, height);
    }
}
void EMeterGroup::refresh()
{
    updateGeometry();
    update();
    for (auto *host = parentWidget(); host && qobject_cast<EContainer *>(host); host = host->parentWidget())
        host->update();
}
void EMeterGroup::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    refresh();
}
void EMeterGroup::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    drawContents(painter);
}
void EMeterGroup::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (!isVisibleTo(host))
        return;
    auto *child = static_cast<const QWidget *>(this);
    while (child->parentWidget() != host)
    {
        child = child->parentWidget();
        if (!qobject_cast<const EContainer *>(child) || qobject_cast<const EClip *>(child))
            return;
    }
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    painter.translate(mapTo(host, QPoint()));
    drawContents(painter);
    painter.restore();
}
void EMeterGroup::drawContents(QPainter &painter) const
{
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setFont(font());
    const qreal ratio = painter.device()->devicePixelRatioF();
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    const qreal sampleRatio = 1;
#else
    const qreal sampleRatio = ratio;
#endif
    const int legendWidth = qMax(0, width() - (m_vertical && !m_circular ? m_barSize + 12 : 0));
    const int legend      = legendHeight(legendWidth);
    const int diameter    = qMax(0, qMin(width(), m_diameter));
    const int legendX     = m_vertical && !m_circular ? m_barSize + 12 : 0;
    const int legendY = m_labelsOnTop || m_vertical && !m_circular ? 0 : m_circular ? diameter + 12 : m_barSize + 12;
    drawLegend(painter, QRect(legendX, legendY, legendWidth, legend));
    if (m_circular)
    {
        if (diameter <= 0)
            return;
        const qreal stroke = qMax(qreal(1), qMin(qreal(diameter) / 2, qreal(m_barSize))),
                    radius = qMax(qreal(0), (diameter - stroke - 2) / 2.);
        const qreal x = (width() - diameter) / 2., y = m_labelsOnTop ? legend + 12 : 0;
        QImage ring(qCeil(diameter * ratio), qCeil(diameter * ratio), QImage::Format_ARGB32_Premultiplied);
        ring.setDevicePixelRatio(ratio);
        ring.fill(Qt::transparent);
        QPainter canvas(&ring);
        canvas.setRenderHint(QPainter::Antialiasing);
        const QRectF circle(diameter / 2. - radius, diameter / 2. - radius, radius * 2, radius * 2);
        canvas.setBrush(Qt::NoBrush);
        canvas.setPen(QPen(ETheme::instance()->border(), stroke));
        canvas.drawEllipse(circle);
        qreal start = 90;
        for (int index = 0; index < m_items.size(); ++index)
        {
            const qreal span = fractionAt(index) * 360;
            if (span <= 0)
                continue;
            canvas.setPen(QPen(meterColor(m_items[index].toMap(), index), stroke, Qt::SolidLine, Qt::FlatCap));
            QPainterPath arc;
            arc.arcMoveTo(circle, start);
            arc.arcTo(circle, start, -span);
            canvas.drawPath(arc);
            start -= span;
        }
        canvas.end();
        painter.drawImage(QPointF(x, y), ring);
        if (diameter >= 80)
        {
            auto large = font();
            large.setPixelSize(26);
            large.setWeight(QFont::DemiBold);
            const auto value       = QString::number(std::round(total() * 100) / 100, 'g', 15);
            const auto maximum     = "/ " + (std::isnan(m_maximum)   ? QString("NaN")
                                             : std::isinf(m_maximum) ? QString(m_maximum > 0 ? "Infinity" : "-Infinity")
                                                                     : QString::number(m_maximum, 'g', 15));
            const auto valueSize   = meterText(nullptr, value, large);
            const auto maximumSize = meterText(nullptr, maximum, font());
            const qreal top = y + qRound(diameter / 2.) - qRound((valueSize.height() + maximumSize.height() + 4) / 2.);
            meterText(&painter,
                      value,
                      large,
                      EControlStyle::tokens().textPrimary,
                      QPointF(x + (diameter - valueSize.width()) / 2., top));
            meterText(&painter,
                      maximum,
                      font(),
                      EControlStyle::tokens().textSecondary,
                      QPointF(x + (diameter - maximumSize.width()) / 2., top + valueSize.height() + 4));
        }
        return;
    }
    const QRectF track(0,
                       !m_vertical && m_labelsOnTop ? legend + 12 : 0,
                       m_vertical ? m_barSize : width(),
                       m_vertical ? height() : m_barSize);
    if (track.width() <= 0 || track.height() <= 0)
        return;
    QImage image(qCeil(track.width()), qCeil(track.height()), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter layer(&image);
    layer.fillRect(image.rect(), ETheme::instance()->border());
    qreal preceding = 0;
    for (int index = 0; index < m_items.size(); ++index)
    {
        const qreal fraction = fractionAt(index);
        const QRectF box(m_vertical ? 0 : track.width() * preceding,
                         m_vertical ? track.height() * preceding : 0,
                         m_vertical ? track.width() : track.width() * fraction,
                         m_vertical ? track.height() * fraction : track.height());
        const QRect pixels(qCeil(qRound(box.x() * sampleRatio) / sampleRatio),
                           qCeil(qRound(box.y() * sampleRatio) / sampleRatio),
                           qCeil(box.width()),
                           qCeil(box.height()));
        layer.fillRect(pixels, meterColor(m_items[index].toMap(), index));
        preceding += fraction;
    }
    layer.end();
    QImage result(qCeil(track.width() * ratio), qCeil(track.height() * ratio), QImage::Format_ARGB32_Premultiplied);
    result.setDevicePixelRatio(ratio);
    result.fill(Qt::transparent);
    QPainter composite(&result);
    composite.setRenderHint(QPainter::SmoothPixmapTransform);
    composite.drawImage(QRectF(QPointF(), track.size()), image);
    QImage mask(result.size(), QImage::Format_ARGB32_Premultiplied);
    mask.setDevicePixelRatio(ratio);
    mask.fill(Qt::transparent);
    QPainter shape(&mask);
    shape.setRenderHint(QPainter::Antialiasing);
    shape.setPen(Qt::NoPen);
    shape.setBrush(Qt::white);
    shape.drawRoundedRect(QRectF(QPointF(), track.size()), m_barSize / 2., m_barSize / 2.);
    shape.end();
    composite.setCompositionMode(QPainter::CompositionMode_DestinationIn);
    composite.drawImage(0, 0, mask);
    composite.end();
    painter.drawImage(track.topLeft(), result);
}
}
