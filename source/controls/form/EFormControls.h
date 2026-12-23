#pragma once

#include <QUrl>
#include <QDial>
#include <QColor>
#include <QSlider>
#include <QWidget>
#include <QPointer>
#include <QSpinBox>
#include <QVariant>
#include <QCheckBox>
#include <QComboBox>
#include <QDateEdit>
#include <QLineEdit>
#include <QTextEdit>
#include <QTimeEdit>
#include <functional>
#include <QListWidget>
#include <QPushButton>
#include <QTextLayout>
#include <QKeySequence>
#include <QRadioButton>
#include <QDateTimeEdit>
#include <QCalendarWidget>
#include <QVariantAnimation>

#include "../basic/EBasic.h"
#include "../layout/ELayout.h"

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
Q_MOC_INCLUDE("QFileDialog")
#endif

class QFileDialog;
class QTreeWidget;
class QTreeWidgetItem;
class QNetworkReply;
class QNetworkAccessManager;

namespace EUI
{
class ELoading;

class EInput : public QLineEdit
{
    Q_OBJECT
    Q_PROPERTY(Qt::Alignment alignment READ alignment WRITE setAlignment)

public:
    explicit EInput(QWidget *parent = nullptr);

    int wordCount() const;
    bool clearable() const;
    void setSize(ESize size);
    qreal passwordStrength() const;
    void setPrefixIcon(int source);
    void setSuffixIcon(int source);
    Qt::Alignment alignment() const;
    void setPassword(bool password);
    QSize sizeHint() const override;
    void setClearable(bool clearable);
    void setShowWordLimit(bool visible);
    void setSurfaceVisible(bool visible);
    void setAppendWidget(QWidget *widget);
    void setPasswordVisible(bool visible);
    void setPrefixWidget(QWidget *widget);
    void setSuffixWidget(QWidget *widget);
    void setPrependWidget(QWidget *widget);
    QString formatInput(const QString &value);
    QVariantList passwordRequirements() const;
    void setAlignment(Qt::Alignment alignment);
    void setShowPasswordStrength(bool visible);
    void setPasswordRules(const QVariantList &rules);
    int cursorPositionAt(const QPoint &position) const;
    void setParser(std::function<QString(const QString &)> parser);
    QVariant inputMethodQuery(Qt::InputMethodQuery query) const override;
    void setFormatter(std::function<QString(const QString &)> formatter);
    void setValidationState(int state, const QString &message = QString());

signals:
    void cleared();
    void formatFailed(const QString &message);

protected:
    QRect suffixRect() const;
    virtual void clearInput();
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void focusInEvent(QFocusEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void updateIconMargins();
    void refreshPasswordPopup();
    void dispatchTextMouseEvent(QMouseEvent *event);
    void setSlot(QPointer<QWidget> &slot, QWidget *widget);
    QRectF textArea(QTextLayout &layout, bool placeholder) const;
    qreal textScroll(const QTextLine &line, qreal available, bool placeholder) const;

    QTimer m_cursorTimer;
    int m_prefixIcon = 0;
    int m_suffixIcon = 0;
    QString m_preeditText;
    qreal m_textScroll    = 0;
    int m_preeditCursor   = 0;
    bool m_clearable      = false;
    bool m_wordLimit      = false;
    int m_validationState = 0;
    QPointer<QWidget> m_append;
    QPointer<QWidget> m_prefix;
    QPointer<QWidget> m_suffix;
    bool m_cursorVisible = true;
    QPointer<QWidget> m_prepend;
    bool m_showPassword = false;
    QVariantList m_passwordRules;
    ESize m_size             = ESize::Medium;
    bool m_suffixPressed     = false;
    bool m_surfaceVisible    = true;
    bool m_passwordVisible   = false;
    bool m_passwordStrength  = false;
    bool m_alignmentExplicit = false;
    QPointer<QWidget> m_strengthPopup;
    bool m_preeditCursorVisible = true;
    std::function<QString(const QString &)> m_parser;
    QVector<QTextLayout::FormatRange> m_preeditFormats;
    std::function<QString(const QString &)> m_formatter;
};
class ETextArea : public QTextEdit
{
    Q_OBJECT
    Q_PROPERTY(int wordCount READ wordCount)
    Q_PROPERTY(qreal lineHeight READ lineHeight)
    Q_PROPERTY(int minimumRows READ minimumRows)
    Q_PROPERTY(int rows READ rows WRITE setRows)
    Q_PROPERTY(qreal maximumRows READ maximumRows)
    Q_PROPERTY(ESize size READ controlSize WRITE setSize)
    Q_PROPERTY(qreal automaticHeight READ automaticHeight)
    Q_PROPERTY(bool hasValidationError READ hasValidationError)
    Q_PROPERTY(QVariant autosize READ autosize WRITE setAutosize)
    Q_PROPERTY(QString resize READ resizeMode WRITE setResizeMode)
    Q_PROPERTY(EStyle styleType READ styleType WRITE setStyleType)
    Q_PROPERTY(QColor textColor READ textColor WRITE setTextColor)
    Q_PROPERTY(QString resizeMode READ resizeMode WRITE setResizeMode)
    Q_PROPERTY(int maximumLength READ maximumLength WRITE setMaximumLength)
    Q_PROPERTY(bool showWordLimit READ showWordLimit WRITE setShowWordLimit)
    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)
    Q_PROPERTY(bool adaptiveHeight READ adaptiveHeight WRITE setAdaptiveHeight)
    Q_PROPERTY(int validationState READ validationState WRITE setValidationState)
    Q_PROPERTY(QString validationMessage READ validationMessage WRITE setValidationMessage)
    Q_PROPERTY(QString text READ toPlainText WRITE setPlainText NOTIFY textChanged USER true)

public:
    explicit ETextArea(QWidget *parent = nullptr);

    int rows() const;
    int wordCount() const;
    void setRows(int rows);
    int minimumRows() const;
    qreal lineHeight() const;
    void setSize(ESize size);
    EStyle styleType() const;
    QColor textColor() const;
    QVariant autosize() const;
    ESize controlSize() const;
    int maximumLength() const;
    qreal maximumRows() const;
    QString resizeMode() const;
    bool showWordLimit() const;
    bool validateEvent() const;
    bool adaptiveHeight() const;
    int validationState() const;
    qreal automaticHeight() const;
    void setAutosize(bool enabled);
    bool hasValidationError() const;
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    QString validationMessage() const;
    void setMaximumLength(int maximum);
    void setValidationState(int state);
    void setShowWordLimit(bool visible);
    void setValidateEvent(bool enabled);
    void setAdaptiveHeight(bool adaptive);
    QSize minimumSizeHint() const override;
    void setTextColor(const QColor &color);
    void setAutosize(const QVariant &value);
    void setResizeMode(const QString &mode);
    void setValidationMessage(const QString &message);
    void setAutosize(int minimumRows, int maximumRows);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void refreshStyle();
    void updateHeight();
    void enforceLength();
    void refreshValidationTooltip();

    int m_rows = 1;
    QSize m_userSize;
    QColor m_textColor;
    QVariant m_autosize;
    QSize m_resizeStart;
    QTimer m_cursorTimer;
    QPoint m_resizeOrigin;
    bool m_adaptive = true;
    bool m_resizing = false;
    bool m_updating = false;
    bool m_wordLimit = false;
    int m_validationState = 0;
    bool m_cursorVisible = true;
    bool m_validateEvent = true;
    QString m_validationMessage;
    ESize m_size = ESize::Medium;
    bool m_enforcingLength = false;
    int m_maximumLength = 2147483647;
    EStyle m_style = EStyle::Default;
    QPointer<QWidget> m_validationTooltip;
    QString m_resizeMode = QStringLiteral("none");
};
class ECheckBox : public QCheckBox
{
    Q_OBJECT
    Q_PROPERTY(QColor color READ color WRITE setColor)
    Q_PROPERTY(ESize size READ controlSize WRITE setSize)
    Q_PROPERTY(EStyle styleType READ styleType WRITE setStyleType)
    Q_PROPERTY(QVariant trueValue READ trueValue WRITE setTrueValue)
    Q_PROPERTY(int optSize READ indicatorSize WRITE setIndicatorSize)
    Q_PROPERTY(QVariant falseValue READ falseValue WRITE setFalseValue)
    Q_PROPERTY(int optRadius READ indicatorRadius WRITE setIndicatorRadius)
    Q_PROPERTY(bool borderVisible READ borderVisible WRITE setBorderVisible)
    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)
    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged USER true)
    Q_PROPERTY(Qt::CheckState checkState READ checkState WRITE setCheckState NOTIFY checkStateNotify)

public:
    explicit ECheckBox(QWidget *parent = nullptr);
    explicit ECheckBox(const QString &text, QWidget *parent = nullptr);

    void toggle();
    QColor color() const;
    QVariant value() const;
    void setSize(ESize size);
    EStyle styleType() const;
    ESize controlSize() const;
    int indicatorSize() const;
    bool borderVisible() const;
    QVariant trueValue() const;
    bool validateEvent() const;
    QVariant falseValue() const;
    int indicatorRadius() const;
    void setChecked(bool checked);
    void setIndicatorSize(int size);
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    Qt::CheckState checkState() const;
    void setColor(const QColor &color);
    void setBorderVisible(bool visible);
    void setIndicatorRadius(int radius);
    void setValidateEvent(bool enabled);
    void setValue(const QVariant &value);
    void setCheckState(Qt::CheckState state);
    void setTrueValue(const QVariant &value);
    void setFalseValue(const QVariant &value);
    void setNextCheckState(std::function<Qt::CheckState()> nextState);

signals:
    void canceled();
    void checkedChanged();
    void checkStateNotify();
    void valueChanged(const QVariant &value);
    void nextCheckStateFailed(const QString &message);

protected:
    void checkStateSet() override;
    void nextCheckState() override;
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    bool hitButton(const QPoint &point) const override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void animateMark();
    void refreshLabel();

    QColor m_color;
    bool m_syncing              = false;
    qreal m_markOpacity         = 0;
    int m_indicatorSize         = -1;
    EText *m_label = nullptr;
    QVariant m_value            = false;
    int m_indicatorRadius       = 3;
    bool m_borderVisible        = true;
    bool m_settingState         = false;
    QVariant m_trueValue        = true;
    bool m_validateEvent        = true;
    ESize m_size                = ESize::Medium;
    bool m_advancingState       = false;
    QVariant m_falseValue       = false;
    EStyle m_style              = EStyle::Default;
    QVariantAnimation *m_markAnimation;
    Qt::CheckState m_checkState = Qt::Unchecked;
    std::function<Qt::CheckState()> m_nextCheckState;
};
class ERadio : public QRadioButton
{
    Q_OBJECT
    Q_PROPERTY(QColor color READ color WRITE setColor)
    Q_PROPERTY(ESize size READ controlSize WRITE setSize)
    Q_PROPERTY(EStyle styleType READ styleType WRITE setStyleType)
    Q_PROPERTY(int optSize READ indicatorSize WRITE setIndicatorSize)
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(bool borderVisible READ borderVisible WRITE setBorderVisible)
    Q_PROPERTY(QVariant label READ label WRITE setLabel NOTIFY labelChanged)
    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)
    Q_PROPERTY(QVariant effectiveValue READ value NOTIFY effectiveValueChanged)
    Q_PROPERTY(QVariant value READ keyValue WRITE setValue NOTIFY valueChanged)
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)
    Q_PROPERTY(bool checkable READ isCheckable WRITE setCheckable NOTIFY checkableChanged)
    Q_PROPERTY(QVariant modelValue READ modelValue WRITE setModelValue NOTIFY modelValueChanged USER true)

public:
    explicit ERadio(QWidget *parent = nullptr);
    explicit ERadio(const QString &text, QWidget *parent = nullptr);

    void toggle();
    QColor color() const;
    QVariant label() const;
    QVariant value() const;
    bool isCheckable() const;
    void setSize(ESize size);
    EStyle styleType() const;
    ESize controlSize() const;
    int indicatorSize() const;
    QVariant keyValue() const;
    bool borderVisible() const;
    bool validateEvent() const;
    QVariant modelValue() const;
    void setChecked(bool checked);
    void setIndicatorSize(int size);
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    void setCheckable(bool checkable);
    void setText(const QString &text);
    void setColor(const QColor &color);
    void setBorderVisible(bool visible);
    void setValidateEvent(bool enabled);
    void setLabel(const QVariant &label);
    void setValue(const QVariant &value);
    void setModelValue(const QVariant &value);

signals:
    void canceled();
    void textChanged();
    void checkedChanged();
    void checkableChanged();
    void effectiveValueChanged();
    void changed(const QVariant &value);
    void labelChanged(const QVariant &value);
    void valueChanged(const QVariant &value);
    void modelValueChanged(const QVariant &value);

