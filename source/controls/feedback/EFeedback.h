#pragma once

#include <QUrl>
#include <QTimer>
#include <QDialog>
#include <QPointer>
#include <QVariant>
#include <functional>
#include <QSharedPointer>
#include <QRegularExpression>

#include "../basic/EBasic.h"
#include "../layout/ELayout.h"

class QPropertyAnimation;

namespace EUI
{
class EAlert : public EContainer
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString description READ description WRITE setDescription)
    Q_PROPERTY(bool closable READ closable WRITE setClosable)
public:
    explicit EAlert(QWidget *parent = nullptr);

    bool close();
    bool center() const;
    bool closable() const;
    bool showIcon() const;
    QString title() const;
    QString effect() const;
    int iconSource() const;
    EStyle styleType() const;
    QString closeText() const;
    QString description() const;
    void setCenter(bool center);
    void setShowIcon(bool show);
    void setIconSource(int icon);
    void setClosable(bool closable);
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    void setSeverity(EStyle severity);
    void setText(const QString &text);
    void setIconWidget(QWidget *widget);
    void setTitle(const QString &title);
    void setTitleWidget(QWidget *widget);
    void setEffect(const QString &effect);
    void setCloseText(const QString &text);
    bool hasHeightForWidth() const override;
    void setDescriptionWidget(QWidget *widget);
    int heightForWidth(int width) const override;
    void setDescription(const QString &description);

signals:
    void closed();

protected:
    void changeEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    class State;

    void refresh();
    void replaceSlot(QWidget *host, QWidget *widget);

    QSharedPointer<State> m_state;
};
class EDialog : public QDialog
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(bool fullscreen READ fullscreen WRITE setFullscreen)
    Q_PROPERTY(bool destroyOnClose READ destroyOnClose WRITE setDestroyOnClose)
public:
    ~EDialog() override;
    explicit EDialog(QWidget *parent = nullptr);

    bool close();
    bool dim() const;
    bool openDialog();
    qreal top() const;
    bool modal() const;
    bool center() const;
    void open() override;
    void resetPosition();
    QString text() const;
    int closeIcon() const;
    int openDelay() const;
    bool overflow() const;
    void setDim(bool dim);
    QString title() const;
    void accept() override;
    bool autofocus() const;
    int closeDelay() const;
    bool draggable() const;
    void reject() override;
    void setTop(qreal top);
    bool showClose() const;
    bool fullscreen() const;
    bool showFooter() const;
    bool showHeader() const;
    bool alignCenter() const;
    int exitDuration() const;
    bool closePending() const;
    int enterDuration() const;
    void setModal(bool modal);
    QString cancelText() const;
    bool closeOnEscape() const;
    qreal dialogRadius() const;
    qreal windowMargin() const;
    QWidget *bodyWidget() const;
    QString confirmText() const;
    bool destroyOnClose() const;
    virtual bool requestClose();
    void setCenter(bool center);
    void setCloseIcon(int icon);
    bool modalPenetrable() const;
    void setOpenDelay(int delay);
    void setShowClose(bool show);
    EButton *cancelButton() const;
    void setCloseDelay(int delay);
    void setShowFooter(bool show);
    void setShowHeader(bool show);
    bool showCancelButton() const;
    EButton *confirmButton() const;
    void done(int result) override;
    QWidget *loadedContent() const;
    QWidget *overlayWidget() const;
    bool showConfirmButton() const;
    EStyle confirmStyleType() const;
    void setOverflow(bool overflow);
    bool closeOnClickOutside() const;
    void setAlignCenter(bool center);
    void setAutofocus(bool autofocus);
    void setCloseOnEscape(bool close);
    void setContent(QWidget *content);
    void setDraggable(bool draggable);
    void setText(const QString &text);
    void setDialogRadius(qreal radius);
    void setExitDuration(int duration);
    void setWindowMargin(qreal margin);
    void setEnterDuration(int duration);
    void setFullscreen(bool fullscreen);
    void setShowCancelButton(bool show);
    void setTitle(const QString &title);
    void setDestroyOnClose(bool destroy);
    void setShowConfirmButton(bool show);
    void setFooterWidget(QWidget *widget);
    void setHeaderWidget(QWidget *widget);
    void setConfirmStyleType(EStyle style);
    void setTextColor(const QColor &color);
    void setCancelText(const QString &text);
    void setCloseOnClickOutside(bool close);
    void setTitleColor(const QColor &color);
    void setBorderColor(const QColor &color);
    void setConfirmText(const QString &text);
    void setModalPenetrable(bool penetrable);
    void setTextFormat(Qt::TextFormat format);
    void setBackgroundColor(const QColor &color);
    void setModalOverlayColor(const QColor &color);
    void setModelessOverlayColor(const QColor &color);
    void setBeforeClose(std::function<bool()> handler);
    void setContentFactory(std::function<QWidget *(QWidget *)> factory);
    void setAsyncBeforeClose(std::function<void(std::function<void(bool)>)> handler);

