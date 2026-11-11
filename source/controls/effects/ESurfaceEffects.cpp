#include <QEvent>
#include <QTimer>
#include <QtMath>
#include <QPixmap>
#include <QThread>
#include <QPainter>
#include <QRunnable>
#include <QThreadPool>
#include <QApplication>
#include <QPainterPath>
#include <QResizeEvent>

#include "EEffects.h"
#include "../data/EData.h"
#include "EEffectImages.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class AcrylicBlurTask : public QObject, public QRunnable
{
    Q_OBJECT

public:
    AcrylicBlurTask(const QImage &image, int radius, quint64 revision);

    void run() override;

signals:
    void finished(quint64 revision, const QImage &image);

private:
    int m_radius;
    QImage m_image;
    quint64 m_revision;
};
AcrylicBlurTask::AcrylicBlurTask(const QImage &image, int radius, quint64 revision)
    : m_radius(radius), m_image(image), m_revision(revision)
{
    moveToThread(nullptr);
}
void AcrylicBlurTask::run()
{
    moveToThread(QThread::currentThread());
    emit finished(m_revision, EffectImages::blur(m_image, m_radius));
}
}
class EAcrylic::State
{
public:
    QImage image;
    QImage noise;
    QRect region;
    QTimer timer;
    qreal radius = 8;
    QColor tintColor;
    bool dirty        = true;
    bool live         = false;
    int blurRadius    = 32;
    bool pending      = false;
    quint64 revision  = 0;
    bool working      = false;
    bool capturing    = false;
    qreal tintOpacity = .7;
    QPointer<QWidget> source;
    qreal noiseOpacity = .025;
    QMetaObject::Connection destruction;
};
EAcrylic::EAcrylic(QWidget *parent) : EContainer(parent), m_state(new State)
{
    m_state->noise = QImage(64, 64, QImage::Format_ARGB32_Premultiplied);
    quint32 seed   = 1;
    for (int y = 0; y < 64; ++y)
    {
        auto *row = reinterpret_cast<QRgb *>(m_state->noise.scanLine(y));
        for (int x = 0; x < 64; ++x)
        {
            seed            = seed * 1664525 + 1013904223;
            const int value = seed >> 24;
            row[x]          = qRgb(value, value, value);
        }
    }
    m_state->timer.setInterval(33);
    connect(&m_state->timer, &QTimer::timeout, this, &EAcrylic::capture);
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this, previous = ETheme::instance()->surface()]() mutable
            {
                const auto current = ETheme::instance()->surface();
                if (current == previous)
                    return;
                previous = current;
                if (!m_state->tintColor.isValid())
                {
                    refresh();
                    emit changed();
                }
            });
    setAttribute(Qt::WA_NoSystemBackground);
    if (qApp)
        qApp->installEventFilter(this);
}
EAcrylic::~EAcrylic()
{
    if (qApp)
        qApp->removeEventFilter(this);
    disconnect(m_state->destruction);
}
bool EAcrylic::live() const
{
    return m_state->live;
}
QSize EAcrylic::sizeHint() const
{
    return QSize(0, 0);
}
bool EAcrylic::ready() const
{
    return !m_state->image.isNull();
}
qreal EAcrylic::radius() const
{
    return m_state->radius;
}
int EAcrylic::blurRadius() const
{
    return m_state->blurRadius;
}
QColor EAcrylic::tintColor() const
{
    return m_state->tintColor.isValid() ? m_state->tintColor : ETheme::instance()->surface();
}
qreal EAcrylic::tintOpacity() const
{
    return m_state->tintOpacity;
}
qreal EAcrylic::noiseOpacity() const
{
    return m_state->noiseOpacity;
}
QWidget *EAcrylic::sourceItem() const
{
    return m_state->source;
}
void EAcrylic::setLive(bool value)
{
    if (m_state->live == value)
        return;
    m_state->live = value;
    refresh();
    emit changed();
}
void EAcrylic::setRadius(qreal value)
{
    value = qIsFinite(value) ? qMax(qreal(0), value) : 0;
    if (qFuzzyCompare(m_state->radius, value))
        return;
    m_state->radius = value;
    update();
    emit changed();
}
void EAcrylic::setBlurRadius(int value)
{
    value = qBound(0, value, 128);
    if (m_state->blurRadius == value)
        return;
    m_state->blurRadius = value;
    refresh();
    emit changed();
}
void EAcrylic::setTint(const QColor &value)
{
    setTintColor(value);
}
void EAcrylic::setTintColor(const QColor &value)
{
    const bool same    = tintColor() == value;
    m_state->tintColor = value;
    if (same)
        return;
    refresh();
    emit changed();
}
void EAcrylic::setTintOpacity(qreal value)
{
    value = qIsFinite(value) ? qBound(qreal(0), value, qreal(1)) : 0;
    if (qFuzzyCompare(m_state->tintOpacity, value))
        return;
    m_state->tintOpacity = value;
    update();
    emit changed();
}
void EAcrylic::setNoiseOpacity(qreal value)
{
    value = qIsFinite(value) ? qBound(qreal(0), value, qreal(1)) : 0;
    if (qFuzzyCompare(m_state->noiseOpacity, value))
        return;
    m_state->noiseOpacity = value;
    update();
    emit changed();
}
void EAcrylic::setSourceItem(QWidget *value)
{
    if (value && (value == this || value->isAncestorOf(this)))
        value = nullptr;
    if (sourceItem() == value)
        return;
    const QPointer<EAcrylic> guard(this);
    disconnect(m_state->destruction);
    m_state->source = value;
    m_state->image  = {};
    if (value)
    {
        m_state->destruction = connect(value,
                                       &QObject::destroyed,
                                       this,
                                       [this]
                                       {
                                           const QPointer<EAcrylic> guard(this);
                                           m_state->image  = {};
                                           m_state->source = nullptr;
                                           m_state->timer.stop();
                                           update();
                                           emit readyChanged();
                                           if (guard)
                                               emit changed();
                                       });
    }
    refresh();
    emit readyChanged();
    if (guard)
        emit changed();
}
void EAcrylic::refresh()
{
    if (!m_state)
        return;
    m_state->dirty = true;
    ++m_state->revision;
    if (live() && isVisible() && sourceItem())
        m_state->timer.start();
    else
        m_state->timer.stop();
    if (!m_state->pending)
    {
        m_state->pending = true;
        QTimer::singleShot(0,
                           this,
                           [this]
                           {
                               m_state->pending = false;
                               capture();
                           });
    }
    update();
}
void EAcrylic::capture()
{
    if (m_state->capturing || m_state->working || !sourceItem() || !isVisible() || width() <= 0 || height() <= 0 ||
        sourceItem()->width() <= 0 || sourceItem()->height() <= 0)
        return;
    if (sourceItem() == this || sourceItem()->isAncestorOf(this))
    {
        setSourceItem(nullptr);
        return;
    }
    QPointer<EAcrylic> guard(this);
    const auto state         = m_state;
    const quint64 revision   = state->revision;
    QPointer<QWidget> source = sourceItem();
    const qreal scale        = qMin(qreal(1), qreal(512) / qMax(source->width(), source->height()));
    const QSize captureSize(qMax(1, qRound(source->width() * scale)), qMax(1, qRound(source->height() * scale)));
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const qreal captureRatio = source->devicePixelRatioF();
#else
    // Qt 5 software grabToImage returns the requested size without the window DPR.
    const qreal captureRatio = 1;
#endif
    QImage snapshot(captureSize * captureRatio, QImage::Format_ARGB32_Premultiplied);
    snapshot.fill(Qt::transparent);
    m_state->capturing = true;
    QPainter rendering(&snapshot);
    rendering.scale(qreal(snapshot.width()) / source->width(), qreal(snapshot.height()) / source->height());
    source->render(&rendering);
    rendering.end();
    if (!guard)
        return;
    m_state->capturing = false;
    if (!source || source != sourceItem() || state->revision != revision)
    {
        refresh();
        return;
    }
    state->dirty            = false;
    const auto origin       = source->mapFromGlobal(mapToGlobal(QPoint()));
    state->region           = QRect(origin, size());
    const qreal outputScale = qMin(scale, qreal(512) / qMax(width(), height()));
    QImage image(QSize(qMax(1, qRound(width() * outputScale)), qMax(1, qRound(height() * outputScale))),
                 QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter cropping(&image);
    const qreal sx = qreal(snapshot.width()) / source->width(), sy = qreal(snapshot.height()) / source->height();
    cropping.drawImage(
        QRectF(image.rect()), snapshot, QRectF(origin.x() * sx, origin.y() * sy, width() * sx, height() * sy));
    cropping.end();
    const int radius = qRound(blurRadius() * scale);
    if (radius == 0)
    {
        state->image = image;
        update();
        emit readyChanged();
        return;
    }
    state->working = true;
    auto *task     = new AcrylicBlurTask(image, radius, revision);
    connect(
        task,
        &AcrylicBlurTask::finished,
        this,
        [this](quint64 revision, const QImage &image)
        {
            const QPointer<EAcrylic> guard(this);
            const auto state = m_state;
            state->working   = false;
            if (state->revision == revision && state->source)
            {
                state->image = image;
                update();
                emit readyChanged();
            }
            if (guard && state->dirty)
                QTimer::singleShot(0, this, &EAcrylic::capture);
        },
        Qt::QueuedConnection);
    QThreadPool::globalInstance()->start(task);
}
bool EAcrylic::event(QEvent *value)
{
    const QPointer<EAcrylic> guard(this);
    const auto type   = value->type();
    const bool result = EContainer::event(value);
    if (guard && m_state &&
        (type == QEvent::Show || type == QEvent::Hide || type == QEvent::Resize || type == QEvent::Move ||
         type == QEvent::ParentChange))
        refresh();
    return result;
}
bool EAcrylic::eventFilter(QObject *watched, QEvent *value)
{
    const auto type = value->type();
    if (type != QEvent::Resize && type != QEvent::Move && type != QEvent::Show && type != QEvent::Hide &&
        type != QEvent::ParentChange)
        return false;
    auto *widget = qobject_cast<QWidget *>(watched);
    if (widget && widget != this && sourceItem() && !m_state->capturing &&
        (widget == sourceItem() || widget->isAncestorOf(sourceItem()) || widget->isAncestorOf(this)))
    {
        const auto origin = sourceItem()->mapFromGlobal(mapToGlobal(QPoint()));
        if (widget == sourceItem() || QRect(origin, size()) != m_state->region)
            refresh();
    }
    return false;
}
void EAcrylic::paintEvent(QPaintEvent *)
{
    if (size().isEmpty())
        return;
    QPixmap texture(size() * devicePixelRatioF());
    texture.fill(Qt::transparent);
    QPainter painter(&texture);
    painter.scale(qreal(texture.width()) / width(), qreal(texture.height()) / height());
    painter.setRenderHint(QPainter::Antialiasing);
    QPainterPath path;
    path.addRoundedRect(rect(), radius(), radius());
    painter.setClipPath(path);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    if (ready())
        painter.drawImage(rect(), m_state->image);
    painter.setOpacity(tintOpacity());
    painter.fillRect(rect(), tintColor());
    painter.setOpacity(noiseOpacity());
    painter.fillRect(rect(), QBrush(m_state->noise));
    painter.end();
    QPainter output(this);
    EControlStyle::drawPaintedTexture(output, rect(), texture);
}
class WatermarkSurface : public QWidget
{
public:
    explicit WatermarkSurface(EWatermark *owner);

protected:
    void paintEvent(QPaintEvent *) override;

private:
    EWatermark *m_owner;
};
WatermarkSurface::WatermarkSurface(EWatermark *owner) : QWidget(owner), m_owner(owner)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_NoSystemBackground);
    setObjectName(QStringLiteral("watermarkRenderer"));
}
void WatermarkSurface::paintEvent(QPaintEvent *)
{
    if (width() <= 0 || height() <= 0)
        return;
    // Qt Quick 先按取整后的物理尺寸绘制纹理，再缩放至逻辑尺寸。
    const qreal ratio = devicePixelRatioF();
    QPixmap texture(size() * ratio);
    texture.fill(Qt::transparent);
    QPainter layer(&texture);
    if (m_owner->image().isEmpty())
        layer.scale(qreal(texture.width()) / width(), qreal(texture.height()) / height());
    else
        layer.scale(ratio, ratio);
    layer.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
    m_owner->paintWatermark(layer);
    layer.end();
    QPainter painter(this);
    painter.setOpacity(m_owner->opacity());
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
#else
    painter.setRenderHint(QPainter::SmoothPixmapTransform, !m_owner->image().isEmpty());
#endif
    painter.drawPixmap(0, 0, width(), height(), texture);
}
class EWatermark::State
{
public:
    QUrl image;
    QColor color;
    EImage *loader;
    int zIndex                    = 9;
    QVariant content;
    qreal fontGap                 = 0;
    qreal rotate                  = -22;
    qreal opacity                 = .15;
    QPointF offset                = {0, 0};
    QPointF gap                   = {100, 100};
    qreal effectiveFontGap        = 0;
    QSize tileSize                = {180, 100};
    QString textAlign             = "center";
    QPointer<QWidget> contentWidget;
    QString textBaseline          = "middle";
    WatermarkSurface *surface     = nullptr;
    QString effectiveTextAlign    = "center";
    QString effectiveTextBaseline = "middle";
};
EWatermark::EWatermark(QWidget *parent) : QWidget(parent), m_state(new State)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_NoSystemBackground);
    auto textFont = EControlStyle::font(1);
    textFont.setPixelSize(16);
    setFont(textFont);
    m_state->loader = new EImage(this);
    m_state->loader->hide();
    m_state->surface = new WatermarkSurface(this);
    connect(m_state->loader, &EImage::statusChanged, this, [this] { m_state->surface->update(); });
    connect(ETheme::instance(), &ETheme::changed, this, [this] { m_state->surface->update(); });
}
EWatermark::~EWatermark()
{
    disconnect(m_state->loader, nullptr, this, nullptr);
}
QSize EWatermark::sizeHint() const
{
    return testAttribute(Qt::WA_Resized) ? size() : QSize(0, 0);
}
QUrl EWatermark::image() const
{
    return m_state->image;
}
int EWatermark::zIndex() const
{
    return m_state->zIndex;
}
qreal EWatermark::rotate() const
{
    return m_state->rotate;
}
qreal EWatermark::opacity() const
{
    return m_state->opacity;
}
qreal EWatermark::fontGap() const
{
    return m_state->fontGap;
}
QPointF EWatermark::gap() const
{
    return m_state->gap;
}
QPointF EWatermark::offset() const
{
    return m_state->offset;
}
QSize EWatermark::tileSize() const
{
    return m_state->tileSize;
}
QColor EWatermark::color() const
{
    return m_state->color.isValid() ? m_state->color : QColor(ETheme::instance()->dark() ? "#ffffff" : "#141414");
}
QVariant EWatermark::content() const
{
    return m_state->content;
}
QString EWatermark::textAlign() const
{
    return m_state->textAlign;
}
QString EWatermark::textBaseline() const
{
    return m_state->textBaseline;
}
QWidget *EWatermark::contentWidget() const
{
    return m_state->contentWidget;
}
void EWatermark::setZIndex(int value)
{
    m_state->zIndex = value;
    if (value >= 0)
        raise();
    else
        lower();
}
void EWatermark::setRotate(qreal value)
{
    if (qIsFinite(value))
    {
        m_state->rotate = value;
        m_state->surface->update();
    }
}
void EWatermark::setOpacity(qreal value)
{
    m_state->opacity = qIsFinite(value) ? qBound(qreal(0), value, qreal(1)) : 0;
    m_state->surface->update();
}
void EWatermark::setFontGap(qreal value)
{
    m_state->fontGap = value;
    if (qIsFinite(value) && value >= 0)
        m_state->effectiveFontGap = value;
    m_state->surface->update();
}
void EWatermark::setGap(const QPointF &value)
{
    if (qIsFinite(value.x()) && qIsFinite(value.y()))
    {
        m_state->gap = value;
        m_state->surface->update();
    }
}
void EWatermark::setOffset(const QPointF &value)
{
    if (qIsFinite(value.x()) && qIsFinite(value.y()))
    {
        m_state->offset = value;
        m_state->surface->update();
    }
}
void EWatermark::setTileSize(const QSize &value)
{
    m_state->tileSize = {qMax(1, value.width()), qMax(1, value.height())};
    m_state->surface->update();
}
void EWatermark::setColor(const QColor &value)
{
    m_state->color = value;
    m_state->surface->update();
}
void EWatermark::setContent(const QVariant &value)
{
    m_state->content = value;
    m_state->surface->update();
}
void EWatermark::setText(const QString &value)
{
    setContent(value);
}
void EWatermark::setImage(const QUrl &value)
{
    const QPointer<EWatermark> guard(this);
    m_state->image = value;
    m_state->loader->setSource(value.toString());
    if (guard)
        m_state->surface->update();
}
void EWatermark::setTextAlign(const QString &value)
{
    m_state->textAlign = value;
    if (QStringList{"left", "right", "center"}.contains(value))
        m_state->effectiveTextAlign = value;
    m_state->surface->update();
}
void EWatermark::setTextBaseline(const QString &value)
{
    m_state->textBaseline = value;
    if (QStringList{"top", "hanging", "middle", "alphabetic", "ideographic", "bottom"}.contains(value))
        m_state->effectiveTextBaseline = value;
    m_state->surface->update();
}
void EWatermark::setContentWidget(QWidget *value)
{
    if (value == this || value == m_state->surface || value == m_state->loader ||
        (value && value->isAncestorOf(this)) || contentWidget() == value)
        return;
    const QPointer<EWatermark> guard(this);
    const QPointer<QWidget> previous(contentWidget()), replacement(value);
    m_state->contentWidget = value;
    if (previous)
    {
        previous->hide();
        if (!guard)
            return;
        if (previous)
            previous->deleteLater();
    }
    if (contentWidget() != replacement)
        return;
    setAttribute(Qt::WA_TransparentForMouseEvents, !value);
    if (replacement)
    {
        replacement->setParent(this);
        if (!guard || !replacement || contentWidget() != replacement)
            return;
        replacement->show();
        if (!guard || contentWidget() != replacement)
            return;
    }
    syncContent();
}
void EWatermark::syncContent()
{
    if (!m_state || !m_state->surface)
        return;
    const QPointer<EWatermark> guard(this);
    const QPointer<QWidget> content(contentWidget());
    if (content)
        content->setGeometry(rect());
    if (!guard || contentWidget() != content)
        return;
    m_state->surface->setGeometry(rect());
    if (!guard)
        return;
    m_state->surface->raise();
    m_state->surface->update();
}
bool EWatermark::event(QEvent *value)
{
    const QPointer<EWatermark> guard(this);
    const auto type   = value->type();
    const auto result = QWidget::event(value);
    if (guard && m_state && (type == QEvent::FontChange || type == QEvent::Show))
        syncContent();
    return result;
}
void EWatermark::resizeEvent(QResizeEvent *value)
{
    const QPointer<EWatermark> guard(this);
    QWidget::resizeEvent(value);
    if (guard)
        syncContent();
}
void EWatermark::paintEvent(QPaintEvent *)
{
}
void EWatermark::paintWatermark(QPainter &painter)
{
    const std::function<QString(const QVariant &)> stringify = [&](const QVariant &value) -> QString
    {
        if (value.userType() == QMetaType::QVariantMap)
            return "[object Object]";
        if (value.userType() == QMetaType::QVariantList)
        {
            QStringList parts;
            for (const auto &part : value.toList())
                parts.append(stringify(part));
            return parts.join(',');
        }
        return value.toString();
    };
    QString text;
    if (content().userType() == QMetaType::QStringList)
        text = content().toStringList().join('\n');
    else if (content().userType() == QMetaType::QVariantList)
    {
        QStringList lines;
        for (const auto &entry : content().toList())
            lines.append(stringify(entry));
        text = lines.join('\n');
    }
    else
        text = stringify(content());
    if ((image().isEmpty() && text.isEmpty()) || width() <= 0 || height() <= 0)
        return;
    const qreal stepX = qreal(tileSize().width()) + qMax(qreal(0), gap().x()),
                stepY = qreal(tileSize().height()) + qMax(qreal(0), gap().y());
    if (!qIsFinite(stepX) || !qIsFinite(stepY))
        return;
    if (!image().isEmpty())
    {
        if (m_state->loader->image().isNull())
            return;
        const auto source = m_state->loader->image().scaled(tileSize());
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        const int rows    = qCeil((height() + tileSize().height()) / stepY) + 2;
        const int columns = qCeil((width() + tileSize().width()) / stepX) + 2;
        for (int row = -1; row < rows; ++row)
            for (int column = -1; column < columns; ++column)
            {
                painter.save();
                painter.translate(column * stepX + offset().x() + tileSize().width() / 2.,
                                  row * stepY + offset().y() + tileSize().height() / 2.);
                painter.rotate(rotate());
                painter.drawImage(int(-tileSize().width() / 2.), int(-tileSize().height() / 2.), source);
                painter.restore();
            }
        return;
    }
    const qreal scale = qMin(qreal(1), qreal(2048) / qMax(stepX, stepY));
    QImage tile(qMax(1, qCeil(stepX * scale)), qMax(1, qCeil(stepY * scale)), QImage::Format_ARGB32_Premultiplied);
    tile.fill(Qt::transparent);
    QPainter canvas(&tile);
    canvas.setRenderHint(QPainter::TextAntialiasing);
    canvas.setRenderHint(QPainter::SmoothPixmapTransform);
    canvas.setFont(font());
    canvas.setPen(color());
    canvas.scale(tile.width() / stepX, tile.height() / stepY);
    for (int row = -1; row <= 1; ++row)
        for (int column = -1; column <= 1; ++column)
        {
            canvas.save();
            canvas.translate(column * stepX + tileSize().width() / 2., row * stepY + tileSize().height() / 2.);
            canvas.rotate(rotate());
            const QRectF box(
                -tileSize().width() / 2., -tileSize().height() / 2., tileSize().width(), tileSize().height());
            if (m_state->effectiveFontGap == 0 && m_state->effectiveTextAlign == "center" &&
                m_state->effectiveTextBaseline == "middle")
                canvas.drawText(box, Qt::AlignCenter | Qt::TextWordWrap, text);
            else
            {
                const QFontMetricsF metrics(font());
                const auto lines = text.split('\n');
                const qreal block =
                    lines.size() * metrics.height() + qMax(0, lines.size() - 1) * m_state->effectiveFontGap;
                qreal baseline = -block / 2 + metrics.ascent();
                if (m_state->effectiveTextBaseline == "top")
                    baseline = box.top() + metrics.ascent();
                else if (m_state->effectiveTextBaseline == "hanging")
                    baseline = box.top() + metrics.ascent() * .8;
                else if (m_state->effectiveTextBaseline == "alphabetic")
                    baseline = 0;
                else if (m_state->effectiveTextBaseline == "ideographic")
                    baseline = -metrics.descent();
                else if (m_state->effectiveTextBaseline == "bottom")
                    baseline = box.bottom() - block + metrics.ascent();
                for (const auto &line : lines)
                {
                    const qreal length = metrics.horizontalAdvance(line);
                    const qreal x      = m_state->effectiveTextAlign == "left"    ? box.left()
                                         : m_state->effectiveTextAlign == "right" ? box.right() - length
                                                                                  : -length / 2;
                    canvas.drawText(QPointF(x, baseline), line);
                    baseline += metrics.height() + m_state->effectiveFontGap;
                }
            }
            canvas.restore();
        }
    canvas.end();
    QBrush brush(tile);
    QTransform transform;
    transform.translate(offset().x(), offset().y());
    transform.scale(stepX / tile.width(), stepY / tile.height());
    brush.setTransform(transform);
    painter.fillRect(rect(), brush);
}
}

#include "ESurfaceEffects.moc"