protected:
    void nextCheckState() override;
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    bool hitButton(const QPoint &point) const override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void animateMark();
    void syncChecked();
    void refreshLabel();
    void updateModel(bool checked);

    QVariant m_key;
    QVariant m_label;
    QVariant m_modelValue;
    bool m_syncing       = false;
    bool m_checkable     = true;
    qreal m_markOpacity  = 0;
    EText *m_text        = nullptr;
    int m_indicatorSize  = -1;
    bool m_borderVisible = true;
    bool m_validateEvent = true;
    ESize m_size         = ESize::Medium;
    QColor m_color       = Qt::transparent;
    EStyle m_style       = EStyle::Default;
    QVariantAnimation *m_markAnimation;
};
class ECheckBoxButton : public EButton
{
    Q_OBJECT
    Q_PROPERTY(QColor color READ color WRITE setColor)
    Q_PROPERTY(int radius READ radius WRITE setRadius)
    Q_PROPERTY(ESize size READ controlSize WRITE setSize)
    Q_PROPERTY(bool tristate READ isTristate WRITE setTristate)
    Q_PROPERTY(EStyle styleType READ styleType WRITE setStyleType)
    Q_PROPERTY(QVariant trueValue READ trueValue WRITE setTrueValue)
    Q_PROPERTY(int borderWidth READ borderWidth WRITE setBorderWidth)
    Q_PROPERTY(int optSize READ indicatorSize WRITE setIndicatorSize)
    Q_PROPERTY(QVariant falseValue READ falseValue WRITE setFalseValue)
    Q_PROPERTY(int optRadius READ indicatorRadius WRITE setIndicatorRadius)
    Q_PROPERTY(bool borderVisible READ borderVisible WRITE setBorderVisible)
    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)
    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged USER true)
    Q_PROPERTY(Qt::CheckState checkState READ checkState WRITE setCheckState NOTIFY checkStateNotify)

public:
    explicit ECheckBoxButton(QWidget *parent = nullptr);

    void toggle();
    int radius() const;
    QVariant value() const;
    int borderWidth() const;
    bool isTristate() const;
    int indicatorSize() const;
    bool borderVisible() const;
    void setRadius(int radius);
    QVariant trueValue() const;
    bool validateEvent() const;
    QVariant falseValue() const;
    int indicatorRadius() const;
    void setChecked(bool checked);
    void setBorderWidth(int width);
    void setIndicatorSize(int size);
    void setTristate(bool tristate);
    QSize sizeHint() const override;
    Qt::CheckState checkState() const;
    void setBorderVisible(bool visible);
    void setIndicatorRadius(int radius);
    void setValidateEvent(bool enabled);
    void setValue(const QVariant &value);
    void setCheckState(Qt::CheckState state);
    void setTrueValue(const QVariant &value);
    void setFalseValue(const QVariant &value);
    void setNextCheckState(std::function<Qt::CheckState()> nextState);

signals:
    void canceled();
    void checkedChanged();
    void checkStateNotify();
    void stateChanged(int state);
    void valueChanged(const QVariant &value);
    void nextCheckStateFailed(const QString &message);

protected:
    void checkStateSet() override;
    void nextCheckState() override;
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void refreshLabel();

    int m_radius                = 0;
    int m_borderWidth           = 1;
    bool m_syncing              = false;
    bool m_tristate             = false;
    int m_indicatorSize         = -1;
    EText *m_label = nullptr;
    QVariant m_value            = false;
    int m_indicatorRadius       = 3;
    bool m_borderVisible        = true;
    bool m_settingState         = false;
    QVariant m_trueValue        = true;
    bool m_validateEvent        = true;
    bool m_advancingState       = false;
    QVariant m_falseValue       = false;
    Qt::CheckState m_checkState = Qt::Unchecked;
    std::function<Qt::CheckState()> m_nextCheckState;
};
class ERadioButton : public ECheckBoxButton
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(QVariant label READ label WRITE setLabel NOTIFY labelChanged)
    Q_PROPERTY(QVariant effectiveValue READ value NOTIFY effectiveValueChanged)
    Q_PROPERTY(QVariant value READ keyValue WRITE setValue NOTIFY valueChanged)
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)
    Q_PROPERTY(bool checkable READ isCheckable WRITE setCheckable NOTIFY checkableChanged)
    Q_PROPERTY(QVariant modelValue READ modelValue WRITE setModelValue NOTIFY modelValueChanged USER true)

public:
    explicit ERadioButton(QWidget *parent = nullptr);

    void toggle();
    QVariant label() const;
    QVariant value() const;
    bool isCheckable() const;
    QVariant keyValue() const;
    QVariant modelValue() const;
    void setChecked(bool checked);
    void setCheckable(bool checkable);
    void setText(const QString &text);
    void setLabel(const QVariant &label);
    void setValue(const QVariant &value);
    void setModelValue(const QVariant &value);

signals:
    void textChanged();
    void checkedChanged();
    void checkableChanged();
    void effectiveValueChanged();
    void changed(const QVariant &value);
    void labelChanged(const QVariant &value);
    void valueChanged(const QVariant &value);
    void modelValueChanged(const QVariant &value);

protected:
    void nextCheckState() override;

private:
    void syncChecked();
    void updateModel(bool checked);

    QVariant m_key;
    QVariant m_label;
    QVariant m_modelValue;
    bool m_syncing   = false;
    bool m_checkable = true;
};
class ESwitch : public QCheckBox
{
    Q_OBJECT

public:
    explicit ESwitch(QWidget *parent = nullptr);

    int duration() const;
    bool loading() const;
    QVariant value() const;
    void setSize(ESize size);
    void setLoading(bool loading);
    void setActiveIcon(int source);
    void setDuration(int duration);
    QSize sizeHint() const override;
    void setInactiveIcon(int source);
    void setValue(const QVariant &value);
    void setActiveText(const QString &text);
    void setActiveColor(const QColor &color);
    void setInactiveText(const QString &text);
    void setActiveValue(const QVariant &value);
    void setInactiveColor(const QColor &color);
    void setInactiveValue(const QVariant &value);
    void setBeforeChange(std::function<bool()> guard);
    void setAsyncBeforeChange(std::function<void(std::function<void(bool)>)> guard);

signals:
    void valueChanged(const QVariant &value);
    void changeRejected(const QString &message);

protected:
    qreal visualPosition() const;
    void checkStateSet() override;
    void nextCheckState() override;
    void changeEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool hitButton(const QPoint &point) const override;

private:
    friend class EContainer;

    void cancelGuard();
    void refreshText();
    void refreshColors();
    void syncChecked(bool checked);
    void drawOverflow(QPainter &painter, QWidget *host) const;

    QColor m_iconColor;
    ELoading *m_spinner;
    QColor m_trackColor;
    QColor m_activeColor;
    int m_activeIcon = 0;
    QString m_activeText;
    qreal m_position = 0;
    QColor m_inactiveColor;
    int m_inactiveIcon = 0;
    QString m_inactiveText;
    bool m_checked         = false;
    bool m_labeled         = false;
    bool m_loading         = false;
    bool m_pending         = false;
    int m_guardRevision    = 0;
    int m_pressRevision    = -1;
    ESize m_size           = ESize::Medium;
    QVariant m_activeValue = true;
    QVariantAnimation m_animation;
    std::function<bool()> m_guard;
    QVariant m_inactiveValue = false;
    QVariantAnimation m_iconAnimation;
    QVariantAnimation m_trackAnimation;
    std::function<void(std::function<void(bool)>)> m_asyncGuard;
};
class EThemeSwitch : public ESwitch
{
    Q_OBJECT

public:
    explicit EThemeSwitch(QWidget *parent = nullptr);

    int transitionDuration() const;
    QSize sizeHint() const override;
    void setTransitionDuration(int duration);
    void setDarkIconColor(const QColor &color);
    void setDarkThumbColor(const QColor &color);
    void setDarkTrackColor(const QColor &color);
    void setLightIconColor(const QColor &color);
    void setDarkBorderColor(const QColor &color);
    void setLightThumbColor(const QColor &color);
    void setLightTrackColor(const QColor &color);
    void setLightBorderColor(const QColor &color);

signals:
    void themeChangeRequested();

protected:
    void nextCheckState() override;
    void paintEvent(QPaintEvent *event) override;

private:
    QColor m_darkIconColor;
    QColor m_darkThumbColor;
    QColor m_darkTrackColor;
    QColor m_lightIconColor;
    QColor m_darkBorderColor;
    QColor m_lightThumbColor;
    QColor m_lightTrackColor;
    QColor m_lightBorderColor;
    int m_transitionDuration = 400;
    QPointer<QWidget> m_transitionLayer;
};
class ESpinBox;
class ESlider : public QSlider
{
    Q_OBJECT
    Q_PROPERTY(double numberValue READ numberValue WRITE setNumberValue NOTIFY numberValueChanged USER true)

public:
    explicit ESlider(QWidget *parent = nullptr);

    void setSize(ESize size);
    void setValue(int value);
    QVariantMap marks() const;
    double numberStep() const;
    double numberValue() const;
    void setTrackSize(int size);
    double numberMaximum() const;
    double numberMinimum() const;
    void setHandleSize(int size);
    void setNumberStep(double step);
    void setShowInput(bool visible);
    void setShowStops(bool visible);
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    QList<double> markValues() const;
    void setNumberValue(double value);
    void setShowTooltip(bool visible);
    void setColor(const QColor &color);
    void setStep(const QVariant &step);
    void setInputPrecision(int precision);
    QSize minimumSizeHint() const override;
    void setMarks(const QVariantMap &marks);
    void setShowInputControls(bool visible);
    QString tooltipText(double value) const;
    void setNumberRange(double from, double to);
    void setFormatTooltip(std::function<QString(double)> formatter);

signals:
    void settingsChanged();
    void moved(double value);
    void numberValueChanged(double value);
    void formattingFailed(const QString &message);

protected:
    QRectF trackRect() const;
    QRectF contentRect() const;
    bool event(QEvent *event) override;
    void drawMarks(QPainter &painter) const;
    double numberAt(const QPoint &point) const;
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void showValueTooltip(double value, const QPoint &point);
    QRectF handleRectFor(double value, double scale = 1) const;
    void drawTrack(QPainter &painter, double from, double to) const;
    double normalized(double value, double minimum, double maximum) const;
    void drawHandle(QPainter &painter, double value, double scale = 1) const;
    double keyValue(int key, double value, double minimum, double maximum) const;

private:
    friend class EContainer;

    void drawOverflow(QPainter &painter, QWidget *host) const;
    void refreshInput();
    QRectF handleRect() const;
    void moveTo(const QPoint &point);
    double position(double value) const;
    void setHandleHovered(bool hovered);

    QColor m_color;
    double m_from = 0;
    double m_step = 1;
    double m_to   = 100;
    QVariantMap m_marks;
    int m_trackSize      = -1;
    int m_handleSize     = -1;
    bool m_syncing       = false;
    qreal m_handleScale  = 1;
    bool m_markStep      = false;
    bool m_realMode      = false;
    double m_numberValue = 0;
    bool m_showInput     = false;
    bool m_showStops     = false;
    int m_inputPrecision = -1;
    bool m_showTooltip   = true;
    QPointer<ESpinBox> m_input;
    bool m_inputControls = true;
    bool m_handleHovered = false;
    ESize m_size         = ESize::Medium;
    EStyle m_style       = EStyle::Primary;
    QVariantAnimation m_hoverAnimation;
    std::function<QString(double)> m_formatter;
};
class ESpinBox : public QDoubleSpinBox
{
    Q_OBJECT
    Q_PROPERTY(int decIcon READ decIcon WRITE setDecIcon)
    Q_PROPERTY(int incIcon READ incIcon WRITE setIncIcon)
    Q_PROPERTY(int iconSize READ iconSize WRITE setIconSize)
    Q_PROPERTY(bool editable READ editable WRITE setEditable)
    Q_PROPERTY(bool readOnly READ isReadOnly WRITE setReadOnly)
    Q_PROPERTY(bool selectByMouse READ selectByMouse WRITE setSelectByMouse)
    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)
    Q_PROPERTY(int indicatorWidth READ indicatorWidth WRITE setIndicatorWidth)
    Q_PROPERTY(int indicatorHeight READ indicatorHeight WRITE setIndicatorHeight)
    Q_PROPERTY(QVariant numberValue READ numberValue WRITE setNumberValue NOTIFY numberValueChanged USER true)

public:
    explicit ESpinBox(QWidget *parent = nullptr);

    void clear();
    bool empty() const;
    int decIcon() const;
    int incIcon() const;
    int iconSize() const;
    bool controls() const;
    bool editable() const;
    bool isReadOnly() const;
    double numberTo() const;
    void setSize(ESize size);
    double numberFrom() const;
    void setDecIcon(int icon);
    void setIncIcon(int icon);
    int indicatorWidth() const;
    bool selectByMouse() const;
    bool validateEvent() const;
    int indicatorHeight() const;
    void setValue(double value);
    QVariant numberValue() const;
    QVariant valueOnClear() const;
    void setControls(bool visible);
    void setDecimals(int decimals);
    void setIconSize(int iconSize);
    void setEditable(bool editable);
    void setMaximum(double maximum);
    void setMinimum(double minimum);
    void setNumberStep(double step);
    void setReadOnly(bool readOnly);
    void setStyleType(EStyle style);
    QSize sizeHint() const override;
    QString controlsPosition() const;
    void setNumberTo(double maximum);
    void setPrecision(int precision);
    void setIndicatorWidth(int width);
    void setStepStrictly(bool strict);
    void setNumberFrom(double minimum);
    void setAlign(const QString &align);
    void setIndicatorHeight(int height);
    void setSelectByMouse(bool enabled);
    void setValidateEvent(bool enabled);
    void setPrefix(const QString &prefix);
    void setPrefixWidget(QWidget *widget);
    void setSuffix(const QString &suffix);
    void setSuffixWidget(QWidget *widget);
    bool commitInput(const QString &input);
    void setTextColor(const QColor &color);
    void setDisabledScientific(bool disabled);
    void setNumberValue(const QVariant &value);
    void setValueOnClear(const QVariant &value);
    void setPlaceholderText(const QString &text);
    void setRange(double minimum, double maximum);
    void setControlsPosition(const QString &position);
    void setValueOnClear(std::function<QVariant()> factory);
    void setFormatter(std::function<QString(double)> formatter);
    void setParser(std::function<QVariant(const QString &)> parser);
    void setValidationState(int state, const QString &message = QString());