signals:
    void closed();
    void opened();
    void closeRejected();
    void openAutoFocused();
    void closeAutoFocused();
    void loadFailed(const QString &message);

protected:
    void refreshDialog();
    QString closeAction() const;
    void finishClose(int result);
    virtual void positionDialog();
    void changeEvent(QEvent *event) override;
    void hideEvent(QHideEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void closeEvent(QCloseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    virtual bool processClose(const QString &action);
    bool beginClose(const QString &action, int result);
    bool eventFilter(QObject *watched, QEvent *event) override;
    virtual void configureTransition(QPropertyAnimation *animation, bool entering);

private:
    class State;

    void showNow();
    void finishOpen();
    void syncOverlay();
    void ensureContent();
    void inheritConfiguration();
    void replaceSlot(QWidget *host, QWidget *widget);

    QSharedPointer<State> m_state;
};
class EDrawer : public EDialog
{
    Q_OBJECT
    Q_PROPERTY(bool resizable READ resizable WRITE setResizable)
    Q_PROPERTY(QVariant drawerSize READ drawerSize WRITE setDrawerSize)
    Q_PROPERTY(qreal position READ position WRITE setPosition NOTIFY positionChanged)
public:
    explicit EDrawer(QWidget *parent = nullptr);

    Qt::Edge edge() const;
    qreal position() const;
    bool resizable() const;
    qreal minimumSize() const;
    void setRight(bool right);
    qreal resolvedSize() const;
    QVariant drawerSize() const;
    void setEdge(Qt::Edge edge);
    void setMinimumSize(qreal size);
    void setPosition(qreal position);
    void setResizable(bool resizable);
    void setDrawerSize(const QVariant &size);

signals:
    void positionChanged();
    void resized(qreal size);
    void resizeEnded(qreal size);
    void resizeStarted(qreal size);

protected:
    void positionDialog() override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
    void configureTransition(QPropertyAnimation *animation, bool entering) override;

private:
    QWidget *m_grip;
    qreal m_position = 0;
    QPoint m_resizeOrigin;
    qreal m_initialSize   = 0;
    bool m_resizing       = false;
    qreal m_minimumSize   = 80;
    bool m_resizable      = false;
    QVariant m_drawerSize = 320;
    Qt::Edge m_edge       = Qt::RightEdge;
};
class EPopover : public QDialog
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString trigger READ trigger WRITE setTrigger)
    Q_PROPERTY(bool showArrow READ showArrow WRITE setShowArrow)
    Q_PROPERTY(QWidget *reference READ reference WRITE setReference)
