#pragma once

#include <QUrl>
#include <QColor>
#include <QFrame>
#include <QLabel>
#include <QTimer>
#include <QPointer>
#include <QMetaType>
#include <QTextEdit>
#include <functional>
#include <QPushButton>
#include <QVariantAnimation>

namespace EUI
{
class EText;
class EBadge;
class EShadow;

namespace EControlStyle
{
void drawTextOverflow(QPainter &painter, const EText *text, QWidget *host);
}
enum class EStyle
{
    Default,
    Primary,
    Success,
    Info,
    Warning,
    Danger
};

enum class ESize
{
    Small,
    Medium,
    Large
};

class EButton : public QPushButton
{
    Q_OBJECT
    Q_PROPERTY(bool bg READ bg WRITE setBg NOTIFY bgChanged)
    Q_PROPERTY(bool link READ link WRITE setLink NOTIFY linkChanged)
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(bool plain READ plain WRITE setPlain NOTIFY plainChanged)
    Q_PROPERTY(bool round READ round WRITE setRound NOTIFY roundChanged)
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    Q_PROPERTY(bool circle READ circle WRITE setCircle NOTIFY circleChanged)
    Q_PROPERTY(bool dashed READ dashed WRITE setDashed NOTIFY dashedChanged)
    Q_PROPERTY(ESize size READ controlSize WRITE setSize NOTIFY sizeChanged)
    Q_PROPERTY(QString displayText READ displayText NOTIFY displayTextChanged)
    Q_PROPERTY(bool loading READ loading WRITE setLoading NOTIFY loadingChanged)
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)
    Q_PROPERTY(int duration READ duration WRITE setDuration NOTIFY durationChanged)
    Q_PROPERTY(bool leftIcon READ leftIcon WRITE setLeftIcon NOTIFY leftIconChanged)
    Q_PROPERTY(qreal progress READ progress WRITE setProgress NOTIFY progressChanged)
    Q_PROPERTY(int minHeight READ minHeight WRITE setMinHeight NOTIFY minHeightChanged)
    Q_PROPERTY(bool autofocus READ autofocus WRITE setAutofocus NOTIFY autofocusChanged)
    Q_PROPERTY(int iconSize READ iconPixelSize WRITE setIconSize NOTIFY iconSizeChanged)
    Q_PROPERTY(bool checkable READ isCheckable WRITE setCheckable NOTIFY checkableChanged)
    Q_PROPERTY(EStyle styleType READ styleType WRITE setStyleType NOTIFY styleTypeChanged)
    Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource NOTIFY iconSourceChanged)
    Q_PROPERTY(bool textButton READ textButton WRITE setTextButton NOTIFY textButtonChanged)
    Q_PROPERTY(QString nativeType READ nativeType WRITE setNativeType NOTIFY nativeTypeChanged)
    Q_PROPERTY(int strokeWidth READ strokeWidth WRITE setStrokeWidth NOTIFY strokeWidthChanged)
    Q_PROPERTY(QWidget *iconComponent READ iconContent WRITE setIconContent NOTIFY iconContentChanged)
    Q_PROPERTY(int paddingSpacing READ paddingSpacing WRITE setPaddingSpacing NOTIFY paddingSpacingChanged)
    Q_PROPERTY(QString accessibleName READ accessibleName WRITE setAccessibleName NOTIFY accessibleNameChanged)
    Q_PROPERTY(bool autoInsertSpace READ autoInsertSpace WRITE setAutoInsertSpace NOTIFY autoInsertSpaceChanged)
    Q_PROPERTY(QWidget *loadingComponent READ loadingContent WRITE setLoadingContent NOTIFY loadingContentChanged)
    Q_PROPERTY(int loadingIconSource READ loadingIconSource WRITE setLoadingIconSource NOTIFY loadingIconSourceChanged)