signals:
    void numberModified(double value);
    void inputRejected(const QString &text);
    void formattingFailed(const QString &message);
    void numberValueChanged(const QVariant &value);
    void businessValueModified(const QVariant &value);

protected:
    void stepBy(int steps) override;
    bool event(QEvent *event) override;
    StepEnabled stepEnabled() const override;
    void fixup(QString &input) const override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;
    QString textFromValue(double value) const override;
    double valueFromText(const QString &text) const override;
    bool eventFilter(QObject *object, QEvent *event) override;
    QValidator::State validate(QString &text, int &position) const override;

private:
    void refresh();
    void syncNumberRange();
    double normalized(double value) const;
    bool parse(const QString &text, double &value) const;
    void setSlot(QPointer<QWidget> &slot, QWidget *widget);

    ETextButton *m_up;
    QColor m_textColor;
    ETextButton *m_down;
    bool m_empty               = false;
    QTimer *m_repeatTimer;
    bool m_controls            = true;
    bool m_syncing             = false;
    bool m_editable            = false;
    double m_numberFrom        = 0;
    double m_numberStep        = 1;
    double m_numberTo          = 100;
    QString m_precisionText;
    bool m_readOnly            = false;
    QVariant m_valueOnClear;
    bool m_repeating           = false;
    bool m_committing          = false;
    bool m_formatting          = false;
    QVariant m_precisionValue;
    int m_validationState      = 0;
    QPointer<QWidget> m_prefix;
    QPointer<QWidget> m_suffix;
    bool m_stepStrictly        = false;
    ESize m_size               = ESize::Medium;
    EStyle m_style             = EStyle::Default;
    bool m_disabledScientific  = false;
    bool m_preservingPrecision = false;
    std::function<QString(double)> m_formatter;
    std::function<QVariant(const QString &)> m_parser;
    QString m_controlsPosition = QStringLiteral("both");
};
class EKnob : public QDial
{
    Q_OBJECT
    Q_PROPERTY(bool readOnly READ isReadOnly WRITE setReadOnly)
    Q_PROPERTY(double numberValue READ numberValue WRITE setNumberValue NOTIFY numberValueChanged USER true)

public:
    explicit EKnob(QWidget *parent = nullptr);

    bool isReadOnly() const;
    double numberStep() const;
    double numberValue() const;
    double numberMaximum() const;
    double numberMinimum() const;
    void setStrokeWidth(int width);
    void setNumberStep(double step);
    void setReadOnly(bool readOnly);
    QSize sizeHint() const override;
    void setNumberValue(double value);
    void setColor(const QColor &color);
    void setSuffix(const QString &suffix);
    void setNumberRange(double from, double to);

signals:
    void moved(int value);
    void numberMoved(double value);
    void numberValueChanged(double value);

protected:
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    friend class EContainer;

    QString displayText() const;
    void moveNumber(double value);
    void moveTo(const QPoint &point);
    void drawOverflow(QPainter &painter, QWidget *host) const;

    QColor m_color;
    QString m_suffix;
    double m_from        = 0;
    double m_step        = 1;
    double m_to          = 100;
    int m_strokeWidth    = 10;
    bool m_syncing       = false;
    bool m_readOnly      = false;
    bool m_realMode      = false;
    double m_numberValue = 0;
};
class ESelect : public QComboBox
{
    Q_OBJECT
    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit ESelect(QWidget *parent = nullptr);

    void open();
    void close();
    void clearValue();
    bool empty() const;
    bool loading() const;
    bool requestRemote();
    bool multiple() const;
    QString query() const;
    QVariant value() const;
    bool chooseHighlighted();
    void setSize(ESize size);
    int multipleLimit() const;
    QVariantList options() const;
    void setPrefixIcon(int icon);
    void setRemote(bool enabled);
    void setLoading(bool loading);
    QVariant valueOnClear() const;
    void setMultiple(bool enabled);
    QSize sizeHint() const override;
    QVariantList emptyValues() const;
    void setAllowCreate(bool enabled);
    void setClearable(bool clearable);
    void setCollapseTags(bool enabled);
    void setDebounce(int milliseconds);
    void setMultipleLimit(int maximum);
    bool highlightOption(int direction);
    QVariantList selectedValues() const;
    void setFilterable(bool filterable);
    void setQuery(const QString &query);
    QVariantList visibleOptions() const;
    void setMaxCollapseTags(int maximum);
    void setPopupFooter(QWidget *widget);
    void setPopupHeader(QWidget *widget);
    void setReserveKeyword(bool enabled);
    void setValue(const QVariant &value);
    void setValueKey(const QString &key);
    void setTextRole(const QString &role);
    void setValueRole(const QString &role);
    bool hasHeightForWidth() const override;
    bool removeValue(const QVariant &value);
    void setIndentRole(const QString &role);
    void setNoDataText(const QString &text);
    void setLoadingText(const QString &text);
    void setNoMatchText(const QString &text);
    void setValueOnClear(const QVariant &value);
    int heightForWidth(int width) const override;
    bool isSelected(const QVariant &value) const;
    void setOptions(const QVariantList &options);
    void setPlaceholderText(const QString &text);
    QString labelFor(const QVariant &value) const;
    virtual bool selectValue(const QVariant &value);
    void setEmptyValues(const QVariantList &values);
    void setOptionDelegate(QAbstractItemDelegate *delegate);
    void setValueOnClear(std::function<QVariant()> factory);
    void setValidationState(int state, const QString &message = QString());
    void setFilterMethod(std::function<bool(const QString &, const QVariant &)> filter);
    void setTagDelegate(std::function<QWidget *(const QVariant &, const QString &, QWidget *)> factory);
    void setRemoteMethod(
        std::function<void(const QString &, std::function<void(const QVariantList &, const QString &)>)> method);

signals:
    void cleared();
    void loadingChanged(bool loading);
    void changed(const QVariant &value);
    void popupVisibleChanged(bool visible);
    void removedTag(const QVariant &value);
    void queryChanged(const QString &query);
    void valueChanged(const QVariant &value);
    void searchFailed(const QString &message);

protected:
    void updateEditor();
    void hidePopup() override;
    void showPopup() override;
    void refreshPopupGeometry();
    bool event(QEvent *event) override;
    void setPopupContent(QWidget *widget);
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;
    bool valuesEqual(const QVariant &left, const QVariant &right) const;

private:
    void syncValue();
    void ensurePopup();
    void rebuildTags();
    void arrangePopup();
    void refreshPopup();
    bool advanced() const;
    void rebuildOptions();
    QRectF indicatorRect() const;
    QVariantList sourceOptions() const;
    int arrangeTags(int width, bool apply) const;

    QString m_query;
    QVariant m_value;
    QString m_indentRole;
    QString m_noDataText;
    int m_prefixIcon           = 0;
    QTimer m_remoteTimer;
    QString m_loadingText;
    QString m_noMatchText;
    bool m_remote              = false;
    bool m_grouped             = false;
    bool m_loading             = false;
    QVariantList m_options;
    quint64 m_revision         = 0;
    bool m_syncing             = false;
    bool m_multiple            = false;
    int m_multipleLimit        = 0;
    QVariant m_valueOnClear;
    bool m_clearable           = false;
    bool m_popupOpen           = false;
    bool m_filterable          = false;
    int m_maxCollapseTags      = 1;
    QVariantList m_normalized;
    quint64 m_tagRevision      = 0;
    int m_validationState      = 0;
    bool m_allowCreate         = false;
    QPointer<QWidget> m_footer;
    QPointer<QWidget> m_header;
    EInput *m_search           = nullptr;
    QLabel *m_status           = nullptr;
    bool m_collapseTags        = false;
    QPointer<QWidget> m_content;
    quint64 m_popupRevision    = 0;
    bool m_usingOptions        = false;
    bool m_reserveKeyword      = true;
    QVariantList m_selectedCache;
    ESize m_size               = ESize::Medium;
    QString m_textRole         = "label";
    QString m_valueKey         = "value";
    bool m_rebuildingTags      = false;
    QString m_valueRole        = "value";
    QFrame *m_popupFrame       = nullptr;
    bool m_refreshingPopup     = false;
    QList<QPointer<QWidget>> m_tags;
    QListWidget *m_optionList  = nullptr;
    QPointer<QAbstractItemDelegate> m_delegate;
    QVariantList m_emptyValues = {QVariant(), QVariant(QString())};
    std::function<bool(const QString &, const QVariant &)> m_filter;
    std::function<QWidget *(const QVariant &, const QString &, QWidget *)> m_tagFactory;
    std::function<void(const QString &, std::function<void(const QVariantList &, const QString &)>)> m_remoteMethod;
};
class EAutocomplete : public EInput
{
    Q_OBJECT

public:
    explicit EAutocomplete(QWidget *parent = nullptr);

    void open();
    void close();
    bool loading() const;
    bool choose(int index);
    bool highlight(int index);
    void setOffset(int offset);
    int highlightedIndex() const;
    void setPopupWidth(int width);
    void setShowArrow(bool visible);
    void setHideLoading(bool hidden);
    QVariantList suggestions() const;
    bool getData(const QString &query);
    void setDebounce(int milliseconds);
    void setPopupMaxHeight(int height);
    void setFitInputWidth(bool enabled);
    void setLoopNavigation(bool enabled);
    void setTriggerOnFocus(bool trigger);
    void setFooterWidget(QWidget *widget);
    void setHeaderWidget(QWidget *widget);
    void setTextRole(const QString &role);
    void setLoadingWidget(QWidget *widget);
    void setHighlightFirstItem(bool enabled);
    void setModel(const QVariantList &model);
    void setSelectWhenUnmatched(bool enabled);
    void setPlacement(const QString &placement);
    void setSuggestions(const QStringList &suggestions);
    void setOptionDelegate(QAbstractItemDelegate *delegate);
    void setFetchSuggestions(std::function<void(const QString &, std::function<void(const QVariantList &)>)> fetch);

signals:
    void loadingChanged(bool loading);
    void selected(const QVariant &value);
    void searchFailed(const QString &message);

protected:
    bool event(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void arrangePopup();
    void refreshSuggestions();
    void setPopupSlot(QPointer<QWidget> &slot, QWidget *widget);

    int m_offset = 6;
    QTimer m_fetchTimer;
    QVariantList m_items;
    QVariantList m_model;
    QListWidget *m_popup;
    QFrame *m_popupFrame;
    int m_popupWidth   = 0;
    bool m_loading     = false;
    quint64 m_revision = 0;
    bool m_selecting   = false;
    bool m_showArrow   = false;
    QPointer<QWidget> m_footer;
    QPointer<QWidget> m_header;
    bool m_hideLoading     = false;
    int m_popupMaxHeight   = 240;
    bool m_fitInputWidth   = true;
    bool m_loopNavigation  = true;
    bool m_triggerOnFocus  = true;
    bool m_highlightFirst  = false;
    bool m_selectUnmatched = false;
    QPointer<QWidget> m_loadingWidget;
    QString m_textRole  = QStringLiteral("label");
    QString m_placement = QStringLiteral("bottom-start");
    std::function<void(const QString &, std::function<void(const QVariantList &)>)> m_fetch;
};
class EListbox : public QListWidget
{
    Q_OBJECT
    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)
    Q_PROPERTY(QVariantList selectedValues READ selectedValues WRITE setSelectedValues NOTIFY selectedValuesChanged)

public:
    explicit EListbox(QWidget *parent = nullptr);