public:
    ~EPopover() override;
    explicit EPopover(QWidget *parent = nullptr);

    void hide();
    bool close();
    bool toggle();
    virtual bool show();
    void updatePopper();
    qreal offset() const;
    void open() override;
    QString text() const;
    int autoClose() const;
    int hideAfter() const;
    int showAfter() const;
    QString title() const;
    QString effect() const;
    bool enterable() const;
    bool showArrow() const;
    bool persistent() const;
    bool rawContent() const;
    QString trigger() const;
    QString alignment() const;
    qreal arrowOffset() const;
    QString placement() const;
    QWidget *reference() const;
    QWidget *bodyWidget() const;
    void openAt(QWidget *anchor);
    void setOffset(qreal offset);
    void setRawContent(bool raw);
    void setShowArrow(bool show);
    QWidget *loadedContent() const;
    QList<int> triggerKeys() const;
    void setAutoClose(int duration);
    void setHideAfter(int duration);
    void setShowAfter(int duration);
    QSize sizeHint() const override;
    void setArrowOffset(qreal offset);
    void setContent(QWidget *content);
    void setEnterable(bool enterable);
    void setText(const QString &text);
    QString effectivePlacement() const;
    void setPersistent(bool persistent);
    void setTitle(const QString &title);
    void setEffect(const QString &effect);
    void setReference(QWidget *reference);
    QStringList fallbackPlacements() const;
    void setTrigger(const QString &trigger);
    void setAlignment(const QString &alignment);
    void setPlacement(const QString &placement);
    void setTriggerKeys(const QList<int> &keys);
    void setFallbackPlacements(const QStringList &placements);
    void setContentFactory(std::function<QWidget *(QWidget *)> factory);

signals:
    void closed();
    void opened();
    void loadFailed(const QString &message);

protected:
    void refreshPopup();
    void setCompact(bool compact);
    void hideEvent(QHideEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void setPopupTextColor(const QColor &color);
    void paintEvent(QPaintEvent *event) override;
    void setPopupBackgroundColor(const QColor &color);
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    class State;

    void showNow();
    void scheduleHide();
    bool ensureContent();
    bool hasContent() const;
    bool referenceAvailable() const;

    QSharedPointer<State> m_popup;
};
class EPopconfirm : public EPopover
{
    Q_OBJECT
public:
    explicit EPopconfirm(QWidget *parent = nullptr);

    bool tryAccept();
    bool tryReject();
    bool hideIcon() const;
    void accept() override;
    int iconSource() const;
    void reject() override;
    QColor iconColor() const;
    QString cancelText() const;
    bool cancelDisabled() const;
    QString confirmText() const;
    void setHideIcon(bool hide);
    bool confirmDisabled() const;
    void setIconSource(int icon);
    EButton *cancelButton() const;
    EStyle cancelStyleType() const;
    EButton *confirmButton() const;
    EStyle confirmStyleType() const;
    void setCancelDisabled(bool disabled);
    void setCancelStyleType(EStyle style);
    void setActionsWidget(QWidget *widget);
    void setConfirmDisabled(bool disabled);
    void setConfirmStyleType(EStyle style);
    void setIconColor(const QColor &color);
    void setCancelText(const QString &text);
    void setConfirmText(const QString &text);

signals:
    void canceled();
    void cancelled();
    void confirmed();

private:
    class State;

    void refreshActions();

    QSharedPointer<State> m_actions;
};
class EToolTip : public EPopover
{
    Q_OBJECT
public:
    explicit EToolTip(QObject *parent = nullptr);

    using EPopover::show;
    bool show() override;
    bool showForReference();
    EStyle styleType() const;
    QColor textColor() const;
    bool focusOnTarget() const;
    QWidget *contentRef() const;
    QColor backgroundColor() const;
    void setStyleType(EStyle style);
    void setFocusOnTarget(bool focus);
    void setTextColor(const QColor &color);
    void setBackgroundColor(const QColor &color);
    static void show(QWidget *target, const QString &text);
    static void attach(QWidget *target, const QString &text);

private:
    void refreshColors();

    QColor m_textColor;
    QColor m_backgroundColor;
    bool m_focusOnTarget = false;
    EStyle m_style       = EStyle::Default;
};
class ELoading : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(bool loading READ running WRITE setRunning)
    Q_PROPERTY(bool fullscreen READ fullscreen WRITE setFullscreen)
