#include <cmath>
#include <QtMath>
#include <QPainter>
#include <algorithm>
#include <QPainterPath>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QRegularExpression>
#include <QNetworkAccessManager>
#include <QGraphicsOpacityEffect>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../form/EPickerFormats.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
EAvatar::EAvatar(QWidget *parent) : QLabel(parent)
{
    m_label = new EText(this);
    m_label->setColor(Qt::white);
    m_label->setAlignment(Qt::AlignCenter);
    m_label->setAttribute(Qt::WA_TransparentForMouseEvents);
    auto *opacity = new QGraphicsOpacityEffect(m_label);
    opacity->setOpacity(.5);
    m_label->setGraphicsEffect(opacity);
    setAvatarSize(40);
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
}
bool EAvatar::loaded() const
{
    return !m_image.isNull();
}
bool EAvatar::loading() const
{
    return m_loading;
}
QString EAvatar::alt() const
{
    return m_alt;
}
QString EAvatar::text() const
{
    return m_name;
}
QString EAvatar::shape() const
{
    return m_shape;
}
QString EAvatar::source() const
{
    return m_source;
}
QString EAvatar::srcset() const
{
    return m_srcset;
}
int EAvatar::avatarSize() const
{
    return m_size;
}
int EAvatar::iconSource() const
{
    return m_iconSource;
}
EAvatar::FillMode EAvatar::fillMode() const
{
    return m_fillMode;
}
QString EAvatar::effectiveSource() const
{
    return m_effective;
}
QColor EAvatar::backgroundColor() const
{
    return m_background.isValid() ? m_background : EControlStyle::tokens().textDisabled;
}
void EAvatar::setName(const QString &name)
{
    setText(name);
}
void EAvatar::setText(const QString &text)
{
    if (m_name == text)
        return;
    m_name = text;
    setAccessibleName(m_alt.isEmpty() ? text : m_alt);
    syncContents();
    update();
    emit contentChanged();
}
void EAvatar::setAlt(const QString &alt)
{
    m_alt = alt;
    setAccessibleName(alt.isEmpty() ? m_name : alt);
}
void EAvatar::setSource(const QString &source)
{
    if (m_source == source)
        return;
    m_source = source;
    const QPointer<EAvatar> guard(this);
    reload();
    if (guard)
        emit contentChanged();
}
void EAvatar::setSrcset(const QString &srcset)
{
    m_srcset = srcset;
    reload();
}
void EAvatar::setShape(const QString &shape)
{
    if (shape != "circle" && shape != "square")
        return;
    m_shape = shape;
    syncContents();
    update();
}
void EAvatar::setFillMode(FillMode mode)
{
    if (mode < Stretch || mode > PreserveAspectCrop || m_fillMode == mode)
        return;
    m_fillMode = mode;
    update();
    emit contentChanged();
}
void EAvatar::setAvatarSize(int size)
{
    m_size = qMax(1, size);
    setFixedSize(m_size, m_size);
    QPointer<EAvatar> guard(this);
    reload();
    if (!guard)
        return;
    syncContents();
    updateGeometry();
    update();
}
void EAvatar::setIconSource(int source)
{
    if (m_iconSource == source)
        return;
    m_iconSource = source;
    syncContents();
    update();
    emit contentChanged();
}
void EAvatar::setBackgroundColor(const QColor &color)
{
    if (m_background == color)
        return;
    m_background = color;
    update();
    emit contentChanged();
}
void EAvatar::setFallbackWidget(QWidget *widget)
{
    if ((m_fallback == widget && (widget || !m_fallbackLayer)) || widget == this || widget == m_label ||
        widget == m_fallbackLayer || widget && widget->isAncestorOf(this))
        return;
    const QPointer<EAvatar> guard(this);
    const QPointer<QWidget> replacement(widget);
    const QPointer<QWidget> previous(m_fallbackLayer);
    m_fallback      = widget;
    m_fallbackLayer = nullptr;
    if (widget)
    {
        auto *layer = new QWidget(this);
        layer->setAttribute(Qt::WA_TranslucentBackground);
        auto *opacity = new QGraphicsOpacityEffect(layer);
        opacity->setOpacity(.5);
        layer->setGraphicsEffect(opacity);
        m_fallbackLayer = layer;
        connect(widget, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &EAvatar::syncContents); });
        widget->setParent(layer);
        if (guard && replacement)
            replacement->show();
    }
    if (previous)
        previous->setParent(nullptr);
    delete previous.data();
    if (!guard || m_fallback != replacement)
        return;
    syncContents();
    update();
}
QSize EAvatar::sizeHint() const
{
    return QSize(m_size, m_size);
}
QString EAvatar::sourceForDensity() const
{
    QList<QPair<qreal, QString>> candidates;
    for (const auto &entry : m_srcset.split(','))
    {
        const auto parts = entry.trimmed().split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
        if (parts.isEmpty())
            continue;
        const auto descriptor = parts.size() > 1 ? parts.last() : QString("1x");
        const bool width      = descriptor.endsWith('w');
        QString numeric       = descriptor;
        if (numeric.endsWith('w') || numeric.endsWith('x'))
            numeric.chop(1);
        bool valid          = false;
        const qreal density = numeric.toDouble(&valid) / (width ? qMax(1, m_size) : 1);
        if (valid && std::isfinite(density) && density > 0)
            candidates.append({density, parts.first()});
    }
    if (candidates.isEmpty())
        return m_source;
    std::stable_sort(
        candidates.begin(), candidates.end(), [](const auto &a, const auto &b) { return a.first < b.first; });
    for (const auto &candidate : candidates)
        if (candidate.first >= devicePixelRatioF())
            return candidate.second;
    return candidates.last().second;
}
void EAvatar::reload()
{
    const auto next = sourceForDensity();
    if (next == m_effective)
        return;
    m_effective = next;
    if (m_reply)
    {
        disconnect(m_reply, nullptr, this, nullptr);
        m_reply->abort();
        m_reply->deleteLater();
        m_reply = nullptr;
    }
    const bool wasLoaded = loaded(), wasLoading = m_loading;
    bool failed = false;
    m_image     = QPixmap();
    m_loading   = false;
    const QUrl url(next);
    if (url.scheme() == "http" || url.scheme() == "https")
    {
        if (!m_network)
            m_network = new QNetworkAccessManager(this);
        QNetworkRequest request(url);
        request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
        m_reply     = m_network->get(request);
        m_loading   = true;
        auto *reply = m_reply.data();
        connect(reply,
                &QNetworkReply::finished,
                this,
                [this, reply, next]
                {
                    if (m_reply != reply || m_effective != next)
                    {
                        reply->deleteLater();
                        return;
                    }
                    const bool valid =
                        reply->error() == QNetworkReply::NoError && m_image.loadFromData(reply->readAll());
                    m_reply   = nullptr;
                    m_loading = false;
                    reply->deleteLater();
                    syncContents();
                    update();
                    QPointer<EAvatar> guard(this);
                    emit loadingChanged(false);
                    if (!guard || m_effective != next || m_loading)
                        return;
                    if (valid)
                        emit loadedChanged(true);
                    else
                        emit loadError();
                });
    }
    else if (url.scheme() == "data")
    {
        const int separator = next.indexOf(',');
        const auto payload  = next.mid(separator + 1).toLatin1();
        const bool base64   = next.left(separator).endsWith(";base64", Qt::CaseInsensitive);
        if (separator < 0 ||
            !m_image.loadFromData(base64 ? QByteArray::fromBase64(payload) : QByteArray::fromPercentEncoding(payload)))
            failed = true;
    }
    else if (!next.isEmpty())
    {
        QString path = next;
        if (url.isLocalFile())
            path = url.toLocalFile();
        else if (path.startsWith("qrc:/"))
            path = ":" + path.mid(4);
        failed = !m_image.load(path);
    }
    syncContents();
    update();
    QPointer<EAvatar> guard(this);
    if (wasLoaded != loaded())
        emit loadedChanged(loaded());
    if (!guard || m_effective != next)
        return;
    if (wasLoading != m_loading)
        emit loadingChanged(m_loading);
    if (guard && m_effective == next && failed)
        emit loadError();
}
void EAvatar::syncContents()
{
    if (m_label)
    {
        QFont label = EControlStyle::font(1, true);
        label.setPixelSize(qMax(12, qRound(m_size * .4)));
        m_label->setFont(label);
        m_label->setText(m_name.isEmpty() ? QString(QChar(0x25cf)) : m_name);
        m_label->setGeometry(rect());
        // An active effect at full opacity can misplace children when a parent renders into a QImage.
        if (auto *opacity = qobject_cast<QGraphicsOpacityEffect *>(m_label->graphicsEffect()))
            opacity->setEnabled(!isEnabled());
        m_label->setVisible(!loaded() && !m_fallback && !m_iconSource);
    }
    const QPointer<EAvatar> guard(this);
    const QPointer<QWidget> layer(m_fallbackLayer);
    const QPointer<QWidget> content(m_fallback);
    if (!layer)
        return;
    layer->setGeometry(rect());
    if (content)
        content->setGeometry(layer->rect());
    if (!guard || !layer || m_fallbackLayer != layer)
        return;
    if (auto *opacity = qobject_cast<QGraphicsOpacityEffect *>(layer->graphicsEffect()))
        opacity->setEnabled(!isEnabled());
    layer->setVisible(m_fallback && !loaded());
}
bool EAvatar::event(QEvent *event)
{
    const bool result = QLabel::event(event);
    if (event->type() == QEvent::ScreenChangeInternal)
        reload();
    if (event->type() == QEvent::Resize || event->type() == QEvent::EnabledChange)
        syncContents();
    return result;
}
void EAvatar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setOpacity(isEnabled() ? 1 : .5);
    const qreal radius = m_shape == "square" ? 4 : width() / 2.;
    EControlStyle::drawSurface(
        p, rect(), radius, m_background.isValid() ? m_background : EControlStyle::tokens().textDisabled);
    if (!m_image.isNull())
    {
        QImage layer(size() * devicePixelRatioF(), QImage::Format_ARGB32_Premultiplied);
        layer.setDevicePixelRatio(devicePixelRatioF());
        layer.fill(Qt::transparent);
        QPainter imagePainter(&layer);
        imagePainter.setRenderHint(QPainter::Antialiasing);
        QPainterPath clip;
        if (m_shape == "circle")
        {
            clip.arcMoveTo(QRectF(rect()), 0);
            clip.arcTo(QRectF(rect()), 0, 360);
            clip.closeSubpath();
        }
        else
            clip.addRoundedRect(rect(), radius, radius);
        imagePainter.setClipPath(clip);
        QSizeF target(size());
        if (m_fillMode != Stretch)
        {
            const qreal decodeScale = qMax(qreal(width()) / m_image.width(), qreal(height()) / m_image.height());
            const QSize sourceSize(qRound(m_image.width() * decodeScale), qRound(m_image.height() * decodeScale));
            const qreal horizontal = qreal(width()) / sourceSize.width();
            const qreal vertical   = qreal(height()) / sourceSize.height();
            const qreal factor =
                m_fillMode == PreserveAspectFit ? qMin(horizontal, vertical) : qMax(horizontal, vertical);
            target = QSizeF(sourceSize) * factor;
        }
        const auto image = m_image.toImage().scaled(QSize(int(target.width()), int(target.height())));
        imagePainter.drawImage(int((width() - target.width()) / 2.), int((height() - target.height()) / 2.), image);
        imagePainter.end();
        p.drawImage(QPoint(), layer);
    }
    else if (m_fallback)
    {
    }
    else if (m_iconSource)
    {
        const int iconSize = int(m_size * .55);
        QFont glyphFont("EIcons");
        glyphFont.setWeight(QFont::Normal);
        glyphFont.setPixelSize(iconSize);
        const auto hint = EControlStyle::textSize(QString(QChar(m_iconSource)), glyphFont);
        const QRectF box(qRound(width() / 2.) - qRound(hint.width() / 2.),
                         qRound(height() / 2.) - qRound(hint.height() / 2.),
                         hint.width(),
                         hint.height());
        EControlStyle::drawIcon(p, box, m_iconSource, Qt::white, iconSize);
    }
}
}