    bool multiple() const;
    bool select(int index);
    QVariant value() const;
    bool navigate(int delta);
    QString filterText() const;
    QStringList values() const;
    QVariantList modelData() const;
    bool reorder(int from, int to);
    void setMultiple(bool multiple);
    QSize sizeHint() const override;
    void setFilterable(bool enabled);
    void setReorderable(bool enabled);
    QVariantList selectedValues() const;
    void setValue(const QVariant &value);
    void setLabelKey(const QString &role);
    void setValueKey(const QString &role);
    void setFilterText(const QString &text);
    void setModelData(const QVariantList &model);
    void setSelectedValues(const QVariantList &values);
    void setItemFactory(std::function<QWidget *(const QVariant &, bool, QWidget *)> factory);

signals:
    void changed(const QVariant &value);
    void reorderRequested(int from, int to);
    void valueChanged(const QVariant &value);
    void itemActivated(const QVariant &item, int index);
    void selectedValuesChanged(const QVariantList &values);

protected:
    bool event(QEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void focusInEvent(QFocusEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    friend class EOrderList;
    friend class EListboxOptionDelegate;

    void refreshItems();
    void selectionEdited();
    void refreshSelection();
    static bool isTruthy(const QVariant &value);
    bool sameValue(const QVariant &left, const QVariant &right) const;

    EText *m_empty;
    EInput *m_search;
    QVariant m_value;
    int m_pressRow       = -1;
    QPoint m_pressPoint;
    QVariantList m_model;
    QVariantList m_values;
    quint64 m_generation = 0;
    bool m_syncing       = false;
    bool m_multiple      = false;
    bool m_refreshing    = false;
    bool m_filterable    = false;
    bool m_refreshAgain  = false;
    bool m_usingModel    = false;
    bool m_reorderable   = false;
    QString m_labelKey   = "label";
    QString m_valueKey   = "value";
    QList<QPointer<QWidget>> m_customRows;
    std::function<QWidget *(const QVariant &, bool, QWidget *)> m_factory;
};
class EDatePickerPanel : public QCalendarWidget
{
    Q_OBJECT
    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit EDatePickerPanel(QWidget *parent = nullptr);

    void focusCalendar();
    QString type() const;
    QVariant value() const;
    void setSize(ESize size);
    QString viewMode() const;
    bool navigate(int offset);
    bool shiftMonth(int offset);
    void setFixedView(bool fixed);
    bool setView(const QDate &date);
    QSize sizeHint() const override;
    void setShowFooter(bool visible);
    void hoverDate(const QDate &date);
    void setShowConfirm(bool visible);
    void setType(const QString &type);
    bool selectPeriod(const QDate &date);
    void setShowWeekNumber(bool visible);
    void setValue(const QVariant &value);
    void setViewMode(const QString &mode);
    void setMaximumDate(const QDate &date);
    void setMinimumDate(const QDate &date);
    bool isInRange(const QDate &date) const;
    bool dateAllowed(const QDate &date) const;
    QString valueFor(const QDate &date) const;
    virtual bool selectDate(const QDate &date);
    bool isSelectedDate(const QDate &date) const;
    QDate parseDate(const QVariant &value) const;
    void setDisabledDate(std::function<bool(const QDate &)> disabled);
    QDate periodDate(const QDate &date, const QString &mode = QString()) const;
    void setCellDelegate(std::function<QWidget *(const QDate &, bool, bool, QWidget *)> factory);

signals:
    void picked(const QVariant &value);
    void valueChanged(const QVariant &value);
    void calendarChanged(const QVariant &value);
    void panelChanged(const QDate &date, const QString &mode);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    void paintCell(QPainter *painter, const QRect &rect, QDate date) const override;
#else
    void paintCell(QPainter *painter, const QRect &rect, const QDate &date) const override;
#endif

private:
    void refreshPanel();
    void rebuildPeriods();
    void updateGridSections();
    QString periodMode() const;
    bool handleCalendarKey(QKeyEvent *event);

    QDate m_maximum;
    QDate m_minimum;
    QVariant m_value;
    QWidget *m_footer;
    EButton *m_confirm;
    QWidget *m_periods;
    QDate m_focusedDate;
    QString m_hoverValue;
    QString m_rangeStart;
    QWidget *m_periodFocus;
    QString m_type     = "date";
    bool m_fixedView   = false;
    QString m_viewMode = "date";
    QList<EButton *> m_periodButtons;
    std::function<bool(const QDate &)> m_disabled;
    std::function<QWidget *(const QDate &, bool, bool, QWidget *)> m_cellFactory;
};
class ETimePicker : public EInput
{
    Q_OBJECT
    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit ETimePicker(QWidget *parent = nullptr);

    void open();
    void close();
    bool confirm();
    void clearValue();
    QTime time() const;
    bool isRange() const;
    QVariant value() const;
    bool draftValid() const;
    void setIsRange(bool range);
    QVariant valueOnClear() const;
    void setTime(const QTime &time);
    QSize sizeHint() const override;
    QVariantList emptyValues() const;
    void setSaveOnBlur(bool enabled);
    void setRole(const QString &role);
    void setShowSeconds(bool visible);
    void setArrowControl(bool enabled);
    void setValue(const QVariant &value);
    bool commitInput(const QString &text);
    bool selectTime(const QVariant &time);
    void setFormat(const QString &format);
    void setMaximumTime(const QTime &time);
    void setMinimumTime(const QTime &time);
    void setValueFormat(const QString &format);
    void setComparingDate(const QVariant &date);
    void setDefaultValue(const QVariant &value);
    void setPlacement(const QString &placement);
    void setValueOnClear(const QVariant &value);
    void setDisplayFormat(const QString &format);
    void setEmptyValues(const QVariantList &values);
    void setRangeSeparator(const QString &separator);
    void setValueOnClear(std::function<QVariant()> factory);
    void setFallbackPlacements(const QStringList &placements);
    bool selectRange(const QVariant &start, const QVariant &end);
    void setRangePlaceholders(const QString &start, const QString &end);
    QTime draftTime(const QString &which = QStringLiteral("start")) const;
    bool isValidTime(const QVariant &time, const QString &which = QStringLiteral("start")) const;
    void setDisabledHours(std::function<QList<int>(const QString &, const QVariant &)> disabled);
    void setDisabledMinutes(std::function<QList<int>(int, const QString &, const QVariant &)> disabled);
    bool setDraft(int part, int number, const QString &which = QStringLiteral("start"), int direction = 0);
    void setDisabledSeconds(std::function<QList<int>(int, int, const QString &, const QVariant &)> disabled);

signals:
    void picked(const QVariant &value);
    void changed(const QVariant &value);
    void popupVisibleChanged(bool visible);
    void inputRejected(const QString &text);
    void valueChanged(const QVariant &value);

protected:
    bool event(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void syncText();
    void ensurePopup();
    void refreshPopup();
    void positionPopup();
    QString canonicalFormat() const;
    QString encode(const QTime &time) const;
    QTime parseTime(const QVariant &value) const;
    bool choiceAllowed(int part, int number, const QString &which) const;

    QTime m_end;
    QTime m_start;
    QString m_role;
    QTime m_maximum;
    QTime m_minimum;
    QString m_format;
    QVariant m_value;
    QString m_valueFormat;
    bool m_isRange = false;
    QVariant m_defaultValue;
    QVariant m_valueOnClear;
    QVariant m_comparingDate;
    QFrame *m_popup     = nullptr;
    bool m_refreshing   = false;
    bool m_saveOnBlur   = false;
    bool m_showSeconds  = true;
    bool m_arrowControl = true;
    EButton *m_confirm  = nullptr;
    QList<QListWidget *> m_columns;
    QString m_placement        = "bottom-start";
    QString m_rangeSeparator   = QStringLiteral(" \u2014 ");
    QStringList m_fallbacks    = {"top-start", "bottom-start"};
    QVariantList m_emptyValues = {QVariant(), QVariant(QString())};
    std::function<QList<int>(const QString &, const QVariant &)> m_disabledHours;
    std::function<QList<int>(int, const QString &, const QVariant &)> m_disabledMinutes;
    std::function<QList<int>(int, int, const QString &, const QVariant &)> m_disabledSeconds;
};
class EDatePicker : public EInput
{
    Q_OBJECT
    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit EDatePicker(QWidget *parent = nullptr);

    void open();
    void close();
    bool confirm();
    void clearValue();
    QDate date() const;
    bool isRange() const;
    QString type() const;
    bool multiple() const;
    QVariant value() const;
    QDateTime dateTime() const;
    void setIsRange(bool range);
    void setShowNow(bool visible);
    QVariant valueOnClear() const;
    EDatePickerPanel *panel() const;
    void setDate(const QDate &date);
    QSize sizeHint() const override;
    QVariantList emptyValues() const;
    void setShowFooter(bool visible);
    void setSinglePanel(bool single);
    void setShowConfirm(bool visible);
    void setType(const QString &type);
    EDatePickerPanel *endPanel() const;
    void setArrowControl(bool enabled);
    void setUnlinkPanels(bool unlinked);
    void setShowWeekNumber(bool visible);
    void setValue(const QVariant &value);
    bool commitInput(const QString &text);
    void setFormat(const QString &format);
    bool commitDate(const QVariant &value);
    void setMaximumDate(const QDate &date);
    void setMaximumTime(const QTime &time);
    void setMinimumDate(const QDate &date);
    void setMinimumTime(const QTime &time);
    void setAutomaticDropdown(bool enabled);
    void setDateTime(const QDateTime &date);
    void setDateFormat(const QString &format);
    void setDefaultTime(const QVariant &time);
    void setTimeFormat(const QString &format);
    bool selectDateTime(const QVariant &value);
    void setValueFormat(const QString &format);
    void setDefaultValue(const QVariant &value);
    void setPlacement(const QString &placement);
    void setValueOnClear(const QVariant &value);
    void setDisplayFormat(const QString &format);
    void setEmptyValues(const QVariantList &values);
    void setRangeSeparator(const QString &separator);
    void setShortcuts(const QVariantList &shortcuts);
    void setValueOnClear(std::function<QVariant()> factory);
    void setFallbackPlacements(const QStringList &placements);
    void setDisabledDate(std::function<bool(const QDate &)> disabled);
    void setRangePlaceholders(const QString &start, const QString &end);
    bool selectDateTimeRange(const QVariant &start, const QVariant &end);
    void setCellDelegate(std::function<QWidget *(const QDate &, bool, bool, QWidget *)> factory);
    void setDisabledHours(std::function<QList<int>(const QString &, const QVariant &)> disabled);
    bool isValidDateTime(const QVariant &value, const QString &role = QStringLiteral("start")) const;
    void setDisabledMinutes(std::function<QList<int>(int, const QString &, const QVariant &)> disabled);
    void setDisabledSeconds(std::function<QList<int>(int, int, const QString &, const QVariant &)> disabled);

signals:
    void picked(const QVariant &value);
    void changed(const QVariant &value);
    void popupVisibleChanged(bool visible);
    void inputRejected(const QString &text);
    void valueChanged(const QVariant &value);
    void calendarChanged(const QVariant &value);
    void viewChanged(const QDate &date, const QString &mode);

protected:
    bool event(QEvent *event) override;
    EDatePicker(bool dateTime, QWidget *parent);
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void syncText();
    void refreshPopup();
    void positionPopup();
    void syncDraftEditors();
    QString canonicalFormat() const;
    QString encode(const QDateTime &date) const;
    bool commitValues(const QList<QDateTime> &dates);
    QDateTime parseValue(const QVariant &value) const;
    void linkPanels(EDatePickerPanel *source, const QDate &date, const QString &mode);
    void panelSelection(EDatePickerPanel *source, const QVariant &value, bool picked);

    EButton *m_now;
    QFrame *m_popup;
    QVariant m_draft;
    QString m_format;
    QVariant m_value;
    EInput *m_endDate;
    QWidget *m_footer;
    EButton *m_confirm;
    EInput *m_startDate;
    bool m_showNow = true;
    QString m_valueFormat;
    QVariant m_defaultTime;
    ETimePicker *m_endTime;
    bool m_linking = false;
    QWidget *m_shortcutRow;
    bool m_dateTime = false;
    QVariant m_defaultValue;
    QString m_type = "date";
    QVariant m_valueOnClear;
    QVariantList m_shortcuts;
    bool m_showFooter = true;
    ETimePicker *m_startTime;
    EDatePickerPanel *m_panel;
    bool m_showConfirm  = true;
    bool m_singlePanel  = false;
    bool m_unlinkPanels = false;
    EDatePickerPanel *m_endPanel;
    bool m_automaticDropdown   = false;
    QString m_timeFormat       = "HH:mm:ss";
    QString m_dateFormat       = "YYYY-MM-DD";
    QString m_placement        = "bottom-start";
    QString m_rangeSeparator   = QStringLiteral(" \u2014 ");
    QStringList m_fallbacks    = {"top-start", "bottom-start"};
    QVariantList m_emptyValues = {QVariant(), QVariant(QString())};
};
class EDateTimePicker : public EDatePicker
{
    Q_OBJECT

public:
    explicit EDateTimePicker(QWidget *parent = nullptr);
};
class ETimeSelect : public ESelect
{
    Q_OBJECT

public:
    explicit ETimeSelect(QWidget *parent = nullptr);

    void setEditable(bool editable);
    QStringList timeOptions() const;
    bool commitInput(const QString &text);
    void setFormat(const QString &format);
    void setIncludeEndTime(bool included);
    void setMaximumTime(const QTime &time);
    void setMinimumTime(const QTime &time);
    QString optionLabel(const QString &time) const;
    bool setRange(const QTime &start, const QTime &end, int stepMinutes = 30);

private:
    void refreshOptions();

    QTime m_end;
    QTime m_start;
    QTime m_maximum;
    QTime m_minimum;
    int m_step        = 30;
    bool m_includeEnd = false;
    QString m_format  = "HH:mm";
};
class EShortcutPicker : public EInput
{
    Q_OBJECT
    Q_PROPERTY(bool capturing READ capturing WRITE setCapturing NOTIFY capturingChanged)
    Q_PROPERTY(QString sequence READ sequence WRITE setSequence NOTIFY sequenceChanged USER true)
    Q_PROPERTY(QKeySequence keySequence READ keySequence WRITE setKeySequence NOTIFY keySequenceChanged)

public:
    explicit EShortcutPicker(QWidget *parent = nullptr);

    void clear();
    void cancel();
    void startCapture();
    bool capturing() const;
    QString sequence() const;
    QSize sizeHint() const override;
    QKeySequence keySequence() const;
    void setCapturing(bool capturing);
    void setSequence(const QString &sequence);
    void setKeySequence(const QKeySequence &sequence);
    bool captureKey(int key, Qt::KeyboardModifiers modifiers = Qt::NoModifier);

signals:
    void capturingChanged(bool capturing);
    void captured(const QString &sequence);
    void sequenceChanged(const QString &sequence);
    void keySequenceChanged(const QKeySequence &sequence);

protected:
    bool event(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    void refreshPlaceholder();

    bool m_capturing = false;
};
class EColorPickerPanel : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal hue READ hue WRITE setHue)
    Q_PROPERTY(qreal alpha READ alpha WRITE setAlpha)
    Q_PROPERTY(qreal brightness READ brightness WRITE setBrightness)
    Q_PROPERTY(qreal saturation READ saturation WRITE setSaturation)
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit EColorPickerPanel(QWidget *parent = nullptr);

    void begin();
    bool clear();
    bool cancel();
    bool confirm();
    qreal hue() const;
    bool updateColor();
    qreal alpha() const;
    QColor color() const;
    bool editing() const;
    void setHue(qreal hue);
    bool showAlpha() const;
    QVariant value() const;
    qreal brightness() const;
    qreal saturation() const;
    void setAlpha(qreal alpha);
    QString colorFormat() const;
    QVariant valueOnClear() const;
    void setClearable(bool enabled);
    void setShowAlpha(bool enabled);
    QSize sizeHint() const override;
    void begin(const QVariant &value);
    void setShowButtons(bool enabled);
    void setColor(const QColor &color);
    void setBrightness(qreal brightness);
    void setSaturation(qreal saturation);
    void setValue(const QVariant &value);
    void setCommitOnConfirm(bool enabled);
    bool selectColor(const QVariant &value);
    void setColorFormat(const QString &format);
    void setValueOnClear(const QVariant &value);
    void setPredefine(const QStringList &colors);
    QString formattedColor(const QColor &color) const;
    void setValueOnClear(std::function<QVariant()> factory);
    QColor parseColor(const QVariant &value, const QString &format = QString()) const;

signals:
    void cleared();
    void canceled();
    void picked(const QString &value);
    void confirmed(const QVariant &value);
    void colorChanged(const QColor &color);
    void valueChanged(const QVariant &value);
    void activeChanged(const QVariant &value);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void syncControls();
    void refreshPresets();
    void refreshAppearance();
    void setChannel(QObject *object, const QPoint &point);

    EInput *m_hex;
    qreal m_hue = 0;
    EButton *m_clear;
    qreal m_alpha = 1;
    EButton *m_cancel;
    QWidget *m_footer;
    QWidget *m_square;
    EButton *m_confirm;
    QWidget *m_presets;
    QVariant m_original;
    QSlider *m_hueSlider;
    QSlider *m_alphaSlider;
    qreal m_brightness = 1;
    bool m_editing     = false;
    qreal m_saturation = 0;
    QStringList m_predefine;
    bool m_clearable        = false;
    QString m_format        = "hex";
    bool m_showAlpha        = false;
    bool m_showButtons      = false;
    QVariant m_value        = "#409eff";
    QVariant m_valueOnClear = "";
    bool m_commitOnConfirm  = false;
};
class EColorPicker : public EButton
{
    Q_OBJECT

    Q_PROPERTY(int currentStop READ currentStop WRITE setCurrentStop)
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)
    Q_PROPERTY(qreal gradientAngle READ gradientAngle NOTIFY gradientChanged)
    Q_PROPERTY(bool gradientEnabled READ gradientEnabled WRITE setGradientEnabled)
    Q_PROPERTY(QVariantList gradientStops READ gradientStops NOTIFY gradientChanged)

public:
    explicit EColorPicker(QWidget *parent = nullptr);

    void open();
    bool clear();
    void close();
    bool cancel();
    bool confirm();
    bool empty() const;
    QColor color() const;
    QVariant value() const;
    int currentStop() const;
    bool popupVisible() const;
    bool removeStop(int index);
    qreal gradientAngle() const;
    bool gradientEnabled() const;
    void setCurrentStop(int index);
    void setClearable(bool enabled);
    void setShowAlpha(bool enabled);
    QSize sizeHint() const override;
    QVariantList emptyValues() const;
    EColorPickerPanel *panel() const;
    void setShowButtons(bool enabled);
    QVariantList gradientStops() const;
    void setColor(const QColor &color);
    void setValidateEvent(bool enabled);
    void setValue(const QVariant &value);
    void setCommitOnConfirm(bool enabled);
    void setGradientEnabled(bool enabled);
    void setColorFormat(const QString &format);
    void setPlacement(const QString &placement);
    void setValueOnClear(const QVariant &value);
    void setPredefine(const QStringList &colors);
    void setEmptyValues(const QVariantList &values);
    void setValueOnClear(std::function<QVariant()> factory);
    bool setGradient(const QVariantList &stops, qreal angle);
    bool setStop(int index, qreal position, const QColor &color);

signals:
    void cleared();
    void canceled();
    void gradientChanged();
    void picked(const QString &value);
    void changed(const QVariant &value);
    void confirmed(const QVariant &value);
    void colorChanged(const QColor &color);
    void popupVisibleChanged(bool visible);
    void valueChanged(const QVariant &value);
    void activeChanged(const QVariant &value);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void refreshGradient();
    void restoreGradient();
    void createGradientEditor();

    int m_stop = 0;
    QFrame *m_popup;
    qreal m_angle   = 0;
    int m_savedStop = 0;
    QVariantList m_stops;
    qreal m_savedAngle = 0;
    QVariantList m_savedStops;
    EColorPickerPanel *m_panel;
    bool m_editGradient        = false;
    bool m_validateEvent       = true;
    QVariant m_value           = "#409eff";
    bool m_gradientEnabled     = false;
    QSpinBox *m_angleEditor    = nullptr;
    QSpinBox *m_stopPosition   = nullptr;
    QWidget *m_gradientEditor  = nullptr;
    QComboBox *m_stopSelector  = nullptr;
    QString m_placement        = "bottom-start";
    QVariantList m_emptyValues = {QVariant(), QVariant("")};
};
class ERate : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int currentIcon READ currentIcon)
    Q_PROPERTY(qreal currentScore READ currentScore)
    Q_PROPERTY(QColor currentColor READ currentColor)
    Q_PROPERTY(int max READ maximum WRITE setMaximum)
    Q_PROPERTY(int maximum READ maximum WRITE setMaximum)
    Q_PROPERTY(ESize size READ controlSize WRITE setSize)
    Q_PROPERTY(qreal spacing READ spacing WRITE setSpacing)
    Q_PROPERTY(QStringList texts READ texts WRITE setTexts)
    Q_PROPERTY(int halfIcon READ halfIcon WRITE setHalfIcon)
    Q_PROPERTY(int voidIcon READ voidIcon WRITE setVoidIcon)
    Q_PROPERTY(bool readOnly READ readOnly WRITE setReadOnly)
    Q_PROPERTY(bool showText READ showText WRITE setShowText)
    Q_PROPERTY(bool allowHalf READ allowHalf WRITE setAllowHalf)
    Q_PROPERTY(bool clearable READ clearable WRITE setClearable)
    Q_PROPERTY(bool showScore READ showScore WRITE setShowScore)
    Q_PROPERTY(QColor textColor READ textColor WRITE setTextColor)
    Q_PROPERTY(QColor voidColor READ voidColor WRITE setVoidColor)
    Q_PROPERTY(qreal hoverValue READ hoverValue WRITE setHoverValue)
    Q_PROPERTY(QVariant icons READ iconSettings WRITE setIconSettings)
    Q_PROPERTY(QColor activeColor READ activeColor WRITE setActiveColor)
    Q_PROPERTY(QVariant colors READ colorSettings WRITE setColorSettings)
    Q_PROPERTY(qreal lowThreshold READ lowThreshold WRITE setLowThreshold)
    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)
    Q_PROPERTY(qreal highThreshold READ highThreshold WRITE setHighThreshold)
    Q_PROPERTY(QString scoreTemplate READ scoreTemplate WRITE setScoreTemplate)
    Q_PROPERTY(qreal value READ value WRITE setValue NOTIFY valueChanged USER true)
    Q_PROPERTY(int disabledVoidIcon READ disabledVoidIcon WRITE setDisabledVoidIcon)
    Q_PROPERTY(QColor disabledVoidColor READ disabledVoidColor WRITE setDisabledVoidColor)

