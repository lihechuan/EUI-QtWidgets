#pragma once

#include <QUrl>
#include <QPointer>
#include <functional>
#include <QVariantMap>
#include <QSharedPointer>
#include <QAbstractAnimation>

#include "../layout/ELayout.h"

namespace EUI
{
using EValueOnClear = std::function<QVariant()>;

enum class ESize;
class EText;
class EMessage;
class EMessageBox;
class ENotification;
class EDialogService;
class EAnimation : public QObject
{
    Q_OBJECT
public:
    explicit EAnimation(QObject *parent = nullptr);

    static QStringList effects();
    static void stop(QWidget *target);
    static QAbstractAnimation *play(QWidget *target, const QString &effect, int duration = 300);
    static QAbstractAnimation *play(QWidget *target, const QString &effect, const QVariantMap &options);
};
class EShadow : public QObject
{
    Q_OBJECT
public:
    ~EShadow() override;
    explicit EShadow(QObject *parent = nullptr);

    QColor color() const;
    qreal radius() const;
    int elevation() const;
    QWidget *target() const;
    void attach(QWidget *target);
    void setRadius(qreal radius);
    void setElevation(int elevation);
    void setColor(const QColor &color);
    static void apply(QWidget *target, int radius = 20, const QColor &color = QColor(0, 0, 0, 65));

private:
    friend class EContainer;

    class State;
    void refresh();
    void drawOverflow(QPainter &painter, QWidget *host) const;

    QSharedPointer<State> m_state;
};
class EAcrylic : public EContainer
{
    Q_OBJECT
public:
    ~EAcrylic() override;
    explicit EAcrylic(QWidget *parent = nullptr);

    void refresh();
    bool live() const;
    bool ready() const;
    qreal radius() const;
    int blurRadius() const;
    void setLive(bool live);
    QColor tintColor() const;
    qreal tintOpacity() const;
    qreal noiseOpacity() const;
    QWidget *sourceItem() const;
    void setRadius(qreal radius);
    void setBlurRadius(int radius);
    QSize sizeHint() const override;
    void setTint(const QColor &color);
    void setTintOpacity(qreal opacity);
    void setNoiseOpacity(qreal opacity);
    void setSourceItem(QWidget *source);
    void setTintColor(const QColor &color);

signals:
    void changed();
    void readyChanged();

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    class State;
    void capture();

    QSharedPointer<State> m_state;
};
class EClip : public EContainer
{
    Q_OBJECT
public:
    explicit EClip(QWidget *parent = nullptr);

    qreal radius() const;
    void setRadius(qreal radius);
    QSize sizeHint() const override;

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void refreshClip();

    qreal m_radius = 0;
    QPointer<QGraphicsEffect> m_clipEffect;
};
class EBorderBeam : public EContainer
{
    Q_OBJECT
public:
    ~EBorderBeam() override;
    explicit EBorderBeam(QWidget *parent = nullptr);

    int count() const;
    qreal phase() const;
    qreal outset() const;
    qreal radius() const;
    bool running() const;
    qreal beamSize() const;
    QVariant color() const;
    qreal duration() const;
    qreal lineWidth() const;
    void setCount(int count);
    void setSize(qreal size);
    bool reducedMotion() const;
    void setPhase(qreal phase);
    void setOutset(qreal outset);
    void setRadius(qreal radius);
    void setRunning(bool running);
    void setLineWidth(qreal width);
    void setDuration(qreal seconds);
    QSize sizeHint() const override;
    void setReducedMotion(bool reduced);
    void setColor(const QVariant &color);

protected:
    bool event(QEvent *event) override;

private:
    class State;
    void refresh();
    friend class BeamSurface;
    void paintBeam(QPainter &painter, const QRectF &area);

    QSharedPointer<State> m_state;
};
class ERipple : public QObject
{
    Q_OBJECT
public:
    ~ERipple() override;
    explicit ERipple(QObject *parent = nullptr);

    QColor color() const;
    int duration() const;
    bool enabled() const;
    QWidget *target() const;
    void attach(QWidget *target);
    bool pulse(qreal x, qreal y);
    void setEnabled(bool enabled);
    void setDuration(int duration);
    void setColor(const QColor &color);

signals:
    void triggered(qreal x, qreal y);

protected:
    bool eventFilter(QObject *target, QEvent *event) override;

private:
    class State;

    QSharedPointer<State> m_state;
};
class EParallaxView : public EScrollbar
{
    Q_OBJECT
public:
    ~EParallaxView() override;
    explicit EParallaxView(QWidget *parent = nullptr);

    qreal speed() const;
    void setSpeed(qreal speed);
    QSize sizeHint() const override;
    QWidget *backgroundWidget() const;
    void setBackgroundWidget(QWidget *widget);
    void addLayer(QWidget *layer, double factor = .5);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    class State;
    void refreshLayers();

    QSharedPointer<State> m_state;
};
class EAnimateOnScroll : public QObject
{
    Q_OBJECT
public:
    ~EAnimateOnScroll() override;
    explicit EAnimateOnScroll(QObject *parent = nullptr);

    bool once() const;
    int duration() const;
    bool enabled() const;
    qreal distance() const;
    bool inViewport() const;
    void setOnce(bool once);
    QWidget *target() const;
    bool animate(bool inside);
    QWidget *viewport() const;
    QString enterEffect() const;
    QString leaveEffect() const;
    void setEnabled(bool enabled);
    void setDuration(int duration);
    void setTarget(QWidget *target);
    void setDistance(qreal distance);
    void setViewport(QWidget *viewport);
    void setEnterEffect(const QString &effect);
    void setLeaveEffect(const QString &effect);
    void attach(QWidget *target, QScrollArea *area, const QString &effect = "fadeIn");

signals:
    void exited();
    void entered();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    class State;
    void refreshObserver();