public:
    explicit EButton(QWidget *parent = nullptr);
    explicit EButton(const QString &text, QWidget *parent = nullptr);

    bool bg() const;
    bool link() const;
    bool plain() const;
    bool round() const;
    void activateForm();
    bool circle() const;
    bool dashed() const;
    QColor color() const;
    int duration() const;
    bool loading() const;
    bool leftIcon() const;
    int minHeight() const;
    bool autofocus() const;
    int iconSource() const;
    qreal progress() const;
    void setBg(bool value);
    int strokeWidth() const;
    bool textButton() const;
    bool isCheckable() const;
    void setLink(bool value);
    void setSize(ESize size);
    EStyle styleType() const;
    ESize controlSize() const;
    int iconPixelSize() const;
    void setPlain(bool value);
    void setRound(bool value);
    Q_INVOKABLE void toggle();
    QString nativeType() const;
    int paddingSpacing() const;
    void setCircle(bool value);
    void setDashed(bool value);
    void setIconSize(int size);
    QString displayText() const;
    bool autoInsertSpace() const;
    QWidget *iconContent() const;
    void setLeftIcon(bool value);
    int loadingIconSource() const;
    void setChecked(bool checked);
    void setLoading(bool loading);
    void setMinHeight(int height);
    QString accessibleName() const;
    void setDuration(int duration);
    void setIconSource(int source);
    void setStrokeWidth(int width);
    void setTextButton(bool value);
    QWidget *loadingContent() const;
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    void setProgress(qreal progress);
    void setAutofocus(bool autofocus);
    void setCheckable(bool checkable);
    void setText(const QString &text);
    void setColor(const QColor &color);
    void setPaddingSpacing(int spacing);
    void setAutoInsertSpace(bool enabled);
    void setIconContent(QWidget *content);
    void setLoadingIconSource(int source);
    QSize minimumSizeHint() const override;
    void setNativeType(const QString &type);
    void setLoadingContent(QWidget *content);
    void setAccessibleName(const QString &name);

signals:
    void canceled();
    void bgChanged();
    void linkChanged();
    void sizeChanged();
    void textChanged();
    void colorChanged();
    void plainChanged();
    void roundChanged();
    void circleChanged();
    void dashedChanged();
    void checkedChanged();
    void loadingChanged();
    void durationChanged();
    void iconSizeChanged();
    void leftIconChanged();
    void progressChanged();
    void autofocusChanged();
    void checkableChanged();
    void minHeightChanged();
    void styleTypeChanged();
    void iconSourceChanged();
    void nativeTypeChanged();
    void textButtonChanged();
    void displayTextChanged();
    void iconContentChanged();
    void strokeWidthChanged();
    void accessibleNameChanged();
    void loadingContentChanged();
    void paddingSpacingChanged();
    void autoInsertSpaceChanged();
    void loadingIconSourceChanged();

protected:
    void nextCheckState() override;
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    friend class EToolBar;
    friend class ShadowEffect;

    QRectF overflowBounds() const;
    void setOption(int flag, bool value);
    void paintButton(QPainter &painter, const std::function<void()> &overlay = {});
    void paintWithChildren(QPainter &painter, const std::function<void()> &overlay = {});

    int m_options    = 0;
    int m_iconSize   = -1;
    int m_minHeight  = 0;
    int m_iconSource = 0;
    qreal m_progress  = -1;
    int m_strokeWidth = 3;
    bool m_loading    = false;
    QString m_accessibleName;
    bool m_autofocus        = false;
    bool m_checkable        = false;
    int m_paddingSpacing    = 6;
    int m_loadingIconSource = 0;
    int m_loadingDuration = 2600;
    ESize m_size          = ESize::Medium;
    bool m_pointerPressed = false;
    QPointer<QWidget> m_iconContent;
    bool m_iconSizeExplicit   = false;
    QColor m_color            = Qt::transparent;
    bool m_minHeightExplicit  = false;
    EStyle m_style            = EStyle::Default;
    bool m_textButtonExplicit = false;
    QPointer<QWidget> m_loadingContent;
    QVariantAnimation m_loadingAnimation;
    bool m_accessibleNameExplicit = false;
    QString m_nativeType          = QStringLiteral("button");
};

