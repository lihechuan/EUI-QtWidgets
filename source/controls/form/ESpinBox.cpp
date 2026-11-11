#include <cmath>
#include <QEvent>
#include <QTimer>
#include <QtMath>
#include <limits>
#include <QPainter>
#include <QKeyEvent>
#include <exception>
#include <QFocusEvent>
#include <QMouseEvent>
#include <QTextLayout>
#include <QApplication>
#include <QSignalBlocker>
#include <QGraphicsEffect>
#include <QDoubleValidator>
#include <QRegularExpression>

#include "../../EIcons.h"
#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../feedback/EFeedback.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
class SpinBoxSlotEffect : public QGraphicsEffect
{
public:
    explicit SpinBoxSlotEffect(QWidget *owner) : QGraphicsEffect(owner) {}

    void refresh()
    {
        updateBoundingRect();
        update();
    }

protected:
    QRectF boundingRectFor(const QRectF &rect) const override
    {
        QRectF bounds     = rect;
        const auto *owner = static_cast<QWidget *>(parent());
        for (auto *child : owner->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
            if (!child->isHidden() && !child->isWindow())
            {
                const auto area = child->property("euiLayoutRect");
                bounds          = bounds.united(
                    (area.isValid() ? area.toRectF() : QRectF(child->geometry())).translated(rect.topLeft()));
            }
        return bounds;
    }

    void draw(QPainter *painter) override
    {
        const QPointer<QWidget> owner(static_cast<QWidget *>(parent()));
        owner->render(painter, QPoint(), QRegion(), QWidget::RenderFlags());
        if (!owner)
            return;
        QList<QPointer<QWidget>> children;
        for (auto *child : owner->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
            children.append(child);
        for (const auto &child : children)
        {
            if (!owner)
                return;
            if (!child || child->isHidden() || child->isWindow())
                continue;
            const auto area = child->property("euiLayoutRect");
            painter->save();
            painter->translate(area.isValid() ? area.toRectF().topLeft() : QPointF(child->pos()));
            child->render(painter, QPoint(), QRegion(), QWidget::DrawChildren);
            painter->restore();
        }
    }
};

void refreshValidationTooltip(ESpinBox *spin)
{
    auto *tip = spin->findChild<EToolTip *>("inputValidationTooltip", Qt::FindDirectChildrenOnly);
    if (!tip)
        return;
    const auto *editor = spin->findChild<QLineEdit *>("spinBoxEditor");
    const bool active  = spin->isVisible() && spin->isEnabled() &&
                        (spin->underMouse() || spin->hasFocus() || editor && editor->hasFocus());
    if (active && !tip->text().isEmpty())
    {
        if (!tip->isVisible())
            tip->showForReference();
    }
    else
        tip->hide();
}

void resetSelectionCursor(ESpinBox *spin)
{
    auto *timer  = spin->findChild<QTimer *>("spinBoxSelectionCursor", Qt::FindDirectChildrenOnly);
    auto *editor = spin->findChild<QLineEdit *>("spinBoxEditor");
    if (!timer || !editor)
        return;
    const bool visible = editor->hasFocus() && !editor->isReadOnly() && spin->isEnabled();
    spin->setProperty("euiSpinSelectionCursorVisible", visible);
    if (visible && QApplication::cursorFlashTime() >= 2)
        timer->start(QApplication::cursorFlashTime() / 2);
    else
        timer->stop();
    editor->update();
}
}
ESpinBox::ESpinBox(QWidget *parent)
    : QDoubleSpinBox(parent), m_up(new ETextButton(this)), m_down(new ETextButton(this)),
      m_repeatTimer(new QTimer(this))
{
    QDoubleSpinBox::setRange(0, 99);
    setDecimals(0);
    setKeyboardTracking(false);
    lineEdit()->setReadOnly(true);
    setButtonSymbols(QAbstractSpinBox::NoButtons);
    setAttribute(Qt::WA_Hover);
    setFrame(false);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    setAlignment(Qt::AlignCenter);
    setStyleSheet("QAbstractSpinBox {border:0; min-height:0; padding:0; background:transparent;}");
    lineEdit()->setObjectName("spinBoxEditor");
    auto *selectionCursor = new QTimer(this);
    selectionCursor->setObjectName("spinBoxSelectionCursor");
    connect(selectionCursor,
            &QTimer::timeout,
            this,
            [this]
            {
                setProperty("euiSpinSelectionCursorVisible", !property("euiSpinSelectionCursorVisible").toBool());
                lineEdit()->update();
            });
    connect(lineEdit(), &QLineEdit::cursorPositionChanged, this, [this] { resetSelectionCursor(this); });
    lineEdit()->setFrame(false);
    lineEdit()->setValidator(nullptr);
    auto *validator = new QDoubleValidator(lineEdit());
    validator->setObjectName("spinBoxValidator");
    lineEdit()->installEventFilter(this);
    lineEdit()->setStyleSheet("border:0; padding:0; min-height:0; background:transparent;");
    for (auto *button : {m_up, m_down})
    {
        button->setFocusPolicy(Qt::NoFocus);
        button->setStyleType(EStyle::Default);
        button->setObjectName(button == m_up ? "spinBoxIncrease" : "spinBoxDecrease");
        button->installEventFilter(this);
    }
    connect(m_up,
            &ETextButton::clicked,
            this,
            [this]
            {
                if (!m_repeating)
                    stepBy(1);
            });
    connect(m_down,
            &ETextButton::clicked,
            this,
            [this]
            {
                if (!m_repeating)
                    stepBy(-1);
            });
    connect(m_repeatTimer,
            &QTimer::timeout,
            this,
            [this]
            {
                if (!m_repeating)
                {
                    m_repeating = true;
                    m_repeatTimer->setInterval(100);
                }
                else if (m_up->isDown())
                    stepBy(1);
                else if (m_down->isDown())
                    stepBy(-1);
            });
    connect(this,
            QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this,
            [this](double)
            {
                if (m_syncing)
                    return;
                const QPointer<ESpinBox> guard(this);
                m_empty               = false;
                m_preservingPrecision = false;
                refresh();
                if (guard)
                    emit numberValueChanged(numberValue());
            });
    connect(ETheme::instance(), &ETheme::changed, this, &ESpinBox::refresh);
    refresh();
}
void ESpinBox::setMinimum(double minimum)
{
    const QPointer<ESpinBox> guard(this);
    const auto previous = numberValue();
    m_syncing           = true;
    QDoubleSpinBox::setMinimum(minimum);
    if (!guard)
        return;
    m_numberFrom = this->minimum();
    m_numberTo   = this->maximum();
    m_syncing    = false;
    refresh();
    if (guard && previous != numberValue())
        emit numberValueChanged(numberValue());
}
void ESpinBox::setMaximum(double maximum)
{
    const QPointer<ESpinBox> guard(this);
    const auto previous = numberValue();
    m_syncing           = true;
    QDoubleSpinBox::setMaximum(maximum);
    if (!guard)
        return;
    m_numberFrom = this->minimum();
    m_numberTo   = this->maximum();
    m_syncing    = false;
    refresh();
    if (guard && previous != numberValue())
        emit numberValueChanged(numberValue());
}
void ESpinBox::setRange(double minimum, double maximum)
{
    const QPointer<ESpinBox> guard(this);
    const auto previous = numberValue();
    m_syncing           = true;
    QDoubleSpinBox::setRange(minimum, maximum);
    if (!guard)
        return;
    m_numberFrom = this->minimum();
    m_numberTo   = this->maximum();
    m_syncing    = false;
    refresh();
    if (guard && previous != numberValue())
        emit numberValueChanged(numberValue());
}
void ESpinBox::setDecimals(int decimals)
{
    const QPointer<ESpinBox> guard(this);
    const auto previous = numberValue();
    m_syncing           = true;
    QDoubleSpinBox::setDecimals(qBound(0, decimals, 6));
    if (!guard)
        return;
    m_syncing = false;
    refresh();
    if (guard && previous != numberValue())
        emit numberValueChanged(numberValue());
}
void ESpinBox::setPrefix(const QString &prefix)
{
    QDoubleSpinBox::setPrefix(prefix);
    refresh();
}
void ESpinBox::setSuffix(const QString &suffix)
{
    QDoubleSpinBox::setSuffix(suffix);
    refresh();
}
bool ESpinBox::empty() const
{
    return m_empty;
}
bool ESpinBox::controls() const
{
    return m_controls;
}
QVariant ESpinBox::numberValue() const
{
    return m_empty ? QVariant() : m_preservingPrecision ? m_precisionValue : QVariant(value());
}
QString ESpinBox::controlsPosition() const
{
    return m_controlsPosition;
}
void ESpinBox::setValue(double value)
{
    setNumberValue(value);
}
void ESpinBox::clear()
{
    if (isEnabled() && !isReadOnly())
        commitInput(QString());
}
void ESpinBox::setNumberValue(const QVariant &value)
{
    const QPointer<ESpinBox> guard(this);
    const auto previous   = numberValue();
    bool ok               = false;
    const double number   = value.toDouble(&ok);
    m_preservingPrecision = false;
    m_empty               = !value.isValid() || value.isNull() || !ok || !std::isfinite(number);
    if (!m_empty)
    {
        m_syncing = true;
        QDoubleSpinBox::setValue(normalized(number));
        if (!guard)
            return;
        m_syncing = false;
    }
    lineEdit()->setModified(false);
    refresh();
    if (guard && previous != numberValue())
        emit numberValueChanged(numberValue());
}
void ESpinBox::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    updateGeometry();
    refresh();
}
void ESpinBox::setPrecision(int precision)
{
    const int digits = qBound(0, precision, 6);
    if (digits == decimals())
        return;
    const QPointer<ESpinBox> guard(this);
    const auto previous       = numberValue();
    const double before       = value();
    const double scaledBefore = before * std::pow(10., decimals());
    const QString text        = lineEdit()->text();
    const double scale        = std::pow(10., digits);
    const auto scaled         = [scale](double number)
    { return qBound(-2147483647., std::floor(number * scale + .5), 2147483647.); };
    const double from    = digits > 0 ? scaled(qMin(m_numberFrom, m_numberTo)) : 0;
    const double to      = digits > 0 ? scaled(qMax(m_numberFrom, m_numberTo)) : 99;
    const double clipped = qBound(from, scaledBefore, to);
    // QML can retain the old business value and text while its integer scale changes.
    m_preservingPrecision = clipped == scaledBefore;
    m_precisionValue      = previous;
    m_precisionText       = text;
    m_syncing             = true;
    QDoubleSpinBox::setDecimals(digits);
    if (!guard)
        return;
    QDoubleSpinBox::setRange(from / scale, to / scale);
    if (!guard)
        return;
    setSingleStep(digits > 0 ? qMax(1., std::abs(scaled(m_numberStep))) / scale : 1);
    if (clipped != scaledBefore)
        m_empty = false;
    QDoubleSpinBox::setValue(m_preservingPrecision ? clipped / scale : normalized(clipped / scale));
    if (!guard)
        return;
    m_syncing = false;
    refresh();
    if (guard && previous != numberValue())
        emit numberValueChanged(numberValue());
}
void ESpinBox::setNumberStep(double step)
{
    if (!std::isfinite(step))
        return;
    m_numberStep       = step;
    const double scale = std::pow(10., decimals());
    if (decimals() > 0)
        setSingleStep(qMax(1., std::abs(qBound(-2147483647., std::floor(step * scale + .5), 2147483647.))) / scale);
    if (!m_empty)
    {
        setNumberValue(numberValue());
    }
    else
        refresh();
}
double ESpinBox::numberFrom() const
{
    return m_numberFrom;
}
double ESpinBox::numberTo() const
{
    return m_numberTo;
}
void ESpinBox::syncNumberRange()
{
    const QPointer<ESpinBox> guard(this);
    const auto previous = numberValue();
    const double before = value();
    const double scale  = std::pow(10., decimals());
    const auto scaled   = [scale](double number)
    { return qBound(-2147483647., std::floor(number * scale + .5), 2147483647.) / scale; };
    m_syncing = true;
    QDoubleSpinBox::setRange(decimals() > 0 ? scaled(qMin(m_numberFrom, m_numberTo)) : 0,
                             decimals() > 0 ? scaled(qMax(m_numberFrom, m_numberTo)) : 99);
    if (!guard)
        return;
    if (value() != before)
    {
        m_empty               = false;
        m_preservingPrecision = false;
    }
    m_syncing = false;
    refresh();
    if (guard && previous != numberValue())
        emit numberValueChanged(numberValue());
}
void ESpinBox::setNumberFrom(double from)
{
    if (!std::isfinite(from))
        return;
    m_numberFrom = from;
    syncNumberRange();
}
void ESpinBox::setNumberTo(double to)
{
    if (!std::isfinite(to))
        return;
    m_numberTo = to;
    syncNumberRange();
}
void ESpinBox::setStepStrictly(bool strict)
{
    m_stepStrictly = strict;
    if (!m_empty)
    {
        setNumberValue(numberValue());
    }
}
void ESpinBox::setControls(bool visible)
{
    m_controls = visible;
    updateGeometry();
    refresh();
}
void ESpinBox::setReadOnly(bool readOnly)
{
    m_readOnly = readOnly;
    QDoubleSpinBox::setReadOnly(readOnly);
    lineEdit()->setReadOnly(readOnly || !m_editable);
    resetSelectionCursor(this);
    refresh();
}
bool ESpinBox::editable() const
{
    return m_editable;
}
bool ESpinBox::isReadOnly() const
{
    return m_readOnly;
}
void ESpinBox::setEditable(bool editable)
{
    m_editable = editable;
    lineEdit()->setReadOnly(m_readOnly || !editable);
    resetSelectionCursor(this);
    refresh();
}
void ESpinBox::setDisabledScientific(bool disabled)
{
    m_disabledScientific = disabled;
}
void ESpinBox::setValueOnClear(std::function<QVariant()> factory)
{
    setValueOnClear(QVariant::fromValue(std::move(factory)));
}
void ESpinBox::setValueOnClear(const QVariant &value)
{
    setProperty("euiOwnValueOnClear", true);
    m_valueOnClear = value;
}
void ESpinBox::setStyleType(EStyle style)
{
    m_style = style;
    refresh();
}
void ESpinBox::setTextColor(const QColor &color)
{
    m_textColor = color;
    refresh();
}
void ESpinBox::setPlaceholderText(const QString &text)
{
    lineEdit()->setPlaceholderText(text);
}
void ESpinBox::setAlign(const QString &align)
{
    setAlignment(Qt::AlignVCenter | (align == "left"    ? Qt::AlignLeft
                                     : align == "right" ? Qt::AlignRight
                                                        : Qt::AlignHCenter));
    refresh();
}
void ESpinBox::setControlsPosition(const QString &position)
{
    m_controlsPosition = position == "right" ? position : QStringLiteral("both");
    updateGeometry();
    refresh();
}
int ESpinBox::iconSize() const
{
    const auto value = property("euiSpinIconSize");
    return value.isValid() ? value.toInt() : m_size == ESize::Small ? 12 : 14;
}
int ESpinBox::incIcon() const
{
    const auto icon = property("euiSpinIncIcon");
    return icon.isValid() ? icon.toInt()
                          : int(m_controlsPosition == "right" ? EIcons::IconType::CHEVRON_UP : EIcons::IconType::PLUS);
}
int ESpinBox::decIcon() const
{
    const auto icon = property("euiSpinDecIcon");
    return icon.isValid()
               ? icon.toInt()
               : int(m_controlsPosition == "right" ? EIcons::IconType::CHEVRON_DOWN : EIcons::IconType::MINUS);
}
bool ESpinBox::selectByMouse() const
{
    return property("euiSpinSelectByMouse").toBool();
}
bool ESpinBox::validateEvent() const
{
    const auto enabled = property("euiSpinValidateEvent");
    return !enabled.isValid() || enabled.toBool();
}
void ESpinBox::setIncIcon(int icon)
{
    setProperty("euiSpinIncIcon", icon);
    refresh();
}
void ESpinBox::setDecIcon(int icon)
{
    setProperty("euiSpinDecIcon", icon);
    refresh();
}
void ESpinBox::setSelectByMouse(bool enabled)
{
    setProperty("euiSpinSelectByMouse", enabled);
}
void ESpinBox::setValidateEvent(bool enabled)
{
    setProperty("euiSpinValidateEvent", enabled);
}
int ESpinBox::indicatorWidth() const
{
    const auto value = property("euiSpinIndicatorWidth");
    return value.isValid() ? value.toInt() : EControlStyle::height(int(m_size));
}
int ESpinBox::indicatorHeight() const
{
    const auto value = property("euiSpinIndicatorHeight");
    return value.isValid() ? value.toInt() : qMax(0, height() - 2);
}
void ESpinBox::setIconSize(int iconSize)
{
    setProperty("euiSpinIconSize", qMax(0, iconSize));
    refresh();
}
void ESpinBox::setIndicatorWidth(int width)
{
    setProperty("euiSpinIndicatorWidth", qMax(0, width));
    updateGeometry();
    refresh();
}
void ESpinBox::setIndicatorHeight(int height)
{
    setProperty("euiSpinIndicatorHeight", qMax(0, height));
    refresh();
}
void ESpinBox::setValidationState(int state, const QString &message)
{
    const QPointer<ESpinBox> guard(this);
    m_validationState = qBound(0, state, 3);
    setAccessibleDescription(message);
    setToolTip(QString());
    auto *tip = findChild<EToolTip *>("inputValidationTooltip", Qt::FindDirectChildrenOnly);
    if (!tip && !message.isEmpty())
    {
        tip = new EToolTip(this);
        tip->setWindowFlags(Qt::ToolTip | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint |
                            Qt::WindowDoesNotAcceptFocus);
        tip->setObjectName("inputValidationTooltip");
        tip->setTrigger("manual");
        tip->setTriggerKeys({});
        tip->setShowAfter(300);
    }
    if (tip)
        tip->setText(m_validationState == 2 || m_validationState == 3 ? message : QString());
    if (!guard)
        return;
    refreshValidationTooltip(this);
    update();
}
void ESpinBox::setParser(std::function<QVariant(const QString &)> parser)
{
    m_parser = std::move(parser);
    refresh();
}
void ESpinBox::setFormatter(std::function<QString(double)> formatter)
{
    m_formatter = std::move(formatter);
    refresh();
}
void ESpinBox::setSlot(QPointer<QWidget> &slot, QWidget *widget)
{
    if (slot == widget || widget == this || widget && widget->isAncestorOf(this))
        return;
    const QPointer<ESpinBox> guard(this);
    const QPointer<QWidget> previous(slot);
    const QPointer<QWidget> replacement(widget);
    slot = widget;
    if (previous)
    {
        previous->removeEventFilter(this);
        previous->hide();
        if (!guard || slot != replacement)
            return;
        if (previous)
        {
            previous->setProperty("euiLayoutRect", QVariant());
            previous->setProperty("euiTextOffsetY", QVariant());
            previous->setParent(nullptr);
        }
        if (!guard || slot != replacement)
            return;
    }
    if (replacement)
    {
        replacement->setParent(this);
        if (!guard || slot != replacement)
            return;
        if (replacement)
        {
            replacement->installEventFilter(this);
            replacement->show();
        }
        if (!guard || slot != replacement)
            return;
    }
    updateGeometry();
    refresh();
}
void ESpinBox::setPrefixWidget(QWidget *widget)
{
    setSlot(m_prefix, widget);
}
void ESpinBox::setSuffixWidget(QWidget *widget)
{
    setSlot(m_suffix, widget);
}
double ESpinBox::normalized(double value) const
{
    const double step = decimals() > 0 ? std::abs(m_numberStep) : singleStep();
    if (m_stepStrictly && step > 0)
        value = std::floor(value / step + 0.5) * step;
    const double scale = std::pow(10., decimals());
    value              = qBound(-2147483647., std::floor(value * scale + 0.5), 2147483647.) / scale;
    return qBound(minimum(), value, maximum());
}
bool ESpinBox::parse(const QString &input, double &value) const
{
    const QPointer<ESpinBox> guard(const_cast<ESpinBox *>(this));
    const auto parser = m_parser;
    QString text      = input.trimmed();
    if (!prefix().isEmpty() && text.startsWith(prefix()))
        text.remove(0, prefix().size());
    if (!suffix().isEmpty() && text.endsWith(suffix()))
        text.chop(suffix().size());
    const QVariant parsed = parser ? parser(text) : QVariant(text);
    if (!guard)
        return false;
    const int type     = parsed.userType();
    const bool numeric = type == QMetaType::Int || type == QMetaType::UInt || type == QMetaType::Float ||
                         type == QMetaType::Double || type == QMetaType::LongLong || type == QMetaType::ULongLong;
    bool ok = false;
    value   = numeric ? parsed.toDouble(&ok) : locale().toDouble(parsed.toString(), &ok);
    if (!ok && !numeric)
        return false;
    if (m_disabledScientific && (numeric ? value != 0 && (std::abs(value) < 1e-6 || std::abs(value) >= 1e21)
                                         : parsed.toString().contains(QRegularExpression("[eE]"))))
        return false;
    if (!ok || !std::isfinite(value))
        value = std::numeric_limits<double>::quiet_NaN();
    return true;
}
bool ESpinBox::commitInput(const QString &input)
{
    if (!isEnabled() || isReadOnly() || !m_editable || m_committing)
        return false;
    m_committing     = true;
    QString stripped = input.trimmed();
    if (!prefix().isEmpty() && stripped.startsWith(prefix()))
        stripped.remove(0, prefix().size());
    if (!suffix().isEmpty() && stripped.endsWith(suffix()))
        stripped.chop(suffix().size());
    QVariant next;
    const QPointer<ESpinBox> guard(this);
    if (stripped.trimmed().isEmpty())
    {
        if (!EConfigProvider::resolveValueOnClear(valueOnClear(), next) || !guard)
        {
            if (guard)
                m_committing = false;
            return false;
        }
        next = next == QVariant("min") ? QVariant(minimum()) : next == QVariant("max") ? QVariant(maximum()) : next;
    }
    else
    {
        double number = 0;
        try
        {
            if (!parse(input, number))
            {
                if (!guard)
                    return false;
                emit inputRejected(input);
                if (guard)
                    m_committing = false;
                return false;
            }
            if (std::isfinite(number))
                next = number;
        }
        catch (...)
        {
            if (guard)
            {
                emit inputRejected(input);
                if (guard)
                    m_committing = false;
            }
            return false;
        }
    }
    setNumberValue(next);
    if (!guard)
        return true;
    emit businessValueModified(numberValue());
    if (!guard)
        return true;
    if (!m_empty)
        emit numberModified(numberValue().toDouble());
    if (guard)
        m_committing = false;
    return true;
}
QString ESpinBox::textFromValue(double value) const
{
    // Native spin box formatting must not call user code that can destroy the control.
    if (m_empty)
        return {};
    return locale().toString(value, 'f', decimals());
}
double ESpinBox::valueFromText(const QString &) const
{
    return value();
}
QValidator::State ESpinBox::validate(QString &, int &) const
{
    return QValidator::Acceptable;
}
void ESpinBox::fixup(QString &) const
{
}
void ESpinBox::stepBy(int steps)
{
    if (!isEnabled() || isReadOnly() || steps == 0 || m_committing)
        return;
    const QPointer<ESpinBox> guard(this);
    m_committing      = true;
    const double next = value() + steps * singleStep() * (decimals() > 0 && m_numberFrom > m_numberTo ? -1 : 1);
    setNumberValue(wrapping() && next > maximum() ? minimum() : wrapping() && next < minimum() ? maximum() : next);
    if (!guard)
        return;
    emit numberModified(numberValue().toDouble());
    if (guard)
        emit businessValueModified(numberValue());
    if (guard)
        m_committing = false;
}
QAbstractSpinBox::StepEnabled ESpinBox::stepEnabled() const
{
    if (!isEnabled() || isReadOnly())
        return StepNone;
    StepEnabled result = StepNone;
    const bool reverse = decimals() > 0 && m_numberFrom > m_numberTo;
    if (wrapping() || value() < (reverse ? minimum() : maximum()))
        result |= StepUpEnabled;
    if (wrapping() || value() > (reverse ? maximum() : minimum()))
        result |= StepDownEnabled;
    return result;
}
QSize ESpinBox::sizeHint() const
{
    const int inset     = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? 6 : 1;
    const int indicator = indicatorWidth() + inset;
    const int padding   = EControlStyle::padding(int(m_size));
    const int left      = m_controls && m_controlsPosition == "both" ? indicator : padding;
    const int right     = m_controls ? indicator : padding;
    return QSize(64 + left + right + (m_prefix ? m_prefix->sizeHint().width() + 6 : 0) +
                     (m_suffix ? m_suffix->sizeHint().width() + 6 : 0),
                 EControlStyle::height(int(m_size)));
}
void ESpinBox::refresh()
{
    if (m_formatting)
        return;
    const QPointer<ESpinBox> guard(this);
    QString text = m_preservingPrecision ? m_precisionText : textFromValue(value());
    if (!m_empty && m_formatter && !m_preservingPrecision && !lineEdit()->isModified())
    {
        const auto formatter = m_formatter;
        const double before  = value();
        m_formatting         = true;
        try
        {
            text = formatter(before);
        }
        catch (const std::exception &error)
        {
            if (guard)
            {
                text = QStringLiteral("Error: ") + QString::fromUtf8(error.what());
                emit formattingFailed(QString::fromUtf8(error.what()));
            }
        }
        catch (...)
        {
            if (guard)
            {
                text = tr("Unable to format the number");
                emit formattingFailed(tr("Unable to format the number"));
            }
        }
        if (!guard)
            return;
        m_formatting = false;
        if (value() != before)
            text = textFromValue(value());
    }
    const int buttonWidth  = indicatorWidth();
    const int right        = m_controls ? buttonWidth : 0;
    const int left         = m_controls && m_controlsPosition == "both" ? buttonWidth : 0;
    const int padding      = EControlStyle::padding(int(m_size));
    const int inset        = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? 6 : 1;
    const int leftPadding  = left ? left + inset : padding;
    const int rightPadding = right ? right + inset : padding;
    const int prefixWidth  = m_prefix ? m_prefix->sizeHint().width() + 6 : 0;
    const int suffixWidth  = m_suffix ? m_suffix->sizeHint().width() + 6 : 0;
    if (auto *validator = lineEdit()->findChild<QDoubleValidator *>("spinBoxValidator"))
    {
        validator->setRange(minimum(), maximum(), decimals());
        validator->setLocale(locale());
        lineEdit()->setValidator(prefix().isEmpty() && suffix().isEmpty() && !m_formatter && !m_parser ? validator
                                                                                                       : nullptr);
    }
    lineEdit()->setGeometry(leftPadding, 1, qMax(0, width() - leftPadding - rightPadding), qMax(0, height() - 2));
    lineEdit()->setTextMargins(prefixWidth, 0, suffixWidth, 0);
    lineEdit()->setFont(EControlStyle::font(int(m_size)));
    auto palette = lineEdit()->palette();
    palette.setColor(QPalette::Text, m_textColor.isValid() ? m_textColor : EControlStyle::tokens().textRegular);
    const auto disabledText =
        EControlStyle::mix(m_textColor.isValid() ? m_textColor : EControlStyle::tokens().textDisabled,
                           ETheme::instance()->background(),
                           .5);
    palette.setColor(QPalette::Disabled, QPalette::Text, disabledText);
    lineEdit()->setPalette(palette);
    lineEdit()->setStyleSheet(
        QStringLiteral("QLineEdit {border:0;padding:0;min-height:0;background:transparent;color:%1;}"
                       "QLineEdit:disabled {color:%2;}")
            .arg(palette.color(QPalette::Active, QPalette::Text).name(), disabledText.name()));
    if (!lineEdit()->isModified())
    {
        const QSignalBlocker editorBlocker(lineEdit());
        const auto displayed = m_empty ? QString() : m_preservingPrecision ? text : prefix() + text + suffix();
        if (lineEdit()->text() != displayed)
            lineEdit()->setText(displayed);
    }
    const auto positionSlot = [this](QWidget *widget, int x, int width)
    {
        if (!widget)
            return;
        const auto hint = widget->sizeHint();
        const qreal y   = (height() - hint.height()) / 2.;
        widget->setGeometry(x, qFloor(y), width, hint.height());
        widget->setProperty("euiLayoutRect", QRectF(x, y, width, hint.height()));
    };
    const int slotInset = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? 0 : 1;
    positionSlot(m_prefix, leftPadding - (left ? slotInset : 0), prefixWidth - 6);
    positionSlot(m_suffix, width() - rightPadding - suffixWidth + 6 + (right ? slotInset : 0), suffixWidth - 6);
    m_up->setVisible(m_controls);
    m_down->setVisible(m_controls);
    if (m_controlsPosition == "right")
    {
        const int half = indicatorHeight() / 2;
        m_up->setGeometry(width() - right - 1, 1, right, half);
        m_down->setGeometry(width() - right - 1, height() / 2, right, half);
    }
    else
    {
        m_up->setGeometry(width() - right - 1, 1, right, indicatorHeight());
        m_down->setGeometry(1, 1, left, indicatorHeight());
    }
    for (auto *button : {m_up, m_down})
    {
        button->setSize(m_size);
        button->setIconSize(iconSize());
        button->setStyleType(EStyle::Default);
        button->setAttribute(Qt::WA_TransparentForMouseEvents, isReadOnly());
    }
    m_up->setIconSource(incIcon());
    m_down->setIconSource(decIcon());
    m_up->setEnabled(stepEnabled().testFlag(StepUpEnabled));
    m_down->setEnabled(stepEnabled().testFlag(StepDownEnabled));
    const auto separator = [this](const QString &name, const QRect &rect)
    {
        auto *line = findChild<QWidget *>(name, Qt::FindDirectChildrenOnly);
        if (!line)
        {
            line = new QWidget(this);
            line->setObjectName(name);
            line->setAutoFillBackground(true);
            line->setAttribute(Qt::WA_TransparentForMouseEvents);
        }
        auto palette = line->palette();
        palette.setColor(QPalette::Window, EControlStyle::tokens().border);
        line->setPalette(palette);
        line->setGeometry(rect);
        line->setVisible(m_controls);
        line->raise();
    };
    separator("spinBoxIncreaseSeparator", QRect(m_up->x(), m_up->y(), 1, m_up->height()));
    separator("spinBoxDecreaseSeparator",
              QRect(m_controlsPosition == "both" ? m_down->geometry().right() + 1 : m_down->x(),
                    m_down->y(),
                    1,
                    m_down->height()));
    lineEdit()->raise();
    auto *effect = dynamic_cast<SpinBoxSlotEffect *>(graphicsEffect());
    if ((m_prefix || m_suffix) && !graphicsEffect())
    {
        effect = new SpinBoxSlotEffect(this);
        setGraphicsEffect(effect);
    }
    if (effect)
    {
        if (m_prefix || m_suffix)
            effect->refresh();
        else
            setGraphicsEffect(nullptr);
    }
    update();
}
void ESpinBox::paintEvent(QPaintEvent *)
{
    const auto tokens = EControlStyle::tokens();
    const bool error  = property("euiInvalid").toBool() || m_validationState == 3;
    const QColor border =
        error                    ? EControlStyle::seed(5)
        : m_validationState == 1 ? EControlStyle::seed(2)
        : m_validationState == 2 ? EControlStyle::seed(4)
        : hasFocus() || lineEdit()->hasFocus() ||
                QT_VERSION >= QT_VERSION_CHECK(6, 0, 0) && (m_up->underMouse() || m_down->underMouse())
            ? EControlStyle::seed(int(m_style))
        : underMouse() ? tokens.borderHover
                       : tokens.border;
    QPainter painter(this);
    EControlStyle::drawSurface(painter, rect(), 4, ETheme::instance()->background(), border);
    if (m_controls)
    {
        painter.fillRect(QRect(m_up->x(), m_up->y(), 1, m_up->height()), tokens.border);
        if (m_controlsPosition == "both")
            painter.fillRect(QRect(m_down->geometry().right() + 1, m_down->y(), 1, m_down->height()), tokens.border);
        else
            painter.fillRect(QRect(m_down->x(), m_down->y(), 1, m_down->height()), tokens.border);
    }
}
void ESpinBox::resizeEvent(QResizeEvent *event)
{
    QDoubleSpinBox::resizeEvent(event);
    refresh();
}
void ESpinBox::focusOutEvent(QFocusEvent *event)
{
    const QPointer<ESpinBox> guard(this);
    const QString input = lineEdit()->text();
    const bool accepted = commitInput(input);
    if (!guard)
        return;
    QDoubleSpinBox::focusOutEvent(event);
    if (!guard)
        return;
    if (accepted)
    {
        lineEdit()->setModified(false);
        refresh();
    }
}
void ESpinBox::keyPressEvent(QKeyEvent *event)
{
    resetSelectionCursor(this);
    if (event->matches(QKeySequence::SelectAll))
    {
        lineEdit()->setSelection(0, lineEdit()->text().size());
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_PageUp || event->key() == Qt::Key_PageDown)
    {
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter)
    {
        const QPointer<ESpinBox> guard(this);
        const bool accepted = commitInput(lineEdit()->text());
        if (!guard)
            return;
        if (accepted)
        {
            lineEdit()->setModified(false);
            refresh();
        }
        if (guard)
            emit editingFinished();
        event->accept();
        return;
    }
    QDoubleSpinBox::keyPressEvent(event);
}
bool ESpinBox::event(QEvent *event)
{
    const QPointer<ESpinBox> guard(this);
    const bool result = QDoubleSpinBox::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::Show || event->type() == QEvent::EnabledChange ||
        event->type() == QEvent::LayoutRequest || event->type() == QEvent::LocaleChange ||
        event->type() == QEvent::LayoutDirectionChange)
        refresh();
    if (!guard)
        return result;
    if (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave ||
        event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
        update();
    if (event->type() == QEvent::Show || event->type() == QEvent::Hide || event->type() == QEvent::EnabledChange ||
        event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave ||
        event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
        refreshValidationTooltip(this);
    if (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut || event->type() == QEvent::EnabledChange)
        resetSelectionCursor(this);
    return result;
}
bool ESpinBox::eventFilter(QObject *object, QEvent *event)
{
    if ((object == m_prefix || object == m_suffix) &&
        (event->type() == QEvent::FontChange || event->type() == QEvent::LayoutRequest))
    {
        updateGeometry();
        refresh();
    }
    if (object == lineEdit() &&
        (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonDblClick ||
         event->type() == QEvent::MouseMove || event->type() == QEvent::MouseButtonRelease))
    {
        auto *mouse = static_cast<QMouseEvent *>(event);
        if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonDblClick)
            resetSelectionCursor(this);
        if (mouse->button() == Qt::LeftButton || mouse->buttons().testFlag(Qt::LeftButton))
        {
            if (event->type() == QEvent::MouseButtonRelease)
            {
                setProperty("euiSpinMousePressed", false);
                return true;
            }
            if (event->type() == QEvent::MouseMove && (!selectByMouse() || !property("euiSpinMousePressed").toBool()))
                return true;
            const auto text       = lineEdit()->text();
            const int prefixWidth = m_prefix ? m_prefix->sizeHint().width() + 6 : 0;
            const int suffixWidth = m_suffix ? m_suffix->sizeHint().width() + 6 : 0;
            const int available   = lineEdit()->width() - prefixWidth - suffixWidth;
            QTextLayout layout(text, lineEdit()->font());
            QTextOption option;
            option.setUseDesignMetrics(true);
            option.setWrapMode(QTextOption::NoWrap);
            option.setAlignment(lineEdit()->alignment() & Qt::AlignHorizontal_Mask);
            option.setFlags(QTextOption::IncludeTrailingSpaces);
            layout.setTextOption(option);
            layout.beginLayout();
            auto line = layout.createLine();
            if (line.isValid())
                line.setLineWidth(available);
            layout.endLayout();
            const int cursor = line.isValid() ? line.xToCursor(mouse->localPos().x() - prefixWidth) : 0;
            if (event->type() == QEvent::MouseButtonDblClick && selectByMouse())
            {
                const int start = layout.previousCursorPosition(qMin(cursor + 1, text.size()), QTextLayout::SkipWords);
                int end         = layout.nextCursorPosition(start, QTextLayout::SkipWords);
                while (end > cursor && text[end - 1].isSpace())
                    --end;
                lineEdit()->setSelection(start, end - start);
            }
            else if (event->type() == QEvent::MouseMove)
            {
                const int anchor = property("euiSpinMouseAnchor").toInt();
                lineEdit()->setSelection(anchor, cursor - anchor);
            }
            else
            {
                const int anchor = selectByMouse() && mouse->modifiers().testFlag(Qt::ShiftModifier)
                                       ? lineEdit()->cursorPosition()
                                       : cursor;
                setProperty("euiSpinMouseAnchor", anchor);
                setProperty("euiSpinMousePressed", selectByMouse());
                lineEdit()->setSelection(anchor, cursor - anchor);
            }
            return true;
        }
    }
    if (object == lineEdit() && event->type() == QEvent::KeyPress &&
        static_cast<QKeyEvent *>(event)->matches(QKeySequence::SelectAll))
    {
        lineEdit()->setSelection(0, lineEdit()->text().size());
        return true;
    }
    if (object == m_up || object == m_down)
    {
        auto *button = static_cast<ETextButton *>(object);
        if (event->type() == QEvent::MouseButtonPress && button->isEnabled())
        {
            m_repeating = false;
            m_repeatTimer->start(300);
        }
        if (event->type() == QEvent::MouseButtonRelease || event->type() == QEvent::UngrabMouse ||
            event->type() == QEvent::EnabledChange && !button->isEnabled())
            m_repeatTimer->stop();
        if (event->type() == QEvent::MouseMove && !button->rect().contains(static_cast<QMouseEvent *>(event)->pos()))
        {
            m_repeatTimer->stop();
            m_repeating = false;
        }
    }
    if ((object == m_up || object == m_down) && event->type() == QEvent::Paint)
    {
        auto *button       = static_cast<ETextButton *>(object);
        const auto tokens  = EControlStyle::tokens();
        const QColor color = !button->isEnabled()                                              ? tokens.textDisabled
                             : QT_VERSION >= QT_VERSION_CHECK(6, 0, 0) && button->underMouse() ? EControlStyle::seed(1)
                                                                                               : tokens.textRegular;
        QPainter painter(button);
        EControlStyle::drawIcon(painter, button->rect(), button->iconSource(), color, iconSize());
        return true;
    }
    if (object == lineEdit() && event->type() == QEvent::Paint &&
        (!lineEdit()->hasFocus() || lineEdit()->isReadOnly() || lineEdit()->hasSelectedText()))
    {
        QPainter painter(lineEdit());
        painter.setFont(lineEdit()->font());
        const auto tokens      = EControlStyle::tokens();
        const bool placeholder = lineEdit()->text().isEmpty();
        const auto text        = placeholder ? lineEdit()->placeholderText() : lineEdit()->text();
        const auto normalColor = m_textColor.isValid() ? m_textColor : tokens.textRegular;
        painter.setPen(placeholder   ? tokens.textSecondary
                       : isEnabled() ? normalColor
                                     : EControlStyle::mix(m_textColor.isValid() ? m_textColor : tokens.textDisabled,
                                                          ETheme::instance()->background(),
                                                          .5));
        const int prefixWidth = m_prefix ? m_prefix->sizeHint().width() + 6 : 0;
        const int suffixWidth = m_suffix ? m_suffix->sizeHint().width() + 6 : 0;
        const int available   = lineEdit()->width() - prefixWidth - suffixWidth;
        QTextLayout layout(text, painter.font());
        QTextOption option;
        option.setUseDesignMetrics(true);
        option.setWrapMode(QTextOption::NoWrap);
        option.setAlignment(lineEdit()->alignment() & Qt::AlignHorizontal_Mask);
        option.setFlags(QTextOption::IncludeTrailingSpaces);
        layout.setTextOption(option);
        layout.beginLayout();
        auto line = layout.createLine();
        if (line.isValid())
            line.setLineWidth(available);
        layout.endLayout();
        if (line.isValid())
        {
            const qreal x = line.naturalTextWidth() > available ? -int(line.cursorToX(text.size()) - available) : 0;
            const int verticalPadding = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? 6 : 0;
            const qreal top           = height() - verticalPadding * 2 < line.height()
                                            ? height() - verticalPadding - line.height() - lineEdit()->y()
                                            : (lineEdit()->height() - line.height()) / 2.;
            const qreal y             = top - line.ascent() + QFontMetricsF(painter.font()).ascent();
            painter.setClipRect(QRect(prefixWidth,
                                      verticalPadding - lineEdit()->y(),
                                      qMax(0, available),
                                      qMax(0, height() - verticalPadding * 2)));
            const QPointF origin(prefixWidth + x, y);
            painter.save();
            if (lineEdit()->hasSelectedText())
            {
                QRectF selected;
                const int start = lineEdit()->selectionStart();
                for (const auto &run : line.glyphRuns(start, lineEdit()->selectedText().size()))
                    selected = selected.isNull() ? run.boundingRect() : selected.united(run.boundingRect());
                selected.setY(0);
                selected.setHeight(line.height());
                const QRect area = selected.translated(origin).toAlignedRect();
                painter.save();
                const auto unselected = painter.clipRegion().subtracted(QRegion(area));
                painter.setClipRegion(unselected);
                EControlStyle::drawTextLine(painter, line, origin);
                painter.restore();
                painter.fillRect(area, QColor("#409eff"));
                painter.setClipRect(selected.translated(origin).toRect(), Qt::IntersectClip);
                painter.setPen(Qt::white);
                auto runs     = start > 0 ? line.glyphRuns(0, start) : QList<QGlyphRun>();
                const int end = start + lineEdit()->selectedText().size();
                if (end < text.size())
                    for (const auto &next : line.glyphRuns(end, text.size() - end))
                    {
                        bool merged = false;
                        for (auto &run : runs)
                            if (run.rawFont() == next.rawFont())
                            {
                                auto indexes = run.glyphIndexes();
                                indexes += next.glyphIndexes();
                                auto positions = run.positions();
                                positions += next.positions();
                                run.setGlyphIndexes(indexes);
                                run.setPositions(positions);
                                run.setBoundingRect(run.boundingRect().united(next.boundingRect()));
                                merged = true;
                                break;
                            }
                        if (!merged)
                            runs.append(next);
                    }
                for (const auto &run : line.glyphRuns(start, end - start))
                    if (!runs.contains(run))
                        runs.append(run);
                for (int runIndex = 0; runIndex < runs.size(); ++runIndex)
                {
                    const auto &run = runs[runIndex];
                    painter.save();
                    painter.translate(origin);
                    const auto indexes   = run.glyphIndexes();
                    const auto positions = run.positions();
                    QRectF bounds;
                    for (int index = 0; index < qMin(indexes.size(), positions.size()); ++index)
                    {
                        const auto box = run.rawFont().boundingRect(indexes[index]).translated(positions[index]);
                        bounds         = index ? bounds.united(box) : box;
                    }
                    const auto world       = painter.worldTransform();
                    const auto transform   = painter.deviceTransform();
                    const auto transformed = transform.mapRect(bounds);
                    const auto ratio       = painter.device()->devicePixelRatioF();
                    painter.setWorldTransform(QTransform::fromScale(ratio, ratio) * transform.inverted() * world);
                    painter.setClipRegion(
                        QRegion(QRectF(transformed.topLeft() / ratio, transformed.size() / ratio).toAlignedRect()),
                        Qt::IntersectClip);
                    painter.setWorldTransform(world);
                    painter.drawGlyphRun(QPointF(), run);
                    painter.restore();
                }
            }
            else
                EControlStyle::drawTextLine(painter, line, origin);
            painter.restore();
            if (lineEdit()->hasFocus() && !lineEdit()->isReadOnly() &&
                property("euiSpinSelectionCursorVisible").toBool())
                painter.fillRect(
                    QRectF(origin.x() + line.cursorToX(lineEdit()->cursorPosition()), origin.y(), 1, line.height())
                        .toAlignedRect(),
                    normalColor);
        }
        return true;
    }
    if (object == lineEdit() && event->type() == QEvent::Paint && lineEdit()->alignment().testFlag(Qt::AlignHCenter))
    {
        QTextLayout layout(lineEdit()->text(), lineEdit()->font());
        layout.beginLayout();
        const auto nativeLine = layout.createLine();
        layout.endLayout();
        const int nativeWidth = nativeLine.isValid() ? qRound(nativeLine.naturalTextWidth()) + 1 : 1;
        QTextOption option;
        option.setUseDesignMetrics(true);
        layout.setTextOption(option);
        layout.beginLayout();
        const auto line = layout.createLine();
        layout.endLayout();
        const int textWidth   = line.isValid() ? qCeil(line.naturalTextWidth()) : 0;
        const int prefixWidth = m_prefix ? m_prefix->sizeHint().width() + 6 : 0;
        const int suffixWidth = m_suffix ? m_suffix->sizeHint().width() + 6 : 0;
        const int available   = lineEdit()->width() - prefixWidth - suffixWidth;
        if (nativeWidth <= available - 4)
        {
            const int desired = qRound(available / 2.) - qRound(textWidth / 2.);
            const int current = 2 - (nativeWidth - available + 4) / 2;
            lineEdit()->setTextMargins(prefixWidth + 2 * (desired - current), 0, suffixWidth, 0);
        }
    }
    if (object == lineEdit() && (event->type() == QEvent::FocusOut || event->type() == QEvent::KeyPress))
    {
        const auto *key = event->type() == QEvent::KeyPress ? static_cast<QKeyEvent *>(event) : nullptr;
        if (!key || key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter)
        {
            const QPointer<ESpinBox> guard(this);
            const QString input = lineEdit()->text();
            const bool accepted = commitInput(input);
            if (!guard)
                return true;
            if (accepted)
            {
                lineEdit()->setModified(false);
                refresh();
                if (!guard)
                    return true;
            }
            if (!key && (m_empty || !accepted))
                QTimer::singleShot(0,
                                   this,
                                   [this, input, accepted]
                                   {
                                       if (lineEdit()->hasFocus())
                                           return;
                                       if (m_empty)
                                           refresh();
                                       else if (!accepted)
                                       {
                                           const QSignalBlocker blocker(lineEdit());
                                           lineEdit()->setText(input);
                                       }
                                   });
            if (key)
            {
                emit editingFinished();
                return true;
            }
        }
    }
    if (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave ||
        event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
    {
        update();
        refreshValidationTooltip(this);
    }
    if (object == lineEdit() && (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut))
        resetSelectionCursor(this);
    return QDoubleSpinBox::eventFilter(object, event);
}
QVariant ESpinBox::valueOnClear() const
{
    return property("euiOwnValueOnClear").toBool() ? m_valueOnClear
                                                   : EConfigProvider::valueFor(this, "valueOnClear", m_valueOnClear);
}
}