    QSharedPointer<State> m_state;
};
class EDivider : public QFrame
{
    Q_OBJECT

public:
    explicit EDivider(QWidget *parent = nullptr);

    QWidget *contentWidget() const;
    void setLineWidth(qreal width);
    void setVertical(bool vertical);
    QSize sizeHint() const override;
    void setText(const QString &text);
    void setColor(const QColor &color);
    void setVerticalHeight(int height);
    void setContentSpacing(int spacing);
    void setContentWidget(QWidget *widget);
    void setTextColor(const QColor &color);
    void setBorderStyle(const QString &style);
    void setContentPosition(Qt::Alignment position);

protected:
    bool event(QEvent *event) override;
    void changeEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    friend class EContainer;

    bool refreshContent();
    QSizeF labelSize() const;
    void paintDivider(QPainter &painter) const;
    void drawOverflow(QPainter &painter, QWidget *host) const;

    EText *m_label;
    QColor m_color;
    QString m_text;
    QWidget *m_lines;
    QColor m_textColor;
    qreal m_lineWidth    = 1;
    qreal m_labelWidth   = 0;
    bool m_vertical      = false;
    int m_contentSpacing = 20;
    int m_verticalHeight = 16;
    QPointer<QWidget> m_content;
    QPointer<QWidget> m_contentLayer;
    Qt::Alignment m_position = Qt::AlignCenter;
    QString m_borderStyle    = QStringLiteral("solid");
};
class EWatermark : public QWidget
{
    Q_OBJECT
public:
    ~EWatermark() override;
    explicit EWatermark(QWidget *parent = nullptr);

    QUrl image() const;
    int zIndex() const;
    QPointF gap() const;
    QColor color() const;
    qreal rotate() const;
    qreal fontGap() const;
    qreal opacity() const;
    QPointF offset() const;
    QSize tileSize() const;
    QVariant content() const;
    void setZIndex(int index);
    QString textAlign() const;
    void setFontGap(qreal gap);
    void setRotate(qreal rotate);
    QString textBaseline() const;
    QWidget *contentWidget() const;
    void setOpacity(qreal opacity);
    void setGap(const QPointF &gap);
    QSize sizeHint() const override;
    void setImage(const QUrl &image);
    void setText(const QString &text);
    void setColor(const QColor &color);
    void setTileSize(const QSize &size);
    void setOffset(const QPointF &offset);
    void setContentWidget(QWidget *widget);
    void setTextAlign(const QString &align);
    void setContent(const QVariant &content);
    void setTextBaseline(const QString &baseline);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    class State;
    void syncContent();
    friend class WatermarkSurface;
    void paintWatermark(QPainter &painter);

    QSharedPointer<State> m_state;
};
class EConfigProvider : public EContainer
{
    Q_OBJECT
public:
    explicit EConfigProvider(QWidget *parent = nullptr);

    int zIndex() const;
    QVariant locale() const;
    QString language() const;
    void setZIndex(int index);
    void setControlSize(int size);
    QVariant valueOnClear() const;
    void setControlSize(ESize size);
    void setDisabled(bool disabled);
    QVariant effectiveLocale() const;
    QVariantList emptyValues() const;
    QVariantMap localizedTexts() const;
    void setLocale(const QVariant &locale);
    void setValueOnClear(const QVariant &value);
    void setValueOnClear(EValueOnClear factory);
    void setEmptyValues(const QVariantList &values);
    QVariantMap defaults(const QString &group) const;
    void setCardDefaults(const QVariantMap &defaults);
    void setLinkDefaults(const QVariantMap &defaults);
    void setTableDefaults(const QVariantMap &defaults);
    void setButtonDefaults(const QVariantMap &defaults);
    void setDialogDefaults(const QVariantMap &defaults);
    void setMessageDefaults(const QVariantMap &defaults);
    static void stackOverlay(QWidget *widget, int zIndex);
    static QString textFor(const QObject *control, const QString &key);
    static bool resolveValueOnClear(const QVariant &value, QVariant &resolved);
    static QVariant valueFor(const QObject *control, const QString &key, const QVariant &fallback = {});
    static QVariant
    optionFor(const QObject *control, const QString &group, const QString &key, const QVariant &fallback = {});

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void refresh();
    void scheduleRefresh();
    void applyConfiguration(QWidget *widget);
    void setDefaults(const QString &group, const QVariantMap &defaults);

    QVariant m_locale;
    QVariantMap m_values;
    int m_controlSize = -1;
    QVariantMap m_defaults;
    bool m_refreshPending = false;
};
class EApp : public EConfigProvider
{
    Q_OBJECT
public:
    explicit EApp(QWidget *parent = nullptr);

    EApp *useApp();
    EMessage *message() const;
    EMessageBox *modal() const;
    EDialogService *dialog() const;
    QVariantMap dialogConfig() const;
    QVariantMap messageConfig() const;
    ENotification *notification() const;
    EDialogService *dialogService() const;
    QWidget *showMessage(const QString &text);
    void setDialogConfig(const QVariantMap &config);
    void setMessageConfig(const QVariantMap &config);
    EMessageBox *alert(const QString &title, const QString &text);
    ENotification *notify(const QString &title, const QString &text, int duration = 4500);

protected:
    bool event(QEvent *event) override;

private:
    EMessage *m_message;
    EMessageBox *m_modal;
    ENotification *m_notification;
    EDialogService *m_dialogService;
};
}

Q_DECLARE_METATYPE(EUI::EValueOnClear)