class ETextButton : public EButton
{
    Q_OBJECT
    Q_PROPERTY(bool isOpenBackgroundColor READ isOpenBackgroundColor WRITE setOpenBackgroundColor NOTIFY
                   openBackgroundColorChanged)

public:
    explicit ETextButton(QWidget *parent = nullptr);
    explicit ETextButton(const QString &text, QWidget *parent = nullptr);

    bool isOpenBackgroundColor() const;
    void setOpenBackgroundColor(bool enabled);

signals:
    void openBackgroundColorChanged();

private:
    bool m_openBackgroundColor = false;
};

class EText : public QLabel
{
    Q_OBJECT

    Q_PROPERTY(QString type READ type WRITE setType)
    Q_PROPERTY(QColor color READ color WRITE setColor)
    Q_PROPERTY(ESize size READ controlSize WRITE setSize)
    Q_PROPERTY(int lineClamp READ lineClamp WRITE setLineClamp)
    Q_PROPERTY(bool truncated READ truncated WRITE setTruncated)
    Q_PROPERTY(qreal lineHeight READ lineHeight WRITE setLineHeight)
    Q_PROPERTY(qreal gradientAngle READ gradientAngle WRITE setGradientAngle)
    Q_PROPERTY(QVariantList gradientColors READ gradientColors WRITE setGradientColors)

public:
    explicit EText(QWidget *parent = nullptr);
    explicit EText(const QString &text, QWidget *parent = nullptr);

    QColor color() const;
    QString type() const;
    int lineClamp() const;
    bool truncated() const;
    qreal lineHeight() const;
    void setSize(ESize size);
    ESize controlSize() const;
    qreal gradientAngle() const;
    QSize sizeHint() const override;
    void setLineClamp(int lineClamp);
    void setTruncated(bool truncated);
    void setType(const QString &type);
    void setColor(const QColor &color);
    QVariantList gradientColors() const;
    void setGradientAngle(qreal degrees);
    void setLineHeight(qreal lineHeight);
    QSize minimumSizeHint() const override;
    bool hasHeightForWidth() const override;
    int heightForWidth(int width) const override;
    void setGradientColors(const QVariantList &colors);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    friend class EIcon;
    friend class ELabel;
    friend class EButton;
    friend class EDivider;
    friend class EListboxOptionDelegate;
    friend void EControlStyle::drawTextOverflow(QPainter &painter, const EText *text, QWidget *host);

    void refreshColor();
    QSizeF layoutText(QPainter *painter, int width, int maximumHeight = -1) const;

    QColor m_color;
    QString m_type;
    int m_lineClamp       = 0;
    qreal m_lineHeight    = 1;
    bool m_truncated      = false;
    qreal m_gradientAngle = 0;
    ESize m_size          = ESize::Medium;
    QVariantList m_gradientColors;
};

class EIcon : public EText
{
    Q_OBJECT

public:
    explicit EIcon(QWidget *parent = nullptr);

    void setIconSize(int size);
    void setIconSource(int source);
    void setText(const QString &text);
    QSize sizeHint() const override;
    void setColor(const QColor &color);
    QSize minimumSizeHint() const override;
    void setIconSource(const QString &source);

protected:
    void paintIcon(QPainter &painter) const;
    void paintEvent(QPaintEvent *event) override;

private:
    friend class EEmpty;
    friend class ETimeline;
    friend void EControlStyle::drawTextOverflow(QPainter &painter, const EText *text, QWidget *host);

    int m_iconSize   = 20;
    int m_iconSource = 0;
    QString m_imageSource;
    bool m_sourceText = true;
};

class ELink : public ETextButton
{
    Q_OBJECT

public:
    explicit ELink(QWidget *parent = nullptr);

    void setUrl(const QUrl &url);
    void setUnderline(const QVariant &underline);

signals:
    void activated(const QUrl &url);

private:
    QUrl m_url;
};

class ECopyableText : public QTextEdit
{
    Q_OBJECT

public:
    explicit ECopyableText(QWidget *parent = nullptr);

