#include <QDir>
#include <QFile>
#include <cmath>
#include <QtMath>
#include <QThread>
#include <QPainter>
#include <QFileInfo>
#include <QKeyEvent>
#include <QRunnable>
#include <QSaveFile>
#include <QScrollBar>
#include <QFileDialog>
#include <QMouseEvent>
#include <QThreadPool>
#include <QWheelEvent>
#include <QApplication>
#include <QPixmapCache>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QNetworkAccessManager>

#include "EData.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../feedback/EFeedback.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
QString localPath(const QString &source)
{
    const QUrl url(source);
    if (url.isLocalFile())
        return url.toLocalFile();
    return source.startsWith("qrc:/") ? ":" + source.mid(4) : source;
}
bool dataBytes(const QUrl &source, QByteArray &bytes)
{
    const auto encoded   = source.toEncoded(QUrl::RemoveFragment);
    const auto separator = encoded.indexOf(',');
    if (separator < 0)
        return false;
    bytes = QByteArray::fromPercentEncoding(encoded.mid(separator + 1));
    if (encoded.left(separator).toLower().endsWith(";base64"))
    {
        for (char space : QByteArrayLiteral(" \t\n\f\r"))
            bytes.replace(space, "");
        const auto decoded = QByteArray::fromBase64Encoding(bytes, QByteArray::AbortOnBase64DecodingErrors);
        if (!decoded || bytes.size() % 4 == 1)
            return false;
        bytes = decoded.decoded;
    }
    return true;
}
class ImageLoadTask : public QObject, public QRunnable
{
    Q_OBJECT

public:
    ImageLoadTask(const QByteArray &data, quint64 revision);
    ImageLoadTask(const QString &source, quint64 revision);

    void run() override;

signals:
    void finished(quint64 revision, const QImage &image);

private:
    QString m_source;
    QByteArray m_data;
    quint64 m_revision;
};
ImageLoadTask::ImageLoadTask(const QByteArray &data, quint64 revision) : m_data(data), m_revision(revision)
{
    moveToThread(nullptr);
}
ImageLoadTask::ImageLoadTask(const QString &source, quint64 revision) : m_source(source), m_revision(revision)
{
    moveToThread(nullptr);
}
void ImageLoadTask::run()
{
    moveToThread(QThread::currentThread());
    QImage image;
    if (m_source.isEmpty())
        image.loadFromData(m_data);
    else if (const QUrl url(m_source); url.scheme() == "data")
    {
        QByteArray bytes;
        if (dataBytes(url, bytes))
            image.loadFromData(bytes);
    }
    else
        image.load(localPath(m_source));
    emit finished(m_revision, image);
}
class ImageCanvas : public QWidget
{
public:
    explicit ImageCanvas(EImageViewer *viewer);

    void refreshImage();

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void layoutError();

