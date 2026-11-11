#include <cmath>
#include <QtMath>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>

#include "EData.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
class CompareOverlay : public QWidget
{
public:
    explicit CompareOverlay(ECompare *compare);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    ECompare *m_compare;
};
CompareOverlay::CompareOverlay(ECompare *compare) : QWidget(compare), m_compare(compare)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_NoSystemBackground);
}
void CompareOverlay::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    m_compare->paintOverlay(painter);
}
namespace
{
class CompareImageLayer : public QWidget
{
public:
    explicit CompareImageLayer(EImage *image, QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QPixmap m_pixmap;
};
CompareImageLayer::CompareImageLayer(EImage *image, QWidget *parent) : QWidget(parent)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    connect(image,
            &EImage::statusChanged,
            this,
            [this, image]
            {
                m_pixmap = QPixmap::fromImage(image->image());
                update();
            });
}
void CompareImageLayer::paintEvent(QPaintEvent *)
{
    if (m_pixmap.isNull())
        return;
    const qreal scaleX = width() / qreal(m_pixmap.width()), scaleY = height() / qreal(m_pixmap.height());
    QRectF source = m_pixmap.rect();
    if (scaleX > scaleY)
    {
        const int height = int(scaleY / scaleX * m_pixmap.height());
        source           = QRectF(0, qCeil((m_pixmap.height() - height) / 2.), m_pixmap.width(), height);
    }
    else
    {
        const int width = int(scaleX / scaleY * m_pixmap.width());
        source          = QRectF(qCeil((m_pixmap.width() - width) / 2.), 0, width, m_pixmap.height());
    }
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawPixmap(rect(), m_pixmap, source);
}
}
ECompare::ECompare(QWidget *parent) : QWidget(parent)
{
    m_afterImage       = new EImage(this);
    m_beforeLayer      = new QWidget(this);
    m_beforeImage      = new EImage(m_beforeLayer);
    m_overlay          = new CompareOverlay(this);
    m_afterLayer       = new CompareImageLayer(m_afterImage, this);
    m_beforeImageLayer = new CompareImageLayer(m_beforeImage, m_beforeLayer);
    m_afterImage->setFillMode(EImage::PreserveAspectCrop);
    m_beforeImage->setFillMode(EImage::PreserveAspectCrop);
    m_afterImage->hide();
    m_beforeImage->hide();
    m_afterImage->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_beforeLayer->setAttribute(Qt::WA_TransparentForMouseEvents);
    setFocusPolicy(Qt::StrongFocus);
    setAccessibleName(tr("Compare"));
    setCursor(Qt::SplitHCursor);
    connect(ETheme::instance(), &ETheme::changed, this, &ECompare::refreshOverlay);
}
bool ECompare::hover() const
{
    return m_hover;
}
bool ECompare::vertical() const
{
    return m_vertical;
}
double ECompare::value() const
{
    return m_value;
}
QString ECompare::afterSource() const
{
    return m_afterImage->source();
}
QString ECompare::beforeSource() const
{
    return m_beforeImage->source();
}
QSize ECompare::sizeHint() const
{
    return QSize(480, 280);
}
void ECompare::setHover(bool hover)
{
    m_hover = hover;
    setMouseTracking(hover);
}
void ECompare::setVertical(bool vertical)
{
    m_vertical = vertical;
    setCursor(vertical ? Qt::SplitVCursor : Qt::SplitHCursor);
    arrange();
}
bool ECompare::setValue(double value)
{
    if (!isEnabled() || !std::isfinite(value))
        return false;
    value = qBound(0., value, 100.);
    if (m_value == value)
        return false;
    m_value = value;
    QPointer<ECompare> safe(this);
    arrange();
    if (safe)
        emit moved(value);
    return true;
}
void ECompare::setAfterSource(const QString &source)
{
    QPointer<ECompare> guard(this);
    m_afterImage->setSource(source);
    if (guard)
        arrange();
}
void ECompare::setBeforeSource(const QString &source)
{
    QPointer<ECompare> guard(this);
    m_beforeImage->setSource(source);
    if (guard)
        arrange();
}
void ECompare::setImages(const QImage &before, const QImage &after)
{
    QPointer<ECompare> guard(this);
    m_beforeImage->setImage(before);
    if (!guard)
        return;
    m_afterImage->setImage(after);
    if (guard)
        arrange();
}
void ECompare::setAfterWidget(QWidget *widget)
{
    replaceContent(m_afterWidget, widget, this);
}
void ECompare::setBeforeWidget(QWidget *widget)
{
    replaceContent(m_beforeWidget, widget, m_beforeLayer);
}
void ECompare::setHandleWidget(QWidget *widget)
{
    replaceContent(m_handleWidget, widget, m_overlay);
}
void ECompare::replaceContent(QPointer<QWidget> &slot, QWidget *widget, QWidget *parent)
{
    if (slot == widget || widget && (widget == this || widget->isAncestorOf(this)))
        return;
    if (widget)
    {
        for (auto content : {m_afterWidget, m_beforeWidget, m_handleWidget})
            if (content != slot && content && (content == widget || content->isAncestorOf(widget)))
                return;
        if (!slot || !slot->isAncestorOf(widget))
            for (auto *internal : {m_overlay,
                                   m_afterLayer,
                                   m_beforeLayer,
                                   m_beforeImageLayer,
                                   static_cast<QWidget *>(m_afterImage),
                                   static_cast<QWidget *>(m_beforeImage)})
                if (internal == widget || internal->isAncestorOf(widget))
                    return;
    }
    QPointer<ECompare> safe(this);
    QPointer<QWidget> previous = slot, replacement = widget;
    slot = widget;
    if (widget)
    {
        widget->setParent(parent);
        if (!safe)
            return;
        if (replacement)
        {
            replacement->setAttribute(Qt::WA_TransparentForMouseEvents);
            if (&slot == &m_handleWidget)
                replacement->setObjectName("compareHandle");
            if (!safe)
                return;
            if (replacement && slot == replacement)
                connect(replacement,
                        &QObject::destroyed,
                        this,
                        [this]
                        {
                            QMetaObject::invokeMethod(
                                this, [this] { arrange(); }, Qt::QueuedConnection);
                        });
        }
    }
    if (previous)
    {
        previous->setParent(nullptr);
        delete previous.data();
    }
    if (safe && slot == replacement)
        arrange();
}
void ECompare::arrange()
{
    QPointer<ECompare> safe(this);
    m_afterLayer->setGeometry(rect());
    m_afterLayer->setVisible(!m_afterWidget);
    if (m_afterWidget)
    {
        m_afterWidget->setGeometry(rect());
        if (!safe)
            return;
        if (m_afterWidget)
            m_afterWidget->show();
        if (!safe)
            return;
    }
    m_beforeLayer->setGeometry(0,
                               0,
                               m_vertical ? width() : qRound(width() * m_value / 100),
                               m_vertical ? qRound(height() * m_value / 100) : height());
    m_beforeImageLayer->setGeometry(rect());
    m_beforeImageLayer->setVisible(!m_beforeWidget);
    if (m_beforeWidget)
    {
        m_beforeWidget->setGeometry(rect());
        if (!safe)
            return;
        if (m_beforeWidget)
            m_beforeWidget->show();
        if (!safe)
            return;
    }
    m_beforeLayer->raise();
    m_overlay->setGeometry(rect());
    m_overlay->raise();
    if (m_handleWidget)
    {
        const qreal x = m_vertical ? width() / 2. : width() * m_value / 100.;
        const qreal y = m_vertical ? height() * m_value / 100. : height() / 2.;
        m_handleWidget->setGeometry(qFloor(x - 18 + .5), qFloor(y - 18 + .5), 36, 36);
        if (!safe)
            return;
        if (m_handleWidget)
            m_handleWidget->show();
        if (!safe)
            return;
    }
    refreshOverlay();
}
void ECompare::refreshOverlay()
{
    m_overlay->update();
    for (auto *host = parentWidget(); host && qobject_cast<EContainer *>(host); host = host->parentWidget())
        host->update(QRect(mapTo(host, QPoint()), size()).adjusted(-18, -18, 18, 18));
}
void ECompare::paintOverlay(QPainter &painter) const
{
    const QPointF point(m_vertical ? width() / 2. : width() * m_value / 100.,
                        m_vertical ? height() * m_value / 100. : height() / 2.);
    painter.fillRect(m_vertical ? QRect(0, qFloor(point.y() - 1 + .5), width(), 2)
                                : QRect(qFloor(point.x() - 1 + .5), 0, 2, height()),
                     Qt::white);
    const QRectF handle(qFloor(point.x() - 18 + .5), qFloor(point.y() - 18 + .5), 36, 36);
    EControlStyle::drawSurface(
        painter, handle, 18, EControlStyle::tokens().surface, ETheme::instance()->primary(), hasFocus() ? 2 : 1);
    if (!m_handleWidget)
    {
        painter.save();
        // Qt Quick rounds the rectangle and the glyph origin independently.
        QFont iconFont("EIcons");
        iconFont.setPixelSize(18);
        const bool oddHeight = QFontMetrics(iconFont).height() % 2;
        painter.translate(
            QPointF(oddHeight && m_vertical ? qRound(point.x()) : qFloor(point.x()),
                    oddHeight ? m_vertical ? qFloor(point.y()) : qRound(point.y()) - 1 : qRound(point.y())));
        if (m_vertical)
            painter.rotate(90);
        EControlStyle::drawIcon(painter,
                                QRectF(-9, -9, 18, 18),
                                int(EIcons::IconType::ARROW_RIGHT_ARROW_LEFT),
                                ETheme::instance()->primary(),
                                18);
        painter.restore();
    }
}
void ECompare::drawOverflow(QPainter &painter, QWidget *host) const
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
    paintOverlay(painter);
    if (m_handleWidget && !rect().contains(m_handleWidget->geometry()))
        m_handleWidget->render(&painter, m_handleWidget->pos(), {}, QWidget::DrawChildren);
    painter.restore();
}
bool ECompare::event(QEvent *event)
{
    QPointer<ECompare> safe(this);
    const bool result = QWidget::event(event);
    if (!safe)
        return result;
    if (event->type() == QEvent::Resize)
    {
        arrange();
        if (!safe)
            return result;
        for (auto *host = parentWidget(); host && qobject_cast<EContainer *>(host); host = host->parentWidget())
            host->update();
    }
    else if (event->type() == QEvent::Move)
        for (auto *host = parentWidget(); host && qobject_cast<EContainer *>(host); host = host->parentWidget())
            host->update();
    else if (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
        refreshOverlay();
    return result;
}
void ECompare::moveTo(const QPoint &point)
{
    setValue(m_vertical ? point.y() * 100. / qMax(1, height()) : point.x() * 100. / qMax(1, width()));
}
void ECompare::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        QPointer<ECompare> safe(this);
        setFocus();
        if (safe)
            moveTo(event->pos());
    }
}
void ECompare::mouseMoveEvent(QMouseEvent *event)
{
    if (m_hover || event->buttons() & Qt::LeftButton)
        moveTo(event->pos());
}
void ECompare::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Home)
        setValue(0);
    else if (event->key() == Qt::Key_End)
        setValue(100);
    else if (event->key() == Qt::Key_Left || event->key() == Qt::Key_Up)
        setValue(m_value - 1);
    else if (event->key() == Qt::Key_Right || event->key() == Qt::Key_Down)
        setValue(m_value + 1);
    else
        QWidget::keyPressEvent(event);
}
}