    void copy();
    QString text() const;
    QSize sizeHint() const override;
    void setText(const QString &text);
    void setColor(const QColor &color);
    QSize minimumSizeHint() const override;
    bool hasHeightForWidth() const override;
    int heightForWidth(int width) const override;

signals:
    void copied(const QString &text);

protected:
    void changeEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    friend class EContainer;

    void refreshColor();
    void drawDocument(QPainter &painter) const;
    void drawOverflow(QPainter &painter, QWidget *host) const;

    QColor m_color;
};

class ERectangle : public QFrame
{
    Q_OBJECT

public:
    explicit ERectangle(QWidget *parent = nullptr);

    void setRadius(int radius);
    QSize sizeHint() const override;
    void setBorderWidth(qreal width);
    void setColor(const QColor &color);
    void setBorderColor(const QColor &color);
    void setGradient(const QColor &start, const QColor &end);

protected:
    bool hasOpaqueChildren() const;
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    friend class EAnimation;
    friend class TransformEffect;
    friend class MotionController;

    void refreshOverflow();
    void releaseOverflow();
    void scheduleOverflow();
    QRect overflowRect() const;
    void renderOverflow(QPainter *painter);

protected:
    QColor m_color;
    QColor m_border;
    int m_radius = 0;
    QColor m_gradientEnd;
    QColor m_gradientStart;
    qreal m_borderWidth = 0;

private:
    bool m_overflowPending = false;
    QPointer<QObject> m_overflowInput;
    QPointer<QGraphicsEffect> m_watchedEffect;
    QPointer<QGraphicsEffect> m_overflowEffect;
};

class EAdvancedRectangle : public ERectangle
{
    Q_OBJECT

public:
    explicit EAdvancedRectangle(QWidget *parent = nullptr);

    using ERectangle::setRadius;
    void setBorderStyle(Qt::PenStyle style);
    void setRadius(const QList<int> &radii);
    void setDashPattern(const QVector<qreal> &pattern);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QList<int> m_radii;
    QVector<qreal> m_dashPattern;
    Qt::PenStyle m_borderStyle = Qt::SolidLine;
};

class ETypography : public EText
{
    Q_OBJECT
    Q_PROPERTY(int level READ level WRITE setLevel)

public:
    explicit ETypography(QWidget *parent = nullptr);

    int level() const;
    void setLevel(int level);
    void setHeading(int level);

private:
    int m_level = 0;
};

class ERotatingIcon : public EIcon
{
    Q_OBJECT

public:
    explicit ERotatingIcon(QWidget *parent = nullptr);

    int duration() const;
    bool running() const;
    QPointF origin() const;
    void setRunning(bool running);
    void setDuration(int duration);
    void setOrigin(const QPointF &origin);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    friend class RotatingIconEffect;

    void refreshRotation();
    void scheduleRotation();

    QPointF m_origin;
    qreal m_angle       = 0;
    int m_duration      = 1500;
    bool m_customOrigin = false;
    QVariantAnimation m_rotation;
    bool m_rotationPending = false;
};

class EFloatButton : public EButton
{
    Q_OBJECT
    Q_PROPERTY(QString content READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(QString shape READ shape WRITE setShape NOTIFY shapeChanged)
    Q_PROPERTY(QVariant badge READ badge WRITE setBadge NOTIFY badgeChanged)
    Q_PROPERTY(QString tooltip READ tooltip WRITE setTooltip NOTIFY tooltipChanged)

public:
    ~EFloatButton() override;
    explicit EFloatButton(QWidget *parent = nullptr);

    QString shape() const;
    QVariant badge() const;
    QString tooltip() const;
    QSize sizeHint() const override;
    void setShape(const QString &shape);
    void setBadge(const QVariant &badge);
    void setTooltip(const QString &tooltip);

signals:
    void badgeChanged();
    void shapeChanged();
    void tooltipChanged();

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    friend class ShadowEffect;

    void refreshBadge();

    QPointer<EBadge> m_badge;
    QPointer<EShadow> m_shadow;
    QVariant m_badgeValue = QString();
    QString m_shape       = QStringLiteral("circle");
};
}

Q_DECLARE_METATYPE(EUI::ESize)
Q_DECLARE_METATYPE(EUI::EStyle)