    EText *m_error;
    QPixmap m_pixmap;
    EImageViewer *m_viewer;
};
ImageCanvas::ImageCanvas(EImageViewer *viewer) : QWidget(viewer), m_error(new EText(this)), m_viewer(viewer)
{
    setMouseTracking(true);
    m_error->setColor(Qt::white);
    m_error->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_error->hide();
}
void ImageCanvas::layoutError()
{
    EControlStyle::centerLabel(m_error, m_error->sizeHint());
}
void ImageCanvas::refreshImage()
{
    m_pixmap = QPixmap::fromImage(m_viewer->image()->image());
    m_error->setText(m_viewer->image()->errorText());
    m_error->setVisible(m_viewer->image()->status() == EImage::Error);
    layoutError();
    update();
}
void ImageCanvas::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    layoutError();
}
void ImageCanvas::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    if (m_pixmap.isNull())
    {
        EControlStyle::drawTextOverflow(painter, m_error, this);
        return;
    }
    // Skipping opaque thumbnails also keeps the scaler's sampling aligned with the visible spans.
    if (m_viewer->showThumbnails() && isVisible())
        painter.setClipRegion(visibleRegion());
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    const auto fitted = QSizeF(m_pixmap.size()).scaled(QSizeF(size()), Qt::KeepAspectRatio);
    const QRectF target(QPointF(int((width() - fitted.width()) / 2.), int((height() - fitted.height()) / 2.)), fitted);
    const auto pan = property("imagePan").toPointF();
    painter.translate(width() / 2. + pan.x(), height() / 2. + pan.y());
    painter.scale(m_viewer->scale() * (m_viewer->flippedHorizontal() ? -1 : 1),
                  m_viewer->scale() * (m_viewer->flippedVertical() ? -1 : 1));
    painter.rotate(m_viewer->rotation());
    painter.translate(-width() / 2., -height() / 2.);
    painter.drawPixmap(target, m_pixmap, m_pixmap.rect());
}

}
EImage::EImage(QWidget *parent) : QWidget(parent), m_errorText(EConfigProvider::textFor(this, "FailedToLoad"))
{
    m_label = new EText(this);
    m_label->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_visibilityTimer.setInterval(150);
    connect(&m_visibilityTimer, &QTimer::timeout, this, &EImage::checkVisibility);
    connect(ETheme::instance(), &ETheme::changed, this, &EImage::syncStatus);
    syncStatus();
}
int EImage::status() const
{
    return m_status;
}
bool EImage::lazy() const
{
    return m_lazy;
}
bool EImage::preview() const
{
    return m_preview;
}
int EImage::fillMode() const
{
    return m_fillMode;
}
QString EImage::source() const
{
    return m_source;
}
QImage EImage::image() const
{
    return m_image;
}
QString EImage::errorText() const
{
    return m_errorText;
}
QSize EImage::sizeHint() const
{
    return QSize(200, 160);
}
QStringList EImage::previewSources() const
{
    return !m_sources.isEmpty() ? m_sources : m_source.isEmpty() ? QStringList() : QStringList{m_source};
}
void EImage::setLazy(bool lazy)
{
    if (m_lazy == lazy)
        return;
    m_lazy = lazy;
    if (!lazy)
        loadNow();
    else
        checkVisibility();
}
void EImage::setPreview(bool preview)
{
    m_preview = preview;
    setCursor(preview || previewSources().size() > 1 ? Qt::PointingHandCursor : Qt::ArrowCursor);
}
void EImage::setFillMode(int mode)
{
    m_fillMode = qBound(int(Stretch), mode, int(Pad));
    update();
}
void EImage::setErrorText(const QString &text)
{
    if (m_errorText == text)
        return;
    const QPointer<EImage> guard(this);
    m_errorText = text;
    syncStatus();
    if (guard)
        emit errorTextChanged();
}
void EImage::setPreviewSrcList(const QStringList &sources)
{
    m_sources = sources;
    QPointer<EImage> guard(this);
    if (m_viewer)
        m_viewer->setUrlList(previewSources());
    if (guard)
        setPreview(m_preview);
}
void EImage::setPlaceholderWidget(QWidget *widget)
{
    replaceContent(m_placeholder, widget);
}
void EImage::setErrorWidget(QWidget *widget)
{
    replaceContent(m_errorWidget, widget);
}
void EImage::replaceContent(QPointer<QWidget> &slot, QWidget *widget)
{
    if (slot == widget || widget && (widget == this || widget == m_label || widget == m_spinner ||
                                     widget == m_placeholder || widget == m_errorWidget || widget->isAncestorOf(this)))
        return;
    const QPointer<EImage> guard(this);
    const QPointer<QWidget> previous(slot);
    const QPointer<QWidget> replacement(widget);
    slot = widget;
    if (widget)
    {
        connect(widget, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &EImage::syncStatus); });
        widget->setParent(this);
    }
    if (previous)
        previous->setParent(nullptr);
    delete previous.data();
    if (!guard || slot != replacement)
        return;
    syncStatus();
}
void EImage::syncStatus()
{
    const QPointer<EImage> guard(this);
    const bool thumbnail = property("previewThumbnail").toBool();
    if (thumbnail)
        setAttribute(Qt::WA_OpaquePaintEvent, ETheme::instance()->primary().alpha() == 255);
    if (m_label)
    {
        m_label->setFont(font());
        m_label->setColor(EControlStyle::tokens().textSecondary);
        m_label->setText(m_status == Error ? m_errorText : EConfigProvider::textFor(this, "Image"));
        EControlStyle::centerLabel(m_label, m_label->sizeHint());
        m_label->setVisible(!thumbnail && (m_status == Null && !m_placeholder || m_status == Error && !m_errorWidget));
    }
    const bool spinning = !thumbnail && m_status == Loading && !m_placeholder;
    // ELoading owns an EImage for SVGs; creating the spinner eagerly would recurse.
    if (spinning && !m_spinner)
    {
        m_spinner = new ELoading(this);
        m_spinner->setMaterial(true);
        m_spinner->setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    if (m_spinner)
    {
        m_spinner->setGeometry(qRound(width() / 2.) - 12, qRound(height() / 2.) - 12, 24, 24);
        m_spinner->setRunning(spinning);
    }
    const auto place = [this, &guard](QPointer<QWidget> content, bool visible)
    {
        if (!content)
            return;
        content->setGeometry(rect());
        if (guard && content)
            content->setVisible(visible);
    };
    place(m_placeholder, m_status != Ready && m_status != Error);
    if (!guard)
        return;
    place(m_errorWidget, m_status == Error);
    if (guard)
        update();
}
void EImage::setImage(const QImage &image)
{
    ++m_revision;
    if (m_reply)
    {
        disconnect(m_reply, nullptr, this, nullptr);
        m_reply->abort();
        m_reply->deleteLater();
        m_reply = nullptr;
    }
    m_source.clear();
    m_started = true;
    m_visibilityTimer.stop();
    finishLoad(m_revision, image);
}
bool EImage::setSource(const QString &source)
{
    if (m_source == source && !(source.isEmpty() && !m_image.isNull()))
        return m_status != Error;
    m_source = source;
    ++m_revision;
    const auto revision = m_revision;
    QPointer<EImage> guard(this);
    closePreview();
    if (!guard || revision != m_revision)
        return false;
    m_started = !m_lazy;
    reload();
    return guard && revision == m_revision && m_status != Error;
}
void EImage::finishLoad(quint64 revision, const QImage &image)
{
    if (m_revision != revision)
        return;
    QPointer<EImage> guard(this);
    m_image  = image;
    m_pixmap = QPixmap::fromImage(image);
    if (!m_source.isEmpty() && !m_pixmap.isNull())
        QPixmapCache::insert(QStringLiteral("EUI.Image:") + m_source, m_pixmap);
    m_status = image.isNull() ? (m_source.isEmpty() ? Null : Error) : Ready;
    syncStatus();
    if (!guard || revision != m_revision)
        return;
    emit statusChanged(m_status);
    if (!guard || revision != m_revision)
        return;
    if (m_status == Ready)
        emit loaded();
    else if (m_status == Error)
        emit loadError();
}
void EImage::reload()
{
    if (m_reply)
    {
        disconnect(m_reply, nullptr, this, nullptr);
        m_reply->abort();
        m_reply->deleteLater();
        m_reply = nullptr;
    }
    QPointer<EImage> guard(this);
    m_image             = {};
    m_pixmap            = {};
    const auto revision = m_revision;
    if (m_source.isEmpty() || m_lazy && !m_started)
    {
        m_status = Null;
        syncStatus();
        if (!guard || revision != m_revision)
            return;
        if (m_lazy && !m_started)
            m_visibilityTimer.start();
        if (guard)
            emit statusChanged(m_status);
        return;
    }
    const QUrl url(m_source);
    QPixmap cached;
    if (QPixmapCache::find(QStringLiteral("EUI.Image:") + m_source, &cached))
    {
        finishLoad(revision, cached.toImage());
        return;
    }
    if (url.scheme() == "http" || url.scheme() == "https")
    {
        if (!m_network)
            m_network = new QNetworkAccessManager(this);
        QNetworkRequest request(url);
        request.setTransferTimeout(30000);
        request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
        auto *reply = m_network->get(request);
        m_reply     = reply;
        connect(reply,
                &QNetworkReply::finished,
                this,
                [this, reply, revision]
                {
                    if (revision != m_revision || m_reply != reply)
                    {
                        reply->deleteLater();
                        return;
                    }
                    const bool valid = reply->error() == QNetworkReply::NoError;
                    const auto data  = valid ? reply->readAll() : QByteArray();
                    m_reply          = nullptr;
                    reply->deleteLater();
                    if (!valid)
                    {
                        finishLoad(revision, QImage());
                        return;
                    }
                    auto *task = new ImageLoadTask(data, revision);
                    connect(task, &ImageLoadTask::finished, this, &EImage::finishLoad, Qt::QueuedConnection);
                    QThreadPool::globalInstance()->start(task);
                });
        m_status = Loading;
        syncStatus();
        if (guard && revision == m_revision)
            emit statusChanged(m_status);
        return;
    }
    m_status = Loading;
    syncStatus();
    if (!guard || revision != m_revision)
        return;
    emit statusChanged(m_status);
    if (!guard || revision != m_revision)
        return;
    auto *task = new ImageLoadTask(m_source, revision);
    connect(task, &ImageLoadTask::finished, this, &EImage::finishLoad, Qt::QueuedConnection);
    QThreadPool::globalInstance()->start(task);
}
void EImage::loadNow()
{
    if (m_started)
        return;
    m_started = true;
    m_visibilityTimer.stop();
    reload();
}
void EImage::checkVisibility()
{
    if (!m_lazy || m_started || !isVisible() || !window()->windowHandle())
        return;
    QRect visible = rect();
    for (auto *ancestor = parentWidget(); ancestor; ancestor = ancestor->parentWidget())
    {
        visible = visible.intersected(QRect(mapFrom(ancestor, QPoint()), ancestor->size()));
        if (visible.isEmpty() || !ancestor->isVisible())
            return;
    }
    loadNow();
}
bool EImage::event(QEvent *event)
{
    const bool handled = QWidget::event(event);
    if (event->type() == QEvent::Resize || event->type() == QEvent::FontChange)
        syncStatus();
    if (event->type() == QEvent::Show || event->type() == QEvent::Move || event->type() == QEvent::ParentChange)
        QTimer::singleShot(0, this, &EImage::checkVisibility);
    return handled;
}
void EImage::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    const bool thumbnail = property("previewThumbnail").toBool();
    if (thumbnail)
    {
        const bool active = property("previewActive").toBool();
        EControlStyle::drawSurface(
            painter, rect(), 0, Qt::white, active ? ETheme::instance()->primary() : QColor("#888888"), active ? 3 : 1);
    }
    else
        painter.fillRect(rect(), EControlStyle::tokens().surfaceHover);
    if (m_image.isNull())
    {
        if (!thumbnail)
            EControlStyle::drawTextOverflow(painter, m_label, this);
        return;
    }
    const auto area = thumbnail ? rect().adjusted(3, 3, -3, -3) : rect();
    painter.setClipRect(area);
    painter.translate(area.topLeft());
    const int imageWidth  = area.width();
    const int imageHeight = area.height();
    const int xOffset     = int((imageWidth - m_image.width()) / 2.);
    const int yOffset     = int((imageHeight - m_image.height()) / 2.);
    if (m_fillMode >= Tile && m_fillMode <= TileHorizontally)
    {
        const qreal scaleX = m_fillMode == TileVertically ? imageWidth / qreal(m_image.width()) : 1;
        const qreal scaleY = m_fillMode == TileHorizontally ? imageHeight / qreal(m_image.height()) : 1;
        painter.scale(scaleX, scaleY);
        painter.drawTiledPixmap(
            QRectF(0, 0, imageWidth / scaleX, imageHeight / scaleY),
            m_pixmap,
            QPointF(m_fillMode == TileVertically ? 0 : -xOffset, m_fillMode == TileHorizontally ? 0 : -yOffset));
        return;
    }
    QRectF target(QPointF(), QSizeF(area.size()));
    QRectF source = m_image.rect();
    if (m_fillMode == PreserveAspectFit)
    {
        const auto fitted = QSizeF(m_image.size()).scaled(QSizeF(area.size()), Qt::KeepAspectRatio);
        target =
            QRectF(QPointF(int((imageWidth - fitted.width()) / 2.), int((imageHeight - fitted.height()) / 2.)), fitted);
    }
    else if (m_fillMode == PreserveAspectCrop)
    {
        const qreal scaleX = imageWidth / qreal(m_image.width());
        const qreal scaleY = imageHeight / qreal(m_image.height());
        if (scaleX > scaleY)
        {
            const int cropHeight = int(scaleY / scaleX * m_image.height());
            source               = QRectF(0, qCeil((m_image.height() - cropHeight) / 2.), m_image.width(), cropHeight);
        }
        else
        {
            const int cropWidth = int(scaleX / scaleY * m_image.width());
            source              = QRectF(qCeil((m_image.width() - cropWidth) / 2.), 0, cropWidth, m_image.height());
        }
    }
    else if (m_fillMode == Pad)
    {
        const int x = m_image.width() > imageWidth ? -xOffset : 0;
        const int y = m_image.height() > imageHeight ? -yOffset : 0;
        const QSize crop(qMin(m_image.width(), imageWidth), qMin(m_image.height(), imageHeight));
        source = QRectF(QPoint(x, y), crop);
        target = QRectF(QPoint(x + xOffset, y + yOffset), crop);
    }
    painter.drawPixmap(target, m_pixmap, source);
}
bool EImage::infinite() const
{
    return m_viewer ? m_viewer->infinite() : true;
}
int EImage::initialIndex() const
{
    return m_viewer ? m_viewer->initialIndex() : 0;
}
double EImage::minScale() const
{
    return m_viewer ? m_viewer->minScale() : .2;
}
double EImage::maxScale() const
{
    return m_viewer ? m_viewer->maxScale() : 7;
}
double EImage::zoomRate() const
{
    return m_viewer ? m_viewer->zoomRate() : 1.2;
}
bool EImage::showProgress() const
{
    return m_viewer ? m_viewer->showProgress() : true;
}
bool EImage::allowDownload() const
{
    return m_viewer ? m_viewer->allowDownload() : true;
}
bool EImage::showThumbnails() const
{
    return m_viewer ? m_viewer->showThumbnails() : false;
}
bool EImage::hideOnClickModal() const
{
    return m_viewer ? m_viewer->hideOnClickModal() : true;
}
bool EImage::closeOnPressEscape() const
{
    return m_viewer ? m_viewer->closeOnPressEscape() : true;
}
int EImage::previewIndex() const
{
    return m_viewer ? m_viewer->currentIndex() : 0;
}
double EImage::previewScale() const
{
    return m_viewer ? m_viewer->scale() : 1;
}
double EImage::previewRotation() const
{
    return m_viewer ? m_viewer->rotation() : 0;
}
bool EImage::previewVisible() const
{
    return m_viewer && m_viewer->isVisible();
}
bool EImage::previewFlippedVertical() const
{
    return m_viewer && m_viewer->flippedVertical();
}
bool EImage::previewFlippedHorizontal() const
{
    return m_viewer && m_viewer->flippedHorizontal();
}
bool EImage::downloadBusy() const
{
    return m_viewer && m_viewer->downloadBusy();
}
void EImage::resetPreview()
{
    if (m_viewer)
        m_viewer->resetPreview();
}
bool EImage::setActiveItem(int index)
{
    return previewVisible() && m_viewer->setActiveItem(index);
}
bool EImage::zoomPreview(double factor)
{
    return previewVisible() && m_viewer->zoomPreview(factor);
}
bool EImage::rotatePreview(double angle)
{
    return previewVisible() && m_viewer->rotatePreview(angle);
}
bool EImage::flipPreview(bool vertical)
{
    return isEnabled() && previewVisible() && m_viewer->flipPreview(vertical);
}
bool EImage::downloadPreview(const QString &destination)
{
    if (!isEnabled())
        return false;
    QPointer<EImageViewer> dialog(viewer());
    dialog->setUrlList(previewSources());
    return dialog && dialog->downloadPreview(destination);
}
void EImage::setInfinite(bool infinite)
{
    viewer()->setInfinite(infinite);
}
void EImage::setInitialIndex(int index)
{
    viewer()->setInitialIndex(index);
}
void EImage::setMinScale(double scale)
{
    viewer()->setMinScale(scale);
}
void EImage::setMaxScale(double scale)
{
    viewer()->setMaxScale(scale);
}
void EImage::setZoomRate(double rate)
{
    viewer()->setZoomRate(rate);
}
void EImage::setShowProgress(bool show)
{
    viewer()->setShowProgress(show);
}
void EImage::setAllowDownload(bool allow)
{
    viewer()->setAllowDownload(allow);
}
void EImage::setShowThumbnails(bool show)
{
    viewer()->setShowThumbnails(show);
}
void EImage::setHideOnClickModal(bool hide)
{
    viewer()->setHideOnClickModal(hide);
}
void EImage::setCloseOnPressEscape(bool close)
{
    viewer()->setCloseOnPressEscape(close);
}
void EImage::setViewerWidget(QWidget *widget)
{
    viewer()->setViewerWidget(widget);
}
void EImage::setToolbarWidget(QWidget *widget)
{
    viewer()->setToolbarWidget(widget);
}
EImageViewer *EImage::viewer()
{
    if (!m_viewer)
    {
        m_viewer = new EImageViewer(this);
        m_viewer->image()->setErrorText(m_errorText);
        connect(this,
                &EImage::errorTextChanged,
                m_viewer->image(),
                [this] { m_viewer->image()->setErrorText(m_errorText); });
        connect(m_viewer, &EImageViewer::previewShown, this, &EImage::previewShown);
        connect(m_viewer, &EImageViewer::downloaded, this, &EImage::downloaded);
        connect(m_viewer, &EImageViewer::downloadFailed, this, &EImage::downloadFailed);
        connect(m_viewer, &EImageViewer::previewRotated, this, &EImage::previewRotated);
        connect(m_viewer, &EImageViewer::previewClosed, this, &EImage::previewClosed);
        connect(m_viewer, &EImageViewer::previewSwitched, this, &EImage::previewSwitched);
    }
    return m_viewer;
}
void EImage::closePreview()
{
    if (m_viewer)
        m_viewer->close();
}
bool EImage::openPreview(int index)
{
    if (!isEnabled() || (!m_preview && previewSources().size() <= 1) || m_status != Ready || previewSources().isEmpty())
        return false;
    auto *dialog = viewer();
    QPointer<EImageViewer> guard(dialog);
    dialog->setUrlList(previewSources());
    return guard && dialog->openPreview(index);
}
bool EImage::showPreview(int index)
{
    return openPreview(index);
}
void EImage::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || !isEnabled())
        return;
    QPointer<EImage> guard(this);
    emit clicked();
    if (guard)
        openPreview();
}
EImageViewer::EImageViewer(QWidget *parent) : QDialog(parent, Qt::Dialog | Qt::FramelessWindowHint), m_owner(parent)
{
    setModal(!parent);
    setAttribute(Qt::WA_TranslucentBackground);
    if (parent)
    {
        setParent(parent->window(), Qt::Widget);
        // An embedded viewer must stay closed when its host is first shown.
        hide();
        connect(parent,
                &QObject::destroyed,
                this,
                [this](QObject *owner)
                {
                    disconnect(this, nullptr, owner, nullptr);
                    const QPointer<EImageViewer> guard(this);
                    hide();
                    if (guard)
                        deleteLater();
                });
    }
    m_image = new EImage(this);
    if (parent)
        m_image->setErrorText(EConfigProvider::textFor(parent, "FailedToLoad"));
    m_image->hide();
    m_canvas = new ImageCanvas(this);
    m_canvas->installEventFilter(this);
    m_toolbar     = new QFrame(this);
    auto *buttons = EControlStyle::buttonRow(m_toolbar, 8);
    buttons->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    m_thumbnails = new ESpace(this);
    m_thumbnails->setSize(8);
    m_thumbnails->setWrap(false);
    m_thumbnailScroll = new QScrollArea(this);
    m_thumbnailScroll->setFrameShape(QFrame::NoFrame);
    m_thumbnailScroll->setStyleSheet("QScrollArea { background:transparent; border:0; }");
    m_thumbnailScroll->viewport()->setAutoFillBackground(false);
    m_thumbnailScroll->setWidget(m_thumbnails);
    m_thumbnails->setAutoFillBackground(false);
    m_thumbnailScroll->setWidgetResizable(false);
    m_thumbnailScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_thumbnailScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_progress = new EText(m_toolbar);
    m_progress->setColor(Qt::white);
    m_progress->setFixedHeight(32);
    m_progress->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_next     = new EButton(QStringLiteral("›"), this);
    m_close    = new EButton(QStringLiteral("×"), this);
    m_previous = new EButton(QStringLiteral("‹"), this);
    m_download = new EButton(QStringLiteral("↓"), m_toolbar);
    for (const auto &entry :
         QList<QPair<QString, std::function<void()>>>{{QStringLiteral("−"), [this] { zoomOut(); }},
                                                      {"+", [this] { zoomIn(); }},
                                                      {QStringLiteral("↶"), [this] { rotatePreview(-90); }},
                                                      {"1:1", [this] { resetPreview(); }},
                                                      {QStringLiteral("↔"), [this] { flipPreview(); }},
                                                      {QStringLiteral("↕"), [this] { flipPreview(true); }}})
    {
        auto *button = new EButton(entry.first, m_toolbar);
        buttons->addWidget(button);
        connect(button, &EButton::clicked, this, entry.second);
    }
    buttons->addWidget(m_download);
    buttons->addWidget(m_progress);
    connect(m_download, &EButton::clicked, this, [this] { downloadPreview(); });
    connect(m_next, &EButton::clicked, this, [this] { setActiveItem(m_current + 1); });
    connect(m_previous, &EButton::clicked, this, [this] { setActiveItem(m_current - 1); });
    connect(m_close, &EButton::clicked, this, &QDialog::close);
    connect(
        m_image, &EImage::statusChanged, m_canvas, [this] { static_cast<ImageCanvas *>(m_canvas)->refreshImage(); });
    connect(
        m_image, &EImage::errorTextChanged, m_canvas, [this] { static_cast<ImageCanvas *>(m_canvas)->refreshImage(); });
    m_area = new EFocusTrap(this);
    m_area->layout()->setContentsMargins(0, 0, 0, 0);
    m_area->setFocusPolicy(Qt::StrongFocus);
    for (auto *child : {m_canvas,
                        static_cast<QWidget *>(m_close),
                        static_cast<QWidget *>(m_previous),
                        static_cast<QWidget *>(m_next),
                        static_cast<QWidget *>(m_toolbar),
                        static_cast<QWidget *>(m_thumbnailScroll)})
    {
        child->setParent(m_area);
        child->show();
    }
    m_area->show();
    qApp->installEventFilter(this);
    resize(sizeHint());
    refresh();
}
QSize EImageViewer::sizeHint() const
{
    return QSize(800, 600);
}
int EImageViewer::currentIndex() const
{
    return m_current;
}
int EImageViewer::initialIndex() const
{
    return m_initialIndex;
}
double EImageViewer::scale() const
{
    return m_scale;
}
double EImageViewer::rotation() const
{
    return m_rotation;
}
double EImageViewer::minScale() const
{
    return m_minScale;
}
double EImageViewer::maxScale() const
{
    return m_maxScale;
}
double EImageViewer::zoomRate() const
{
    return m_zoomRate;
}
bool EImageViewer::infinite() const
{
    return m_infinite;
}
bool EImageViewer::allowDownload() const
{
    return m_allowDownload;
}
bool EImageViewer::showProgress() const
{
    return m_showProgress;
}
bool EImageViewer::showThumbnails() const
{
    return m_showThumbnails;
}
bool EImageViewer::hideOnClickModal() const
{
    return m_hideOnClickModal;
}
bool EImageViewer::closeOnPressEscape() const
{
    return m_closeOnPressEscape;
}
bool EImageViewer::flippedVertical() const
{
    return m_flippedVertical;
}
bool EImageViewer::flippedHorizontal() const
{
    return m_flippedHorizontal;
}
bool EImageViewer::downloadBusy() const
{
    return m_downloadBusy;
}
QStringList EImageViewer::urlList() const
{
    return m_sources;
}
EImage *EImageViewer::image() const
{
    return m_image;
}
void EImageViewer::setInitialIndex(int index)
{
    m_initialIndex = qMax(0, index);
}
void EImageViewer::setMinScale(double scale)
{
    if (std::isfinite(scale))
        m_minScale = qMax(.01, scale);
}
void EImageViewer::setMaxScale(double scale)
{
    if (std::isfinite(scale))
        m_maxScale = qMax(.01, scale);
}
void EImageViewer::setZoomRate(double rate)
{
    if (std::isfinite(rate))
        m_zoomRate = qMax(1.01, rate);
}
void EImageViewer::setInfinite(bool infinite)
{
    m_infinite = infinite;
    refresh();
}
void EImageViewer::setShowProgress(bool show)
{
    m_showProgress = show;
    refresh();
}
void EImageViewer::setShowThumbnails(bool show)
{
    m_showThumbnails = show;
    refreshThumbnails();
    refresh();
}
void EImageViewer::setAllowDownload(bool allow)
{
    m_allowDownload = allow;
    refresh();
}
void EImageViewer::setHideOnClickModal(bool hide)
{
    m_hideOnClickModal = hide;
}
void EImageViewer::setCloseOnPressEscape(bool close)
{
    m_closeOnPressEscape = close;
}
void EImageViewer::setUrlList(const QStringList &sources)
{
    if (m_sources == sources)
        return;
    m_sources = sources;
    m_current = qBound(0, m_initialIndex, qMax(0, int(sources.size()) - 1));
    QPointer<EImageViewer> guard(this);
    m_image->setSource(m_sources.value(m_current));
    if (!guard)
        return;
    resetPreview();
    if (!guard)
        return;
    refreshThumbnails();
    refresh();
}
bool EImageViewer::setSource(const QString &source)
{
    QPointer<EImageViewer> guard(this);
    setUrlList(source.isEmpty() ? QStringList() : QStringList{source});
    return guard && m_image->status() != EImage::Error;
}
void EImageViewer::resetPreview()
{
    const QPointer<EImageViewer> guard(this);
    m_scale             = 1;
    m_rotation          = 0;
    m_flippedVertical   = false;
    m_flippedHorizontal = false;
    m_pan               = {};
    layoutViewer();
    if (guard)
        emit transformed();
}
bool EImageViewer::setActiveItem(int index)
{
    if (!isVisible() || m_sources.isEmpty())
        return false;
    const int count = m_sources.size();
    index           = m_infinite ? (index % count + count) % count : qBound(0, index, count - 1);
    if (index == m_current)
        return false;
    m_current = index;
    QPointer<EImageViewer> guard(this);
    m_image->setSource(m_sources[index]);
    if (!guard)
        return true;
    resetPreview();
    if (!guard)
        return true;
    refresh();
    if (guard)
        emit previewSwitched(index);
    return true;
}
bool EImageViewer::openPreview(int index)
{
    if (!isEnabled() || m_sources.isEmpty())
        return false;
    index = qBound(0, index < 0 ? m_initialIndex : index, int(m_sources.size()) - 1);
    QPointer<EImageViewer> guard(this);
    m_current = index;
    m_image->setSource(m_sources[index]);
    if (!guard)
        return false;
    refresh();
    if (!guard)
        return false;
    resetPreview();
    if (!guard)
        return false;
    if (m_owner)
    {
        auto *host          = m_owner->window();
        const bool embedded = host->isVisible();
        QWidget *parent     = embedded ? host : m_owner.data();
        if (parentWidget() != parent || isWindow() == embedded)
            setParent(parent, embedded ? Qt::Widget : Qt::Dialog | Qt::FramelessWindowHint);
        setModal(!embedded);
    }
    raise();
    show();
    return true;
}
void EImageViewer::zoomIn()
{
    zoomPreview(m_zoomRate);
}
void EImageViewer::zoomOut()
{
    zoomPreview(1 / m_zoomRate);
}
bool EImageViewer::zoomPreview(double factor)
{
    if (!isVisible() || !std::isfinite(factor) || factor <= 0)
        return false;
    const double lower = qMax(.01, qMin(m_minScale, m_maxScale));
    m_scale            = qBound(lower, m_scale * factor, qMax(lower, m_maxScale));
    m_canvas->update();
    emit transformed();
    return true;
}
bool EImageViewer::rotatePreview(double angle)
{
    if (!isVisible() || !std::isfinite(angle))
        return false;
    m_rotation = std::fmod(m_rotation + std::fmod(angle, 360.), 360.);
    m_canvas->update();
    QPointer<EImageViewer> guard(this);
    emit transformed();
    if (guard)
        emit previewRotated(m_rotation);
    return true;
}
bool EImageViewer::flipPreview(bool vertical)
{
    if (!isEnabled() || !isVisible())
        return false;
    if (vertical)
        m_flippedVertical = !m_flippedVertical;
    else
        m_flippedHorizontal = !m_flippedHorizontal;
    m_canvas->update();
    emit transformed();
    return true;
}
void EImageViewer::setViewerWidget(QWidget *widget)
{
    replaceContent(m_customViewer, widget);
}
void EImageViewer::setToolbarWidget(QWidget *widget)
{
    replaceContent(m_customToolbar, widget);
}
void EImageViewer::replaceContent(QPointer<QWidget> &slot, QWidget *widget)
{
    if (slot == widget ||
        widget && (widget == this || widget == m_customViewer || widget == m_customToolbar || widget == m_area ||
                   widget == m_canvas || widget == m_image || m_toolbar->isAncestorOf(widget) ||
                   m_thumbnailScroll->isAncestorOf(widget) || widget == m_toolbar || widget == m_thumbnailScroll ||
                   widget == m_close || widget == m_next || widget == m_previous || widget->isAncestorOf(this)))
        return;
    const QPointer<EImageViewer> guard(this);
    const QPointer<QWidget> previous(slot);
    const QPointer<QWidget> replacement(widget);
    slot = widget;
    if (widget)
    {
        connect(widget, &QObject::destroyed, this, [this] { QTimer::singleShot(0, this, &EImageViewer::refresh); });
        widget->setParent(m_area);
    }
    if (previous)
        previous->setParent(nullptr);
    delete previous.data();
    if (!guard || slot != replacement)
        return;
    if (m_customViewer)
        m_customViewer->lower();
    refresh();
}
void EImageViewer::layoutViewer()
{
    if (!m_area)
        return;
    const QPointer<EImageViewer> guard(this);
    m_area->setGeometry(48, 48, qMax(0, width() - 96), qMax(0, height() - 96));
    const auto area = m_area->rect();
    m_canvas->setGeometry(area);
    m_canvas->setProperty("imagePan", m_pan);
    if (m_customViewer)
        m_customViewer->setGeometry(area);
    if (!guard)
        return;
    m_previous->setGeometry(0, qRound(area.height() / 2.) - 16, 32, 32);
    m_next->setGeometry(area.width() - 32, qRound(area.height() / 2.) - 16, 32, 32);
    m_close->setGeometry(area.width() - 44, 12, 32, 32);
    m_toolbar->adjustSize();
    m_toolbar->move(qRound(area.width() / 2.) - qRound(m_toolbar->width() / 2.),
                    area.height() - m_toolbar->height() - (m_showThumbnails ? 76 : 8));
    if (m_customToolbar)
    {
        const QPointer<QWidget> toolbar(m_customToolbar);
        toolbar->adjustSize();
        if (!guard || !toolbar || toolbar != m_customToolbar)
            return;
        toolbar->move(qRound(area.width() / 2.) - qRound(toolbar->width() / 2.), area.height() - toolbar->height());
        if (!guard)
            return;
    }
    m_thumbnails->adjustSize();
    m_thumbnails->setFixedHeight(56);
    const int thumbnailWidth = qMax(0, qMin(area.width() - 24, m_thumbnails->width()));
    m_thumbnailScroll->setGeometry(
        qRound(area.width() / 2.) - qRound(thumbnailWidth / 2.), area.height() - 68, thumbnailWidth, 60);
    m_thumbnailScroll->raise();
    m_canvas->update();
}
void EImageViewer::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    if (isWindow())
    {
        painter.fillRect(rect(), QColor("#1a1a1a"));
        return;
    }
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    auto shadow = QColor(40, 40, 42, 127);
#else
    auto shadow = palette().color(QPalette::Shadow);
    shadow.setAlphaF(shadow.alphaF() * .5);
