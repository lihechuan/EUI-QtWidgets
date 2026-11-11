#include <QPixmap>
#include <QPainter>
#include <QPointer>
#include <stdexcept>

#include "EData.h"
#include "../../style/EControlStyle.h"
#include "../../thirdparty/qrcodegen/qrcodegen.hpp"

namespace EUI
{
EQRCode::EQRCode(QWidget *parent) : QWidget(parent)
{
    m_color = QColor("#141414");
}

bool EQRCode::valid() const
{
    return m_modules > 0;
}
QString EQRCode::text() const
{
    return m_text;
}
int EQRCode::modules() const
{
    return m_modules;
}
QColor EQRCode::color() const
{
    return m_color;
}
int EQRCode::quietZone() const
{
    return m_quietZone;
}
int EQRCode::errorCorrection() const
{
    return m_correction;
}
QColor EQRCode::backgroundColor() const
{
    return m_backgroundColor;
}

bool EQRCode::setText(const QString &text)
{
    const QPointer<EQRCode> guard(this);
    if (m_text != text)
    {
        m_text = text;
        encode();
    }
    return guard && valid();
}

void EQRCode::setColor(const QColor &color)
{
    if (m_color == color)
        return;
    m_color = color;
    update();
    emit changed();
}

void EQRCode::setBackgroundColor(const QColor &color)
{
    if (m_backgroundColor == color)
        return;
    m_backgroundColor = color;
    update();
    emit changed();
}

void EQRCode::setQuietZone(int quietZone)
{
    quietZone = qBound(4, quietZone, 32);
    if (m_quietZone == quietZone)
        return;
    m_quietZone = quietZone;
    update();
    emit changed();
}

void EQRCode::setErrorCorrection(int correction)
{
    correction = qBound(0, correction, 3);
    if (m_correction == correction)
        return;
    m_correction = correction;
    encode();
}

bool EQRCode::moduleAt(int x, int y) const
{
    return x >= 0 && y >= 0 && x < m_modules && y < m_modules && m_matrix.testBit(y * m_modules + x);
}

void EQRCode::encode()
{
    m_modules = 0;
    m_matrix.clear();
    const QByteArray bytes = m_text.toUtf8();
    if (!bytes.isEmpty() && bytes.size() <= 2953)
    {
        try
        {
            const std::vector<std::uint8_t> data(bytes.begin(), bytes.end());
            const auto qr = qrcodegen::QrCode::encodeBinary(data, static_cast<qrcodegen::QrCode::Ecc>(m_correction));
            m_modules     = qr.getSize();
            m_matrix.resize(m_modules * m_modules);
            for (int y = 0; y < m_modules; ++y)
                for (int x = 0; x < m_modules; ++x)
                    m_matrix.setBit(y * m_modules + x, qr.getModule(x, y));
        }
        catch (const std::length_error &)
        {
            m_modules = 0;
        }
    }
    update();
    emit changed();
}

void EQRCode::paint(QPainter *painter, const QRectF &area) const
{
    painter->fillRect(area, m_backgroundColor);
    if (!valid())
        return;
    const int count  = m_modules + m_quietZone * 2;
    const qreal cell = qMin(area.width(), area.height()) / count;
    const QPointF origin(area.x() + (area.width() - cell * count) / 2, area.y() + (area.height() - cell * count) / 2);
    for (int y = 0; y < m_modules; ++y)
    {
        for (int x = 0; x < m_modules; ++x)
        {
            if (moduleAt(x, y))
                painter->fillRect(
                    QRectF(origin.x() + (x + m_quietZone) * cell, origin.y() + (y + m_quietZone) * cell, cell, cell),
                    m_color);
        }
    }
}

QSize EQRCode::sizeHint() const
{
    return QSize(180, 180);
}
QImage EQRCode::image(int size) const
{
    size = qBound(32, size, 4096);
    QImage image(size, size, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter painter(&image);
    paint(&painter, image.rect());
    return image;
}
void EQRCode::paintEvent(QPaintEvent *)
{
    if (size().isEmpty())
        return;
    // Match the painted-item texture size before the scene graph scales it back to logical coordinates.
    QPixmap texture(size() * devicePixelRatioF());
    texture.fill(Qt::transparent);
    QPainter contents(&texture);
    contents.scale(qreal(texture.width()) / width(), qreal(texture.height()) / height());
    paint(&contents, rect());
    contents.end();
    QPainter painter(this);
    EControlStyle::drawPaintedTexture(painter, rect(), texture);
}
}
