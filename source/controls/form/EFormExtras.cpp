#include <QEvent>
#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QRandomGenerator>

#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
ECaptcha::ECaptcha(QWidget *parent) : QWidget(parent)
{
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    setAccessibleName(tr("Refresh verification code"));
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
    refresh();
}
QSize ECaptcha::sizeHint() const
{
    return QSize(160, 48);
}
QString ECaptcha::code() const
{
    return m_code;
}
int ECaptcha::length() const
{
    return m_length;
}
QColor ECaptcha::color() const
{
    return m_color.isValid() ? m_color : EControlStyle::tokens().textPrimary;
}
QColor ECaptcha::backgroundColor() const
{
    return m_backgroundColor.isValid() ? m_backgroundColor : EControlStyle::tokens().surfaceHover;
}
void ECaptcha::setColor(const QColor &color)
{
    if (m_color == color)
        return;
    m_color = color;
    update();
    emit changed();
}
void ECaptcha::setBackgroundColor(const QColor &color)
{
    if (m_backgroundColor == color)
        return;
    m_backgroundColor = color;
    update();
    emit changed();
}
void ECaptcha::setLength(int length)
{
    length = qBound(3, length, 8);
    if (m_length == length)
        return;
    m_length = length;
    refresh();
}
bool ECaptcha::verify(const QString &value) const
{
    return value.compare(m_code, Qt::CaseInsensitive) == 0;
}
bool ECaptcha::validate(const QString &value, bool sensitive) const
{
    return !value.isEmpty() &&
           value.trimmed().compare(m_code, sensitive ? Qt::CaseSensitive : Qt::CaseInsensitive) == 0;
}
void ECaptcha::refresh()
{
    m_code.clear();
    const QString alphabet("23456789ABCDEFGHJKLMNPQRSTUVWXYZ");
    for (int index = 0; index < m_length; ++index)
        m_code.append(alphabet.at(QRandomGenerator::global()->bounded(alphabet.size())));
    update();
    emit refreshed();
    emit changed();
}
void ECaptcha::mousePressEvent(QMouseEvent *event)
{
    if (isEnabled() && event->button() == Qt::LeftButton)
        refresh();
}
void ECaptcha::keyPressEvent(QKeyEvent *event)
{
    if (isEnabled() && (event->key() == Qt::Key_Return || event->key() == Qt::Key_Space))
    {
        refresh();
        event->accept();
    }
    else
        QWidget::keyPressEvent(event);
}
void ECaptcha::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), backgroundColor());
    const qreal cell = qreal(width()) / m_length;
    QFont font       = painter.font();
    font.setBold(true);
    font.setPixelSize(qMax(1, qRound(qMin(cell, qreal(height())) * 0.6)));
    painter.setFont(font);
    for (int index = 0; index < m_length; ++index)
    {
        painter.save();
        painter.setPen(color());
        painter.translate(cell * (index + 0.5), height() / 2.);
        painter.rotate((m_code.at(index).unicode() % 17) - 8);
        painter.drawText(QRectF(-cell / 2., -height() / 2., cell, height()), Qt::AlignCenter, m_code.mid(index, 1));
        painter.restore();
    }
    painter.setPen(color());
    painter.setOpacity(0.2);
    for (int index = 0; index < 6; ++index)
    {
        const qreal y = height() * (index + 1) / 7.;
        painter.drawLine(QPointF(0, y), QPointF(width(), height() - y));
    }
}

EShortcutPicker::EShortcutPicker(QWidget *parent) : EInput(parent)
{
    setReadOnly(true);
    setClearable(true);
    setCursor(Qt::PointingHandCursor);
    refreshPlaceholder();
    connect(this,
            &QLineEdit::textChanged,
            this,
            [this](const QString &text)
            {
                emit sequenceChanged(text);
                emit keySequenceChanged(keySequence());
            });
}
QString EShortcutPicker::sequence() const
{
    return text();
}
bool EShortcutPicker::capturing() const
{
    return m_capturing;
}
QKeySequence EShortcutPicker::keySequence() const
{
    return QKeySequence::fromString(text(), QKeySequence::NativeText);
}
QSize EShortcutPicker::sizeHint() const
{
    return QSize(240, EInput::sizeHint().height());
}
void EShortcutPicker::setSequence(const QString &sequence)
{
    setText(sequence);
}
void EShortcutPicker::setKeySequence(const QKeySequence &sequence)
{
    setSequence(sequence.toString(QKeySequence::NativeText));
}
void EShortcutPicker::refreshPlaceholder()
{
    setPlaceholderText(EConfigProvider::textFor(this, m_capturing ? "PressShortcut" : "CaptureShortcut"));
}
void EShortcutPicker::setCapturing(bool capturing)
{
    capturing = capturing && isEnabled();
    if (m_capturing == capturing)
        return;
    m_capturing = capturing;
    refreshPlaceholder();
    emit capturingChanged(capturing);
}
void EShortcutPicker::startCapture()
{
    if (isEnabled())
    {
        setFocus(Qt::OtherFocusReason);
        setCapturing(true);
    }
}
void EShortcutPicker::cancel()
{
    setCapturing(false);
}
void EShortcutPicker::clear()
{
    if (!isEnabled())
        return;
    setSequence(QString());
    cancel();
    emit cleared();
    emit captured(QString());
}
bool EShortcutPicker::captureKey(int key, Qt::KeyboardModifiers modifiers)
{
    if (!isEnabled() || !m_capturing || key <= 0 || key == Qt::Key_unknown || key == Qt::Key_Shift ||
        key == Qt::Key_Control || key == Qt::Key_Alt || key == Qt::Key_Meta || key == Qt::Key_AltGr)
        return false;
    const int mask = Qt::ShiftModifier | Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier;
    setSequence(QKeySequence(key | (int(modifiers) & mask)).toString(QKeySequence::NativeText));
    cancel();
    emit captured(sequence());
    emit editingFinished();
    return true;
}
bool EShortcutPicker::event(QEvent *event)
{
    if (event->type() == QEvent::ShortcutOverride && m_capturing)
    {
        event->accept();
        return true;
    }
    if (event->type() == QEvent::FocusOut || event->type() == QEvent::EnabledChange && !isEnabled())
        cancel();
    if (event->type() == QEvent::LocaleChange)
        refreshPlaceholder();
    return EInput::event(event);
}
void EShortcutPicker::keyPressEvent(QKeyEvent *event)
{
    if (!isEnabled())
        return;
    if (m_capturing)
    {
        if (event->key() == Qt::Key_Escape)
            cancel();
        else
            captureKey(event->key(), event->modifiers());
        event->accept();
    }
    else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Space)
    {
        startCapture();
        event->accept();
    }
    else
        EInput::keyPressEvent(event);
}
void EShortcutPicker::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || !isEnabled())
        return;
    if (clearable() && !text().isEmpty() && suffixRect().contains(event->pos()))
        clear();
    else
        startCapture();
    event->accept();
}
}