#endif
    painter.fillRect(rect(), shadow);
    painter.fillRect(rect(), QColor("#e61a1a1a"));
}
void EImageViewer::refresh()
{
    const QPointer<EImageViewer> guard(this);
    m_next->setVisible(m_sources.size() > 1);
    m_previous->setVisible(m_sources.size() > 1);
    m_next->setEnabled(m_infinite || m_current < int(m_sources.size()) - 1);
    m_previous->setEnabled(m_infinite || m_current > 0);
    m_progress->setText(QString("%1 / %2").arg(m_current + 1).arg(m_sources.size()));
    m_progress->setVisible(m_showProgress);
    m_download->setVisible(m_allowDownload);
    m_download->setEnabled(!m_downloadBusy);
    m_thumbnailScroll->setVisible(m_showThumbnails);
    m_toolbar->setVisible(!m_customToolbar);
    m_canvas->setVisible(!m_customViewer);
    if (m_customViewer)
    {
        const QPointer<QWidget> content(m_customViewer);
        content->setProperty("currentIndex", m_current);
        if (!guard || !content || content != m_customViewer)
            return;
        content->setProperty("source", m_sources.value(m_current));
        if (!guard || !content || content != m_customViewer)
            return;
        content->show();
        if (!guard)
            return;
    }
    if (m_customToolbar)
        m_customToolbar->show();
    if (!guard)
        return;
    for (auto *thumbnail : m_thumbnails->findChildren<EImage *>(QString(), Qt::FindDirectChildrenOnly))
    {
        thumbnail->setProperty("previewActive", thumbnail->property("index").toInt() == m_current);
        thumbnail->update();
    }
    layoutViewer();
}
void EImageViewer::refreshThumbnails()
{
    while (auto *item = m_thumbnails->contentLayout()->takeAt(0))
    {
        delete item->widget();
        delete item;
    }
    if (!m_showThumbnails)
        return;
    for (int index = 0; index < m_sources.size(); ++index)
    {
        auto *thumbnail = new EImage(m_thumbnails);
        thumbnail->setFixedSize(72, 56);
        thumbnail->setProperty("index", index);
        thumbnail->setProperty("previewThumbnail", true);
        thumbnail->setFillMode(EImage::PreserveAspectCrop);
        thumbnail->setSource(m_sources[index]);
        m_thumbnails->addWidget(thumbnail);
        // A newly added child would otherwise still be hidden when adjustSize() measures the open strip.
        thumbnail->show();
        connect(thumbnail, &EImage::clicked, this, [this, index] { setActiveItem(index); });
    }
}
bool EImageViewer::event(QEvent *event)
{
    const QPointer<EImageViewer> guard(this);
    if (event->type() == QEvent::Show && m_owner)
    {
        auto *focus = QApplication::focusWidget();
        if (focus && !isAncestorOf(focus))
            m_previousFocus = focus;
    }
    const bool result = QDialog::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::Resize)
        layoutViewer();
    else if (event->type() == QEvent::Show)
    {
        if (m_owner)
        {
            auto *host = m_owner->window();
            setGeometry(isWindow() ? QRect(host->mapToGlobal(QPoint()), host->size()) : host->rect());
        }
        if (!guard)
            return result;
        layoutViewer();
        if (!guard)
            return result;
        m_thumbnailScroll->horizontalScrollBar()->setValue(qMax(0, m_current * 80 + 72 - m_thumbnailScroll->width()));
        m_area->setFocus(Qt::PopupFocusReason);
        if (guard)
            emit previewShown();
    }
    else if (event->type() == QEvent::Hide)
    {
        const QPointer<QWidget> focus(m_previousFocus);
        m_previousFocus = nullptr;
        if (m_owner && focus && focus->isVisible() && focus->isEnabled())
            focus->setFocus(Qt::PopupFocusReason);
        if (guard)
            emit previewClosed();
    }
    return result;
}
bool EImageViewer::eventFilter(QObject *watched, QEvent *event)
{
    const QPointer<EImageViewer> guard(this);
    if (isVisible() && m_owner && watched == m_owner->window() &&
        (event->type() == QEvent::Move || event->type() == QEvent::Resize))
    {
        auto *host = m_owner->window();
        setGeometry(isWindow() ? QRect(host->mapToGlobal(QPoint()), host->size()) : host->rect());
        if (!guard)
            return true;
    }
    if (watched != m_canvas || m_customViewer)
        return QDialog::eventFilter(watched, event);
    if (event->type() == QEvent::Wheel)
    {
        zoomPreview(static_cast<QWheelEvent *>(event)->angleDelta().y() > 0 ? m_zoomRate : 1 / m_zoomRate);
        return true;
    }
    if (event->type() == QEvent::MouseButtonPress)
    {
        const auto *mouse = static_cast<QMouseEvent *>(event);
        if (mouse->button() == Qt::LeftButton)
        {
            m_dragStart = mouse->globalPos();
            m_dragging  = false;
            return true;
        }
    }
    else if (event->type() == QEvent::MouseMove)
    {
        const auto *mouse = static_cast<QMouseEvent *>(event);
        if (mouse->buttons() & Qt::LeftButton)
        {
            const auto delta = mouse->globalPos() - m_dragStart;
            if (m_dragging)
            {
                m_pan += delta;
                m_dragStart = mouse->globalPos();
                layoutViewer();
            }
            else if (qAbs(delta.x()) > QApplication::startDragDistance() ||
                     qAbs(delta.y()) > QApplication::startDragDistance())
            {
                m_dragStart = mouse->globalPos();
                m_dragging  = true;
            }
            return true;
        }
    }
    else if (event->type() == QEvent::MouseButtonRelease &&
             static_cast<QMouseEvent *>(event)->button() == Qt::LeftButton)
    {
        m_dragging = false;
        return true;
    }
    return QDialog::eventFilter(watched, event);
}
void EImageViewer::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && m_hideOnClickModal)
        close();
    else
        QDialog::mousePressEvent(event);
}
void EImageViewer::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape)
    {
        if (m_closeOnPressEscape)
            close();
    }
    else if (event->key() == Qt::Key_Left)
        setActiveItem(m_current - 1);
    else if (event->key() == Qt::Key_Right)
        setActiveItem(m_current + 1);
    else if (event->key() == Qt::Key_Plus || event->key() == Qt::Key_Equal)
        zoomIn();
    else if (event->key() == Qt::Key_Minus)
        zoomOut();
    else if (event->key() == Qt::Key_R)
        rotatePreview();
    else
        QDialog::keyPressEvent(event);
}
bool EImageViewer::downloadPreview(const QString &destination)
{
    if (!isEnabled() || !m_allowDownload || m_downloadBusy || m_sources.isEmpty())
        return false;
    QString target = destination;
    if (target.isEmpty())
    {
        auto *picker = new QFileDialog(this, tr("Save image"));
        picker->setAcceptMode(QFileDialog::AcceptSave);
        picker->setAttribute(Qt::WA_DeleteOnClose);
        connect(picker, &QFileDialog::fileSelected, this, [this](const QString &path) { downloadPreview(path); });
        picker->open();
        return true;
    }
    const QUrl targetUrl(target);
    if (targetUrl.isLocalFile() && (targetUrl.hasQuery() || targetUrl.hasFragment()))
    {
        emit downloadFailed(tr("The destination file URL cannot contain a query or fragment."));
        return false;
    }
    if (!targetUrl.scheme().isEmpty() && !targetUrl.isLocalFile() && !QDir::isAbsolutePath(target))
        return false;
    target            = localPath(target);
    const auto source = m_sources.value(m_current);
    const QUrl url(source);
    m_downloadBusy = true;
    refresh();
    QPointer<EImageViewer> guard(this);
    emit downloadBusyChanged(true);
    if (!guard)
        return false;
    if (url.scheme() == "http" || url.scheme() == "https")
    {
        auto *network = new QNetworkAccessManager(this);
        QNetworkRequest request(url);
        request.setTransferTimeout(30000);
        request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
        auto *reply = network->get(request);
        connect(reply,
                &QNetworkReply::finished,
                this,
                [this, reply, network, target]
                {
                    const auto bytes = reply->readAll();
                    const auto error = reply->error() == QNetworkReply::NoError ? QString() : reply->errorString();
                    network->deleteLater();
                    completeDownload(target, bytes, error);
                });
    }
    else if (url.scheme() == "data")
    {
        QByteArray bytes;
        if (!dataBytes(url, bytes))
            return completeDownload(target, {}, QStringLiteral("invalid-data-url"));
        return completeDownload(target, bytes, {});
    }
    else
    {
        QFile file(localPath(source));
        const bool opened = file.open(QIODevice::ReadOnly);
        return completeDownload(
            target, opened ? file.readAll() : QByteArray(), opened ? QString() : file.errorString());
    }
    return true;
}
bool EImageViewer::completeDownload(const QString &destination, const QByteArray &bytes, const QString &error)
{
    QString message = error;
    if (message.isEmpty())
    {
        QSaveFile file(destination);
        if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit())
            message = file.errorString();
    }
    m_downloadBusy = false;
    refresh();
    QPointer<EImageViewer> guard(this);
    emit downloadBusyChanged(false);
    if (!guard)
        return false;
    if (message.isEmpty())
        emit downloaded(QUrl::fromLocalFile(destination));
    else
        emit downloadFailed(message);
    return message.isEmpty();
}
}

#include "EImage.moc"
