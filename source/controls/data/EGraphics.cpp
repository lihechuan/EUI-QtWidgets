#include <QPainter>
#include <QSaveFile>
#include <algorithm>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QImageReader>
#include <QRegularExpression>

#include "EGraphics.h"
#include "../effects/EEffects.h"

namespace EUI
{
namespace
{
bool savePng(const QImage &image, const QString &path)
{
    if (image.isNull() || !path.endsWith(".png", Qt::CaseInsensitive))
        return false;
    QSaveFile file(path);
    return file.open(QIODevice::WriteOnly) && image.save(&file, "PNG") && file.commit();
}
}

EImageCropper::EImageCropper(QWidget *parent) : QWidget(parent)
{
    setMouseTracking(true);
    reset();
}
QImage EImageCropper::image() const
{
    return m_image;
}
QSize EImageCropper::sizeHint() const
{
    return QSize(360, 260);
}
QRectF EImageCropper::cropRect() const
{
    return m_area;
}
int EImageCropper::rotationAngle() const
{
    return m_angle;
}
qreal EImageCropper::aspectRatio() const
{
    return m_ratio;
}
void EImageCropper::setImage(const QImage &image)
{
    m_image = image;
    reset();
}
bool EImageCropper::load(const QString &path)
{
    QImageReader reader(path);
    reader.setAutoTransform(true);
    const auto image = reader.read();
    if (image.isNull())
        return false;
    setImage(image);
    return true;
}
void EImageCropper::reset()
{
    m_angle = 0;
    if (!setCrop(QRectF(0, 0, 1, 1)))
    {
        m_ratio = 0;
        setCrop(QRectF(0, 0, 1, 1));
    }
}
void EImageCropper::setAspectRatio(qreal ratio)
{
    if (!qIsFinite(ratio) || ratio < 0)
        return;
    const auto before = m_ratio;
    m_ratio           = ratio;
    if (!setCrop(m_area))
        m_ratio = before;
}
bool EImageCropper::setCrop(const QRectF &area)
{
    if (!area.isValid() || !qIsFinite(area.left()) || !qIsFinite(area.top()) || !qIsFinite(area.width()) ||
        !qIsFinite(area.height()))
        return false;
    const auto width  = qMax(1, m_image.width());
    const auto height = qMax(1, m_image.height());
    qreal w           = qBound(m_image.isNull() ? 0.001 : 1. / width, area.width(), 1.);
    qreal h           = qBound(m_image.isNull() ? 0.001 : 1. / height, area.height(), 1.);
    if (!m_image.isNull() && m_ratio > 0)
    {
        const qreal ratio = m_ratio * height / width;
        w                 = qMin(w, h * ratio);
        h                 = w / ratio;
        if (w * width < 1 || h * height < 1)
            return false;
    }
    const qreal x = area.x() + (qMin(1., area.width()) - w) / 2;
    const qreal y = area.y() + (qMin(1., area.height()) - h) / 2;
    m_area        = QRectF(qBound(0., x, 1. - w), qBound(0., y, 1. - h), w, h);
    update();
    emit cropChanged();
    return true;
}
QRect EImageCropper::sourceRect() const
{
    const int x = qRound(m_area.x() * m_image.width());
    const int y = qRound(m_area.y() * m_image.height());
    return QRect(x, y, qRound(m_area.right() * m_image.width()) - x, qRound(m_area.bottom() * m_image.height()) - y);
}
QImage EImageCropper::cropped() const
{
    const auto rect = sourceRect();
    if (rect.isEmpty() || qint64(rect.width()) * rect.height() > 16777216)
        return {};
    return m_image.copy(rect).transformed(QTransform().rotate(m_angle));
}
bool EImageCropper::exportImage(const QString &path) const
{
    return savePng(cropped(), path);
}
bool EImageCropper::rotate(int degrees)
{
    if (degrees % 90)
        return false;
    m_angle = (m_angle + degrees % 360 + 360) % 360;
    update();
    emit cropChanged();
    return true;
}
bool EImageCropper::zoom(qreal factor)
{
    if (!qIsFinite(factor) || factor <= 0)
        return false;
    QRectF next(QPointF(), m_area.size() / factor);
    next.moveCenter(m_area.center());
    return setCrop(next);
}
QRectF EImageCropper::bounds() const
{
    const auto frame = m_angle % 180 ? size().transposed() : size();
    QSizeF size      = m_image.size();
    if (!size.isEmpty())
        size.scale(frame, Qt::KeepAspectRatio);
    return QRectF(QPointF(-size.width() / 2, -size.height() / 2), size);
}
QTransform EImageCropper::transform() const
{
    QTransform transform;
    transform.translate(width() / 2., height() / 2.);
    transform.rotate(m_angle);
    return transform;
}
QPointF EImageCropper::mapPoint(const QPointF &point) const
{
    const auto frame = bounds();
    if (frame.isEmpty())
        return {};
    const auto pos = transform().inverted().map(point) - frame.topLeft();
    return QPointF(qBound(0., pos.x() / frame.width(), 1.), qBound(0., pos.y() / frame.height(), 1.));
}
void EImageCropper::paintEvent(QPaintEvent *)
{
    if (m_image.isNull())
        return;
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.setWorldTransform(transform());
    const auto frame = bounds();
    painter.drawImage(frame, m_image);
    const QRectF selected(frame.x() + m_area.x() * frame.width(),
                          frame.y() + m_area.y() * frame.height(),
                          m_area.width() * frame.width(),
                          m_area.height() * frame.height());
    QPainterPath mask;
    mask.addRect(frame);
    mask.addRect(selected);
    painter.fillPath(mask, QColor(0, 0, 0, 110));
    painter.setPen(QPen(Qt::white, 2));
    painter.drawRect(selected.adjusted(1, 1, -1, -1));
    painter.setPen(QColor(255, 255, 255, 145));
    for (int i = 1; i < 3; ++i)
    {
        const qreal x = selected.x() + selected.width() * i / 3;
        const qreal y = selected.y() + selected.height() * i / 3;
        painter.drawLine(QPointF(x, selected.top()), QPointF(x, selected.bottom()));
        painter.drawLine(QPointF(selected.left(), y), QPointF(selected.right(), y));
    }
}
void EImageCropper::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || m_image.isNull())
        return;
    m_original = m_area;
    m_origin   = mapPoint(event->pos());
    m_moving   = m_area.contains(m_origin) && !(event->modifiers() & Qt::ShiftModifier) && m_area != QRectF(0, 0, 1, 1);
}
void EImageCropper::mouseMoveEvent(QMouseEvent *event)
{
    const auto point = mapPoint(event->pos());
    if (event->buttons() & Qt::LeftButton)
    {
        if (m_moving)
            setCrop(m_original.translated(point - m_origin));
        else
            setCrop(QRectF(m_origin, point).normalized());
    }
    else
        setCursor(m_area.contains(point) && m_area != QRectF(0, 0, 1, 1) ? Qt::SizeAllCursor : Qt::CrossCursor);
}
void EImageCropper::wheelEvent(QWheelEvent *event)
{
    if (!m_image.isNull() && event->angleDelta().y() != 0)
        zoom(event->angleDelta().y() > 0 ? 1.12 : 1. / 1.12);
    else
        event->ignore();
}