public:
    ~ERate() override;
    explicit ERate(QWidget *parent = nullptr);

    int maximum() const;
    qreal value() const;
    int halfIcon() const;
    int voidIcon() const;
    bool readOnly() const;
    bool showText() const;
    qreal spacing() const;
    bool allowHalf() const;
    bool clearable() const;
    bool showScore() const;
    int currentIcon() const;
    qreal hoverValue() const;
    void resetCurrentValue();
    void setSize(ESize size);
    QColor textColor() const;
    QColor voidColor() const;
    ESize controlSize() const;
    QStringList texts() const;
    QColor activeColor() const;
    qreal currentScore() const;
    qreal lowThreshold() const;
    void setValue(qreal value);
    bool validateEvent() const;
    QColor currentColor() const;
    qreal highThreshold() const;
    bool setRating(qreal value);
    int disabledVoidIcon() const;
    void setHalfIcon(int source);
    void setMaximum(int maximum);
    void setSpacing(int spacing);
    void setVoidIcon(int source);
    QVariant iconSettings() const;
    QString scoreTemplate() const;
    QVariant colorSettings() const;
    void setShowText(bool visible);
    void setSpacing(qreal spacing);
    void setHoverValue(qreal value);
    void setReadOnly(bool readOnly);
    void setShowScore(bool visible);
    QSize sizeHint() const override;
    QColor disabledVoidColor() const;
    void setAllowHalf(bool allowHalf);
    void setClearable(bool clearable);
    bool setCurrentValue(qreal value);
    void setLowThreshold(qreal value);
    void setHighThreshold(qreal value);
    void setValidateEvent(bool enabled);
    void setDisabledVoidIcon(int source);
    void setIcons(const QList<int> &icons);
    void setTextColor(const QColor &color);
    void setVoidColor(const QColor &color);
    void setTexts(const QStringList &texts);
    void setActiveColor(const QColor &color);
    void setThresholds(qreal low, qreal high);
    void setScoreTemplate(const QString &text);
    void setColors(const QList<QColor> &colors);
    void setDisabledVoidColor(const QColor &color);
    void setIconSettings(const QVariant &settings);
    void setColorSettings(const QVariant &settings);

signals:
    void rated(qreal value);
    void valueChanged(qreal value);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    friend class EContainer;
    friend class RateOverflowEffect;

    int starWidth() const;
    void refreshOverflow();
    QString displayText() const;
    QRectF contentBounds() const;
    int thresholdIndex(int count) const;
    void paintRate(QPainter &painter) const;
    qreal scoreAt(const QPointF &point) const;
    void drawOverflow(QPainter &painter, QWidget *host) const;
    QVariant thresholdValue(const QVariantMap &settings, const QVariant &fallback) const;

    int m_halfIcon;
    int m_voidIcon;
    int m_maximum = 5;
    qreal m_value = 0;
    QList<int> m_icons;
    QColor m_textColor;
    QColor m_voidColor;
    qreal m_spacing = 6;
    QStringList m_texts;
    QColor m_activeColor;
    int m_hoverIndex = -1;
    int m_pressIndex = -1;
    QList<QColor> m_colors;
    qreal m_hoverValue    = -1;
    bool m_readOnly       = false;
    bool m_showText       = false;
    bool m_allowHalf      = false;
    bool m_clearable      = false;
    qreal m_lowThreshold  = 2;
    bool m_showScore      = false;
    qreal m_highThreshold = 4;
    QColor m_disabledVoidColor;
    int m_disabledVoidIcon = -1;
    bool m_validateEvent   = true;
    QVariantMap m_iconThresholds;
    ESize m_size = ESize::Medium;
    QVariantMap m_colorThresholds;
    QString m_scoreTemplate = QStringLiteral("{value}");
};
class ERangeSlider : public ESlider
{
    Q_OBJECT
    Q_PROPERTY(QVariantList modelValue READ modelValue WRITE setModelValue NOTIFY modelValueChanged USER true)

public:
    explicit ERangeSlider(QWidget *parent = nullptr);

    int lowerValue() const;
    int upperValue() const;
    double firstValue() const;
    double secondValue() const;
    QVariantList modelValue() const;
    void setValues(int lower, int upper);
    void setModelValue(const QVariantList &values);
    void setNumberValues(double lower, double upper);

signals:
    void valuesChanged(int lower, int upper);
    void rangeMoved(double lower, double upper);
    void modelValueChanged(const QVariantList &values);
    void numberValuesChanged(double lower, double upper);

protected:
    bool focusNextPrevChild(bool next) override;
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void moveHandle(const QPoint &point);

    double m_lower;
    double m_upper;
    bool m_upperActive = false;
};
class EInputTag : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int maximum READ maximum WRITE setMaximum)
    Q_PROPERTY(bool closable READ closable WRITE setClosable)
    Q_PROPERTY(bool clearable READ clearable WRITE setClearable)
    Q_PROPERTY(bool draggable READ draggable WRITE setDraggable)
    Q_PROPERTY(QString delimiter READ delimiter WRITE setDelimiter)
    Q_PROPERTY(int validationState READ validationState WRITE setValidationState)
    Q_PROPERTY(QString validationMessage READ validationMessage WRITE setValidationMessage)
    Q_PROPERTY(QStringList values READ values WRITE setValues NOTIFY valuesChanged USER true)

