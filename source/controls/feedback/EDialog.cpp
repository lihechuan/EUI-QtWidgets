#include <cmath>
#include <QTimer>
#include <atomic>
#include <memory>
#include <QScreen>
#include <QPainter>
#include <QKeyEvent>
#include <QHideEvent>
#include <QShowEvent>
#include <QCloseEvent>
#include <QMouseEvent>
#include <QApplication>
#include <QGraphicsEffect>
#include <QPropertyAnimation>

#include "EFeedback.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class DialogOpacityEffect : public QGraphicsEffect
{
public:
    qreal opacity = 1;

protected:
    void draw(QPainter *painter) override;
};
void DialogOpacityEffect::draw(QPainter *painter)
{
    painter->setOpacity(painter->opacity() * opacity);
    drawSource(painter);
}
class DialogAnimation : public QPropertyAnimation
{
public:
    explicit DialogAnimation(QObject *target);

    void smooth(qreal start, qreal end, int limit);

    std::function<void(const QVariant &)> render;

protected:
    void updateCurrentValue(const QVariant &value) override;
    QVariant interpolated(const QVariant &from, const QVariant &to, qreal progress) const override;

private:
    qreal m_time  = 0;
    bool m_smooth = false;
};
DialogAnimation::DialogAnimation(QObject *target) : QPropertyAnimation(target, "windowOpacity", target)
{
}
void DialogAnimation::updateCurrentValue(const QVariant &value)
{
    QPropertyAnimation::updateCurrentValue(value);
    if (render)
        render(value);
}
void DialogAnimation::smooth(qreal start, qreal end, int limit)
{
    m_time   = qMin(qAbs(end - start) / 5., limit / 1000.);
    m_smooth = true;
    setEasingCurve(QEasingCurve::Linear);
    setDuration(m_time > 0 ? int(std::ceil(m_time * 1000)) + 32 : 0);
    setStartValue(start);
    setEndValue(end);
}
QVariant DialogAnimation::interpolated(const QVariant &from, const QVariant &to, qreal progress) const
{
    if (!m_smooth)
        return QPropertyAnimation::interpolated(from, to, progress);
    const qreal time = currentTime() / 1000.;
    if (time >= m_time)
        return to;
    const qreal eased = QEasingCurve(QEasingCurve::InOutQuad).valueForProgress(time / m_time);
    return from.toReal() + (to.toReal() - from.toReal()) * eased;
}
class DialogOverlay : public QWidget
{
public:
    explicit DialogOverlay(QWidget *parent);