ESignature::ESignature(QWidget *parent) : QWidget(parent)
{
    setCursor(Qt::CrossCursor);
    setMinimumSize(40, 30);
}
QSize ESignature::sizeHint() const
{
    return QSize(360, 160);
}
int ESignature::strokeCount() const
{
    return m_strokes.size();
}
qreal ESignature::penWidth() const
{
    return m_width;
}
QColor ESignature::penColor() const
{
    return m_color;
}
void ESignature::setPenColor(const QColor &color)
{
    if (color.isValid())
    {
        m_color = color;
        update();
    }
}
void ESignature::setPenWidth(qreal width)
{
    if (qIsFinite(width) && width > 0)
    {
        m_width = width;
        update();
    }
}
QPointF ESignature::normalize(qreal x, qreal y) const
{
    return QPointF(qBound(0., x / qMax(1, width()), 1.), qBound(0., y / qMax(1, height()), 1.));
}
bool ESignature::beginStroke(qreal x, qreal y)
{
    if (!isEnabled() || m_drawing || !qIsFinite(x) || !qIsFinite(y))
        return false;
    QPolygonF stroke;
    stroke << normalize(x, y);
    m_strokes.append(stroke);
    m_drawing = true;
    update();
    emit strokesChanged();
    return true;
}
bool ESignature::addPoint(qreal x, qreal y)
{
    if (!isEnabled() || !m_drawing || !qIsFinite(x) || !qIsFinite(y))
        return false;
    const auto point = normalize(x, y);
    if (point != m_strokes.last().last())
        m_strokes.last().append(point);
    update();
    return true;
}
bool ESignature::endStroke()
{
    if (!m_drawing)
        return false;
    m_drawing = false;
    emit strokesChanged();
    return true;
}
bool ESignature::clear()
{
    if (m_strokes.isEmpty())
        return false;
    m_strokes.clear();
    m_drawing = false;
    update();
    emit strokesChanged();
    return true;
}
bool ESignature::undo()
{
    if (m_strokes.isEmpty() || m_drawing)
        return false;
    m_strokes.removeLast();
    update();
    emit strokesChanged();
    return true;
}
void ESignature::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        beginStroke(event->pos().x(), event->pos().y());
}
void ESignature::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton)
        addPoint(event->pos().x(), event->pos().y());
}
void ESignature::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        addPoint(event->pos().x(), event->pos().y());
        endStroke();
    }
}
void ESignature::draw(QPainter &painter) const
{
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(m_color, m_width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    const auto scale = QTransform::fromScale(width(), height());
    for (const auto &stroke : m_strokes)
    {
        if (stroke.size() == 1)
            painter.drawPoint(scale.map(stroke.first()));
        else
            painter.drawPolyline(scale.map(stroke));
    }
}
void ESignature::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), Qt::white);
    draw(painter);
}
QImage ESignature::image() const
{
    if (qint64(width()) * height() > 16777216 || size().isEmpty())
        return {};
    QImage result(size(), QImage::Format_ARGB32_Premultiplied);
    result.fill(Qt::transparent);
    QPainter painter(&result);
    draw(painter);
    painter.end();
    return result;
}
bool ESignature::exportImage(const QString &path) const
{
    return !m_strokes.isEmpty() && savePng(image(), path);
}