public:
    ~ELoading() override;
    explicit ELoading(QWidget *parent = nullptr);

    bool close();
    QUrl svg() const;
    int angle() const;
    bool lock() const;
    QColor color() const;
    int duration() const;
    bool running() const;
    QString text() const;
    bool material() const;
    bool clockwise() const;
    int sweepAngle() const;
    bool fullscreen() const;
    void setLock(bool lock);
    int strokeWidth() const;
    QWidget *target() const;
    EStyle styleType() const;
    bool showBackground() const;
    void setSvg(const QUrl &svg);
    void setRunning(bool running);
    void setSweepAngle(int angle);
    QColor backgroundColor() const;
    QWidget *overlayWidget() const;
    void setDuration(int duration);
    void setStrokeWidth(int width);
    void setMaterial(bool material);
    void setStyleType(EStyle style);
    void setTarget(QWidget *target);
    QSize sizeHint() const override;
    void setClockwise(bool clockwise);
    void setShowBackground(bool show);
    void setText(const QString &text);
    void setColor(const QColor &color);
    void setFullscreen(bool fullscreen);
    void setTextWidget(QWidget *widget);
    void setSpinnerWidget(QWidget *widget);
    void setBackgroundColor(const QColor &color);
    void setBeforeClose(std::function<bool()> handler);

signals:
    void closed();
    void closeRejected();

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    class State;

    void refresh();
    void paintSpinner(QPainter &painter, const QRectF &area);

    QSharedPointer<State> m_state;
};
class EMessage : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)
public:
    ~EMessage() override;
    explicit EMessage(QObject *parent = nullptr);

    int clear();
    int closeAll();
    int count() const;
    int clear(EStyle type);
    QStringList keys() const;
    QWidget *appendTo() const;
    QVariantMap options() const;
    bool close(const QString &key);
    void setAppendTo(QWidget *target);
    void setOptions(const QVariantMap &options);
    QWidget *widgetFor(const QString &key) const;
    QVariantMap optionsFor(const QString &key) const;
    void setContentFactory(std::function<QWidget *(QWidget *)> factory);
    static QWidget *show(QWidget *parent, const QString &text, int duration = 3000);
    QString open(const QString &message, const QString &key = QString(), int duration = -1);
    QString open(const QVariantMap &options,
                 std::function<void(const QString &)> onClose = {},
                 std::function<void(const QString &)> onClick = {},
                 std::function<QWidget *(QWidget *)> factory  = {});

    bool plain() const;
    bool center() const;
    int maximum() const;
    EStyle type() const;
    int duration() const;
    qreal offset() const;
    bool grouping() const;
    int repeatNum() const;
    bool showIcon() const;
    int iconSource() const;
    bool showClose() const;
    EStyle styleType() const;
    QColor textColor() const;
    bool closeOnClick() const;
    bool pauseOnHover() const;
    QString placement() const;
    void setPlain(bool value);
    void setCenter(bool value);
    void setMaximum(int value);
    void setType(EStyle value);
    void setDuration(int value);
    void setOffset(qreal value);
    void setGrouping(bool value);
    void setRepeatNum(int value);
    void setShowIcon(bool value);
    int animationDuration() const;
    void setIconSource(int value);
    void setShowClose(bool value);
    QColor backgroundColor() const;
    void setStyleType(EStyle value);
    void setCloseOnClick(bool value);
    void setPauseOnHover(bool value);
    void setAnimationDuration(int value);
    bool dangerouslyUseHTMLString() const;
    void setTextColor(const QColor &value);
    void setPlacement(const QString &value);
    void setBackgroundColor(const QColor &value);
    void setDangerouslyUseHTMLString(bool value);

signals:
    void countChanged();
    void closed(const QString &key);
    void opened(const QString &key);
    void clicked(const QString &key);
    void callbackFailed(const QString &message);