    void fade(bool visible, int duration);
    void renderDialog(EDialog *dialog, qreal opacity = 1, qreal scale = 1);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    qreal m_scale      = 1;
    qreal m_opacity    = 1;
    qreal m_dimOpacity = 0;
    QVariantAnimation *m_fade;
    QPointer<EDialog> m_dialog;
};
DialogOverlay::DialogOverlay(QWidget *parent) : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    m_fade = new QVariantAnimation(this);
    m_fade->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_fade,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_dimOpacity = value.toReal();
                update();
            });
}
void DialogOverlay::fade(bool visible, int duration)
{
    const qreal start = m_dimOpacity;
    m_fade->stop();
    m_fade->setDuration(duration);
    m_fade->setStartValue(start);
    m_fade->setEndValue(visible ? 1. : 0.);
    m_fade->start();
}
void DialogOverlay::renderDialog(EDialog *dialog, qreal opacity, qreal scale)
{
    m_dialog  = dialog;
    m_opacity = opacity;
    m_scale   = scale;
    update();
}
void DialogOverlay::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    auto color = property("color").value<QColor>();
    painter.setOpacity(property("transitionOpacity").isValid() ? property("transitionOpacity").toReal() : m_dimOpacity);
    painter.fillRect(rect(), color);
    painter.setOpacity(1.);
    if (m_dialog)
    {
        const QPoint origin  = m_dialog->pos() - parentWidget()->mapToGlobal(QPoint());
        const QPointF center = origin + QPointF(m_dialog->width() / 2., m_dialog->height() / 2.);
        painter.translate(center);
        painter.scale(m_scale, m_scale);
        painter.translate(-QPointF(m_dialog->width() / 2., m_dialog->height() / 2.));
        auto *effect = dynamic_cast<DialogOpacityEffect *>(m_dialog->graphicsEffect());
        if (effect)
            effect->opacity = float(m_opacity);
        m_dialog->render(&painter);
        if (effect)
            effect->opacity = 1;
    }
}
}
class EDialog::State
{
public:
    EText *text;
    EText *title;
    qreal top = 0;
    EButton *cancel;
    bool dim = true;
    QWidget *footer;
    QWidget *header;
    EContainer *body;
    EButton *confirm;
    QTimer openTimer;
    qreal radius = 8;
    QColor textColor;
    QTimer closeTimer;
    QPoint dragOrigin;
    bool modal    = true;
    int openDelay = 0;
    QColor titleColor;
    QColor borderColor;
    int closeDelay = 0;
    bool center    = false;
    QPoint dragPosition;
    bool opened  = false;
    bool destroy = false;
    ETextButton *dismiss;
    QRect normalGeometry;
    bool pending     = false;
    quint64 revision = 0;
    bool session     = false;
    bool autofocus   = true;
    QWidget *customFooter;
    QWidget *customHeader;
    bool dragging  = false;
    bool overflow  = false;
    bool showClose = true;
    QColor backgroundColor;
    bool draggable    = false;
    int exitDuration  = 180;
    bool finishing    = false;
    bool reopening    = false;
    bool showCancel   = true;
    bool showFooter   = true;
    bool showHeader   = true;
    bool alignCenter  = true;
    bool closeEscape  = true;
    int enterDuration = 220;
    bool fullscreen   = false;
    QPointer<QWidget> owner;
    bool penetrable    = false;
    bool refreshing    = false;
    bool showConfirm   = true;
    qreal windowMargin = 16;
    bool closeOutside  = true;
    QPointer<QWidget> content;
    bool factoryCreating = false;
    QPropertyAnimation *animation;
    bool factoryAttempted = false;
    int result            = QDialog::Rejected;
    QPointer<DialogOverlay> overlay;
    QPointer<QWidget> previousFocus;
    std::function<bool()> beforeClose;
    QString action       = QStringLiteral("close");
    QColor modalColor    = QColor(0, 0, 0, 128);
    QColor modelessColor = QColor(0, 0, 0, 64);
    std::function<QWidget *(QWidget *)> factory;
    int closeIcon = int(EIcons::IconType::XMARK);
    std::function<void(std::function<void(bool)>)> asyncClose;
};
EDialog::EDialog(QWidget *parent) : QDialog(parent), m_state(new State)
{
    setGraphicsEffect(new DialogOpacityEffect);
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    QDialog::setModal(false);
    m_state->body = new EContainer(this);
    m_state->body->contentLayout()->setContentsMargins(24, 0, 24, 0);
    m_state->body->setSpacing(12);
    m_state->header = new QWidget(this);
    m_state->header->setFixedHeight(52);
    m_state->header->installEventFilter(this);
    auto *headerLayout = new QHBoxLayout(m_state->header);
    headerLayout->setContentsMargins(24, 0, 12, 0);
    headerLayout->setSpacing(8);
    m_state->title = new EText(m_state->header);
    m_state->title->setFont(EControlStyle::font(2, true));
    headerLayout->addWidget(m_state->title, 1);
    m_state->dismiss = new ETextButton(m_state->header);
    m_state->dismiss->setIconSource(closeIcon());
    m_state->dismiss->setIconSize(14);
    m_state->dismiss->setCircle(true);
    m_state->dismiss->setFixedSize(30, 30);
    m_state->dismiss->setObjectName(QStringLiteral("closeButton"));
    headerLayout->addWidget(m_state->dismiss);
    m_state->customHeader = new QWidget(this);
    auto *customHeader    = new QVBoxLayout(m_state->customHeader);
    customHeader->setContentsMargins(0, 0, 0, 0);
    m_state->customHeader->hide();
    m_state->footer = new QWidget(this);
    m_state->footer->setFixedHeight(64);
    auto *footer = new QHBoxLayout(m_state->footer);
    footer->setContentsMargins(24, 0, 24, 0);
    footer->setSpacing(12);
    footer->addStretch();
    m_state->cancel = new EButton(
        EConfigProvider::textFor(this, qobject_cast<EMessageBox *>(this) ? "Cancel" : "Cancel2"), m_state->footer);
    m_state->cancel->setMinimumWidth(80);
    m_state->cancel->setObjectName(QStringLiteral("cancelButton"));
    footer->addWidget(m_state->cancel);
    m_state->confirm = new EButton(
        EConfigProvider::textFor(this, qobject_cast<EMessageBox *>(this) ? "Confirm" : "Confirm2"), m_state->footer);
    m_state->confirm->setMinimumWidth(80);
    m_state->confirm->setStyleType(EStyle::Primary);
    m_state->confirm->setObjectName(QStringLiteral("confirmButton"));
    footer->addWidget(m_state->confirm);
    m_state->customFooter = new QWidget(this);
    auto *customFooter    = new QVBoxLayout(m_state->customFooter);
    customFooter->setContentsMargins(24, 0, 24, 16);
    m_state->customFooter->hide();
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(1, 0, 1, 0);
    box->setSpacing(0);
    box->addWidget(m_state->header);
    box->addWidget(m_state->customHeader);
    box->addWidget(m_state->body, 1);
    box->addWidget(m_state->footer);
    box->addWidget(m_state->customFooter);
    m_state->text = new EText(m_state->body);
    m_state->text->setWordWrap(true);
    m_state->text->hide();
    m_state->body->addWidget(m_state->text);
    m_state->animation                                         = new DialogAnimation(this);
    static_cast<DialogAnimation *>(m_state->animation)->render = [this](const QVariant &value)
    {
        if (qobject_cast<EDrawer *>(this))
            return;
        const qreal progress = m_state->animation->duration() > 0
                                   ? qreal(m_state->animation->currentTime()) / m_state->animation->duration()
                                   : 1;
        const qreal scale    = m_state->finishing
                                   ? 1 - .04 * QEasingCurve(QEasingCurve::InCubic).valueForProgress(progress)
                                   : .94 + .06 * QEasingCurve(QEasingCurve::OutBack).valueForProgress(progress);
        setProperty("euiDialogOpacity", value);
        setProperty("euiDialogScale", scale);
        if (m_state->overlay)
        {
            m_state->overlay->renderDialog(this, value.toReal(), scale);
            setWindowOpacity(0);
        }
    };
    connect(m_state->animation,
            &QPropertyAnimation::finished,
            this,
            [this]
            {
                if (m_state->finishing)
                    finishClose(m_state->result);
                else
                {
                    if (!qobject_cast<EDrawer *>(this))
                    {
                        setWindowOpacity(1.);
                        if (m_state->overlay)
                            m_state->overlay->renderDialog(nullptr);
                    }
                    finishOpen();
                }
            });
    m_state->openTimer.setSingleShot(true);
    m_state->closeTimer.setSingleShot(true);
    connect(&m_state->openTimer, &QTimer::timeout, this, &EDialog::showNow);
    connect(&m_state->closeTimer, &QTimer::timeout, this, [this] { done(m_state->result); });
    connect(m_state->dismiss, &QPushButton::clicked, this, [this] { requestClose(); });
    connect(m_state->confirm, &QPushButton::clicked, this, &EDialog::accept);
    connect(m_state->cancel, &QPushButton::clicked, this, &EDialog::reject);
    connect(ETheme::instance(), &ETheme::changed, this, &EDialog::refreshDialog);
    resize(420, 0);
    refreshDialog();
}
EDialog::~EDialog()
{
    qApp->removeEventFilter(this);
    if (m_state->owner)
        m_state->owner->removeEventFilter(this);
    delete m_state->overlay;
    for (auto *child : findChildren<QObject *>())
        disconnect(child, nullptr, this, nullptr);
}
QString EDialog::title() const
{
    return windowTitle();
}
QString EDialog::text() const
{
    return m_state->text->text();
}
bool EDialog::center() const
{
    return m_state->center;
}
bool EDialog::alignCenter() const
{
    return m_state->alignCenter;
}
bool EDialog::showClose() const
{
    return m_state->showClose;
}
bool EDialog::showHeader() const
{
    return m_state->showHeader;
}
bool EDialog::showFooter() const
{
    return m_state->showFooter;
}
bool EDialog::showCancelButton() const
{
    return m_state->showCancel;
}
bool EDialog::showConfirmButton() const
{
    return m_state->showConfirm;
}
bool EDialog::closeOnEscape() const
{
    return m_state->closeEscape;
}
bool EDialog::closeOnClickOutside() const
{
    return m_state->closeOutside;
}
bool EDialog::modalPenetrable() const
{
    return m_state->penetrable;
}
bool EDialog::modal() const
{
    return m_state->modal;
}
bool EDialog::dim() const
{
    return m_state->dim;
}
bool EDialog::autofocus() const
{
    return m_state->autofocus;
}
bool EDialog::fullscreen() const
{
    return m_state->fullscreen;
}
bool EDialog::destroyOnClose() const
{
    return m_state->destroy;
}
bool EDialog::draggable() const
{
    return m_state->draggable;
}
bool EDialog::overflow() const
{
    return m_state->overflow;
}
bool EDialog::closePending() const
{
    return m_state->pending || m_state->closeTimer.isActive() || m_state->finishing;
}
QString EDialog::closeAction() const
{
    return m_state->action;
}
qreal EDialog::top() const
{
    return m_state->top;
}
qreal EDialog::windowMargin() const
{
    return m_state->windowMargin;
}
qreal EDialog::dialogRadius() const
{
    return m_state->radius;
}
int EDialog::openDelay() const
{
    return m_state->openDelay;
}
int EDialog::closeDelay() const
{
    return m_state->closeDelay;
}
int EDialog::enterDuration() const
{
    return m_state->enterDuration;
}
int EDialog::exitDuration() const
{
    return m_state->exitDuration;
}
int EDialog::closeIcon() const
{
    return m_state->closeIcon;
}
QString EDialog::cancelText() const
{
    return m_state->cancel->text();
}
QString EDialog::confirmText() const
{
    return m_state->confirm->text();
}
EStyle EDialog::confirmStyleType() const
{
    return m_state->confirm->styleType();
}
QWidget *EDialog::loadedContent() const
{
    return m_state->content;
}
QWidget *EDialog::overlayWidget() const
{
    return m_state->overlay;
}
QWidget *EDialog::bodyWidget() const
{
    return m_state->body;
}
EButton *EDialog::confirmButton() const
{
    return m_state->confirm;
}
EButton *EDialog::cancelButton() const
{
    return m_state->cancel;
}
void EDialog::setTitle(const QString &value)
{
    setWindowTitle(value);
    m_state->title->setText(value);
    refreshDialog();
}
void EDialog::setText(const QString &value)
{
    m_state->text->setText(value);
    m_state->text->setVisible(!value.isEmpty());
    refreshDialog();
}
void EDialog::setTextFormat(Qt::TextFormat format)
{
    m_state->text->setTextFormat(format);
}
void EDialog::setCenter(bool value)
{
    m_state->center = value;
    refreshDialog();
}
void EDialog::setAlignCenter(bool value)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnAlignCenter", true);
    m_state->alignCenter = value;
    if (isVisible())
        positionDialog();
}
void EDialog::setShowClose(bool value)
{
    m_state->showClose = value;
    refreshDialog();
}
void EDialog::setShowHeader(bool value)
{
    m_state->showHeader = value;
    refreshDialog();
}
void EDialog::setShowFooter(bool value)
{
    m_state->showFooter = value;
    refreshDialog();
}
void EDialog::setShowCancelButton(bool value)
{
    m_state->showCancel = value;
    refreshDialog();
}
void EDialog::setShowConfirmButton(bool value)
{
    m_state->showConfirm = value;
    refreshDialog();
}
void EDialog::setCloseOnEscape(bool value)
{
    m_state->closeEscape = value;
}
void EDialog::setCloseOnClickOutside(bool value)
{
    m_state->closeOutside = value;
}
void EDialog::setModalPenetrable(bool value)
{
    m_state->penetrable = value;
    syncOverlay();
}
void EDialog::setModal(bool value)
{
    m_state->modal = value;
    syncOverlay();
}
void EDialog::setDim(bool value)
{
    m_state->dim = value;
    syncOverlay();
}
void EDialog::setAutofocus(bool value)
{
    m_state->autofocus = value;
    setAttribute(Qt::WA_ShowWithoutActivating, !value);
}
void EDialog::setFullscreen(bool value)
{
    if (m_state->fullscreen == value)
        return;
    if (value)
        m_state->normalGeometry = geometry();
    m_state->fullscreen = value;
    if (!value && m_state->normalGeometry.isValid())
        setGeometry(m_state->normalGeometry);
    if (isVisible())
        positionDialog();
}
void EDialog::setDestroyOnClose(bool value)
{
    m_state->destroy = value;
}
void EDialog::setDraggable(bool value)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnDraggable", true);
    m_state->draggable = value;
}
void EDialog::setOverflow(bool value)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnOverflow", true);
    m_state->overflow = value;
}
void EDialog::setTop(qreal value)
{
    if (qIsFinite(value))
    {
        m_state->top = value;
        if (isVisible())
            positionDialog();
    }
}
void EDialog::setWindowMargin(qreal value)
{
    if (qIsFinite(value))
    {
        m_state->windowMargin = qMax(qreal(0), value);
        if (isVisible())
            positionDialog();
    }
}
void EDialog::setDialogRadius(qreal value)
{
    if (qIsFinite(value))
    {
        m_state->radius = qMax(qreal(0), value);
        update();
    }
}
void EDialog::setOpenDelay(int value)
{
    m_state->openDelay = qMax(0, value);
}
void EDialog::setCloseDelay(int value)
{
    m_state->closeDelay = qMax(0, value);
}
void EDialog::setEnterDuration(int value)
{
    m_state->enterDuration = qMax(0, value);
}
void EDialog::setExitDuration(int value)
{
    m_state->exitDuration = qMax(0, value);
}
void EDialog::setCloseIcon(int value)
{
    m_state->closeIcon = value;
    m_state->dismiss->setIconSource(value);
}
void EDialog::setCancelText(const QString &value)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnCancelText", true);
    m_state->cancel->setText(value);
}
void EDialog::setConfirmText(const QString &value)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnConfirmText", true);
    m_state->confirm->setText(value);
}
void EDialog::setConfirmStyleType(EStyle value)
{
    m_state->confirm->setStyleType(value);
}
void EDialog::setTextColor(const QColor &value)
{
    m_state->textColor = value;
    refreshDialog();
}
void EDialog::setTitleColor(const QColor &value)
{
    m_state->titleColor = value;
    refreshDialog();
}
void EDialog::setBorderColor(const QColor &value)
{
    m_state->borderColor = value;
    refreshDialog();
}
void EDialog::setBackgroundColor(const QColor &value)
{
    m_state->backgroundColor = value;
    refreshDialog();
}
void EDialog::setModalOverlayColor(const QColor &value)
{
    m_state->modalColor = value;
    syncOverlay();
}
void EDialog::setModelessOverlayColor(const QColor &value)
{
    m_state->modelessColor = value;
    syncOverlay();
}
void EDialog::setBeforeClose(std::function<bool()> handler)
{
    m_state->beforeClose = std::move(handler);
    m_state->asyncClose  = {};
}
void EDialog::setAsyncBeforeClose(std::function<void(std::function<void(bool)>)> handler)
{
    m_state->asyncClose  = std::move(handler);
    m_state->beforeClose = {};
}
void EDialog::setContent(QWidget *widget)
{
    if (!widget || widget == this || widget->isAncestorOf(this) || widget == m_state->body)
        return;
    m_state->body->addWidget(widget);
    widget->show();
}
void EDialog::replaceSlot(QWidget *host, QWidget *widget)
{
    if (widget == this || widget && (widget->isAncestorOf(this) || widget->isAncestorOf(host)))
        return;
    while (auto *item = host->layout()->takeAt(0))
    {
        if (auto *old = item->widget())
        {
            old->hide();
            old->setParent(this);
        }
        delete item;
    }
    if (widget)
    {
        host->layout()->addWidget(widget);
        widget->show();
    }
    refreshDialog();
}
void EDialog::setHeaderWidget(QWidget *widget)
{
    replaceSlot(m_state->customHeader, widget);
}
void EDialog::setFooterWidget(QWidget *widget)
{
    replaceSlot(m_state->customFooter, widget);
}
void EDialog::setContentFactory(std::function<QWidget *(QWidget *)> factory)
{
    ++m_state->revision;
    m_state->pending          = false;
    m_state->factory          = std::move(factory);
    m_state->factoryAttempted = false;
    if (m_state->content)
    {
        m_state->content->hide();
        m_state->content->deleteLater();
        m_state->content.clear();
    }
    if (isVisible())
        ensureContent();
}
void EDialog::ensureContent()
{
    if (m_state->content || !m_state->factory || m_state->factoryCreating || m_state->factoryAttempted)
        return;
    m_state->factoryAttempted = true;
    m_state->factoryCreating  = true;
    const auto factory        = m_state->factory;
    const auto revision       = m_state->revision;
    QPointer<EDialog> guard(this);
    QWidget *widget = nullptr;
    try
    {
        widget = factory(m_state->body);
    }
    catch (...)
    {
        if (guard)
        {
            m_state->factoryCreating = false;
            emit loadFailed(QStringLiteral("Content factory failed"));
        }
        return;
    }
    if (!guard)
        return;
    m_state->factoryCreating = false;
    if (!widget || widget == this || widget == m_state->body || widget->isAncestorOf(this))
    {
        emit loadFailed(QStringLiteral("Invalid dialog content"));
        return;
    }
    if (revision != m_state->revision)
    {
        if (!widget->parent() || widget->parent() == m_state->body)
            widget->deleteLater();
        QTimer::singleShot(0,
                           this,
                           [this]
                           {
                               if (isVisible())
                                   ensureContent();
                           });
        return;
    }
    m_state->content = widget;
    setContent(widget);
}
void EDialog::refreshDialog()
{
    if (m_state->refreshing)
        return;
    m_state->refreshing = true;
    const auto tokens   = EControlStyle::tokens();
    const bool drawer   = qobject_cast<EDrawer *>(this);
    auto *box           = static_cast<QVBoxLayout *>(layout());
    box->setContentsMargins(drawer ? 24 : 0, drawer ? 24 : 0, drawer ? 24 : 0, drawer ? 24 : 0);
    box->setSpacing(drawer ? 24 : 0);
    auto *headerLayout = static_cast<QHBoxLayout *>(m_state->header->layout());
    headerLayout->setContentsMargins(drawer ? 0 : 24, 0, drawer ? 0 : 12, 0);
    headerLayout->setSpacing(drawer ? 0 : 8);
    m_state->header->setFixedHeight(drawer ? 32 : 52);
    auto titleFont = EControlStyle::font(2, true);
    titleFont.setPixelSize(drawer ? 18 : 16);
    m_state->title->setFont(titleFont);
    m_state->title->setProperty("euiTextOffsetY", -qreal(m_state->title->sizeHint().height() % 2) / 2);
    m_state->dismiss->setFixedSize(drawer ? 32 : 30, drawer ? 32 : 30);
    m_state->dismiss->setIconSize(drawer ? 16 : 14);
    m_state->title->setText(windowTitle());
    m_state->title->setColor(m_state->titleColor.isValid() ? m_state->titleColor : tokens.textPrimary);
    m_state->text->setColor(m_state->textColor.isValid() ? m_state->textColor : tokens.textRegular);
    m_state->title->setAlignment(center() ? Qt::AlignCenter : Qt::AlignLeft | Qt::AlignVCenter);
    const bool headerSlot = m_state->customHeader->layout()->count() > 0,
               footerSlot = m_state->customFooter->layout()->count() > 0;
    m_state->header->setVisible(showHeader() && !headerSlot && (!title().isEmpty() || showClose()));
    m_state->customHeader->setVisible(showHeader() && headerSlot);
    m_state->dismiss->setVisible(showClose());
    m_state->footer->setVisible(showFooter() && !footerSlot && (showCancelButton() || showConfirmButton()));
    m_state->customFooter->setVisible((drawer || showFooter()) && footerSlot);
    m_state->cancel->setVisible(showCancelButton());
    m_state->confirm->setVisible(showConfirmButton());
    auto *footer = static_cast<QHBoxLayout *>(m_state->footer->layout());
    footer->setContentsMargins(20, 0, 20, 0);
    footer->setAlignment(center() ? Qt::AlignHCenter : Qt::AlignRight);
    m_state->body->contentLayout()->setContentsMargins(
        drawer ? 0 : 24, drawer ? 0 : 24, drawer ? 0 : 24, drawer ? 0 : 24);
    m_state->body->setSpacing(drawer ? 24 : qobject_cast<EMessageBox *>(this) ? 12 : 16);
    m_state->customFooter->layout()->setContentsMargins(drawer ? 0 : 24, 0, drawer ? 0 : 24, drawer ? 0 : 16);
    m_state->refreshing = false;
    update();
}
void EDialog::open()
{
    openDialog();
}
bool EDialog::openDialog()
{
    if (!isEnabled())
        return false;
    m_state->closeTimer.stop();
    if (isVisible() && !m_state->finishing)
        return true;
    m_state->reopening = isVisible() && m_state->finishing;
    m_state->animation->stop();
    m_state->pending   = false;
    m_state->finishing = false;
    ++m_state->revision;
    m_state->opened = false;
    if (openDelay() > 0)
        m_state->openTimer.start(openDelay());
    else
        showNow();
    return true;
}
void EDialog::inheritConfiguration()
{
    const bool applying = property("euiApplyingConfig").toBool();
    setProperty("euiApplyingConfig", true);
    if (!property("euiOwnAlignCenter").toBool())
        setAlignCenter(EConfigProvider::optionFor(this, "dialog", "alignCenter", true).toBool());
    if (!property("euiOwnDraggable").toBool())
        setDraggable(EConfigProvider::optionFor(this, "dialog", "draggable", false).toBool());
    if (!property("euiOwnOverflow").toBool())
        setOverflow(EConfigProvider::optionFor(this, "dialog", "overflow", false).toBool());
    if (!property("euiOwnConfirmText").toBool())
        setConfirmText(EConfigProvider::textFor(this, qobject_cast<EMessageBox *>(this) ? "Confirm" : "Confirm2"));
    if (!property("euiOwnCancelText").toBool())
        setCancelText(EConfigProvider::textFor(this, qobject_cast<EMessageBox *>(this) ? "Cancel" : "Cancel2"));
    setProperty("euiApplyingConfig", applying);
}
void EDialog::showNow()
{
    if (!isEnabled())
        return;
    inheritConfiguration();
    QPointer<EDialog> guard(this);
    ensureContent();
    if (!guard)
        return;
    const bool visible = isVisible();
    if (!visible)
        m_state->previousFocus = QApplication::focusWidget();
    refreshDialog();
    positionDialog();
    show();
    resize(size().expandedTo(minimumSizeHint()));
    positionDialog();
    if (visible && !m_state->opened)
    {
        syncOverlay();
        configureTransition(m_state->animation, true);
        m_state->animation->start();
        if (m_state->reopening)
        {
            // Popup 取消尚未完成的退出时会在重入开始处发出 opened。
            m_state->reopening = false;
            finishOpen();
        }
    }
    EConfigProvider::stackOverlay(this, EConfigProvider::valueFor(this, "zIndex", 0).toInt());
}
void EDialog::positionDialog()
{
    auto *owner       = parentWidget() ? parentWidget()->window() : nullptr;
    const auto bounds = owner ? QRect(owner->mapToGlobal(QPoint()), owner->size()) : screen()->availableGeometry();
    if (fullscreen())
    {
        setGeometry(bounds);
        return;
    }
    const int margin  = qRound(windowMargin());
    const int maximum = qMax(0, bounds.width() - margin * 2);
    resize(qMin(width(), maximum), qMin(height(), qMax(0, bounds.height() - margin * 2)));
    move(bounds.left() + qRound((bounds.width() - width()) / 2.),
         bounds.top() + (alignCenter() ? qRound((bounds.height() - height()) / 2.) : qRound(top())));
}
void EDialog::resetPosition()
{
    positionDialog();
}
bool EDialog::close()
{
    return requestClose();
}
bool EDialog::requestClose()
{
    return processClose(QStringLiteral("close"));
}
bool EDialog::processClose(const QString &action)
{
    return beginClose(action, QDialog::Rejected);
}
bool EDialog::beginClose(const QString &action, int result)
{
    m_state->openTimer.stop();
    if (!isVisible() || closePending())
        return false;
    const auto sync     = m_state->beforeClose;
    const auto async    = m_state->asyncClose;
    const auto revision = m_state->revision;
    m_state->pending    = true;
    QPointer<EDialog> guard(this);
    auto commit = [guard, revision, result, action](bool allowed)
    {
        if (!guard || guard->m_state->revision != revision)
            return;
        guard->m_state->pending = false;
        if (!allowed)
        {
            emit guard->closeRejected();
            return;
        }
        guard->m_state->result = result;
        guard->m_state->action = action;
        if (guard->closeDelay() > 0)
            guard->m_state->closeTimer.start(guard->closeDelay());
        else
            guard->done(result);
    };
    try
    {
        if (async)
        {
            auto settled = std::make_shared<std::atomic_bool>(false);
            async(
                [commit, settled](bool allowed)
                {
                    if (settled->exchange(true))
                        return;
                    QMetaObject::invokeMethod(
                        qApp, [commit, allowed] { commit(allowed); }, Qt::QueuedConnection);
                });
        }
        else
        {
            const bool allowed = !sync || sync();
            if (guard)
                commit(allowed);
            return allowed;
        }
    }
    catch (...)
    {
        if (guard && revision == m_state->revision)
        {
            ++m_state->revision;
            m_state->pending = false;
            emit closeRejected();
        }
        return false;
    }
    return true;
}
void EDialog::accept()
{
    if (isEnabled())
        done(QDialog::Accepted);
}
void EDialog::reject()
{
    if (isEnabled())
        done(QDialog::Rejected);
}
void EDialog::done(int result)
{
    if (!isVisible() || m_state->finishing)
        return;
    m_state->result  = result;
    m_state->pending = false;
    m_state->closeTimer.stop();
    m_state->animation->stop();
    m_state->finishing = true;
    if (m_state->overlay && !qobject_cast<EDrawer *>(this))
        m_state->overlay->fade(false, enterDuration());
    configureTransition(m_state->animation, false);
    m_state->animation->start();
}
void EDialog::configureTransition(QPropertyAnimation *animation, bool entering)
{
    animation->setDuration(entering ? enterDuration() : exitDuration());
    animation->setEasingCurve(entering ? QEasingCurve::OutCubic : QEasingCurve::InCubic);
    animation->setStartValue(entering ? 0. : 1.);
    animation->setEndValue(entering ? 1. : 0.);
}
void EDialog::finishOpen()
{
    if (!isVisible() || !m_state->session || m_state->finishing || m_state->opened)
        return;
    m_state->opened = true;
    if (!qobject_cast<EDrawer *>(this) && m_state->animation->state() == QAbstractAnimation::Stopped)
    {
        setWindowOpacity(1.);
        if (m_state->overlay)
            m_state->overlay->renderDialog(nullptr);
    }
    const auto revision = m_state->revision;
    QTimer::singleShot(0,
                       this,
                       [this, revision]
                       {
                           if (!isVisible() || m_state->finishing || revision != m_state->revision)
                               return;
                           QPointer<EDialog> guard(this);
                           emit opened();
                           if (guard)
                               emit openAutoFocused();
                       });
}
void EDialog::finishClose(int result)
{
    m_state->finishing = false;
    m_state->animation->stop();
    m_state->closeTimer.stop();
    QDialog::done(result);
}
void EDialog::syncOverlay()
{
    auto *owner = parentWidget() ? parentWidget()->window() : nullptr;
    if (owner != m_state->owner)
    {
        if (m_state->owner)
            m_state->owner->removeEventFilter(this);
        delete m_state->overlay;
        m_state->owner = owner;
        if (owner)
            owner->installEventFilter(this);
    }
    if (!owner)
        return;
    if (!m_state->overlay)
    {
        m_state->overlay = new DialogOverlay(owner);
        m_state->overlay->installEventFilter(this);
    }
    m_state->overlay->setGeometry(owner->rect());
    m_state->overlay->setProperty(
        "color", dim() ? (modal() ? m_state->modalColor : m_state->modelessColor) : QColor(Qt::transparent));
    m_state->overlay->setAttribute(Qt::WA_TransparentForMouseEvents, !modal() && modalPenetrable());
    m_state->overlay->setVisible(isVisible());
    if (isVisible())
    {
        m_state->overlay->raise();
        if (!qobject_cast<EDrawer *>(this))
            m_state->overlay->fade(!m_state->finishing, enterDuration());
    }
    m_state->overlay->update();
}
void EDialog::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    if (m_state->session)
        return;
    ++m_state->revision;
    m_state->session = true;
    m_state->opened  = false;
    m_state->action  = QStringLiteral("close");
    m_state->pending = false;
    inheritConfiguration();
    QPointer<EDialog> guard(this);
    ensureContent();
    if (!guard)
        return;
    refreshDialog();
    syncOverlay();
    qApp->installEventFilter(this);
    configureTransition(m_state->animation, true);
    m_state->animation->start();
    if (autofocus())
    {
        auto *focus = loadedContent() ? loadedContent() : m_state->confirm;
        focus->setFocus(Qt::PopupFocusReason);
    }
    if (!guard)
        return;
}
void EDialog::hideEvent(QHideEvent *event)
{
    QDialog::hideEvent(event);
    if (!m_state->session)
        return;
    m_state->session   = false;
    m_state->opened    = false;
    m_state->reopening = false;
    ++m_state->revision;
    m_state->pending   = false;
    m_state->finishing = false;
    m_state->openTimer.stop();
    m_state->closeTimer.stop();
    m_state->animation->stop();
    qApp->removeEventFilter(this);
    if (m_state->overlay)
    {
        m_state->overlay->fade(false, 0);
        m_state->overlay->renderDialog(nullptr);
        m_state->overlay->hide();
    }
    if (destroyOnClose() && m_state->content)
    {
        m_state->content->hide();
        m_state->content->deleteLater();
        m_state->content.clear();
    }
    m_state->factoryAttempted = false;
    const auto focus          = m_state->previousFocus;
    QPointer<EDialog> guard(this);
    if (focus && focus->isEnabled() && focus->isVisible())
        focus->setFocus(Qt::PopupFocusReason);
    if (!guard)
        return;
    const auto revision = m_state->revision;
    QTimer::singleShot(0,
                       this,
                       [this, revision]
                       {
                           if (revision != m_state->revision || isVisible())
                               return;
                           QPointer<EDialog> guard(this);
                           emit closed();
                           if (guard)
                               emit closeAutoFocused();
                       });
}
void EDialog::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const auto tokens = EControlStyle::tokens();
    EControlStyle::drawSurface(painter,
                               rect(),
                               fullscreen() ? 0 : dialogRadius(),
                               m_state->backgroundColor.isValid() ? m_state->backgroundColor : tokens.surface,
                               m_state->borderColor.isValid() ? m_state->borderColor : tokens.border);
}
void EDialog::closeEvent(QCloseEvent *event)
{
    event->ignore();
    requestClose();
}
void EDialog::changeEvent(QEvent *event)
{
    QDialog::changeEvent(event);
    if (event->type() == QEvent::WindowTitleChange && m_state)
        refreshDialog();
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        hide();
}
void EDialog::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape)
    {
        if (closeOnEscape())
            requestClose();
        event->accept();
        return;
    }
    QDialog::keyPressEvent(event);
}
bool EDialog::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_state->owner && isVisible() && (event->type() == QEvent::Resize || event->type() == QEvent::Move))
    {
        syncOverlay();
        positionDialog();
    }
    if (watched == m_state->overlay)
    {
        if (event->type() == QEvent::MouseButtonPress)
        {
            if (closeOnClickOutside())
                requestClose();
            return true;
        }
        if (event->type() == QEvent::KeyPress && static_cast<QKeyEvent *>(event)->key() == Qt::Key_Escape)
        {
            if (closeOnEscape())
                requestClose();
            return true;
        }
    }
    if (event->type() == QEvent::KeyPress && isVisible() && static_cast<QKeyEvent *>(event)->key() == Qt::Key_Escape)
    {
        auto *widget = qobject_cast<QWidget *>(watched);
        if (widget && (widget == this || isAncestorOf(widget)))
        {
            if (closeOnEscape())
                requestClose();
            return true;
        }
    }
    if (watched == m_state->header && draggable() && !fullscreen())
    {
        if (event->type() == QEvent::MouseButtonPress)
        {
            auto *mouse = static_cast<QMouseEvent *>(event);
            if (mouse->button() == Qt::LeftButton)
            {
                m_state->dragging     = true;
                m_state->dragOrigin   = mouse->globalPos();
                m_state->dragPosition = pos();
                return true;
            }
        }
        if (event->type() == QEvent::MouseMove && m_state->dragging)
        {
            auto point = m_state->dragPosition + static_cast<QMouseEvent *>(event)->globalPos() - m_state->dragOrigin;
            if (!overflow() && m_state->owner)
            {
                const auto origin = m_state->owner->mapToGlobal(QPoint());
                point.setX(qBound(origin.x(), point.x(), origin.x() + qMax(0, m_state->owner->width() - width())));
                point.setY(qBound(origin.y(), point.y(), origin.y() + qMax(0, m_state->owner->height() - height())));
            }
            move(point);
            return true;
        }
        if (event->type() == QEvent::MouseButtonRelease)
            m_state->dragging = false;
    }
    return QDialog::eventFilter(watched, event);
}
EDrawer::EDrawer(QWidget *parent) : EDialog(parent), m_grip(new QWidget(this))
{
    setShowFooter(false);
    setDialogRadius(4);
    setEnterDuration(200);
    setExitDuration(200);
    m_grip->setObjectName(QStringLiteral("drawerResizeHandle"));
    m_grip->installEventFilter(this);
    m_grip->hide();
}
Qt::Edge EDrawer::edge() const
{
    return m_edge;
}
qreal EDrawer::position() const
{
    return m_position;
}
void EDrawer::setPosition(qreal position)
{
    if (!qIsFinite(position))
        return;
    position           = qBound(qreal(0), position, qreal(1));
    const bool changed = !qFuzzyCompare(m_position, position);
    m_position         = position;
    positionDialog();
    if (auto *overlay = overlayWidget())
    {
        overlay->setProperty("transitionOpacity", m_position);
        overlay->update();
    }
    if (changed)
        emit positionChanged();
}
void EDrawer::configureTransition(QPropertyAnimation *animation, bool entering)
{
    setWindowOpacity(1.);
    animation->setPropertyName("position");
    static_cast<DialogAnimation *>(animation)->smooth(
        m_position, entering ? 1. : 0., entering ? enterDuration() : exitDuration());
}
bool EDrawer::resizable() const
{
    return m_resizable;
}
qreal EDrawer::minimumSize() const
{
    return m_minimumSize;
}
QVariant EDrawer::drawerSize() const
{
    return m_drawerSize;
}
qreal EDrawer::resolvedSize() const
{
    auto text             = drawerSize().toString().trimmed();
    const bool percentage = text.endsWith('%');
    if (percentage)
        text.chop(1);
    bool okay        = false;
    const auto value = text.toDouble(&okay);
    auto *owner      = parentWidget() ? parentWidget()->window() : nullptr;
    const int extent =
        owner ? (edge() == Qt::LeftEdge || edge() == Qt::RightEdge ? owner->width() : owner->height()) : 0;
    return okay && qIsFinite(value) ? qMax(qreal(0), percentage ? value * extent / 100 : value) : 0;
}
void EDrawer::setRight(bool right)
{
    setEdge(right ? Qt::RightEdge : Qt::LeftEdge);
}
void EDrawer::setEdge(Qt::Edge edge)
{
    if (edge != Qt::LeftEdge && edge != Qt::RightEdge && edge != Qt::TopEdge && edge != Qt::BottomEdge)
        return;
    m_edge = edge;
    if (isVisible())
        positionDialog();
}
void EDrawer::setResizable(bool resizable)
{
    m_resizable = resizable;
    m_grip->setVisible(resizable);
    if (isVisible())
        positionDialog();
}
void EDrawer::setMinimumSize(qreal size)
{
    if (qIsFinite(size))
        m_minimumSize = qMax(qreal(0), size);
}
void EDrawer::setDrawerSize(const QVariant &size)
{
    m_drawerSize = size;
    if (isVisible())
        positionDialog();
}
void EDrawer::positionDialog()
{
    auto *owner           = parentWidget() ? parentWidget()->window() : nullptr;
    const auto bounds     = owner ? QRect(owner->mapToGlobal(QPoint()), owner->size()) : screen()->availableGeometry();
    const bool horizontal = edge() == Qt::LeftEdge || edge() == Qt::RightEdge;
    const int size        = qRound(qMin(resolvedSize(), qreal(horizontal ? bounds.width() : bounds.height())));
    const int offset      = qRound(size * (1 - m_position));
    setGeometry(
        edge() == Qt::RightEdge ? bounds.right() - size + 1 + offset : bounds.left() - (horizontal ? offset : 0),
        edge() == Qt::BottomEdge ? bounds.bottom() - size + 1 + offset : bounds.top() - (horizontal ? 0 : offset),
        horizontal ? size : bounds.width(),
        horizontal ? bounds.height() : size);
    const auto visible = rect().intersected(QRect(bounds.topLeft() - pos(), bounds.size()));
    if (visible == rect())
        clearMask();
    else
        setMask(visible.isEmpty() ? QRegion(-2, -2, 1, 1) : QRegion(visible));
    m_grip->setCursor(horizontal ? Qt::SizeHorCursor : Qt::SizeVerCursor);
    m_grip->setGeometry(edge() == Qt::LeftEdge ? width() - 6 : 0,
                        edge() == Qt::TopEdge ? height() - 6 : 0,
                        horizontal ? 6 : width(),
                        horizontal ? height() : 6);
    m_grip->setVisible(resizable());
    m_grip->raise();
}
void EDrawer::resizeEvent(QResizeEvent *event)
{
    EDialog::resizeEvent(event);
    const bool horizontal = edge() == Qt::LeftEdge || edge() == Qt::RightEdge;
    m_grip->setGeometry(edge() == Qt::LeftEdge ? width() - 6 : 0,
                        edge() == Qt::TopEdge ? height() - 6 : 0,
                        horizontal ? 6 : width(),
                        horizontal ? height() : 6);
    m_grip->raise();
}
bool EDrawer::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_grip && resizable())
    {
        const bool horizontal = edge() == Qt::LeftEdge || edge() == Qt::RightEdge;
        if (event->type() == QEvent::MouseButtonPress)
        {
            auto *mouse = static_cast<QMouseEvent *>(event);
            if (mouse->button() == Qt::LeftButton)
            {
                m_resizing     = true;
                m_resizeOrigin = mouse->globalPos();
                m_initialSize  = horizontal ? width() : height();
                emit resizeStarted(m_initialSize);
                return true;
            }
        }
        if (event->type() == QEvent::MouseMove && m_resizing)
        {
            auto *owner = parentWidget() ? parentWidget()->window() : nullptr;
            if (!owner)
                return true;
            const auto delta  = static_cast<QMouseEvent *>(event)->globalPos() - m_resizeOrigin;
            const int maximum = horizontal ? owner->width() : owner->height();
            const int sign    = edge() == Qt::LeftEdge || edge() == Qt::TopEdge ? 1 : -1;
            const qreal size  = qBound(qMin(minimumSize(), qreal(maximum)),
                                      m_initialSize + sign * (horizontal ? delta.x() : delta.y()),
                                      qreal(maximum));
            setDrawerSize(size);
            emit resized(size);
            return true;
        }
        if (event->type() == QEvent::MouseButtonRelease && m_resizing)
        {
            m_resizing = false;
            emit resizeEnded(horizontal ? width() : height());
            return true;
        }
    }
    return EDialog::eventFilter(watched, event);
}
}