EBarcode::EBarcode(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
}
bool EBarcode::valid() const
{
    return !m_digits.isEmpty();
}
QString EBarcode::value() const
{
    return m_value;
}
QString EBarcode::digits() const
{
    return m_digits;
}
int EBarcode::moduleWidth() const
{
    return m_module;
}
void EBarcode::setModuleWidth(int width)
{
    m_module = qBound(1, width, 32);
    updateGeometry();
    update();
}
void EBarcode::setBarHeight(int height)
{
    m_height = qBound(1, height, 4096);
    updateGeometry();
    update();
}
void EBarcode::setQuietZone(int modules)
{
    m_margin = qBound(11, modules, 128);
    updateGeometry();
    update();
}
void EBarcode::setShowText(bool show)
{
    m_showText = show;
    updateGeometry();
    update();
}
QString EBarcode::format() const
{
    return m_format;
}
void EBarcode::setFormat(const QString &format)
{
    if (format == m_format)
        return;
    m_format = format;
    setValue(m_value);
    updateGeometry();
}
void EBarcode::setValue(const QString &value)
{
    m_value = value;
    m_digits.clear();
    const int length = m_format == "EAN-13" ? 13 : m_format == "EAN-8" ? 8 : m_format == "UPC-A" ? 12 : 0;
    static const QRegularExpression code("^[0-9]+\\z");
    if (length && (value.size() == length - 1 || value.size() == length) && code.match(value).hasMatch())
    {
        int sum = 0;
        for (int i = 0; i < length - 1; ++i)
            sum += value.at(i).digitValue() * ((length - i) % 2 ? 1 : 3);
        const auto digits = value.left(length - 1) + QString::number((10 - sum % 10) % 10);
        if (value.size() == length - 1 || value == digits)
            m_digits = digits;
    }
    setAccessibleName(valid() ? m_digits : EConfigProvider::textFor(this, "BarcodeInvalid"));
    update();
}
QString EBarcode::modules() const
{
    if (!valid())
        return {};
    static const QStringList left = {
        "0001101", "0011001", "0010011", "0111101", "0100011", "0110001", "0101111", "0111011", "0110111", "0001011"};
    static const QStringList parity = {
        "LLLLLL", "LLGLGG", "LLGGLG", "LLGGGL", "LGLLGG", "LGGLLG", "LGGGLL", "LGLGLG", "LGLGGL", "LGGLGL"};
    const auto code      = m_format == "UPC-A" ? "0" + m_digits : m_digits;
    const bool shortCode = m_format == "EAN-8";
    const int first      = shortCode ? 0 : 1;
    const int half       = shortCode ? 4 : 6;
    const auto sequence  = shortCode ? QStringLiteral("LLLL") : parity.at(code.at(0).digitValue());
    QString bits         = "101";
    for (int i = 0; i < 2 * half; ++i)
    {
        if (i == half)
            bits += "01010";
        auto part = left.at(code.at(first + i).digitValue());
        if (i >= half || sequence.at(i) == 'G')
        {
            for (int n = 0; n < part.size(); ++n)
                part[n] = part.at(n) == '1' ? '0' : '1';
            if (i < half)
                std::reverse(part.begin(), part.end());
        }
        bits += part;
    }
    return bits + "101";
}
QSize EBarcode::sizeHint() const
{
    return QSize(((m_format == "EAN-8" ? 67 : 95) + 2 * m_margin) * m_module, m_height + (m_showText ? 30 : 8));
}
QImage EBarcode::image() const
{
    const auto target = sizeHint();
    if (!valid() || qint64(target.width()) * target.height() > 16777216)
        return {};
    QImage image(target, QImage::Format_RGB32);
    image.fill(Qt::white);
    QPainter painter(&image);
    const auto bits = modules();
    for (int i = 0; i < bits.size(); ++i)
    {
        if (bits.at(i) != '1')
            continue;
        const bool longer = m_showText && (i < 3 || i >= bits.size() - 3 || qAbs(i - bits.size() / 2) <= 2);
        painter.fillRect((m_margin + i) * m_module, 4, m_module, m_height + (longer ? 6 : 0), Qt::black);
    }
    if (m_showText)
    {
        auto face = font();
        face.setPixelSize(14);
        painter.setFont(face);
        painter.setPen(Qt::black);
        painter.drawText(QRect(0, m_height + 10, target.width(), 20), Qt::AlignCenter, m_digits);
    }
    painter.end();
    return image;
}
void EBarcode::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    if (!valid())
    {
        painter.drawText(rect(), Qt::AlignCenter, EConfigProvider::textFor(this, "BarcodeInvalid"));
        return;
    }
    const auto code = image();
    painter.drawImage(QPoint((width() - code.width()) / 2, (height() - code.height()) / 2), code);
}
bool EBarcode::exportImage(const QString &path) const
{
    return savePng(image(), path);
}
}