public:
    explicit EInputTag(QWidget *parent = nullptr);

    bool clear();
    int maximum() const;
    bool closable() const;
    bool clearable() const;
    bool draggable() const;
    EInput *editor() const;
    void setSize(ESize size);
    QString delimiter() const;
    bool removeTag(int index);
    QStringList values() const;
    int validationState() const;
    void setMaximum(int maximum);
    void setTrigger(Qt::Key key);
    bool moveTag(int from, int to);
    void setClosable(bool closable);
    QSize sizeHint() const override;
    bool addTag(const QString &text);
    void setClearable(bool clearable);
    void setDraggable(bool draggable);
    QString validationMessage() const;
    void setValidationState(int state);
    void setPrefixWidget(QWidget *widget);
    void setSuffixWidget(QWidget *widget);
    bool hasHeightForWidth() const override;
    void setValues(const QStringList &values);
    void setDelimiter(const QString &delimiter);
    int heightForWidth(int width) const override;
    void setPlaceholderText(const QString &text);
    void setValidationMessage(const QString &message);
    void setCollapseTags(bool collapse, int maximum = 1);
    void setTagDelegate(std::function<QWidget *(const QString &, int, QWidget *)> factory);

signals:
    void cleared();
    void added(const QString &tag);
    void removed(const QString &tag);
    void reordered(int from, int to);
    void valuesChanged(const QStringList &values);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void rebuildTags();
    void refreshEditor();
    int arrange(int width, bool apply) const;

    EInput *m_input;
    int m_maximum = 0;
    QPoint m_dragStart;
    QString m_delimiter;
    int m_dragFrom = -1;
    ETextButton *m_clear;
    QStringList m_values;
    int m_tagRevision     = 0;
    bool m_closable       = true;
    bool m_collapse       = false;
    bool m_draggable      = true;
    bool m_dragging       = false;
    bool m_clearable      = false;
    int m_maxCollapseTags = 1;
    bool m_rebuilding     = false;
    int m_validationState = 0;
    QPointer<QWidget> m_prefix;
    QPointer<QWidget> m_suffix;
    QString m_validationMessage;
    ESize m_size = ESize::Medium;
    QList<QPointer<QWidget>> m_flow;
    QList<QPointer<QWidget>> m_tags;
    Qt::Key m_trigger = Qt::Key_Return;
    std::function<QWidget *(const QString &, int, QWidget *)> m_factory;
};
class EInputOtp : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int length READ length WRITE setLength)
    Q_PROPERTY(bool masked READ masked WRITE setMasked)
    Q_PROPERTY(bool numericOnly READ numericOnly WRITE setNumericOnly)
    Q_PROPERTY(QString value READ value WRITE setValue NOTIFY valueChanged USER true)

public:
    explicit EInputOtp(QWidget *parent = nullptr);

    void clear();
    int length() const;
    bool masked() const;
    QString text() const;
    QString value() const;
    bool numericOnly() const;
    void setSize(ESize size);
    void setLength(int length);
    void setMasked(bool masked);
    QSize sizeHint() const override;
    void setText(const QString &text);
    void setValue(const QString &value);
    void setNumericOnly(bool numericOnly);
    bool inputAt(int index, const QString &text);

signals:
    void completed(const QString &code);
    void valueChanged(const QString &value);

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void refreshCells();
    QString normalized(const QString &text) const;

    QString m_value;
    int m_length       = 6;
    bool m_masked      = false;
    int m_cellRevision = 0;
    bool m_numericOnly = true;
    ESize m_size       = ESize::Medium;
    QList<QPointer<EInput>> m_cells;
};
class ECaptcha : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY changed)
    Q_PROPERTY(int length READ length WRITE setLength NOTIFY changed)
    Q_PROPERTY(QColor backgroundColor READ backgroundColor WRITE setBackgroundColor NOTIFY changed)

public:
    explicit ECaptcha(QWidget *parent = nullptr);

    void refresh();
    int length() const;
    QString code() const;
    QColor color() const;
    void setLength(int length);
    QColor backgroundColor() const;
    QSize sizeHint() const override;
    void setColor(const QColor &color);
    bool verify(const QString &value) const;
    void setBackgroundColor(const QColor &color);
    bool validate(const QString &value, bool caseSensitive = false) const;

signals:
    void changed();
    void refreshed();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    QString m_code;
    QColor m_color;
    int m_length = 4;
    QColor m_backgroundColor;
};
class ETransfer : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QVariantList value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit ETransfer(QWidget *parent = nullptr);

    QVariantList data() const;
    QVariantList value() const;
    void setDraggable(bool enabled);
    QSize sizeHint() const override;
    QStringList selectedKeys() const;
    void setFilterable(bool enabled);
    void setReorderable(bool enabled);
    void setData(const QVariantList &data);
    void setItems(const QStringList &items);
    void setProps(const QVariantMap &props);
    bool hasHeightForWidth() const override;
    QVariantList panelData(bool right) const;
    void setValue(const QVariantList &value);
    bool moveSelection(bool right, int delta);
    void setTargetOrder(const QString &order);
    QVariantList checkedKeys(bool right) const;
    bool reorder(bool right, int from, int to);
    void setSelectedKeys(const QStringList &keys);
    bool move(const QVariantList &keys, bool toRight);
    void setFooterWidget(bool right, QWidget *widget);
    void setFilterText(bool right, const QString &text);
    void setOptionDelegate(QAbstractItemDelegate *delegate);
    void setTitles(const QString &left, const QString &right);
    void checkKey(const QVariant &key, bool checked, bool right);
    void setFilterMethod(std::function<bool(const QString &, const QVariantMap &)> filter);

signals:
    void reordered(bool right);
    void changed(const QStringList &keys);
    void valueChanged(const QVariantList &value);
    void moved(const QVariantList &value, const QString &direction, const QVariantList &keys);

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void updateRows();
    void refreshTexts();
    void refreshChecks();
    void refreshColors();
    void refreshPanels();
    void populatePanels(bool restartOnChange);
    QVariantMap itemFor(const QVariant &key) const;
    bool canCheck(const QVariant &key, bool right) const;
    bool sameKey(const QVariant &left, const QVariant &right) const;
    bool containsKey(const QVariantList &keys, const QVariant &key) const;

    QPoint m_dragStart;
    QVariantList m_value;
    QList<EText *> m_counts;
    QList<int> m_rowIndexes;
    QList<EText *> m_titles;
    QList<ECheckBox *> m_all;
    bool m_draggable  = false;
    bool m_filterable = true;
    QList<EInput *> m_filters;
    bool m_refreshing = false;
    QVariantList m_sourceData;
    QList<EButton *> m_buttons;
    bool m_reorderable = false;
    bool m_customTitles = false;
    QList<EText *> m_emptyLabels;
    QList<QListWidget *> m_lists;
    QList<ERectangle *> m_panels;
    QList<QVariantList> m_checked;
    bool m_refreshPending = false;
    QList<QPointer<QWidget>> m_footers;
    QString m_targetOrder = "original";
    std::function<bool(const QString &, const QVariantMap &)> m_filter;
    QVariantMap m_props = {{"key", "key"}, {"label", "label"}, {"disabled", "disabled"}};
};
class ETreeSelect : public ESelect
{
    Q_OBJECT

public:
    explicit ETreeSelect(QWidget *parent = nullptr);

    bool lazy() const;
    void setLazy(bool lazy);
    QVariantList nodes() const;
    void setLeavesOnly(bool enabled);
    QVariantList treeOptions() const;
    QVariantList expandedKeys() const;
    bool loadNode(const QVariant &key);
    void setShowCheckbox(bool visible);
    void setCheckStrictly(bool enabled);
    void setNodeKey(const QString &role);
    void setDefaultExpandAll(bool enabled);
    void setLabelRole(const QString &role);
    void setNodes(const QVariantList &nodes);
    bool toggleExpanded(const QVariant &key);
    void setChildrenRole(const QString &role);
    int checkedState(const QVariant &key) const;
    void setCacheData(const QVariantList &nodes);
    bool selectValue(const QVariant &key) override;
    void setExpandedKeys(const QVariantList &keys);
    bool checkNode(const QVariant &key, bool checked);
    void setNodeDelegate(QAbstractItemDelegate *delegate);
    void setFilterNodeMethod(std::function<bool(const QString &, const QVariantMap &)> filter);
    void
    setLoad(std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString &)>)> load);

signals:
    void nodesChanged();
    void loadFailed(const QString &message);
    void nodeExpanded(const QVariant &key, bool expanded);

protected:
    bool loadTreePath(const QVariantList &path);
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void filterTree();
    void rebuildTree();
    void refreshChecks();
    void refreshOptions();
    bool loadOption(const QVariantMap &node);
    QVariantMap option(const QVariant &key) const;
    QVariantList flatten(const QVariantList &nodes) const;
    bool hasKey(const QVariantList &keys, const QVariant &key) const;
    bool replaceChildren(const QVariantList &path, const QVariantList &children);

    QVariantList m_flat;
    bool m_lazy = false;
    QTreeWidget *m_tree;
    QVariantList m_cache;
    QVariantList m_nodes;
    QVariantList m_loading;
    bool m_expandAll = true;
    QVariantList m_expanded;
    quint64 m_generation = 0;
    bool m_leavesOnly    = false;
    bool m_rebuilding    = false;
    QString m_nodeKey    = "value";
    bool m_showCheckbox  = false;
    bool m_checkStrictly = false;
    QVariantList m_pendingChecks;
    QString m_labelRole = "label";
    QList<QTreeWidgetItem *> m_items;
    QString m_childrenRole = "children";
    std::function<bool(const QString &, const QVariantMap &)> m_nodeFilter;
    std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString &)>)> m_load;
};
class ECascader : public ETreeSelect
{
    Q_OBJECT

public:
    explicit ECascader(QWidget *parent = nullptr);

    void clearSelection();
    bool emitPath() const;
    QVariantList nodePaths() const;
    void setEmitPath(bool enabled);
    QSize sizeHint() const override;
    QVariantList expandedPath() const;
    QVariantList filteredPaths() const;
    void setCheckStrictly(bool enabled);
    void setValueRole(const QString &role);
    bool commitPath(const QVariantList &path);
    void setSeparator(const QString &separator);
    void setOptions(const QVariantList &options);
    void setExpandTrigger(const QString &trigger);
    bool isChecked(const QVariantList &path) const;
    int checkedState(const QVariantList &path) const;
    bool selectValue(const QVariant &value) override;
    bool checkPath(const QVariantList &path, bool checked);
    void setNodeDelegate(QAbstractItemDelegate *delegate);
    bool selectLevel(int level, int index, bool expandOnly = false);
    void setFilterMethod(std::function<bool(const QVariantMap &, const QString &)> filter);
    void setLazyLoad(
        std::function<void(const QVariantMap &, std::function<void(const QVariantList &, const QString &)>)> load);

signals:
    void selected(const QVariant &value);

protected:
    void showPopup() override;
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    friend class ECascaderPanel;

    void refreshLabels();
    void rebuildColumns();
    QVariant pathValue(const QVariantList &path) const;
    QVariantMap pathOption(const QVariantList &path) const;
    bool pathStartsWith(const QVariantList &path, const QVariantList &prefix) const;

    QWidget *m_columns;
    QVariantList m_path;
    bool m_strict   = false;
    bool m_emitPath = true;
    QVariantList m_loadingPaths;
    QVariantList m_pendingPaths;
    QString m_separator = " / ";
    QList<QVariantList> m_levels;
    QList<QListWidget *> m_lists;
    bool m_rebuildingColumns = false;
    QString m_expandTrigger  = "click";
    QPointer<QAbstractItemDelegate> m_nodeDelegate;
    std::function<bool(const QVariantMap &, const QString &)> m_pathFilter;
};
class EMention : public ETextArea
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText)

public:
    explicit EMention(QWidget *parent = nullptr);

    void open();
    void close();
    bool removeWhole();
    bool loading() const;
    QString text() const;
    bool choose(int index);
    QVariantMap token() const;
    void setOffset(int offset);
    int mentionPosition() const;
    void setWhole(bool enabled);
    QString activePrefix() const;
    bool dropdownVisible() const;
    QVariantList matches() const;
    void setLoading(bool loading);
    void setPopupWidth(int width);
    QSize sizeHint() const override;
    void setShowArrow(bool visible);
    void setText(const QString &text);
    void setType(const QString &type);
    void setPopupMaxHeight(int height);
    void setFilterEnabled(bool enabled);
    void setFitInputWidth(bool enabled);
    void setSplit(const QString &split);
    void setFooterWidget(QWidget *widget);
    void setHeaderWidget(QWidget *widget);
    void setPrefix(const QString &prefix);
    void setLoadingWidget(QWidget *widget);
    void setProps(const QVariantMap &props);
    void setPlacement(const QString &placement);
    void setOptions(const QVariantList &options);
    void setPrefixes(const QStringList &prefixes);
    void setSuggestions(const QStringList &suggestions);
    void setOptionDelegate(QAbstractItemDelegate *delegate);
    void setCheckIsWhole(std::function<bool(const QString &, const QString &)> check);
    void setFilterOption(std::function<bool(const QString &, const QVariant &)> filter);

