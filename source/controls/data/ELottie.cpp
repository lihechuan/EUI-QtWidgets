#include <QFile>
#include <QHash>
#include <cmath>
#include <QPainter>
#include <QJsonArray>
#include <QJsonDocument>

#include "EGraphics.h"
#include "../effects/EEffects.h"

namespace EUI
{
namespace
{
bool validPoints(const QJsonValue &value)
{
    if (!value.isArray())
        return false;
    const auto points = value.toArray();
    for (const auto &entry : points)
    {
        const auto point = entry.toArray();
        if (point.size() < 2 || !point.at(0).isDouble() || !point.at(1).isDouble())
            return false;
    }
    return true;
}

bool validPath(const QJsonObject &property)
{
    const auto path = property.value("k").toObject();
    return !property.value("a").toVariant().toBool() && validPoints(path.value("v")) &&
           (!path.contains("i") || validPoints(path.value("i"))) &&
           (!path.contains("o") || validPoints(path.value("o")));
}

bool validMask(const QJsonObject &layer)
{
    const auto masks = layer.value("masksProperties");
    if (masks.isUndefined() || (masks.isArray() && masks.toArray().isEmpty()))
        return !layer.value("hasMask").toVariant().toBool();
    if (!masks.isArray() || masks.toArray().size() != 1)
        return false;
    const auto mask  = masks.toArray().first().toObject();
    const auto path  = mask.value("pt").toObject();
    const auto shape = path.value("k").toObject();
    return mask.value("mode") == "a" && !mask.value("inv").toVariant().toBool() &&
           (!mask.contains("o") || mask.value("o").toObject().value("k") == QJsonValue(100)) &&
           (!mask.contains("x") || mask.value("x").toObject().value("k") == QJsonValue(0)) && validPath(path) &&
           shape.value("c").toBool() && shape.value("v").toArray().size() >= 3;
}

bool validShapes(const QJsonValue &items, int depth)
{
    if (!items.isArray() || depth > 24)
        return false;
    const auto list = items.toArray();
    for (const auto &value : list)
    {
        const auto shape = value.toObject();
        const auto type  = shape.value("ty").toString();
        if (type == "gr")
        {
            if (!validShapes(shape.value("it"), depth + 1))
                return false;
        }
        else if (type == "sh")
        {
            const auto path = shape.value("ks").toObject();
            if (!validPath(path))
                return false;
        }
        else if (type != "tr" && type != "rc" && type != "el" && type != "fl" && type != "st")
            return false;
    }
    return true;
}

qreal coord(const QJsonValue &value, int i = 0, qreal fallback = 0)
{
    if (value.isArray())
    {
        const auto array = value.toArray();
        return array.isEmpty() ? fallback : array.at(i < array.size() ? i : 0).toDouble(fallback);
    }
    return value.toDouble(fallback);
}

qreal cubic(qreal t, qreal x, qreal y)
{
    const auto s = 1. - t;
    return 3 * s * s * t * x + 3 * s * t * t * y + t * t * t;
}
qreal sample(const QJsonObject &properties, const QString &key, qreal time, int i = 0, qreal fallback = 0)
{
    const auto keys   = properties.value(key).toObject().value("k");
    const auto frames = keys.toArray();
    if (frames.isEmpty() || !frames.first().toObject().contains("t"))
        return coord(keys, i, fallback);
    int index = 0;
    while (index + 1 < frames.size() && frames.at(index + 1).toObject().value("t").toDouble() <= time)
        ++index;
    const auto a     = frames.at(index).toObject();
    const auto b     = index + 1 < frames.size() ? frames.at(index + 1).toObject() : QJsonObject();
    const auto prev  = index > 0 ? frames.at(index - 1).toObject() : QJsonObject();
    const auto start = coord(a.contains("s")      ? a.value("s")
                             : prev.contains("e") ? prev.value("e")
                                                  : prev.value("s"),
                             i,
                             fallback);
    const auto t        = a.value("t").toDouble();
    const auto duration = b.value("t").toDouble() - t;
    if (b.isEmpty() || time <= t || duration <= 0 || a.value("h").toInt())
        return start;
    const auto end = coord(b.contains("s") ? b.value("s") : a.value("e"), i, start);
    qreal ratio    = (time - t) / duration;
    const auto out = a.value("o").toObject();
    const auto in  = a.value("i").toObject();
    if (!out.isEmpty() && !in.isEmpty())
    {
        qreal low = 0, high = 1;
        for (int n = 0; n < 12; ++n)
        {
            const auto middle = (low + high) * .5;
            if (cubic(middle, coord(out.value("x"), i), coord(in.value("x"), i)) < ratio)
                low = middle;
            else
                high = middle;
        }
        ratio = cubic((low + high) * .5, coord(out.value("y"), i), coord(in.value("y"), i));
    }
    return start + (end - start) * ratio;
}

QPointF point(const QJsonValue &pair)
{
    return QPointF(coord(pair), coord(pair, 1));
}
QColor color(const QJsonObject &style, qreal time)
{
    return QColor::fromRgbF(qBound(0., sample(style, "c", time), 1.),
                            qBound(0., sample(style, "c", time, 1), 1.),
                            qBound(0., sample(style, "c", time, 2), 1.),
                            qBound(0., sample(style, "o", time, 0, 100) / 100, 1.));
}
void applyTransform(QPainter &painter, const QJsonObject &properties, qreal time, bool parentLayer = false)
{
    painter.translate(sample(properties, "p", time), sample(properties, "p", time, 1));
    painter.rotate(sample(properties, "r", time));
    painter.scale(sample(properties, "s", time, 0, 100) / 100, sample(properties, "s", time, 1, 100) / 100);
    painter.translate(-sample(properties, "a", time), -sample(properties, "a", time, 1));
    if (!parentLayer)
        painter.setOpacity(qBound(0., painter.opacity() * sample(properties, "o", time, 0, 100) / 100, 1.));
}
QPainterPath bezierPath(const QJsonObject &geometry)
{
    QPainterPath path;
    const auto points = geometry.value("v").toArray();
    const auto out    = geometry.value("o").toArray();
    const auto in     = geometry.value("i").toArray();
    const bool closed = geometry.value("c").toBool();
    if (points.isEmpty())
        return path;
    path.moveTo(point(points.first()));
    for (int i = 1; i < points.size() + (closed ? 1 : 0); ++i)
    {
        const int j  = i % points.size();
        const auto a = point(points.at(i - 1));
        const auto b = point(points.at(j));
        path.cubicTo(a + (i <= out.size() ? point(out.at(i - 1)) : QPointF()),
                     b + (j < in.size() ? point(in.at(j)) : QPointF()),
                     b);
    }
    if (closed)
        path.closeSubpath();
    return path;
}
QPainterPath shapePath(const QJsonObject &shape, qreal time)
{
    if (shape.value("ty") == "sh")
        return bezierPath(shape.value("ks").toObject().value("k").toObject());
    QPainterPath path;
    const auto w = sample(shape, "s", time);
    const auto h = sample(shape, "s", time, 1);
    const QRectF rect(sample(shape, "p", time) - w * .5, sample(shape, "p", time, 1) - h * .5, w, h);
    const auto r = sample(shape, "r", time);
    if (shape.value("ty") == "el")
        path.addEllipse(rect);
    else
        path.addRoundedRect(rect, r, r);
    return path;
}
void renderShapes(
    QPainter &painter, const QJsonArray &shapes, qreal time, QBrush fill = Qt::NoBrush, QPen stroke = Qt::NoPen)
{
    painter.save();
    for (int i = shapes.size() - 1; i >= 0; --i)
    {
        const auto item = shapes.at(i).toObject();
        if (item.value("hd").toBool())
            continue;
        const auto type = item.value("ty").toString();
        if (type == "tr")
            applyTransform(painter, item, time);
        else if (type == "fl")
            fill = color(item, time);
        else if (type == "st")
            stroke = QPen(color(item, time), sample(item, "w", time, 0, 1));
        else if (type == "gr")
            renderShapes(painter, item.value("it").toArray(), time, fill, stroke);
        else
        {
            painter.setBrush(fill);
            painter.setPen(stroke);
            painter.drawPath(shapePath(item, time));
        }
    }
    painter.restore();
}
}

ELottie::ELottie(QWidget *parent) : QWidget(parent)
{
    m_timer.setInterval(16);
    connect(&m_timer, &QTimer::timeout, this, &ELottie::advance);
}
bool ELottie::ready() const
{
    return !m_document.isEmpty();
}
bool ELottie::playing() const
{
    return m_timer.isActive();
}
bool ELottie::autoPlay() const
{
    return m_auto;
}
void ELottie::setAutoPlay(bool enabled)
{
    m_auto = enabled;
}
int ELottie::loops() const
{
    return m_loops;
}
void ELottie::setLoops(int loops)
{
    m_loops = qMax(-1, loops);
    if (!loops)
        pause();
}
qreal ELottie::speed() const
{
    return m_speed;
}
void ELottie::setSpeed(qreal speed)
{
    if (qIsFinite(speed) && speed >= 0)
        m_speed = speed;
    if (!m_speed)
        pause();
}
qreal ELottie::progress() const
{
    return m_progress;
}
QString ELottie::errorString() const
{
    return m_error;
}
QSize ELottie::sizeHint() const
{
    return QSize(220, 160);
}
qreal ELottie::duration() const
{
    return ready() ? (m_document.value("op").toDouble() - m_document.value("ip").toDouble()) * 1000. /
                         m_document.value("fr").toDouble()
                   : 0;
}
qreal ELottie::frame() const
{
    const auto start = m_document.value("ip").toDouble();
    return start + qMin(1. - 1.e-9, m_progress) * (m_document.value("op").toDouble() - start);
}
bool ELottie::load(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly) || file.size() > 16 * 1024 * 1024)
        return reject("LottieInvalid");
    return setAnimationData(file.readAll());
}
bool ELottie::reject(const QString &key)
{
    m_document = {};
    m_parents.clear();
    m_error = EConfigProvider::textFor(this, key);
    stop();
    emit failed(m_error);
    return false;
}
bool ELottie::setAnimationData(const QByteArray &json)
{
    const auto object = QJsonDocument::fromJson(json).object();
    const auto layers = object.value("layers").toArray();
    if (layers.isEmpty() || object.value("w").toInt() <= 0 || object.value("h").toInt() <= 0 ||
        !object.value("ip").isDouble() || !object.value("op").isDouble() ||
        object.value("op").toDouble() <= object.value("ip").toDouble() || object.value("fr").toDouble() <= 0)
        return reject("LottieInvalid");
    QHash<int, int> byId;
    for (int i = 0; i < layers.size(); ++i)
    {
        const auto layer = layers.at(i).toObject();
        const int type   = layer.value("ty").toInt();
        if ((type != 1 && type != 3 && type != 4) || layer.value("tt").toInt() || layer.value("ddd").toInt() ||
            !layer.value("ef").toArray().isEmpty() || !validMask(layer) ||
            (type == 4 && !validShapes(layer.value("shapes"), 0)))
            return reject("LottieUnsupported");
        if (layer.contains("ind"))
        {
            const auto id = layer.value("ind");
            if (id != QJsonValue(id.toInt()) || byId.contains(id.toInt()))
                return reject("LottieInvalid");
            byId.insert(id.toInt(), i);
        }
    }
    m_parents.clear();
    for (int i = 0; i < layers.size(); ++i)
    {
        QVector<int> chain;
        auto link = layers.at(i).toObject();
        while (link.contains("parent"))
        {
            const auto id   = link.value("parent");
            const int index = byId.value(id.toInt(), -1);
            if (id != QJsonValue(id.toInt()) || index < 0 || i == index || chain.contains(index) || chain.size() >= 32)
                return reject("LottieInvalid");
            chain.prepend(index);
            link = layers.at(index).toObject();
        }
        m_parents.append(chain);
    }
    m_document = object;
    if (!qIsFinite(duration()) || duration() <= 0)
        return reject("LottieInvalid");
    m_error.clear();
    stop();
    if (m_auto)
        play();
    return true;
}
bool ELottie::seek(qreal progress)
{
    if (!ready() || !qIsFinite(progress) || progress < 0 || progress > 1)
        return false;
    m_clock.start();
    m_progress = progress;
    update();
    emit progressChanged();
    return true;
}
void ELottie::pause()
{
    m_timer.stop();
}
void ELottie::stop()
{
    pause();
    m_loop     = 0;
    m_progress = 0;
    update();
    emit progressChanged();
}
bool ELottie::play()
{
    if (!ready() || !isEnabled() || m_speed <= 0 || !m_loops)
        return false;
    if (m_progress >= 1)
        stop();
    m_clock.start();
    m_timer.start();
    return true;
}
void ELottie::advance()
{
    if (!isEnabled() || !ready())
    {
        pause();
        return;
    }
    const auto next = m_progress + m_clock.restart() * m_speed / duration();
    if (!qIsFinite(next))
    {
        pause();
        return;
    }
    const bool done = m_loops > 0 && next >= m_loops - m_loop;
    if (done)
    {
        m_progress = 1;
        pause();
    }
    else
    {
        if (m_loops > 0)
            m_loop += int(next);
        m_progress = std::fmod(next, 1.);
    }
    update();
    emit progressChanged();
    if (done)
        emit finished();
}
void ELottie::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    if (!ready())
    {
        painter.drawText(rect(), Qt::AlignCenter | Qt::TextWordWrap, m_error);
        return;
    }
    const auto w     = m_document.value("w").toDouble();
    const auto h     = m_document.value("h").toDouble();
    const auto scale = qMin(width() / w, height() / h);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.translate((width() - scale * w) / 2, (height() - scale * h) / 2);
    painter.scale(scale, scale);
    painter.setClipRect(QRectF(0, 0, w, h));
    const auto layers = m_document.value("layers").toArray();
    const auto time   = frame();
    for (int i = layers.size() - 1; i >= 0; --i)
    {
        const auto layer = layers.at(i).toObject();
        if (layer.value("ty").toInt() == 3 || layer.value("hd").toBool() || time < layer.value("ip").toDouble(time) ||
            time >= layer.value("op").toDouble(time + 1))
            continue;
        painter.save();
        for (const auto ancestor : m_parents.at(i))
            applyTransform(painter, layers.at(ancestor).toObject().value("ks").toObject(), time, true);
        applyTransform(painter, layer.value("ks").toObject(), time);
        const auto masks = layer.value("masksProperties").toArray();
        if (!masks.isEmpty())
        {
            const auto path = masks.first().toObject().value("pt").toObject().value("k").toObject();
            painter.setClipPath(bezierPath(path), Qt::IntersectClip);
        }
        if (layer.value("ty").toInt() == 1)
            painter.fillRect(QRectF(0, 0, layer.value("sw").toDouble(), layer.value("sh").toDouble()),
                             QColor(layer.value("sc").toString()));
        else
            renderShapes(painter, layer.value("shapes").toArray(), time);
        painter.restore();
    }
}
}