private:
    class State;
    friend class ENotification;

    void relayout();
    void setNotificationMode();
    bool eventFilter(QObject *watched, QEvent *event) override;

    QSharedPointer<State> m_queue;
};
class ENotification : public EDialog
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)
public:
    explicit ENotification(QWidget *parent = nullptr);

    int clear();
    int closeAll();
    int count() const;
    using EDialog::close;
    void open() override;
    QStringList keys() const;
    QWidget *appendTo() const;
    QVariantMap options() const;
    bool close(const QString &key);
    void setAppendTo(QWidget *target);
    QString open(const QString &message);
    void setOptions(const QVariantMap &options);
    QWidget *widgetFor(const QString &key) const;
    QVariantMap optionsFor(const QString &key) const;
    void setContentFactory(std::function<QWidget *(QWidget *)> factory);
    void notify(const QString &title, const QString &text, int duration = 4500);
    QString open(const QVariantMap &options,
                 std::function<void(const QString &)> onClose = {},
                 std::function<void(const QString &)> onClick = {},
                 std::function<QWidget *(QWidget *)> factory  = {});

    bool plain() const;
    bool center() const;
    int maximum() const;
    EStyle type() const;
    int duration() const;
    qreal offset() const;
    int closeIcon() const;
    bool grouping() const;
    int repeatNum() const;
    bool showIcon() const;
    int iconSource() const;
    bool showClose() const;
    qreal widthHint() const;
    qreal edgeMargin() const;
    QColor iconColor() const;
    EStyle styleType() const;
    QColor textColor() const;
    bool closeOnClick() const;
    bool pauseOnHover() const;
    QString placement() const;
    QVariant progress() const;
    void setPlain(bool value);
    QColor titleColor() const;
    QColor borderColor() const;
    qreal maximumWidth() const;
    qreal minimumWidth() const;
    void setCenter(bool value);
    void setMaximum(int value);
    void setType(EStyle value);
    void setDuration(int value);
    void setOffset(qreal value);
    void setCloseIcon(int value);
    void setGrouping(bool value);
    void setRepeatNum(int value);
    void setShowIcon(bool value);
    int animationDuration() const;
    void setIconSource(int value);
    void setShowClose(bool value);
    QColor backgroundColor() const;
    void setWidthHint(qreal value);
    void setEdgeMargin(qreal value);
    void setStyleType(EStyle value);
    void setCloseOnClick(bool value);
    void setPauseOnHover(bool value);
    void setMaximumWidth(qreal value);
    void setMinimumWidth(qreal value);
    void setAnimationDuration(int value);
    bool dangerouslyUseHTMLString() const;
    void setIconColor(const QColor &value);
    void setTextColor(const QColor &value);
    void setPlacement(const QString &value);
    void setProgress(const QVariant &value);
    void setTitleColor(const QColor &value);
    void setBorderColor(const QColor &value);
    void setBackgroundColor(const QColor &value);
    void setDangerouslyUseHTMLString(bool value);

signals:
    void countChanged();
    void closed(const QString &key);
    void opened(const QString &key);
    void clicked(const QString &key);
    void callbackFailed(const QString &message);

private:
    EMessage *m_notifications;
};
class EMessageBox : public EDialog
{
    Q_OBJECT
    Q_PROPERTY(QString inputValue READ inputValue WRITE setInputValue)
    Q_PROPERTY(bool showInput READ showInput WRITE setShowInput)
public:
    explicit EMessageBox(QWidget *parent = nullptr);