signals:
    void mentioned(const QString &value);
    void popupVisibleChanged(bool visible);
    void selected(const QVariant &value, const QString &prefix);
    void searched(const QString &pattern, const QString &prefix);
    void wholeRemoved(const QString &pattern, const QString &prefix);

protected:
    bool event(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;
    void inputMethodEvent(QInputMethodEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void positionPopup();
    void syncSuggestions();
    QString optionLabel(const QVariant &option) const;
    QString optionValue(const QVariant &option) const;
    void setSlot(QPointer<QWidget> &slot, QWidget *widget, int position);

    QFrame *m_popup;
    int m_offset = 0;
    QLabel *m_status;
    QString m_lastQuery;
    QListWidget *m_list;
    QString m_lastPrefix;
    int m_popupWidth = 0;
    bool m_whole     = false;
    QString m_split  = " ";
    bool m_fitWidth  = true;
    bool m_loading   = false;
    QVariantList m_matches;
    QVariantList m_options;
    bool m_choosing    = false;
    int m_lastPosition = -1;
    bool m_composing   = false;
    bool m_showArrow   = false;
    QPointer<QWidget> m_footer;
    QPointer<QWidget> m_header;
    int m_popupMaxHeight   = 220;
    bool m_filterEnabled   = true;
    QString m_placement    = "bottom";
    QStringList m_prefixes = {"@"};
    QPointer<QWidget> m_loadingWidget;
    std::function<bool(const QString &, const QString &)> m_check;
    std::function<bool(const QString &, const QVariant &)> m_filter;
    QVariantMap m_props = {{"value", "value"}, {"label", "label"}, {"disabled", "disabled"}};
};
class EFilePicker : public EInput
{
    Q_OBJECT
    Q_PROPERTY(QFileDialog *dialog READ dialog NOTIFY dialogChanged)
    Q_PROPERTY(QString mode READ mode WRITE setMode NOTIFY modeChanged)
    Q_PROPERTY(QString path READ path WRITE setPath NOTIFY pathChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)
    Q_PROPERTY(QUrl folder READ folder WRITE setFolder NOTIFY folderChanged)
    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)
    Q_PROPERTY(bool popupVisible READ popupVisible NOTIFY popupVisibleChanged)
    Q_PROPERTY(bool multiple READ multiple WRITE setMultiple NOTIFY multipleChanged)
    Q_PROPERTY(QVariantList selectedUrls READ selectedValues NOTIFY selectedUrlsChanged)
    Q_PROPERTY(QString dialogTitle READ dialogTitle WRITE setDialogTitle NOTIFY dialogTitleChanged)
    Q_PROPERTY(QStringList nameFilters READ nameFilters WRITE setNameFilters NOTIFY nameFiltersChanged)

public:
    explicit EFilePicker(QWidget *parent = nullptr);

    bool open();
    void clear();
    void close();
    void browse();
    void resetDialog();
    QUrl folder() const;
    QString mode() const;
    QString path() const;
    bool multiple() const;
    QVariant value() const;
    QString lastError() const;
    bool popupVisible() const;
    QFileDialog *dialog() const;
    QString dialogTitle() const;
    QStringList nameFilters() const;
    void setMultiple(bool multiple);
    QSize sizeHint() const override;
    QList<QUrl> selectedUrls() const;
    void setDirectory(bool directory);
    void setMode(const QString &mode);
    void setPath(const QString &path);
    void setFolder(const QUrl &folder);
    QVariantList selectedValues() const;
    void setValue(const QVariant &value);
    void setFilter(const QString &filter);
    void setDialogTitle(const QString &title);
    bool acceptSelection(const QVariant &urls);
    void setNameFilters(const QStringList &filters);

signals:
    void rejected();
    void modeChanged();
    void dialogChanged();
    void folderChanged();
    void multipleChanged();
    void lastErrorChanged();
    void dialogTitleChanged();
    void nameFiltersChanged();
    void selectedUrlsChanged();
    void picked(const QVariant &value);
    void pathChanged(const QString &path);
    void popupVisibleChanged(bool visible);
    void valueChanged(const QVariant &value);
    void selectionRejected(const QString &reason);

protected:
    void clearInput() override;
    bool event(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void refreshTitle();
    void refreshDialog();
    void refreshDisplay();
    void setLastError(const QString &error);

    QUrl m_folder;
    QString m_title;
    QString m_lastError;
    QVariant m_value      = "";
    QString m_mode        = "open";
    bool m_multiple       = false;
    bool m_titleExplicit  = false;
    QPointer<QFileDialog> m_dialog;
    QStringList m_filters = {"All files (*)"};
};
class EFolderPicker : public EFilePicker
{
    Q_OBJECT

public:
    explicit EFolderPicker(QWidget *parent = nullptr);
};
class EInputGroup : public ESpace
{
    Q_OBJECT

public:
    explicit EInputGroup(QWidget *parent = nullptr);
};
class ELabel : public EText
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(QWidget *target READ target WRITE setTarget NOTIFY targetChanged)

public:
    explicit ELabel(QWidget *parent = nullptr);

    bool activate();
    QWidget *target() const;
    void setTarget(QWidget *target);
    void setText(const QString &text);

signals:
    void activated();
    void targetChanged(QWidget *target);
    void textChanged(const QString &text);

protected:
    bool event(QEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    friend class LabelOverflowEffect;

    void clearTarget();
    void refreshOverflow();
    QRectF contentBounds() const;
    void paintLabel(QPainter &painter) const;

    QString m_targetName;
};
class EFloatLabel : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool raised READ raised NOTIFY raisedChanged)
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(bool fixed READ fixed WRITE setFixed NOTIFY fixedChanged)
    Q_PROPERTY(bool filled READ filled WRITE setFilled NOTIFY filledChanged)
    Q_PROPERTY(QWidget *target READ target WRITE setTarget NOTIFY targetChanged)

public:
    ~EFloatLabel() override;
    explicit EFloatLabel(QWidget *parent = nullptr);

    bool fixed() const;
    bool filled() const;
    bool raised() const;
    QString text() const;
    QWidget *target() const;
    void setFixed(bool fixed);
    void setFilled(bool filled);
    void setTarget(QWidget *target);
    QSize sizeHint() const override;
    void setControl(QWidget *control);
    void setText(const QString &text);
    void setLabel(const QString &label);

signals:
    void fixedChanged(bool fixed);
    void filledChanged(bool filled);
    void raisedChanged(bool raised);
    void targetChanged(QWidget *target);
    void textChanged(const QString &text);

protected:
    bool event(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    friend class LabelOverflowEffect;

    void placeLabel();
    void arrangeLabel();
    void refreshOverflow();
    Q_SLOT void refreshLabel();
    void updateTargetPadding();
    void releaseTargetPadding();
    QRectF contentBounds() const;
    void bindTarget(QWidget *target);

    ELabel *m_label;
    qreal m_labelY = 0;
    qreal m_targetY = 0;
    bool m_fixed = false;
    qreal m_fontSize = 14;
    bool m_raised = false;
    QSize m_originalMaximum;
    QSize m_originalMinimum;
    bool m_updating = false;
    int m_originalHeight = 0;
    QVariant m_filledOverride;
    bool m_lastFilled = false;
    QMargins m_originalMargins;
    QPointer<QWidget> m_target;
    QPointer<QWidget> m_control;
    bool m_paddingActive = false;
    QVariant m_originalTopPadding;
    bool m_targetExplicit = false;
    QVariantAnimation m_yAnimation;
    QVariant m_originalLabelPadding;
    QVariantAnimation m_fontAnimation;
};
class EIftaLabel : public EFloatLabel
{
    Q_OBJECT

public:
    explicit EIftaLabel(QWidget *parent = nullptr);
};
class ETextEditor : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool readOnly READ isReadOnly WRITE setReadOnly)
    Q_PROPERTY(QString plainText READ plainText NOTIFY textChanged)
    Q_PROPERTY(bool showToolbar READ showToolbar WRITE setShowToolbar)
    Q_PROPERTY(QString text READ html WRITE setHtml NOTIFY textChanged USER true)

public:
    explicit ETextEditor(QWidget *parent = nullptr);

    void redo();
    void undo();
    bool canRedo() const;
    bool canUndo() const;
    QString html() const;
    bool isReadOnly() const;
    bool showToolbar() const;
    QTextEdit *editor() const;
    QString plainText() const;
    void setReadOnly(bool readOnly);
    QSize sizeHint() const override;
    QVariantMap currentFormat() const;
    void setHtml(const QString &html);
    void setShowToolbar(bool visible);
    void setText(const QString &text);
    void setPlaceholderText(const QString &text);
    bool applyFormat(const QString &operation, const QVariant &value = QVariant());

signals:
    void textChanged();
    void currentFormatChanged();
    void redoAvailable(bool available);
    void undoAvailable(bool available);
    void formatApplied(const QString &operation);

protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void refreshToolbar();

    ESpace *m_toolbar;
    QTextEdit *m_editor;
    ETextButton *m_redo;
    ETextButton *m_undo;
    bool m_showToolbar = true;
    QList<ETextButton *> m_actions;
};
class ECheckBoxGroup : public ESpace
{
    Q_OBJECT
    Q_PROPERTY(int max READ maximum WRITE setMaximum)
    Q_PROPERTY(int min READ minimum WRITE setMinimum)
    Q_PROPERTY(ESize size READ controlSize WRITE setSize)
    Q_PROPERTY(QVariantMap props READ props WRITE setProps)
    Q_PROPERTY(QVariantList options READ model WRITE setModel)
    Q_PROPERTY(bool buttonStyle READ buttonStyle WRITE setButtonStyle)
    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)
    Q_PROPERTY(QVariantList value READ selectedValues WRITE setSelectedValues NOTIFY valueChanged USER true)

public:
    using ESpace::setSize;

    explicit ECheckBoxGroup(QWidget *parent = nullptr);

    int maximum() const;
    int minimum() const;
    bool buttonStyle() const;
    void setSize(ESize size);
    ESize controlSize() const;
    QVariantMap props() const;
    QVariantList model() const;
    bool validateEvent() const;
    QStringList values() const;
    void setMaximum(int maximum);
    void setMinimum(int minimum);
    QSize sizeHint() const override;
    void setButtonStyle(bool buttons);
    QVariantList selectedValues() const;
    void setValidateEvent(bool enabled);
    void setProps(const QVariantMap &props);
    void setValues(const QStringList &values);
    void setModel(const QVariantList &options);
    void setOptions(const QStringList &options);
    QList<QAbstractButton *> optionButtons() const;
    bool toggle(const QVariant &value, bool selected);
    void setSelectedValues(const QVariantList &values);
    void setOptionFactory(std::function<QAbstractButton *(const QVariant &, QWidget *)> factory);

signals:
    void changed(const QVariantList &values);
    void valueChanged(const QVariantList &value);
    void selectionRejected(const QVariant &value);
    void optionFactoryFailed(const QString &message);

private:
    void rebuild();
    void synchronize();

    int m_maximum             = 0;
    int m_minimum             = 0;
    QVariantMap m_props;
    QVariantList m_values;
    bool m_buttons            = false;
    QVariantList m_options;
    bool m_validateEvent      = true;
    ESize m_size              = ESize::Medium;
    quint64 m_rebuildRevision = 0;
    QList<QAbstractButton *> m_choices;
    std::function<QAbstractButton *(const QVariant &, QWidget *)> m_factory;
};
class ERadioGroup : public ESpace
{
    Q_OBJECT
    Q_PROPERTY(QVariantList effectiveOptions READ model)
    Q_PROPERTY(ESize size READ controlSize WRITE setSize)
    Q_PROPERTY(QVariantMap props READ props WRITE setProps)
    Q_PROPERTY(QVariantList options READ options WRITE setModel)
    Q_PROPERTY(bool buttonStyle READ buttonStyle WRITE setButtonStyle)
    Q_PROPERTY(bool validateEvent READ validateEvent WRITE setValidateEvent)
    Q_PROPERTY(QVariant value READ selectedValue WRITE setSelectedValue NOTIFY valueChanged USER true)

public:
    using ESpace::setSize;

    explicit ERadioGroup(QWidget *parent = nullptr);

    QString value() const;
    bool buttonStyle() const;
    void setSize(ESize size);
    ESize controlSize() const;
    QVariantMap props() const;
    QVariantList model() const;
    bool validateEvent() const;
    QVariantList options() const;
    QVariant selectedValue() const;
    QSize sizeHint() const override;
    void setButtonStyle(bool buttons);
    bool select(const QVariant &value);
    void setValidateEvent(bool enabled);
    void setValue(const QString &value);
    void setProps(const QVariantMap &props);
    void setModel(const QVariantList &options);
    void setOptions(const QStringList &options);
    void setSelectedValue(const QVariant &value);
    QList<QAbstractButton *> optionButtons() const;
    void setOptionFactory(std::function<QAbstractButton *(const QVariant &, QWidget *)> factory);

signals:
    void changed(const QVariant &value);
    void valueChanged(const QVariant &value);
    void selectionRejected(const QVariant &value);
    void optionFactoryFailed(const QString &message);

private:
    void rebuild();
    void synchronize();