    bool validateInput();
    void accept() override;
    int iconSource() const;
    void reject() override;
    bool showInput() const;
    ESize buttonSize() const;
    bool roundButton() const;
    EStyle styleType() const;
    QString inputType() const;
    QString inputValue() const;
    QWidget *inputWidget() const;
    bool requestClose() override;
    void setIconSource(int icon);
    void setShowInput(bool show);
    using EDialog::setBeforeClose;
    EStyle cancelStyleType() const;
    void setButtonSize(ESize size);
    void setRoundButton(bool round);
    void setStyleType(EStyle style);
    bool cancelButtonLoading() const;
    QString inputPlaceholder() const;
    bool confirmButtonLoading() const;
    QString inputErrorMessage() const;
    bool dispatch(const QString &action);
    bool dangerouslyUseHTMLString() const;
    void setCancelStyleType(EStyle style);
    bool distinguishCancelAndClose() const;
    void setInputType(const QString &type);
    void setInputValue(const QString &value);
    void setCancelButtonLoading(bool loading);
    void setCancelButtonLoadingIcon(int icon);
    void setConfirmButtonLoading(bool loading);
    void setConfirmButtonLoadingIcon(int icon);
    void setInputPlaceholder(const QString &text);
    void setDangerouslyUseHTMLString(bool richText);
    void setInputErrorMessage(const QString &message);
    void setDistinguishCancelAndClose(bool distinguish);
    void setInputPattern(const QRegularExpression &pattern);
    bool alert(const QString &message, const QString &heading = QString());
    bool confirm(const QString &message, const QString &heading = QString());
    void setInputValidator(std::function<QVariant(const QString &)> validator);
    void setCallback(std::function<void(const QString &, const QString &)> callback);
    static EMessageBox *confirm(QWidget *parent, const QString &title, const QString &text);
    void setBeforeCloseHandler(std::function<bool(const QString &, EMessageBox *)> handler);
    bool prompt(const QString &message, const QString &heading = QString(), const QString &initialValue = QString());
    void
    setAsyncBeforeCloseHandler(std::function<void(const QString &, EMessageBox *, std::function<void(bool)>)> handler);

signals:
    void canceled();
    void confirmed(const QString &value);
    void completed(const QString &action, const QString &value);

protected:
    void showEvent(QShowEvent *event) override;

private:
    class State;

    void refreshMessage();

    QSharedPointer<State> m_message;
};
class EDynamicDialog : public EDialog
{
    Q_OBJECT
    Q_PROPERTY(QVariantMap parameters READ parameters WRITE setParameters)
    Q_PROPERTY(QVariant resultData READ resultData WRITE setResultData)
public:
    explicit EDynamicDialog(QWidget *parent = nullptr);

    QWidget *instance() const;
    void finish(bool accepted);
    QVariant resultData() const;
    QVariantMap parameters() const;
    void resolve(const QVariant &value);
    void setResultData(const QVariant &value);
    void setParameters(const QVariantMap &parameters);
    void setCallback(std::function<void(const QVariant &, bool)> callback);
    void setComponent(std::function<QWidget *(QWidget *, const QVariantMap &)> factory);
    bool openComponent(std::function<QWidget *(QWidget *, const QVariantMap &)> factory,
                       const QVariantMap &parameters = {});

signals:
    void finished(const QVariant &result, bool accepted);

protected:
    void showEvent(QShowEvent *event) override;

private:
    void refreshComponent();

    QVariant m_resultData;
    bool m_finished = true;
    QVariantMap m_parameters;
    std::function<void(const QVariant &, bool)> m_callback;
    std::function<QWidget *(QWidget *, const QVariantMap &)> m_factory;
};
class EDialogService : public QObject
{
    Q_OBJECT
public:
    ~EDialogService() override;
    explicit EDialogService(QObject *parent = nullptr);

    void closeAll();
    bool isEnabled() const;
    void setEnabled(bool enabled);
    QList<EDynamicDialog *> dialogs() const;
    EDynamicDialog *open(QWidget *parent, const QString &title, QWidget *content);
    EDynamicDialog *open(QWidget *parent,
                         std::function<QWidget *(QWidget *, const QVariantMap &)> factory,
                         const QVariantMap &parameters                        = {},
                         const QVariantMap &options                           = {},
                         std::function<void(const QVariant &, bool)> callback = {});

signals:
    void opened(EUI::EDynamicDialog *dialog);
    void closed(const QVariant &result, bool accepted);

private:
    void registerDialog(EDynamicDialog *dialog);

    bool m_enabled = true;
    QList<QPointer<EDynamicDialog>> m_dialogs;
};
}