    QVariant m_value;
    QVariantMap m_props;
    bool m_buttons = false;
    QVariantList m_options;
    bool m_validateEvent      = true;
    ESize m_size              = ESize::Medium;
    quint64 m_rebuildRevision = 0;
    QList<QAbstractButton *> m_choices;
    std::function<QAbstractButton *(const QVariant &, QWidget *)> m_factory;
};
struct EFormRule
{
    QVariantMap options;
    std::function<QVariant(const QVariant &)> transform;
    std::function<void(const QVariant &, std::function<void(const QVariant &)>)> validator;
};
class EForm;
class EFormItem : public QWidget
{
    Q_OBJECT

public:
    explicit EFormItem(QWidget *parent = nullptr);
    ~EFormItem() override;

    void reset();
    bool validate();
    void focusControl();
    QString key() const;
    void clearValidation();
    QVariant value() const;
    QString message() const;
    bool validating() const;
    void setSize(ESize size);
    void captureInitialValue();
    int validationState() const;
    void setLabelWidth(int width);
    void setRequired(bool required);
    void setResettable(bool enabled);
    void setShowMessage(bool enabled);
    void setInlineMessage(bool enabled);
    void setValidateEvent(bool enabled);
    void setLabelWidget(QWidget *widget);
    void setValue(const QVariant &value);
    void setError(const QString &message);
    void setHelpText(const QString &text);
    void setMessageWidget(QWidget *widget);
    void setShowSuccessState(bool enabled);
    void setValidateOnChange(bool enabled);
    void setInheritFormConfig(bool enabled);
    void setRules(const QVariantList &rules);
    void setHideRequiredAsterisk(bool hidden);
    void setLabelSuffix(const QString &suffix);
    void setInitialValue(const QVariant &value);
    void setLabelPosition(const QString &position);
    void setRequiredMessage(const QString &message);
    void setValueProperty(const QByteArray &property);
    void setValidationRules(const QList<EFormRule> &rules);
    void setRequiredAsteriskPosition(const QString &position);
    void setValidator(std::function<QString(const QVariant &)> validator);
    void setField(const QString &key, const QString &label, QWidget *control);
    bool validateAsync(std::function<void(bool, const QString &, bool)> callback, const QString &trigger = QString());

signals:
    void validatingChanged(bool validating);
    void valueChanged(const QVariant &value);
    void validated(bool valid, const QString &message);

private:
    friend class EForm;

    void fieldChanged();
    void rebuildLayout();
    bool cancelValidation();
    void refreshValidation();
    QByteArray valueProperty() const;
    Q_SLOT void observedValueChanged();
    QList<EFormRule> effectiveRules() const;
    void scheduleValidation(const QString &trigger);
    bool eventFilter(QObject *object, QEvent *event) override;
    void runRule(int index, quint64 revision, const QVariant &value);
    void finishValidation(quint64 revision, bool valid, const QString &message, int state = 0);

    QString m_key;
    QLabel *m_error;
    QLabel *m_label;
    QString m_message;
    QString m_helpText;
    QVariant m_initial;
    QString m_errorText;
    QString m_labelText;
    bool m_valid     = true;
    int m_labelWidth = 0;
    QString m_labelSuffix;
    QPointer<EForm> m_form;
    quint64 m_revision = 0;
    int m_successState = 0;
    bool m_required    = false;
    QVariant m_observedValue;
    bool m_resettable = true;
    bool m_resetting  = false;
    QList<EFormRule> m_rules;
    QString m_successMessage;
    QString m_requiredMessage;
    bool m_showMessage    = true;
    bool m_validating     = false;
    int m_validationState = 0;
    QByteArray m_valueProperty;
    QPointer<QWidget> m_control;
    bool m_validateEvent = true;
    bool m_inlineMessage = false;
    ESize m_size         = ESize::Medium;
    QList<EFormRule> m_activeRules;
    bool m_inheritFormConfig = true;
    QString m_labelPosition  = "top";
    QPointer<QWidget> m_labelWidget;
    bool m_showSuccessState = false;
    bool m_validateOnChange = false;
    QPointer<QWidget> m_messageWidget;
    QString m_asteriskPosition  = "left";
    bool m_hideRequiredAsterisk = false;
    QList<QMetaObject::Connection> m_connections;
    std::function<QString(const QVariant &)> m_validator;
    std::function<void(bool, const QString &, bool)> m_pending;
};
class EForm : public EContainer
{
    Q_OBJECT

public:
    explicit EForm(QWidget *parent = nullptr);
    ~EForm() override;

    bool submit();
    bool validate();
    bool valid() const;
    bool validating() const;
    void setSize(ESize size);
    QVariantMap model() const;
    void setInline(bool enabled);
    void setLabelWidth(int width);
    void addField(EFormItem *field);
    void setShowMessage(bool enabled);
    EFormItem *firstInvalidItem() const;
    void setInlineMessage(bool enabled);
    void setFocusFirstError(bool enabled);
    bool scrollToField(const QString &key);
    void setValidateOnChange(bool enabled);
    void setModel(const QVariantMap &model);
    void setRules(const QVariantMap &rules);
    void setHideRequiredAsterisk(bool hidden);
    void setLabelSuffix(const QString &suffix);
    void setValidateOnRuleChange(bool enabled);
    EFormItem *getField(const QString &key) const;
    QVariant modelValue(const QString &key) const;
    void resetFields(const QStringList &keys = {});
    void setLabelPosition(const QString &position);
    void clearValidate(const QStringList &keys = {});
    void setInitialValues(const QVariantMap &values);
    void captureInitialValues(const QStringList &keys = {});
    void setRequiredAsteriskPosition(const QString &position);
    void setModelValue(const QString &key, const QVariant &value);
    bool validateAsync(std::function<void(bool, const QVariantMap &)> callback);
    bool validateField(const QStringList &keys,
                       std::function<void(bool, const QVariantMap &)> callback = {},
                       const QString &trigger                                  = QStringLiteral("submit"));

signals:
    void validatingChanged(bool validating);
    void modelChanged(const QVariantMap &model);
    void submitted(bool valid, const QVariantMap &model);
    void validationFinished(bool valid, EFormItem *firstInvalidItem);
    void fieldValidated(const QString &key, bool valid, const QString &message);

private:
    friend class EFormItem;

    void syncFields();
    bool cancelValidation();
    QList<EFormItem *> fields(const QStringList &keys = {}) const;
    bool runValidation(const QStringList &keys,
                       const QString &trigger,
                       std::function<void(bool, const QVariantMap &)> callback,
                       bool updateState);

    QVariantMap m_model;
    QVariantMap m_rules;
    bool m_valid     = true;
    int m_labelWidth = 0;
    QString m_labelSuffix;
    quint64 m_revision     = 0;
    bool m_showMessage     = true;
    bool m_validating      = false;
    bool m_inlineMessage   = false;
    ESize m_size           = ESize::Medium;
    bool m_focusFirstError = true;
    std::function<void()> m_cancel;
    QString m_labelPosition = "top";
    bool m_validateOnChange = false;
    QPointer<EFormItem> m_firstInvalid;
    bool m_validateOnRuleChange = true;
    QString m_asteriskPosition  = "left";
    bool m_hideRequiredAsterisk = false;
};
struct EUploadRequest
{
    QUrl action;
    QString method;
    QVariantMap data;
    QVariantMap file;
    QString filename;
    bool withCredentials = false;
    QMap<QByteArray, QByteArray> headers;
    std::function<void(qreal)> onProgress;
    std::function<void(const QString &)> onError;
    std::function<void(const QByteArray &)> onSuccess;
};
class EUpload : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool uploading READ busy NOTIFY busyChanged)
    Q_PROPERTY(QVariantList fileList READ fileList WRITE setFileList NOTIFY fileListChanged)

public:
    ~EUpload() override;
    explicit EUpload(QWidget *parent = nullptr);

    void open();
    void abort();
    bool submit();
    bool busy() const;
    void clearFiles();
    bool upload(int index);
    bool preview(int index);
    void setLimit(int limit);
    bool abortFile(int index);
    QStringList files() const;
    QString lastError() const;
    bool removeFile(int index);
    void setDrag(bool enabled);
    QVariantList fileList() const;
    void setMultiple(bool enabled);
    QSize sizeHint() const override;
    void setAction(const QUrl &url);
    void setDirectory(bool enabled);
    void setAutoUpload(bool enabled);
    void setMaxFileSize(qint64 bytes);
    void setPictureCardSize(int size);
    void setShowFileList(bool visible);
    void setTipWidget(QWidget *widget);
    void setAccept(const QString &accept);
    void setData(const QVariantMap &data);
    void setListType(const QString &type);
    void setMethod(const QString &method);
    void setWithCredentials(bool enabled);
    void setContentWidget(QWidget *widget);
    void setFieldName(const QString &name);
    void setTriggerWidget(QWidget *widget);
    bool addFiles(const QStringList &paths);
    void setFileList(const QVariantList &files);
    bool clearFiles(const QStringList &statuses);
    bool addDirectories(const QStringList &paths);
    void setNameFilters(const QStringList &filters);
    bool addFileEntries(const QVariantList &entries);
    void setHeaders(const QMap<QByteArray, QByteArray> &headers);
    void setBeforeUpload(std::function<bool(const QVariantMap &)> before);
    void setHttpRequest(std::function<std::function<void()>(const EUploadRequest &)> request);
    void setBeforeRemove(std::function<bool(const QVariantMap &, const QVariantList &)> before);
    void setFileDelegate(std::function<QWidget *(const QVariantMap &, int, QWidget *)> factory);
    void setDataProvider(
        std::function<void(const QVariantMap &, std::function<void(const QVariantMap &, const QString &)>)> provider);
    void setBeforeUploadAsync(
        std::function<void(const QVariantMap &, std::function<void(bool, const QVariantMap &, const QString &)>)>
            before);
    void setBeforeRemoveAsync(
        std::function<void(const QVariantMap &, const QVariantList &, std::function<void(bool, const QString &)>)>
            before);

signals:
    void changed();
    void busyChanged(bool busy);
    void rejected(const QString &message);
    void removed(const QVariantMap &file);
    void previewed(const QVariantMap &file);
    void selected(const QVariantList &files);
    void fileListChanged(const QVariantList &files);
    void failed(const QString &file, const QString &error);
    void progress(const QString &file, qint64 sent, qint64 total);
    void uploadProgress(const QVariantMap &file, qreal percentage);
    void succeeded(const QString &file, const QByteArray &response);
    void exceeded(const QStringList &paths, const QVariantList &files);
    void fileChanged(const QVariantMap &file, const QVariantList &files);

protected:
    bool event(QEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    bool uploadNext();
    void abortActive();
    void refreshFiles();
    void setBusy(bool busy);
    void updateCardHeight();
    void refreshAppearance();
    void removeUid(quint64 uid);
    int fileIndex(quint64 uid) const;
    void setError(const QString &message);
    void notifyFiles(const QVariantMap &file = {});
    bool acceptsFile(const QVariantMap &file) const;
    void prepareData(quint64 uid, quint64 revision);
    QVariantMap localFile(const QVariant &entry) const;
    void setSlot(QPointer<QWidget> &slot, QWidget *widget, int position);
    void updateProgress(quint64 uid, quint64 revision, qreal percentage);
    bool startRequest(quint64 uid, quint64 revision, const QVariantMap &fields);
    void finishUpload(quint64 uid, quint64 revision, bool success, const QByteArray &response, const QString &error);
    void
    prepareUpload(quint64 uid, quint64 revision, bool allowed, const QVariantMap &replacement, const QString &error);

    QUrl m_action;
    EText *m_tip;
    QLabel *m_error;
    int m_limit = 0;
    EButton *m_send;
    QString m_accept;
    EButton *m_cancel;
    EButton *m_choose;
    QWidget *m_actions;
    QVariantMap m_data;
    bool m_busy = false;
    bool m_drag = false;
    QString m_lastError;
    QListWidget *m_list;
    QVariantList m_files;
    qint64 m_maxSize  = 0;
    quint64 m_nextUid = 0;
    bool m_multiple   = true;
    QList<quint64> m_queue;
    quint64 m_revision  = 0;
    quint64 m_activeUid = 0;
    bool m_directory    = false;
    bool m_autoUpload   = false;
    QString m_method    = "POST";
    bool m_showFileList = true;
    QPointer<QWidget> m_content;
    QString m_listType    = "text";
    int m_pictureCardSize = 144;
    QPointer<QWidget> m_trigger;
    QString m_fieldName = "file";
    QPointer<QWidget> m_tipWidget;
    std::function<void()> m_abort;
    QPointer<QFileDialog> m_dialog;
    bool m_withCredentials = false;
    QPointer<QNetworkReply> m_reply;
    QNetworkAccessManager *m_network;
    QMap<QByteArray, QByteArray> m_headers;
    QStringList m_filters = {"All files (*)"};
    std::function<bool(const QVariantMap &)> m_beforeUpload;
    std::function<std::function<void()>(const EUploadRequest &)> m_httpRequest;
    std::function<QWidget *(const QVariantMap &, int, QWidget *)> m_fileFactory;
    std::function<bool(const QVariantMap &, const QVariantList &)> m_beforeRemove;
    std::function<void(const QVariantMap &, std::function<void(const QVariantMap &, const QString &)>)> m_dataProvider;
    std::function<void(const QVariantMap &, std::function<void(bool, const QVariantMap &, const QString &)>)>
        m_beforeUploadAsync;
    std::function<void(const QVariantMap &, const QVariantList &, std::function<void(bool, const QString &)>)>
        m_beforeRemoveAsync;
};
}
