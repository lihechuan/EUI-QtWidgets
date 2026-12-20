#include <QFile>
#include <cmath>
#include <QStyle>
#include <QtMath>
#include <memory>
#include <QPixmap>
#include <QScreen>
#include <QPainter>
#include <QGlyphRun>
#include <QKeyEvent>
#include <QMetaEnum>
#include <algorithm>
#include <exception>
#include <QCompleter>
#include <QFocusEvent>
#include <QMouseEvent>
#include <QProxyStyle>
#include <QTextLayout>
#include <QWheelEvent>
#include <QApplication>
#include <QPainterPath>
#include <QProgressBar>
#include <QMetaProperty>
#include <QTextDocument>
#include <QGraphicsEffect>
#include <QRandomGenerator>
#include <QAccessibleWidget>
#include <QInputMethodEvent>
#include <QRegularExpression>
#include <QScopedValueRollback>

#include "../../EIcons.h"
#include "../data/EData.h"
#include "EFormControls.h"
#include "../basic/EBasic.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../feedback/EFeedback.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
bool sameSwitchValue(const QVariant &left, const QVariant &right)
{
    return left.userType() == right.userType() && left == right;
}

QRectF checkBoxContentBounds(const QAbstractButton *button)
{
    EText label(button->text());
    label.setFont(button->font());
    const auto hint = label.sizeHint();
    const auto *check = qobject_cast<const ECheckBox *>(button);
    const qreal left = check ? EControlStyle::padding(int(check->controlSize())) +
                                  (check->layoutDirection() == Qt::RightToLeft ? 0 : check->indicatorSize() + 8)
                            : (button->width() - hint.width()) / 2.;
    QRectF bounds(left, (button->height() - hint.height()) / 2., hint.width(), hint.height());
    if (check)
        bounds = bounds.united(QRectF(EControlStyle::padding(int(check->controlSize())),
                                      (button->height() - check->indicatorSize()) / 2.,
                                      check->indicatorSize(), check->indicatorSize()));
    return bounds;
}

void drawCheckBoxIndicator(QPainter &painter, const ECheckBox *control, qreal opacity)
{
    const bool enabled = control->isEnabled();
    const bool marked = int(control->checkState()) > 0;
    const int size = control->indicatorSize();
    const auto colors = EControlStyle::colors(marked || control->underMouse() ? int(control->styleType()) : 0,
                                               true, false, marked || control->underMouse(), false, enabled,
                                               control->color());
    const QColor fill = marked && enabled ? colors.border
                        : enabled ? EControlStyle::tokens().surface : EControlStyle::tokens().borderDisabled;
    const QRectF area(EControlStyle::padding(int(control->controlSize())), (control->height() - size) / 2., size, size);
    EControlStyle::drawSurface(painter, area, control->indicatorRadius(), fill, colors.border);
    if (opacity > 0)
    {
        painter.save();
        painter.setOpacity(opacity);
        EControlStyle::drawIcon(painter, area,
                                int(control->checkState() == Qt::Checked ? EIcons::IconType::CHECK : EIcons::IconType::MINUS),
                                enabled ? QColor(Qt::white) : EControlStyle::tokens().textDisabled, size);
        painter.restore();
    }
}

class CheckBoxOverflowEffect : public QGraphicsEffect
{
public:
    explicit CheckBoxOverflowEffect(QWidget *owner) : QGraphicsEffect(owner) {}

    void refresh()
    {
        updateBoundingRect();
        update();
    }

protected:
    QRectF boundingRectFor(const QRectF &rect) const override
    {
        QRectF bounds = rect;
        const auto *owner = static_cast<QWidget *>(parent());
        for (auto *child : owner->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
            if (!child->isHidden() && !child->isWindow())
                bounds = bounds.united((child->graphicsEffect() && child->graphicsEffect()->isEnabled()
                                            ? child->graphicsEffect()->boundingRect() : QRectF(child->rect()))
                                           .translated(QPointF(child->pos()) + rect.topLeft()));
        if (const auto *button = qobject_cast<const QAbstractButton *>(owner))
            bounds = bounds.united(checkBoxContentBounds(button).translated(rect.topLeft()));
        return bounds;
    }

    void sourceChanged(ChangeFlags flags) override
    {
        updateBoundingRect();
        QGraphicsEffect::sourceChanged(flags);
    }

    void draw(QPainter *painter) override
    {
        const QPointer<QWidget> owner(static_cast<QWidget *>(parent()));
        owner->render(painter, QPoint(), QRegion(owner->rect()), QWidget::RenderFlags());
        if (!owner)
            return;
        if (const auto *check = qobject_cast<const ECheckBox *>(owner))
        {
            const auto *animation = check->findChild<QVariantAnimation *>("checkBoxMarkAnimation");
            drawCheckBoxIndicator(*painter, check, animation ? animation->currentValue().toReal() : 0.);
        }
        QList<QPointer<QWidget>> children;
        for (auto *child : owner->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
            children.append(child);
        for (const auto &child : children)
        {
            if (!owner)
                return;
            if (!child || child->isHidden() || child->isWindow())
                continue;
            painter->save();
            painter->translate(child->pos());
            child->render(painter, QPoint(), QRegion(child->rect()), QWidget::DrawChildren);
            painter->restore();
        }
    }
};
}

void refreshCheckBoxOverflow(QWidget *widget)
{
    auto *effect = dynamic_cast<CheckBoxOverflowEffect *>(widget->graphicsEffect());
    if (!widget->graphicsEffect())
    {
        effect = new CheckBoxOverflowEffect(widget);
        widget->setGraphicsEffect(effect);
    }
    if (effect)
    {
        const auto *button = qobject_cast<const QAbstractButton *>(widget);
        effect->setEnabled(!button || !QRectF(widget->rect()).contains(checkBoxContentBounds(button)));
        effect->refresh();
    }
}

static QString wordLimitText(const EInput *input)
{
    return QString::number(input->wordCount()) +
           (input->maxLength() < 32767 ? "/" + QString::number(input->maxLength()) : QString());
}

class EInputStyle : public QProxyStyle
{
public:
    EInputStyle() : QProxyStyle(QStringLiteral("Fusion")) {}
    int pixelMetric(PixelMetric metric, const QStyleOption *option, const QWidget *widget) const override
    {
        return metric == PM_TextCursorWidth ? 0 : QProxyStyle::pixelMetric(metric, option, widget);
    }
};
EInput::EInput(QWidget *parent) : QLineEdit(parent)
{
    static QPointer<EInputStyle> inputStyle;
    if (!inputStyle)
    {
        inputStyle = new EInputStyle;
        // Child dialogs can still query this style while their input parent is being destroyed.
        inputStyle->setParent(qApp);
    }
    setStyle(inputStyle);
    setClearButtonEnabled(false);
    setAttribute(Qt::WA_Hover);
    setTextMargins(-3, 0, -3, 0);
    setSize(ESize::Medium);
    setProperty("euiOwnSize", QVariant());
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this]
            {
                const auto ownSize = property("euiOwnSize");
                setSize(m_size);
                setProperty("euiOwnSize", ownSize);
            });
    connect(&m_cursorTimer,
            &QTimer::timeout,
            this,
            [this]
            {
                m_cursorVisible = !m_cursorVisible;
                update();
            });
    connect(this,
            &QLineEdit::cursorPositionChanged,
            this,
            [this]
            {
                m_cursorVisible = true;
                update();
            });
    m_passwordRules = {
        QVariantMap{{"label", EConfigProvider::textFor(this, "PasswordLength")}, {"minLength", 8}},
        QVariantMap{{"label", EConfigProvider::textFor(this, "PasswordUppercase")}, {"pattern", "[A-Z]"}},
        QVariantMap{{"label", EConfigProvider::textFor(this, "PasswordLowercase")}, {"pattern", "[a-z]"}},
        QVariantMap{{"label", EConfigProvider::textFor(this, "PasswordNumber")}, {"pattern", "[0-9]"}},
        QVariantMap{{"label", tr("Symbol")}, {"pattern", "[^A-Za-z0-9]"}}};
    connect(this,
            &QLineEdit::textChanged,
            this,
            [this]
            {
                m_preeditText.clear();
                m_preeditFormats.clear();
                m_preeditCursor = 0;
                m_preeditCursorVisible = true;
                updateIconMargins();
                refreshPasswordPopup();
            });
    connect(this,
            &QLineEdit::editingFinished,
            this,
            [this]
            {
                if (m_parser || m_formatter)
                {
                    QPointer<EInput> guard(this);
                    const auto value = formatInput(text());
                    if (guard)
                        setText(value);
                }
            });
}
QSize EInput::sizeHint() const
{
    auto countFont = font();
    countFont.setPixelSize(11);
    const int space       = (m_size == ESize::Small ? 12 : 14) + 6;
    const QString content = text().isEmpty() ? placeholderText() : displayText();
    return QSize(
        EControlStyle::textSize(content, EControlStyle::font(int(m_size))).width() +
            EControlStyle::padding(int(m_size)) * 2 + (m_prefixIcon ? space : 0) +
            (m_showPassword || m_suffixIcon || m_clearable && !text().isEmpty() ? space : 0) +
            (m_prepend ? m_prepend->sizeHint().width() + 16 : 0) + (m_append ? m_append->sizeHint().width() + 16 : 0) +
            (m_prefix ? m_prefix->sizeHint().width() + 6 : 0) + (m_suffix ? m_suffix->sizeHint().width() + 6 : 0) +
            (m_wordLimit && !text().isEmpty() && !hasFocus()
                 ? EControlStyle::textSize(wordLimitText(this), countFont).width() + 6
                 : 0),
        EControlStyle::height(int(m_size)) +
            (property("euiLabelPadding").toInt() ? property("euiLabelPadding").toInt() + 2 : 0));
}
void EInput::setSurfaceVisible(bool visible)
{
    m_surfaceVisible = visible;
    update();
}
Qt::Alignment EInput::alignment() const
{
    auto result = QLineEdit::alignment();
    if (!m_alignmentExplicit && result.testFlag(Qt::AlignLeft) && displayText().isRightToLeft())
        result = result & ~Qt::AlignHorizontal_Mask | Qt::AlignRight;
    return result;
}
void EInput::setAlignment(Qt::Alignment alignment)
{
    m_alignmentExplicit = true;
    const QPointer<EInput> guard(this);
    QLineEdit::setAlignment(alignment);
    if (guard)
        updateIconMargins();
}
void EInput::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size                 = size;
    const int labelPadding = property("euiLabelPadding").toInt();
    const int height       = EControlStyle::height(int(size)) + (labelPadding ? labelPadding + 2 : 0);
    const QColor disabled =
        EControlStyle::mix(EControlStyle::tokens().textDisabled, ETheme::instance()->background(), .5);
    setStyleSheet(QStringLiteral("EUI--EInput,EUI--EInput:hover,EUI--EInput:focus,EUI--EInput:disabled { border:1px "
                                 "solid transparent; background:transparent; min-height:%1px;padding:0 "
                                 "%2px;font-size:%3px; } EUI--EInput:disabled {color:%4;}")
                      .arg(height - 2)
                      .arg(EControlStyle::padding(int(size)))
                      .arg(EControlStyle::fontSize(int(size)))
                      .arg(disabled.name()));
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    setStyleSheet(styleSheet() +
                  QStringLiteral("EUI--EInput { placeholder-text-color:%1; } "
                                 "EUI--EInput:disabled { placeholder-text-color:%2; }")
                      .arg(EControlStyle::tokens().textSecondary.name(), EControlStyle::tokens().textDisabled.name()));
#endif
    updateGeometry();
    updateIconMargins();
}
void EInput::paintEvent(QPaintEvent *)
{
    const auto tokens   = EControlStyle::tokens();
    const QColor border = !isEnabled()                      ? tokens.borderDisabled
                          : property("euiInvalid").toBool() ? EControlStyle::seed(5)
                          : m_validationState > 0           ? EControlStyle::seed(m_validationState == 1   ? 2
                                                                                  : m_validationState == 2 ? 4
                                                                                                           : 5)
                          : hasFocus()                      ? ETheme::instance()->primary()
                          : underMouse()                    ? tokens.borderHover
                                                            : tokens.border;
    if (m_surfaceVisible)
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        EControlStyle::drawSurface(painter, rect(), 4, isEnabled() ? tokens.surface : tokens.surfaceDisabled, border);
    }
    QRectF caret;
    {
        QPainter painter(this);
        painter.setFont(font());
        const bool placeholder = text().isEmpty() && m_preeditText.isEmpty();
        const auto value       = placeholder ? placeholderText() : displayText();
        painter.setPen(placeholder   ? (isEnabled() ? tokens.textSecondary : tokens.textDisabled)
                       : isEnabled() ? tokens.textRegular
                                     : EControlStyle::mix(tokens.textDisabled, ETheme::instance()->background(), .5));
        QTextLayout layout;
        const auto area     = textArea(layout, placeholder);
        const int left      = qRound(area.x());
        const int available = qRound(area.width());
        const auto formats  = layout.formats();
        const auto line     = layout.lineCount() ? layout.lineAt(0) : QTextLine();
        if (line.isValid())
        {
            const qreal scroll = textScroll(line, available, placeholder);
            m_textScroll       = scroll;
            const qreal top    = area.y();
            const qreal y = top + (area.height() - line.height()) / 2. - line.ascent() + QFontMetricsF(font()).ascent();
            QStyleOptionFrame frame;
            initStyleOption(&frame);
            painter.setClipRect(area.adjusted(0, -frame.lineWidth, 1, frame.lineWidth).toRect());
            const QPointF origin(left - scroll, y);
            caret = QRectF(left - scroll + line.cursorToX(cursorPosition() + m_preeditCursor),
                           top + (area.height() - line.height()) / 2.,
                           1,
                           line.height());
            if (hasSelectedText())
            {
                auto colors = palette();
                colors.setColor(QPalette::Text, painter.pen().color());
                colors.setColor(QPalette::Highlight, QColor("#409eff"));
                colors.setColor(QPalette::HighlightedText, Qt::white);
                EControlStyle::drawTextSelection(
                    painter, layout, origin, selectionStart(), selectionStart() + selectedText().size(), colors, true);
            }
            else if (!formats.isEmpty())
            {
                const int count = value.size() + m_preeditText.size();
                QList<int> boundaries{0, count};
                for (const auto &range : formats)
                {
                    boundaries.append(qBound(0, range.start, count));
                    boundaries.append(qBound(0, range.start + range.length, count));
                }
                std::sort(boundaries.begin(), boundaries.end());
                for (int index = 1; index < boundaries.size(); ++index)
                {
                    const int begin = boundaries[index - 1];
                    const int end   = boundaries[index];
                    if (begin == end)
                        continue;
                    QTextCharFormat format;
                    for (const auto &range : formats)
                        if (begin >= range.start && begin < range.start + range.length)
                            format.merge(range.format);
                    painter.save();
                    if (format.foreground().style() != Qt::NoBrush)
                        painter.setPen(QPen(format.foreground(), 1));
                    auto runs = line.glyphRuns(begin, end - begin);
                    for (auto &run : runs)
                    {
                        run.setFlag(QGlyphRun::Underline, false);
                        run.setFlag(QGlyphRun::Overline, false);
                        run.setFlag(QGlyphRun::StrikeOut, false);
                    }
                    if (format.background().style() != Qt::NoBrush)
                    {
                        const qreal first = line.cursorToX(begin);
                        const qreal last  = line.cursorToX(end);
                        painter.fillRect(
                            QRectF(origin.x() + qMin(first, last), origin.y(), qAbs(last - first), line.height()),
                            format.background());
                    }
                    EControlStyle::drawGlyphRuns(painter, runs, origin);
                    for (const auto &run : runs)
                    {
                        const auto raw      = run.rawFont();
                        const auto ink      = run.boundingRect();
                        const auto decorate = [&](qreal offset)
                        {
                            painter.fillRect(QRectF(origin.x() + ink.x(),
                                                    qRound(origin.y() + line.ascent() + offset),
                                                    ink.width(),
                                                    raw.lineThickness()),
                                             painter.pen().brush());
                        };
                        if (format.fontUnderline())
                            decorate(raw.underlinePosition());
                        if (format.fontOverline())
                            decorate(-raw.ascent());
                        if (format.fontStrikeOut())
                            decorate(raw.ascent() / -3.);
                    }
                    painter.restore();
                }
            }
            else
                EControlStyle::drawTextLine(painter, line, origin);
        }
    }
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const int iconSize     = int(m_size) == 0 ? 12 : 14;
        const int padding      = EControlStyle::padding(int(m_size));
        const QColor iconColor = isEnabled() ? tokens.textRegular : tokens.textDisabled;
        if (m_wordLimit && !text().isEmpty() && !hasFocus())
        {
            auto countFont = font();
            countFont.setPixelSize(11);
            painter.setFont(countFont);
            const auto count = wordLimitText(this);
            const auto size  = EControlStyle::textSize(count, countFont);
            const int suffixWidth =
                (m_showPassword || m_suffixIcon || m_clearable && !text().isEmpty() ? iconSize + 6 : 0) +
                (m_suffix ? m_suffix->width() + 6 : 0) + (m_append ? m_append->width() + 16 : 0);
            painter.setPen(tokens.textSecondary);
            EControlStyle::drawCenteredText(
                painter, QRectF(width() - padding - suffixWidth - size.width(), 0, size.width(), height()), count);
        }
        for (auto *slot : {m_prepend.data(), m_append.data()})
        {
            if (!slot)
                continue;
            const int slotWidth = slot->width() + 16;
            const QRectF area(slot == m_prepend ? 0 : width() - slotWidth, 0, slotWidth, height());
            painter.save();
            const auto box  = area.adjusted(.5, .5, -.5, -.5);
            const bool left = slot == m_prepend;
            QPainterPath shape;
            shape.moveTo(box.left() + (left ? 4 : 0), box.top());
            shape.lineTo(box.right() - (left ? 0 : 4), box.top());
            if (!left)
                shape.arcTo(QRectF(box.right() - 8, box.top(), 8, 8), 90, -90);
            shape.lineTo(box.right(), box.bottom() - (left ? 0 : 4));
            if (!left)
                shape.arcTo(QRectF(box.right() - 8, box.bottom() - 8, 8, 8), 0, -90);
            shape.lineTo(box.left() + (left ? 4 : 0), box.bottom());
            if (left)
                shape.arcTo(QRectF(box.left(), box.bottom() - 8, 8, 8), 270, -90);
            shape.lineTo(box.left(), box.top() + (left ? 4 : 0));
            if (left)
                shape.arcTo(QRectF(box.left(), box.top(), 8, 8), 180, -90);
            shape.closeSubpath();
            QPixmap image(QSize(slotWidth, height()) * devicePixelRatioF());
            image.fill(Qt::transparent);
            QPainter slotPainter(&image);
            slotPainter.scale(qreal(image.width()) / slotWidth, qreal(image.height()) / height());
            slotPainter.setRenderHint(QPainter::Antialiasing);
            slotPainter.translate(-area.topLeft());
            slotPainter.fillPath(shape, tokens.surfaceHover);
            slotPainter.strokePath(shape, QPen(border, 1));
            slotPainter.end();
            EControlStyle::drawPaintedTexture(painter, area, image);
            painter.restore();
        }
        const auto drawInputIcon = [&](const QRectF &area, int source)
        {
            const auto meta  = QMetaEnum::fromType<EIcons::IconType>();
            const char *name = meta.valueToKey(source);
            if (name && QFile::exists(QStringLiteral(":/eui/icons/%1.svg").arg(QString::fromLatin1(name))))
            {
                EControlStyle::drawIcon(painter, area, source, iconColor, iconSize);
                return;
            }
            QFont iconFont("EIcons");
            iconFont.setWeight(QFont::Normal);
            iconFont.setPixelSize(iconSize);
            QTextLayout layout(QString(QChar(source)), iconFont);
            QTextOption option;
            option.setUseDesignMetrics(true);
            option.setAlignment(Qt::AlignHCenter);
            layout.setTextOption(option);
            layout.beginLayout();
            auto line = layout.createLine();
            if (line.isValid())
                line.setLineWidth(area.width());
            layout.endLayout();
            if (line.isValid())
            {
                painter.setPen(iconColor);
                EControlStyle::drawTextLayout(
                    painter, layout, QPointF(area.x(), area.y() + (area.height() - qCeil(line.height())) / 2.));
            }
        };
        if (m_prefixIcon)
            drawInputIcon(
                QRectF(padding + (m_prepend ? m_prepend->width() + 16 : 0) + (m_prefix ? m_prefix->width() + 6 : 0),
                       (height() - iconSize) / 2.,
                       iconSize,
                       iconSize),
                m_prefixIcon);
        const int suffix = m_showPassword ? int(m_passwordVisible ? EIcons::IconType::EYE : EIcons::IconType::EYE_SLASH)
                           : m_clearable && !text().isEmpty() ? int(EIcons::IconType::CIRCLE_XMARK)
                                                              : m_suffixIcon;
        if (suffix)
            drawInputIcon(QRectF(suffixRect()), suffix);
        for (auto *slot : {m_prepend.data(), m_prefix.data(), m_append.data(), m_suffix.data()})
            if (auto *label = qobject_cast<EText *>(slot))
                EControlStyle::drawTextOverflow(painter, label, this);
    }
    if (hasFocus() && isEnabled() && !isReadOnly() && m_cursorVisible && m_preeditCursorVisible && !caret.isNull())
    {
        QPainter painter(this);
        painter.fillRect(caret.toAlignedRect(), tokens.textRegular);
    }
}
bool EInput::event(QEvent *event)
{
    const QPointer<EInput> guard(this);
    const bool result = QLineEdit::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::InputMethod)
    {
        const auto *input      = static_cast<QInputMethodEvent *>(event);
        m_preeditText          = input->preeditString();
        m_preeditCursor        = m_preeditText.size();
        m_preeditCursorVisible = true;
        m_preeditFormats.clear();
        for (const auto &attribute : input->attributes())
            if (attribute.type == QInputMethodEvent::Cursor)
            {
                m_preeditCursor        = attribute.start;
                m_preeditCursorVisible = attribute.length != 0;
            }
            else if (attribute.type == QInputMethodEvent::TextFormat)
                m_preeditFormats.append(
                    {attribute.start, attribute.length, attribute.value.value<QTextFormat>().toCharFormat()});
    }
    if (event->type() == QEvent::FocusIn)
    {
        m_cursorVisible = true;
        if (QApplication::cursorFlashTime() > 0)
            m_cursorTimer.start(qMax(1, QApplication::cursorFlashTime() / 2));
    }
    else if (event->type() == QEvent::FocusOut)
        m_cursorTimer.stop();
    if (event->type() == QEvent::DynamicPropertyChange)
        if (static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName() == "euiLabelPadding")
        {
            const auto ownSize = property("euiOwnSize");
            setSize(m_size);
            setProperty("euiOwnSize", ownSize);
        }
    if (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
        updateIconMargins();
    if (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut || event->type() == QEvent::Hide ||
        event->type() == QEvent::EnabledChange)
        refreshPasswordPopup();
    return result;
}
void EInput::focusInEvent(QFocusEvent *event)
{
    if (event->reason() == Qt::TabFocusReason || event->reason() == Qt::BacktabFocusReason)
    {
        // QLineEdit's ordinary focus path preserves the QML input's existing cursor and selection.
        QFocusEvent focus(event->type(), Qt::OtherFocusReason);
        QLineEdit::focusInEvent(&focus);
    }
    else
        QLineEdit::focusInEvent(event);
}
void EInput::setPassword(bool password)
{
    m_showPassword = password;
    setEchoMode(password && !m_passwordVisible ? QLineEdit::Password : QLineEdit::Normal);
    updateIconMargins();
    refreshPasswordPopup();
}
void EInput::setClearable(bool clearable)
{
    m_clearable = clearable;
    updateIconMargins();
}
bool EInput::clearable() const
{
    return m_clearable;
}
void EInput::setPrefixIcon(int source)
{
    m_prefixIcon = source;
    updateIconMargins();
}
void EInput::setSuffixIcon(int source)
{
    m_suffixIcon = source;
    updateIconMargins();
}
void EInput::setPasswordVisible(bool visible)
{
    m_passwordVisible = visible;
    setPassword(m_showPassword);
}
QRect EInput::suffixRect() const
{
    const int size = int(m_size) == 0 ? 12 : 14;
    return QRect(width() - EControlStyle::padding(int(m_size)) - size - (m_append ? m_append->width() + 16 : 0) -
                     (m_suffix ? m_suffix->width() + 6 : 0),
                 (height() - size) / 2,
                 size,
                 size);
}
void EInput::updateIconMargins()
{
    const int space = (int(m_size) == 0 ? 12 : 14) + 6;
    int left        = 0;
    int right       = 0;
    for (auto *slot : {m_prepend.data(), m_prefix.data(), m_append.data(), m_suffix.data()})
    {
        if (!slot)
            continue;
        slot->adjustSize();
        const bool outer   = slot == m_prepend || slot == m_append;
        const bool leading = slot == m_prepend || slot == m_prefix;
        int &offset        = leading ? left : right;
        const int padding  = outer ? 8 : EControlStyle::padding(int(m_size));
        const int x        = leading ? padding + offset : width() - padding - offset - slot->width();
        const qreal y      = outer ? EControlStyle::anchorCenter(height()) - EControlStyle::anchorCenter(slot->height())
                                   : (height() - slot->height()) / 2.;
        slot->move(x, qFloor(y));
        if (qobject_cast<EText *>(slot))
        {
            slot->setProperty("euiTextOffsetY", y - qFloor(y));
            slot->update();
        }
        offset += slot->width() + (outer ? 16 : 6);
    }
    if (m_wordLimit && !text().isEmpty() && !hasFocus())
    {
        auto countFont = font();
        countFont.setPixelSize(11);
        right += EControlStyle::textSize(wordLimitText(this), countFont).width() + 6;
    }
    left += m_prefixIcon ? space : 0;
    right += m_showPassword || m_suffixIcon || m_clearable && !text().isEmpty() ? space : 0;
    setTextMargins(-3 + left, property("euiLabelPadding").toInt(), -3 + right, 0);
    updateGeometry();
    update();
}
QRectF EInput::textArea(QTextLayout &layout, bool placeholder) const
{
    QStyleOptionFrame frame;
    initStyleOption(&frame);
    const auto contents = style()->subElementRect(QStyle::SE_LineEditContents, &frame, this);
    const auto margins  = textMargins();
    const QRectF area(contents.x() + margins.left() + 2,
                      contents.y() + margins.top(),
                      qMax(0, contents.width() - margins.left() - margins.right() - 4),
                      qMax(0, contents.height() - margins.top() - margins.bottom()));
    const auto value = placeholder ? QFontMetricsF(font()).elidedText(placeholderText(), Qt::ElideRight, area.width())
                                   : displayText();
    layout.setText(value);
    layout.setFont(font());
    QTextOption option;
    option.setUseDesignMetrics(true);
    option.setWrapMode(QTextOption::NoWrap);
    option.setTextDirection(value.isRightToLeft() ? Qt::RightToLeft : Qt::LeftToRight);
    option.setAlignment(alignment() & Qt::AlignHorizontal_Mask);
    layout.setTextOption(option);
    layout.setPreeditArea(cursorPosition(), m_preeditText);
    auto formats = m_preeditFormats;
    for (auto &format : formats)
        format.start += cursorPosition();
    layout.setFormats(formats);
    layout.beginLayout();
    auto line = layout.createLine();
    if (line.isValid())
        line.setLineWidth(area.width());
    layout.endLayout();
    return area;
}
qreal EInput::textScroll(const QTextLine &line, qreal available, bool placeholder) const
{
    const qreal cursor = line.cursorToX(placeholder ? 0 : cursorPosition() + m_preeditText.size());
    const qreal used   = qMax(line.naturalTextWidth(), cursor >= 0 ? cursor : available - cursor);
    qreal scroll       = m_textScroll;
    if (used <= available || placeholder)
        scroll = 0;
    else if (cursor - scroll >= available)
        scroll = cursor - available;
    else if (cursor - scroll < 0 && scroll < used)
        scroll = cursor;
    else if (used - scroll < available)
        scroll = used - available;
    else if (available - scroll > used)
        scroll = available - used;
    if (!m_preeditText.isEmpty())
        scroll = qMin(scroll, line.cursorToX(cursorPosition() + qMax(0, m_preeditCursor - 1)));
    return scroll;
}
int EInput::cursorPositionAt(const QPoint &position) const
{
    QTextLayout layout;
    const auto area = textArea(layout, false);
    if (!layout.lineCount())
        return 0;
    const auto line  = layout.lineAt(0);
    const int cursor = line.xToCursor(position.x() - area.x() + textScroll(line, area.width(), false));
    return cursor - qBound(0, cursor - cursorPosition(), int(m_preeditText.size()));
}
QVariant EInput::inputMethodQuery(Qt::InputMethodQuery query) const
{
    if (query != Qt::ImCursorRectangle && query != Qt::ImAnchorRectangle)
        return QLineEdit::inputMethodQuery(query);
    QTextLayout layout;
    const auto area = textArea(layout, false);
    if (!layout.lineCount())
        return QRectF();
    const auto line = layout.lineAt(0);
    int cursor      = cursorPosition() + m_preeditCursor;
    if (query == Qt::ImAnchorRectangle && hasSelectedText())
        cursor = cursorPosition() == selectionStart() ? selectionStart() + selectedText().size() : selectionStart();
    return QRectF(area.x() - textScroll(line, area.width(), false) + line.cursorToX(cursor),
                  area.y() + (area.height() - line.height()) / 2.,
                  1,
                  line.height());
}
void EInput::mousePressEvent(QMouseEvent *event)
{
    m_suffixPressed = event->button() == Qt::LeftButton && suffixRect().contains(event->pos()) &&
                      (m_showPassword || m_clearable && !text().isEmpty());
    if (!m_suffixPressed)
        dispatchTextMouseEvent(event);
}
void EInput::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_suffixPressed)
        dispatchTextMouseEvent(event);
}
void EInput::mouseDoubleClickEvent(QMouseEvent *event)
{
    dispatchTextMouseEvent(event);
}
void EInput::dispatchTextMouseEvent(QMouseEvent *event)
{
    const auto value = displayText();
    QTextLayout layout;
    const auto area = textArea(layout, false);
    const auto line = layout.lineCount() ? layout.lineAt(0) : QTextLine();
    auto position   = event->localPos();
    if (line.isValid())
    {
        const int cursor = line.xToCursor(position.x() - area.x() + textScroll(line, area.width(), false));
        QTextLayout native(value, font());
        auto option = layout.textOption();
        option.setUseDesignMetrics(false);
        option.setAlignment(Qt::AlignLeft);
        option.setFlags(QTextOption::IncludeTrailingSpaces);
        native.setTextOption(option);
        native.beginLayout();
        const auto nativeLine = native.createLine();
        native.endLayout();
        if (nativeLine.isValid())
            // QLineEdit's cursor rectangle includes a five-pixel repaint margin.
            position.setX(cursorRect().x() + 5 - qRound(nativeLine.cursorToX(cursorPosition())) +
                          nativeLine.cursorToX(cursor));
    }
    QMouseEvent mapped(event->type(),
                       position,
                       event->windowPos() + position - event->localPos(),
                       event->screenPos(),
                       event->button(),
                       event->buttons(),
                       event->modifiers(),
                       event->source());
    mapped.setTimestamp(event->timestamp());
    if (event->type() == QEvent::MouseButtonPress)
        QLineEdit::mousePressEvent(&mapped);
    else if (event->type() == QEvent::MouseMove)
        QLineEdit::mouseMoveEvent(&mapped);
    else if (event->type() == QEvent::MouseButtonDblClick)
        QLineEdit::mouseDoubleClickEvent(&mapped);
    else
        QLineEdit::mouseReleaseEvent(&mapped);
    event->setAccepted(mapped.isAccepted());
}
void EInput::clearInput()
{
    QLineEdit::clear();
}
void EInput::mouseReleaseEvent(QMouseEvent *event)
{
    QPointer<EInput> guard(this);
    if (!m_suffixPressed)
        dispatchTextMouseEvent(event);
    else if (event->button() == Qt::LeftButton && suffixRect().contains(event->pos()))
    {
        if (m_showPassword)
            setPasswordVisible(!m_passwordVisible);
        else
        {
            clearInput();
            if (!guard)
                return;
            emit cleared();
            if (!guard)
                return;
            setFocus();
        }
    }
    if (guard)
        m_suffixPressed = false;
}
int EInput::wordCount() const
{
    return text().size();
}
void EInput::setParser(std::function<QString(const QString &)> parser)
{
    m_parser = std::move(parser);
}
void EInput::setFormatter(std::function<QString(const QString &)> formatter)
{
    m_formatter = std::move(formatter);
}
QString EInput::formatInput(const QString &value)
{
    QPointer<EInput> guard(this);
    try
    {
        const auto parser    = m_parser;
        const QString parsed = parser ? parser(value) : value;
        if (!guard)
            return value;
        const auto formatter = m_formatter;
        return formatter ? formatter(parsed) : parsed;
    }
    catch (const std::exception &error)
    {
        if (guard)
            emit formatFailed(QString::fromUtf8(error.what()));
    }
    catch (...)
    {
        if (guard)
            emit formatFailed(tr("Input formatting failed"));
    }
    return value;
}
void EInput::setValidationState(int state, const QString &message)
{
    m_validationState = qBound(0, state, 3);
    setAccessibleDescription(message);
    setToolTip(message);
    update();
}
void EInput::setShowWordLimit(bool visible)
{
    m_wordLimit = visible;
    updateIconMargins();
}
void EInput::setSlot(QPointer<QWidget> &slot, QWidget *widget)
{
    if (slot == widget || widget == this || widget && widget->isAncestorOf(this))
        return;
    if (slot)
    {
        slot->removeEventFilter(this);
        slot->hide();
        slot->setParent(nullptr);
    }
    slot = widget;
    if (widget)
    {
        widget->setParent(this);
        widget->installEventFilter(this);
        widget->show();
    }
    updateIconMargins();
}
void EInput::setPrefixWidget(QWidget *widget)
{
    setSlot(m_prefix, widget);
}
void EInput::setSuffixWidget(QWidget *widget)
{
    setSlot(m_suffix, widget);
}
void EInput::setAppendWidget(QWidget *widget)
{
    setSlot(m_append, widget);
}
void EInput::setPrependWidget(QWidget *widget)
{
    setSlot(m_prepend, widget);
}
void EInput::resizeEvent(QResizeEvent *event)
{
    QLineEdit::resizeEvent(event);
    if (m_prefix || m_suffix || m_prepend || m_append || m_wordLimit)
        updateIconMargins();
    refreshPasswordPopup();
}
bool EInput::eventFilter(QObject *object, QEvent *event)
{
    if (event->type() == QEvent::LayoutRequest || event->type() == QEvent::FontChange)
        updateIconMargins();
    return QLineEdit::eventFilter(object, event);
}
void EInput::setPasswordRules(const QVariantList &rules)
{
    m_passwordRules = rules;
    refreshPasswordPopup();
}
QVariantList EInput::passwordRequirements() const
{
    QVariantList result;
    for (const auto &value : m_passwordRules)
    {
        auto rule         = value.toMap();
        const bool passed = rule.contains("minLength")
                                ? text().size() >= rule.value("minLength").toInt()
                                : rule.contains("pattern") &&
                                      QRegularExpression(rule.value("pattern").toString()).match(text()).hasMatch();
        result.append(QVariantMap{{"label", rule.value("label")}, {"passed", passed}});
    }
    return result;
}
qreal EInput::passwordStrength() const
{
    const auto rules = passwordRequirements();
    int passed       = 0;
    for (const auto &rule : rules)
        passed += rule.toMap().value("passed").toBool();
    return rules.isEmpty() ? 0 : qreal(passed) / rules.size();
}
void EInput::setShowPasswordStrength(bool visible)
{
    m_passwordStrength = visible;
    refreshPasswordPopup();
}
void EInput::refreshPasswordPopup()
{
    if (!isVisible() || !isEnabled() || !hasFocus() || !m_showPassword || !m_passwordStrength)
    {
        if (m_strengthPopup)
            m_strengthPopup->hide();
        return;
    }
    if (!m_strengthPopup)
    {
        m_strengthPopup = new QFrame(this, Qt::ToolTip | Qt::WindowDoesNotAcceptFocus);
        m_strengthPopup->setAttribute(Qt::WA_ShowWithoutActivating);
        auto *box = new QVBoxLayout(m_strengthPopup);
        auto *bar = new QProgressBar(m_strengthPopup);
        bar->setRange(0, 100);
        bar->setTextVisible(false);
        bar->setFixedHeight(6);
        box->addWidget(bar);
        box->addWidget(new QLabel(m_strengthPopup));
    }
    auto *label = m_strengthPopup->findChild<QLabel *>();
    QStringList lines;
    for (const auto &value : passwordRequirements())
    {
        const auto rule   = value.toMap();
        const bool passed = rule.value("passed").toBool();
        lines.append(QString("<span style='color:%1'>%2 %3</span>")
                         .arg(EControlStyle::seed(passed ? 2 : 3).name(),
                              passed ? QString::fromUtf8("✓") : QString::fromUtf8("○"),
                              rule.value("label").toString().toHtmlEscaped()));
    }
    label->setText(lines.join("<br>"));
    m_strengthPopup->findChild<QProgressBar *>()->setValue(qRound(passwordStrength() * 100));
    m_strengthPopup->setMinimumWidth(qMax(240, width()));
    m_strengthPopup->adjustSize();
    m_strengthPopup->move(mapToGlobal(QPoint(0, height() + 6)));
    m_strengthPopup->show();
}
ECheckBox::ECheckBox(QWidget *parent) : ECheckBox(QString(), parent)
{
}
ECheckBox::ECheckBox(const QString &text, QWidget *parent)
    : QCheckBox(text, parent), m_markAnimation(new QVariantAnimation(this))
{
    qRegisterMetaType<ESize>("ESize");
    qRegisterMetaType<EStyle>("EStyle");
    m_label = new EText(this);
    setFont(EControlStyle::font(int(m_size), true));
    setAttribute(Qt::WA_Hover);
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    m_label->setObjectName("checkBoxLabel");
    m_label->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_markAnimation->setObjectName("checkBoxMarkAnimation");
    m_markAnimation->setDuration(200);
    m_markAnimation->setEasingCurve(QEasingCurve::InOutQuad);
    connect(m_markAnimation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_markOpacity = value.toReal();
                update();
            });
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
    connect(this,
            &QCheckBox::toggled,
            this,
            [this](bool checked)
            {
                if (m_syncing)
                    return;
                const QPointer<ECheckBox> guard(this);
                m_syncing = true;
                setValue(checked ? m_trueValue : m_falseValue);
                if (guard)
                    m_syncing = false;
            });
    connect(this, &QCheckBox::toggled, this, &ECheckBox::checkedChanged);
    connect(this, &QCheckBox::stateChanged, this, &ECheckBox::checkStateNotify);
    refreshLabel();
    refreshCheckBoxOverflow(this);
}
namespace
{
class RadioAccessible : public QAccessibleWidget, public QAccessible::ActivationObserver
{
public:
    explicit RadioAccessible(QAbstractButton *button, QWidget *label)
        : QAccessibleWidget(button, QAccessible::RadioButton), m_label(label)
    {
        QAccessible::installActivationObserver(this);
        if (m_active)
            refreshPublishedState();
    }
    ~RadioAccessible() override { QAccessible::removeActivationObserver(this); }

    void accessibilityActiveChanged(bool) override
    {
        if (m_active)
            refreshPublishedState();
        m_active = QAccessible::isActive();
        if (m_active)
            refreshPublishedState();
    }
    int childCount() const override
    {
        int count = 0;
        for (int index = 0; index < QAccessibleWidget::childCount(); ++index)
            if (visibleChild(QAccessibleWidget::child(index)))
                ++count;
        return count;
    }
    int indexOfChild(const QAccessibleInterface *child) const override
    {
        for (int index = 0; index < childCount(); ++index)
            if (this->child(index) == child)
                return index;
        return -1;
    }
    QAccessibleInterface *child(int index) const override
    {
        if (index < 0)
            return nullptr;
        for (int native = 0; native < QAccessibleWidget::childCount(); ++native)
            if (auto *candidate = QAccessibleWidget::child(native); visibleChild(candidate) && !index--)
                return candidate;
        return nullptr;
    }
    QAccessibleInterface *childAt(int x, int y) const override
    {
        for (int index = childCount() - 1; index >= 0; --index)
            if (auto *candidate = child(index); !candidate->state().invisible && candidate->rect().contains(x, y))
                return candidate;
        return nullptr;
    }
    QString text(QAccessible::Text type) const override
    {
        if (type == QAccessible::Name && widget()->accessibleName().isEmpty())
            return static_cast<QAbstractButton *>(widget())->text();
        return QAccessibleWidget::text(type);
    }
    QStringList actionNames() const override
    {
        QStringList actions{toggleAction(), pressAction()};
        if (state().focusable)
            actions.append(setFocusAction());
        return actions;
    }
    QAccessible::State state() const override
    {
        auto state         = QAccessibleWidget::state();
        const auto *button = static_cast<QAbstractButton *>(widget());
        if (m_active)
            refreshPublishedState();
        state.checkable = m_checkable;
        state.checked   = button->isChecked();
        state.pressed   = m_pressed;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        // Qt 5 Quick keeps the role default for disabled controls.
        state.disabled  = false;
        state.focusable = true;
#else
        state.focusable = button->isEnabled();
#endif
        return state;
    }
    void doAction(const QString &action) override
    {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        // Quick invokes clicked without changing checked through its Qt 6 press action.
        if (action == pressAction())
        {
            auto *button = static_cast<QAbstractButton *>(widget());
            if (button->isEnabled())
                emit button->clicked(button->isChecked());
            return;
        }
#endif
        if (action == toggleAction() || action == pressAction())
            object()->setProperty("checked", !object()->property("checked").toBool());
        else
            QAccessibleWidget::doAction(action);
    }
    QStringList keyBindingsForAction(const QString &) const override { return {}; }

private:
    void refreshPublishedState() const
    {
        const auto *button = static_cast<QAbstractButton *>(widget());
        const auto *radio  = qobject_cast<const ERadio *>(button);
        m_checkable        = radio ? radio->isCheckable() : static_cast<const ERadioButton *>(button)->isCheckable();
        m_pressed          = button->isDown();
    }
    bool visibleChild(const QAccessibleInterface *child) const
    {
        if (!child || !child->object())
            return false;
        return child->object() != m_label;
    }

    QPointer<QWidget> m_label;
    mutable bool m_pressed   = false;
    mutable bool m_checkable = true;
    bool m_active            = QAccessible::isActive();
};
}
static void registerRadioAccessible(QAbstractButton *button, QWidget *label)
{
    // Qt 5 can cache the native interface while the base button constructor runs.
    if (auto *previous = QAccessible::queryAccessibleInterface(button))
        QAccessible::deleteAccessibleInterface(QAccessible::uniqueId(previous));
    QAccessible::registerAccessibleInterface(new RadioAccessible(button, label));
}
static QRectF radioIndicatorRect(const ERadio *control)
{
    return QRectF(EControlStyle::padding(int(control->controlSize())),
                  (control->height() - control->indicatorSize()) / 2.,
                  control->indicatorSize(),
                  control->indicatorSize());
}
static void drawRadioIndicator(QPainter &painter, const ERadio *control, qreal opacity)
{
    const bool checked = control->isChecked();
    const bool enabled = control->isEnabled();
    const int size     = control->indicatorSize();
    const auto colors  = EControlStyle::colors(checked || control->underMouse() ? int(control->styleType()) : 0,
                                              true,
                                              false,
                                              checked,
                                              false,
                                              enabled,
                                              control->color());
    const auto area = radioIndicatorRect(control);
    EControlStyle::drawSurface(painter,
                               area,
                               size / 2.,
                               checked && enabled ? colors.border
                               : enabled          ? EControlStyle::tokens().surface
                                                  : EControlStyle::tokens().borderDisabled,
                               colors.border);
    if (opacity > 0)
    {
        painter.save();
        painter.setOpacity(opacity);
        EControlStyle::drawSurface(painter,
                                   QRectF(area.x() + size / 4., area.y() + size / 4., size / 2., size / 2.),
                                   size / 4.,
                                   enabled ? QColor(Qt::white) : EControlStyle::tokens().textDisabled);
        painter.restore();
    }
}
class RadioOverflowEffect : public QGraphicsEffect
{
public:
    explicit RadioOverflowEffect(ERadio *owner) : QGraphicsEffect(owner) {}

    void refresh()
    {
        updateBoundingRect();
        update();
    }

protected:
    QRectF boundingRectFor(const QRectF &rect) const override
    {
        const auto *owner = static_cast<ERadio *>(parent());
        QRectF bounds     = rect.united(radioIndicatorRect(owner).translated(rect.topLeft()));
        for (auto *child : owner->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
            if (!child->isHidden() && !child->isWindow())
                bounds = bounds.united((child->graphicsEffect() && child->graphicsEffect()->isEnabled()
                                            ? child->graphicsEffect()->boundingRect()
                                            : QRectF(child->rect()))
                                           .translated(QPointF(child->pos()) + rect.topLeft()));
        return bounds;
    }
    void sourceChanged(ChangeFlags flags) override
    {
        updateBoundingRect();
        QGraphicsEffect::sourceChanged(flags);
    }
    void draw(QPainter *painter) override
    {
        const QPointer<ERadio> owner(static_cast<ERadio *>(parent()));
        owner->render(painter, QPoint(), QRegion(owner->rect()), QWidget::RenderFlags());
        if (!owner)
            return;
        const auto *animation = owner->findChild<QVariantAnimation *>("radioMarkAnimation");
        drawRadioIndicator(*painter,
                           owner,
                           animation && animation->currentValue().isValid() ? animation->currentValue().toReal()
                           : owner->isChecked()                             ? 1.
                                                                            : 0.);
        QList<QPointer<QWidget>> children;
        for (auto *child : owner->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
            children.append(child);
        for (const auto &child : children)
        {
            if (!owner)
                return;
            if (!child || child->isHidden() || child->isWindow())
                continue;
            painter->save();
            painter->translate(child->pos());
            child->render(painter, QPoint(), QRegion(child->rect()), QWidget::DrawChildren);
            painter->restore();
        }
    }
};
static void refreshRadioOverflow(ERadio *control)
{
    const QPointer<ERadio> guard(control);
    auto *effect = dynamic_cast<RadioOverflowEffect *>(control->graphicsEffect());
    if (!control->graphicsEffect())
    {
        effect = new RadioOverflowEffect(control);
        control->setGraphicsEffect(effect);
    }
    if (!guard)
        return;
    if (effect)
    {
        QRectF bounds = radioIndicatorRect(control);
        for (auto *child : control->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
            if (!child->isHidden() && !child->isWindow())
                bounds = bounds.united(child->geometry());
        effect->setEnabled(!QRectF(control->rect()).contains(bounds));
        if (guard)
            effect->refresh();
    }
}
ERadio::ERadio(QWidget *parent) : ERadio(QString(), parent)
{
}
ERadio::ERadio(const QString &text, QWidget *parent)
    : QRadioButton(text, parent), m_markAnimation(new QVariantAnimation(this))
{
    qRegisterMetaType<ESize>("ESize");
    qRegisterMetaType<EStyle>("EStyle");
    m_text = new EText(this);
    setFont(EControlStyle::font(int(m_size), true));
    setAttribute(Qt::WA_Hover);
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    m_text->setObjectName("radioLabel");
    m_text->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_text->setAlignment(Qt::AlignCenter);
    m_markAnimation->setObjectName("radioMarkAnimation");
    m_markAnimation->setDuration(200);
    m_markAnimation->setEasingCurve(QEasingCurve::InOutQuad);
    connect(m_markAnimation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_markOpacity = value.toReal();
                update();
            });
    connect(this,
            &QAbstractButton::toggled,
            this,
            [this](bool checked)
            {
                const QPointer<ERadio> guard(this);
                animateMark();
                if (guard)
                    updateModel(checked);
            });
    connect(this, &QAbstractButton::toggled, this, &ERadio::checkedChanged);
    connect(this, &ERadio::effectiveValueChanged, this, &ERadio::syncChecked);
    connect(ETheme::instance(), &ETheme::changed, this, QOverload<>::of(&QWidget::update));
    refreshLabel();
    registerRadioAccessible(this, m_text);
}
void ECheckBox::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    auto labelFont = font();
    labelFont.setPixelSize(EControlStyle::fontSize(int(size)));
    setFont(labelFont);
    updateGeometry();
    update();
}
void ERadio::setSize(ESize size)
{
    const QPointer<ERadio> guard(this);
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    if (!guard)
        return;
    m_size         = size;
    auto labelFont = font();
    labelFont.setPixelSize(EControlStyle::fontSize(int(size)));
    setFont(labelFont);
    if (!guard)
        return;
    updateGeometry();
    if (guard)
        update();
}
QSize ECheckBox::sizeHint() const
{
    m_label->setText(text());
    m_label->setFont(font());
    return QSize(m_label->sizeHint().width() + EControlStyle::padding(int(m_size)) * 2 + indicatorSize() +
                     (layoutDirection() == Qt::RightToLeft ? 8 : 18),
                 EControlStyle::height(int(m_size)));
}
QSize ERadio::sizeHint() const
{
    const QPointer<const ERadio> guard(this);
    m_text->setText(text());
    if (!guard)
        return {};
    m_text->setFont(font());
    if (!guard)
        return {};
    const auto hint = m_text->sizeHint();
    if (!guard)
        return {};
    return QSize(hint.width() + EControlStyle::padding(int(m_size)) * 2 + indicatorSize() +
                     (layoutDirection() == Qt::RightToLeft ? 8 : 18),
                 EControlStyle::height(int(m_size)));
}
void ECheckBox::setBorderVisible(bool visible)
{
    m_borderVisible = visible;
    update();
}
void ERadio::setBorderVisible(bool visible)
{
    m_borderVisible = visible;
    update();
}
void ECheckBox::setStyleType(EStyle style)
{
    m_style = style;
    update();
}
void ERadio::setStyleType(EStyle style)
{
    m_style = style;
    update();
}
bool ECheckBox::hitButton(const QPoint &point) const
{
    return rect().contains(point);
}
bool ERadio::hitButton(const QPoint &point) const
{
    return rect().contains(point);
}
void ECheckBox::paintEvent(QPaintEvent *)
{
    refreshLabel();
    const bool checked = isChecked();
    const bool enabled = isEnabled();
    const auto colors = EControlStyle::colors(checked && enabled ? int(m_style) : 0,
                                               true, false, checked, false, enabled, m_color);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    if (m_borderVisible)
        EControlStyle::drawSurface(painter, rect(), 0, QColor(Qt::transparent), colors.border);
    if (!dynamic_cast<CheckBoxOverflowEffect *>(graphicsEffect()) || !graphicsEffect()->isEnabled())
        drawCheckBoxIndicator(painter, this, m_markOpacity);
}
void ECheckBox::animateMark()
{
    const qreal target = int(m_checkState) > 0 ? 1. : 0.;
    if (!testAttribute(Qt::WA_WState_Created))
    {
        m_markAnimation->stop();
        m_markOpacity = target;
        m_markAnimation->setStartValue(target);
        m_markAnimation->setEndValue(target);
        m_markAnimation->setCurrentTime(m_markAnimation->duration());
        return;
    }
    if (m_markAnimation->state() != QAbstractAnimation::Stopped && m_markAnimation->endValue().toReal() == target ||
        m_markOpacity == target)
        return;
    m_markAnimation->stop();
    m_markAnimation->setStartValue(m_markOpacity);
    m_markAnimation->setEndValue(target);
    m_markAnimation->start();
}
void ECheckBox::refreshLabel()
{
    if (!m_label)
        return;
    m_label->setText(text());
    m_label->setFont(font());
    const int padding = EControlStyle::padding(int(m_size));
    const int left = layoutDirection() == Qt::RightToLeft ? 0 : indicatorSize() + 8;
    const int right = layoutDirection() == Qt::RightToLeft ? indicatorSize() + 8 : 10;
    const auto hint = m_label->sizeHint();
    const int labelWidth = qMax(hint.width(), qMax(0, width() - padding * 2 - left - right));
    const int labelHeight = qMax(hint.height(), height());
    const qreal y = (height() - labelHeight) / 2.;
    m_label->setGeometry(padding + left, qFloor(y), labelWidth, labelHeight);
    m_label->setProperty("euiTextOffsetY", y - qFloor(y));
    m_label->setColor(EControlStyle::colors(isChecked() && isEnabled() ? int(m_style) : 0,
                                           true, true, isChecked(), false, isEnabled(), m_color).text);
    refreshCheckBoxOverflow(this);
}
bool ECheckBox::event(QEvent *event)
{
    const QPointer<ECheckBox> guard(this);
    const bool result = QCheckBox::event(event);
    if (guard && m_label && (event->type() == QEvent::Resize || event->type() == QEvent::FontChange ||
                             event->type() == QEvent::LayoutDirectionChange || event->type() == QEvent::EnabledChange))
        refreshLabel();
    if (guard && (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave))
        update();
    return result;
}
void ECheckBox::mouseMoveEvent(QMouseEvent *event)
{
    const QPointer<ECheckBox> guard(this);
    const bool blocked = blockSignals(true);
    QCheckBox::mouseMoveEvent(event);
    if (guard)
        blockSignals(blocked);
}
void ECheckBox::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && !hitButton(event->pos()))
    {
        setDown(false);
        event->accept();
        emit canceled();
    }
    else
        QCheckBox::mouseReleaseEvent(event);
}
void ERadio::animateMark()
{
    const QPointer<ERadio> guard(this);
    const qreal target = isChecked() ? 1. : 0.;
    if (!testAttribute(Qt::WA_WState_Created))
    {
        m_markAnimation->stop();
        if (!guard)
            return;
        m_markOpacity = target;
        m_markAnimation->setStartValue(target);
        if (!guard)
            return;
        m_markAnimation->setEndValue(target);
        if (guard)
            m_markAnimation->setCurrentTime(m_markAnimation->duration());
        return;
    }
    if ((m_markAnimation->state() != QAbstractAnimation::Stopped && m_markAnimation->endValue().toReal() == target) ||
        m_markOpacity == target)
        return;
    m_markAnimation->stop();
    if (!guard)
        return;
    m_markAnimation->setStartValue(m_markOpacity);
    if (!guard)
        return;
    m_markAnimation->setEndValue(target);
    if (guard)
        m_markAnimation->start();
}
void ERadio::refreshLabel()
{
    if (!m_text)
        return;
    const QPointer<ERadio> guard(this);
    m_text->setText(text());
    if (!guard)
        return;
    m_text->setFont(font());
    if (!guard)
        return;
    const int padding     = EControlStyle::padding(int(m_size));
    const int left        = layoutDirection() == Qt::RightToLeft ? 0 : indicatorSize() + 8;
    const int right       = layoutDirection() == Qt::RightToLeft ? indicatorSize() + 8 : 10;
    const auto hint       = m_text->sizeHint();
    const int available   = width() - padding * 2 - left - right;
    const int labelWidth  = qMax(hint.width(), available);
    const int labelHeight = qMax(hint.height(), height());
    const qreal x         = padding + left + (available - labelWidth) / 2.;
    const qreal y         = (height() - labelHeight) / 2.;
    m_text->setGeometry(qFloor(x), qFloor(y), labelWidth, labelHeight);
    if (!guard)
        return;
    m_text->setProperty("euiTextOffsetX", x - qFloor(x));
    if (!guard)
        return;
    m_text->setProperty("euiTextOffsetY", y - qFloor(y));
    if (!guard)
        return;
    m_text->setColor(
        EControlStyle::colors(
            isChecked() && isEnabled() ? int(m_style) : 0, true, true, isChecked(), false, isEnabled(), m_color)
            .text);
    if (guard)
        refreshRadioOverflow(this);
}
bool ERadio::event(QEvent *event)
{
    const QPointer<ERadio> guard(this);
    const bool result = QRadioButton::event(event);
    if (guard && m_text &&
        (event->type() == QEvent::Resize || event->type() == QEvent::FontChange ||
         event->type() == QEvent::LayoutDirectionChange || event->type() == QEvent::EnabledChange))
        refreshLabel();
    if (guard && (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave))
        update();
    return result;
}
void ERadio::mouseMoveEvent(QMouseEvent *event)
{
    const QPointer<ERadio> guard(this);
    const bool blocked = blockSignals(true);
    QRadioButton::mouseMoveEvent(event);
    if (guard)
        blockSignals(blocked);
}
void ERadio::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && !rect().contains(event->pos()))
    {
        setDown(false);
        event->accept();
        emit canceled();
    }
    else
        QRadioButton::mouseReleaseEvent(event);
}
void ERadio::paintEvent(QPaintEvent *)
{
    const QPointer<ERadio> guard(this);
    refreshLabel();
    if (!guard)
        return;
    const auto colors = EControlStyle::colors(
        isChecked() && isEnabled() ? int(m_style) : 0, true, false, isChecked(), false, isEnabled(), m_color);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    if (m_borderVisible)
        EControlStyle::drawSurface(painter, rect(), 0, QColor(Qt::transparent), colors.border);
    if (!dynamic_cast<RadioOverflowEffect *>(graphicsEffect()) || !graphicsEffect()->isEnabled())
        drawRadioIndicator(painter, this, m_markOpacity);
}
ECheckBoxButton::ECheckBoxButton(QWidget *parent) : EButton(parent)
{
    qRegisterMetaType<ESize>("ESize");
    qRegisterMetaType<EStyle>("EStyle");
    m_label = new EText(this);
    setCheckable(true);
    m_label->setObjectName("checkBoxButtonLabel");
    m_label->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_label->setAlignment(Qt::AlignCenter);
    connect(this,
            &QAbstractButton::toggled,
            this,
            [this](bool checked)
            {
                if (m_syncing)
                    return;
                const QPointer<ECheckBoxButton> guard(this);
                m_syncing = true;
                setValue(checked ? m_trueValue : m_falseValue);
                if (guard)
                    m_syncing = false;
            });
    connect(this, &QAbstractButton::toggled, this, &ECheckBoxButton::checkedChanged);
    connect(this, &ECheckBoxButton::stateChanged, this, &ECheckBoxButton::checkStateNotify);
    refreshLabel();
    refreshCheckBoxOverflow(this);
}
QSize ECheckBoxButton::sizeHint() const
{
    m_label->setText(text());
    m_label->setFont(font());
    return QSize(m_label->sizeHint().width() + EControlStyle::padding(int(controlSize())) * 2,
                 EControlStyle::height(int(controlSize())));
}
void ECheckBoxButton::refreshLabel()
{
    if (!m_label)
        return;
    m_label->setText(text());
    m_label->setFont(font());
    const auto hint = m_label->sizeHint();
    const int labelWidth = qMax(hint.width(), width());
    const int labelHeight = qMax(hint.height(), height());
    const qreal x = (width() - labelWidth) / 2.;
    const qreal y = (height() - labelHeight) / 2.;
    m_label->setGeometry(qFloor(x), qFloor(y), labelWidth, labelHeight);
    m_label->setProperty("euiTextOffsetX", x - qFloor(x));
    m_label->setProperty("euiTextOffsetY", y - qFloor(y));
    const auto label = EControlStyle::colors(underMouse() ? int(styleType()) : 0,
                                             true, true, underMouse(), isDown(), isEnabled(),
                                             underMouse() ? color() : QColor());
    m_label->setColor(isChecked() && isEnabled() ? QColor(Qt::white) : label.text);
    refreshCheckBoxOverflow(this);
}
bool ECheckBoxButton::event(QEvent *event)
{
    const QPointer<ECheckBoxButton> guard(this);
    const bool result = EButton::event(event);
    if (guard && m_label && (event->type() == QEvent::Resize || event->type() == QEvent::FontChange ||
                             event->type() == QEvent::EnabledChange))
        refreshLabel();
    return result;
}
void ECheckBoxButton::mouseMoveEvent(QMouseEvent *event)
{
    const QPointer<ECheckBoxButton> guard(this);
    const bool blocked = blockSignals(true);
    EButton::mouseMoveEvent(event);
    if (guard)
        blockSignals(blocked);
}
void ECheckBoxButton::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && !rect().contains(event->pos()))
    {
        setDown(false);
        event->accept();
        emit canceled();
    }
    else
        EButton::mouseReleaseEvent(event);
}
void ECheckBoxButton::setRadius(int radius)
{
    m_radius = qMax(0, radius);
    update();
}
void ECheckBoxButton::setBorderWidth(int width)
{
    m_borderWidth = qMax(0, width);
    update();
}
void ECheckBoxButton::paintEvent(QPaintEvent *)
{
    refreshLabel();
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const auto surface = EControlStyle::colors(int(styleType()), true, false, isChecked(), false, isEnabled(), color());
    EControlStyle::drawSurface(painter,
                               rect(),
                               m_radius,
                               isChecked() ? surface.border : QColor(Qt::transparent),
                               surface.border,
                               m_borderWidth);
}
ERadioButton::ERadioButton(QWidget *parent) : ECheckBoxButton(parent)
{
    disconnect(this, &QAbstractButton::toggled, this, nullptr);
    setAutoExclusive(true);
    setColor(Qt::transparent);
    connect(this, &QAbstractButton::toggled, this, &ERadioButton::updateModel);
    connect(this, &QAbstractButton::toggled, this, &ECheckBoxButton::checkedChanged);
    connect(this, &QAbstractButton::toggled, this, &ERadioButton::checkedChanged);
    connect(this, &ERadioButton::effectiveValueChanged, this, &ERadioButton::syncChecked);
    registerRadioAccessible(this, findChild<QWidget *>("checkBoxButtonLabel"));
}
ESwitch::ESwitch(QWidget *parent) : QCheckBox(parent)
{
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    QEasingCurve curve(QEasingCurve::BezierSpline);
    curve.addCubicBezierSegment(QPointF(.645, .045), QPointF(.355, 1), QPointF(1, 1));
    for (auto *animation : {&m_animation, &m_iconAnimation, &m_trackAnimation})
    {
        animation->setDuration(300);
        animation->setEasingCurve(curve);
    }
    connect(&m_iconAnimation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_iconColor = value.value<QColor>();
                update();
            });
    connect(&m_trackAnimation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_trackColor = value.value<QColor>();
                update();
            });
    connect(&m_animation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_position = value.toReal();
                update();
            });
    connect(this, &QCheckBox::pressed, this, [this] { m_pressRevision = m_guardRevision; });
    connect(this, &QCheckBox::released, this, [this] { m_pressRevision = -1; });
    connect(this, &QCheckBox::toggled, this, &ESwitch::syncChecked);
    connect(ETheme::instance(), &ETheme::changed, this, [this] { refreshColors(); });
    m_spinner = new ELoading(this);
    m_spinner->setObjectName("switchLoading");
    m_spinner->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_spinner->setRunning(false);
    m_spinner->hide();
    refreshColors();
}
int ESwitch::duration() const
{
    return m_animation.duration();
}
void ESwitch::setDuration(int duration)
{
    for (auto *animation : {&m_animation, &m_iconAnimation, &m_trackAnimation})
        animation->setDuration(qMax(0, duration));
}
bool ESwitch::loading() const
{
    return m_loading;
}
void ESwitch::setLoading(bool loading)
{
    if (!loading)
        m_pending = false;
    m_loading = loading;
    m_spinner->setRunning(loading);
    m_spinner->setVisible(loading);
    update();
}
QVariant ESwitch::value() const
{
    return isChecked() ? m_activeValue : m_inactiveValue;
}
void ESwitch::setValue(const QVariant &value)
{
    setChecked(sameSwitchValue(value, m_activeValue) ||
               (!sameSwitchValue(value, m_inactiveValue) && value == m_activeValue));
}
void ESwitch::setActiveValue(const QVariant &value)
{
    if (sameSwitchValue(m_activeValue, value))
        return;
    cancelGuard();
    m_activeValue = value;
    if (isChecked())
        emit valueChanged(this->value());
}
void ESwitch::setInactiveValue(const QVariant &value)
{
    if (sameSwitchValue(m_inactiveValue, value))
        return;
    cancelGuard();
    m_inactiveValue = value;
    if (!isChecked())
        emit valueChanged(this->value());
}
void ESwitch::setActiveText(const QString &text)
{
    m_labeled    = true;
    m_activeText = text;
    refreshText();
}
void ESwitch::setInactiveText(const QString &text)
{
    m_labeled      = true;
    m_inactiveText = text;
    refreshText();
}
void ESwitch::refreshText()
{
    if (m_labeled)
        setText(isChecked() ? m_activeText : m_inactiveText);
    updateGeometry();
    update();
}
void ESwitch::setActiveIcon(int source)
{
    m_activeIcon = source;
    update();
}
void ESwitch::setInactiveIcon(int source)
{
    m_inactiveIcon = source;
    update();
}
void ESwitch::checkStateSet()
{
    QCheckBox::checkStateSet();
    if (signalsBlocked())
        syncChecked(isChecked());
}
void ESwitch::syncChecked(bool checked)
{
    if (m_checked == checked)
        return;
    m_checked = checked;
    cancelGuard();
    refreshColors();
    m_animation.stop();
    if (isVisible())
    {
        m_animation.setStartValue(m_position);
        m_animation.setEndValue(checked ? 1. : 0.);
        m_animation.start();
    }
    else
    {
        m_position = checked ? 1 : 0;
        update();
    }
    refreshText();
    if (!sameSwitchValue(m_activeValue, m_inactiveValue))
        emit valueChanged(value());
}
void ESwitch::cancelGuard()
{
    ++m_guardRevision;
    if (m_pending)
        setLoading(false);
}
void ESwitch::setBeforeChange(std::function<bool()> guard)
{
    cancelGuard();
    m_guard      = std::move(guard);
    m_asyncGuard = {};
}
void ESwitch::setAsyncBeforeChange(std::function<void(std::function<void(bool)>)> guard)
{
    cancelGuard();
    m_asyncGuard = std::move(guard);
    m_guard      = {};
}
void ESwitch::nextCheckState()
{
    if (!isEnabled() || m_loading || (m_pressRevision >= 0 && m_pressRevision != m_guardRevision))
        return;
    const int revision = ++m_guardRevision;
    const bool checked = !isChecked();
    const QPointer<ESwitch> self(this);
    const auto reject = [self, revision](const QString &reason)
    {
        if (self && revision == self->m_guardRevision)
        {
            self->setLoading(false);
            emit self->changeRejected(reason);
        }
    };
    try
    {
        if (m_asyncGuard)
        {
            m_pending = true;
            setLoading(true);
            const auto resolve = [self, revision, checked](bool allowed)
            {
                if (!self)
                    return;

                const auto apply = [self, revision, checked, allowed]
                {
                    if (!self || revision != self->m_guardRevision || !self->m_pending || !self->isEnabled())
                        return;

                    self->setLoading(false);
                    if (allowed)
                        self->setChecked(checked);
                };
                QTimer::singleShot(0, self, apply);
            };
            m_asyncGuard(resolve);
        }
        else if ((!m_guard || m_guard()) && self && revision == m_guardRevision && isEnabled())
            setChecked(checked);
    }
    catch (const std::exception &error)
    {
        reject(QString::fromUtf8(error.what()));
    }
    catch (...)
    {
        reject(tr("Unable to change the switch"));
    }
}
void ESwitch::changeEvent(QEvent *event)
{
    QCheckBox::changeEvent(event);
    if (event->type() == QEvent::EnabledChange)
    {
        if (!isEnabled())
        {
            ++m_guardRevision;
            setLoading(false);
        }
        refreshColors();
    }
}
QSize ESwitch::sizeHint() const
{
    const int height = EControlStyle::switchHeight(int(m_size));
    const int labelWidth =
        text().isEmpty() ? 0 : QFontMetrics(EControlStyle::font(int(m_size))).horizontalAdvance(text()) + 8;
    return QSize(height * 2 + labelWidth,
                 text().isEmpty()
                     ? height
                     : qMax(height, EControlStyle::textSize(text(), EControlStyle::font(int(m_size))).height()));
}
void ESwitch::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    updateGeometry();
    update();
}
void ESwitch::setActiveColor(const QColor &color)
{
    m_activeColor = color;
    refreshColors();
}
void ESwitch::setInactiveColor(const QColor &color)
{
    m_inactiveColor = color;
    refreshColors();
}
void ESwitch::refreshColors()
{
    const QColor active   = m_activeColor.isValid() ? m_activeColor : ETheme::instance()->primary();
    const QColor inactive = m_inactiveColor.isValid() ? m_inactiveColor : EControlStyle::tokens().border;
    const QColor icon     = isChecked() ? active : inactive;
    const QColor track    = EControlStyle::colors(0, false, false, false, false, isEnabled(), icon).background;
    const auto transition = [this](QVariantAnimation &animation, QColor &current, const QColor &target)
    {
        if (animation.state() == QAbstractAnimation::Running && animation.endValue().value<QColor>() == target)
            return;
        const QColor previous = current;
        animation.stop();
        if (previous == target)
            return;
        if (isVisible() && previous.isValid() && animation.duration() > 0)
        {
            animation.setStartValue(previous);
            animation.setEndValue(target);
            animation.start();
        }
        else
            current = target;
    };
    transition(m_iconAnimation, m_iconColor, icon);
    transition(m_trackAnimation, m_trackColor, track);
    update();
}
qreal ESwitch::visualPosition() const
{
    return m_position;
}
bool ESwitch::hitButton(const QPoint &point) const
{
    return rect().contains(point);
}
void ESwitch::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (text().isEmpty() || !isVisibleTo(host))
        return;
    const QWidget *child = this;
    while (child->parentWidget() != host && qobject_cast<const EContainer *>(child->parentWidget()))
        child = child->parentWidget();
    if (child->parentWidget() != host)
        return;
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    painter.translate(mapTo(host, QPoint()));
    painter.setFont(EControlStyle::font(int(m_size)));
    painter.setPen(isEnabled() ? EControlStyle::tokens().textRegular : EControlStyle::tokens().textDisabled);
    const int trackWidth = EControlStyle::switchHeight(int(m_size)) * 2;
    EControlStyle::drawText(
        painter, QRect(trackWidth + 8, 0, width() - trackWidth - 8, height()), Qt::AlignVCenter, text());
    painter.restore();
}
void ESwitch::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    const int trackHeight = text().isEmpty() ? height() : EControlStyle::switchHeight(int(m_size));
    const int trackWidth  = text().isEmpty() ? width() : trackHeight * 2;
    painter.setBrush(m_trackColor);
    const qreal top = qRound((height() - trackHeight) / 2.);
    painter.drawRoundedRect(QRectF(0, top, trackWidth, trackHeight), trackHeight / 2., trackHeight / 2.);
    painter.setBrush(Qt::white);
    const QRectF thumb(2 + m_position * (trackWidth - trackHeight), top + 2, trackHeight - 4, trackHeight - 4);
    painter.drawEllipse(thumb);
    m_spinner->setGeometry(thumb.adjusted(2, 2, -2, -2).toRect());
    if (!m_loading)
        EControlStyle::drawIcon(
            painter, thumb, isChecked() ? m_activeIcon : m_inactiveIcon, m_iconColor, qMax(0, trackHeight - 8));
    painter.setFont(EControlStyle::font(int(m_size)));
    painter.setPen(isEnabled() ? EControlStyle::tokens().textRegular : EControlStyle::tokens().textDisabled);
    EControlStyle::drawText(
        painter, QRect(trackWidth + 8, 0, width() - trackWidth - 8, height()), Qt::AlignVCenter, text());
}
namespace
{
class ThemeTransitionLayer : public QWidget
{
public:
    ThemeTransitionLayer(QWidget *window,
                         const QPixmap &oldImage,
                         const QPixmap &newImage,
                         const QPoint &origin,
                         const QRect &toggle,
                         bool dark,
                         int duration)
        : QWidget(window), m_dark(dark), m_toggle(toggle), m_origin(origin), m_newImage(newImage), m_oldImage(oldImage)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setAttribute(Qt::WA_NoSystemBackground);
        setObjectName("themeTransitionLayer");
        setGeometry(window->rect());
        m_animation.setDuration(duration);
        m_animation.setStartValue(0.);
        m_animation.setEndValue(1.);
        m_animation.setEasingCurve(dark ? QEasingCurve::InCubic : QEasingCurve::OutCubic);
        connect(&m_animation,
                &QVariantAnimation::valueChanged,
                this,
                [this](const QVariant &value)
                {
                    m_progress = value.toReal();
                    update();
                });
        connect(&m_animation, &QVariantAnimation::finished, this, &QObject::deleteLater);
        show();
        raise();
        m_animation.start();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        QPainterPath content;
        content.addRect(rect());
        QPainterPath toggle;
        toggle.addRoundedRect(m_toggle, m_toggle.height() / 2., m_toggle.height() / 2.);
        content = content.subtracted(toggle);
        painter.setClipPath(content);
        painter.drawPixmap(0, 0, m_newImage);
        const qreal maximum =
            std::hypot(qMax(m_origin.x(), width() - m_origin.x()), qMax(m_origin.y(), height() - m_origin.y()));
        const qreal radius = maximum * (m_dark ? 1 - m_progress : m_progress);
        QPainterPath circle;
        circle.addEllipse(m_origin, radius, radius);
        painter.setClipPath(m_dark ? circle : content.subtracted(circle), Qt::IntersectClip);
        painter.drawPixmap(0, 0, m_oldImage);
    }

private:
    bool m_dark;
    QRect m_toggle;
    QPoint m_origin;
    QPixmap m_newImage;
    QPixmap m_oldImage;
    qreal m_progress = 0;
    QVariantAnimation m_animation;
};
}
EThemeSwitch::EThemeSwitch(QWidget *parent) : ESwitch(parent)
{
    setChecked(ETheme::instance()->dark());
    setAccessibleName(EConfigProvider::textFor(this, "DarkTheme"));
    connect(this, &QCheckBox::toggled, ETheme::instance(), &ETheme::setDark);
    connect(ETheme::instance(), &ETheme::changed, this, [this] { setChecked(ETheme::instance()->dark()); });
}
int EThemeSwitch::transitionDuration() const
{
    return m_transitionDuration;
}
void EThemeSwitch::setTransitionDuration(int duration)
{
    m_transitionDuration = qMax(0, duration);
}
void EThemeSwitch::nextCheckState()
{
    if (!isEnabled() || loading())
        return;
    auto *root = window();
    const QPointer<EThemeSwitch> self(this);
    const bool before = ETheme::instance()->dark();
    if (auto *old = root->findChild<QWidget *>("themeTransitionLayer"))
        delete old;
    const bool animate     = m_transitionDuration > 0 && root->isVisible();
    const QPixmap previous = animate ? root->grab() : QPixmap();
    emit themeChangeRequested();
    ESwitch::nextCheckState();
    if (!self || !animate || before == ETheme::instance()->dark())
        return;
    const QPoint position = mapTo(root, QPoint());
    const QRect toggle(position, size());
    const QPixmap current = root->grab();
    m_transitionLayer     = new ThemeTransitionLayer(
        root, previous, current, toggle.center(), toggle, ETheme::instance()->dark(), m_transitionDuration);
}
void EThemeSwitch::setDarkIconColor(const QColor &color)
{
    m_darkIconColor = color;
    update();
}
void EThemeSwitch::setDarkThumbColor(const QColor &color)
{
    m_darkThumbColor = color;
    update();
}
void EThemeSwitch::setDarkTrackColor(const QColor &color)
{
    m_darkTrackColor = color;
    update();
}
void EThemeSwitch::setDarkBorderColor(const QColor &color)
{
    m_darkBorderColor = color;
    update();
}
void EThemeSwitch::setLightIconColor(const QColor &color)
{
    m_lightIconColor = color;
    update();
}
void EThemeSwitch::setLightThumbColor(const QColor &color)
{
    m_lightThumbColor = color;
    update();
}
void EThemeSwitch::setLightTrackColor(const QColor &color)
{
    m_lightTrackColor = color;
    update();
}
void EThemeSwitch::setLightBorderColor(const QColor &color)
{
    m_lightBorderColor = color;
    update();
}
QSize EThemeSwitch::sizeHint() const
{
    return QSize(40, 20);
}
void EThemeSwitch::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setOpacity(isEnabled() ? 1 : .55);
    const bool dark         = ETheme::instance()->dark();
    const QColor border     = dark ? m_darkBorderColor.isValid() ? m_darkBorderColor : QColor("#4c4d4f")
                              : m_lightBorderColor.isValid() ? m_lightBorderColor
                                                             : QColor("#dcdfe6");
    const QColor track      = dark ? m_darkTrackColor.isValid() ? m_darkTrackColor : QColor("#303133")
                              : m_lightTrackColor.isValid() ? m_lightTrackColor
                                                            : QColor("#f5f7fa");
    const QColor thumbColor = dark ? m_darkThumbColor.isValid() ? m_darkThumbColor : QColor("#141414")
                              : m_lightThumbColor.isValid() ? m_lightThumbColor
                                                            : QColor("#ffffff");
    EControlStyle::drawSurface(painter, rect(), height() / 2., track, border);
    const int diameter = qMax(0, qMin(height() - 4, width() - 4));
    const QRectF thumb(2 + visualPosition() * (width() - diameter - 4), (height() - diameter) / 2., diameter, diameter);
    EControlStyle::drawSurface(painter, thumb, diameter / 2., thumbColor, border);
    const QColor lightIcon = m_lightIconColor.isValid() ? m_lightIconColor : EControlStyle::seed(int(EStyle::Warning));
    const QColor darkIcon  = m_darkIconColor.isValid() ? m_darkIconColor : QColor(Qt::white);
    painter.translate(property("euiTextOffsetX").toDouble(), property("euiTextOffsetY").toDouble());
    painter.save();
    painter.translate(thumb.center());
    painter.rotate(visualPosition() * 90);
    painter.setOpacity((isEnabled() ? 1 : .55) * (1 - visualPosition()));
    painter.scale(1 - visualPosition() * .35, 1 - visualPosition() * .35);
    EControlStyle::drawIcon(painter,
                            QRectF(-diameter / 2., -diameter / 2., diameter, diameter),
                            int(EIcons::IconType::SUN),
                            lightIcon,
                            qMax(0, diameter - 6));
    painter.restore();
    painter.translate(thumb.center());
    painter.rotate(-90 + visualPosition() * 90);
    painter.setOpacity((isEnabled() ? 1 : .55) * visualPosition());
    painter.scale(.65 + visualPosition() * .35, .65 + visualPosition() * .35);
    EControlStyle::drawIcon(painter,
                            QRectF(-diameter / 2., -diameter / 2., diameter, diameter),
                            int(EIcons::IconType::MOON),
                            darkIcon,
                            qMax(0, diameter - 6));
}
EAutocomplete::EAutocomplete(QWidget *parent)
    : EInput(parent), m_popup(new QListWidget(this)),
      m_popupFrame(new QFrame(this, Qt::ToolTip | Qt::FramelessWindowHint | Qt::WindowDoesNotAcceptFocus))
{
    m_popupFrame->setObjectName("autocompletePopup");
    m_popupFrame->setAttribute(Qt::WA_TranslucentBackground);
    m_popupFrame->setAttribute(Qt::WA_ShowWithoutActivating);
    auto *box = new QVBoxLayout(m_popupFrame);
    box->setContentsMargins(1, 6, 1, 6);
    box->setSpacing(0);
    m_popup->setParent(m_popupFrame);
    m_popup->setFrameShape(QFrame::NoFrame);
    box->addWidget(m_popup);
    qApp->installEventFilter(this);
    connect(ETheme::instance(), &ETheme::changed, this, &EAutocomplete::refreshSuggestions);
    m_popup->setFocusPolicy(Qt::NoFocus);
    m_popup->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_popupFrame->hide();
    m_popup->installEventFilter(this);
    m_fetchTimer.setSingleShot(true);
    m_fetchTimer.setInterval(300);
    connect(&m_fetchTimer, &QTimer::timeout, this, [this] { getData(text()); });
    connect(this,
            &QLineEdit::textChanged,
            this,
            [this]
            {
                if (m_selecting)
                    return;
                ++m_revision;
                if (m_fetch)
                    m_fetchTimer.start();
                else
                    refreshSuggestions();
            });
    connect(this, &QLineEdit::textEdited, this, [this] { open(); });
    connect(m_popup, &QListWidget::itemClicked, this, [this](QListWidgetItem *item) { choose(m_popup->row(item)); });
}
void EAutocomplete::setSuggestions(const QStringList &suggestions)
{
    QVariantList model;
    for (const auto &suggestion : suggestions)
        model.append(suggestion);
    setModel(model);
}
void EAutocomplete::setModel(const QVariantList &model)
{
    ++m_revision;
    m_model = model;
    refreshSuggestions();
}
void EAutocomplete::setTextRole(const QString &role)
{
    m_textRole = role;
    refreshSuggestions();
}
void EAutocomplete::setDebounce(int milliseconds)
{
    m_fetchTimer.setInterval(qMax(0, milliseconds));
}
void EAutocomplete::setTriggerOnFocus(bool trigger)
{
    m_triggerOnFocus = trigger;
}
void EAutocomplete::setLoopNavigation(bool enabled)
{
    m_loopNavigation = enabled;
}
void EAutocomplete::setHighlightFirstItem(bool enabled)
{
    m_highlightFirst = enabled;
    refreshSuggestions();
}
void EAutocomplete::setSelectWhenUnmatched(bool enabled)
{
    m_selectUnmatched = enabled;
}
void EAutocomplete::setFetchSuggestions(
    std::function<void(const QString &, std::function<void(const QVariantList &)>)> fetch)
{
    close();
    m_fetch = std::move(fetch);
    refreshSuggestions();
}
bool EAutocomplete::loading() const
{
    return m_loading;
}
int EAutocomplete::highlightedIndex() const
{
    return m_popup->currentRow();
}
QVariantList EAutocomplete::suggestions() const
{
    return m_items;
}
void EAutocomplete::close()
{
    ++m_revision;
    m_fetchTimer.stop();
    m_popupFrame->hide();
    if (m_loading)
    {
        m_loading = false;
        refreshSuggestions();
        emit loadingChanged(false);
    }
}
void EAutocomplete::open()
{
    if (!isEnabled() || isReadOnly() || !isVisible())
        return;
    refreshSuggestions();
    if (m_popup->count() || m_loading && m_loadingWidget && !m_hideLoading)
    {
        arrangePopup();
        m_popupFrame->show();
        m_popupFrame->raise();
    }
}
void EAutocomplete::refreshSuggestions()
{
    m_items.clear();
    m_popup->clear();
    if (m_loading)
    {
        if (!m_hideLoading && !m_loadingWidget)
        {
            auto *item = new QListWidgetItem(EConfigProvider::textFor(this, "Loading3"), m_popup);
            item->setFlags(Qt::NoItemFlags);
        }
    }
    else
    {
        for (const auto &value : m_model)
        {
            const auto map    = value.toMap();
            const bool object = value.userType() == QMetaType::QVariantMap;
            if (!value.isValid() || object && (map.value("disabled").toBool() || !map.contains(m_textRole)))
                continue;
            const QString label = object ? map.value(m_textRole).toString() : value.toString();
            if (!m_fetch && !label.contains(text(), Qt::CaseInsensitive))
                continue;
            m_items.append(value);
            auto *item = new QListWidgetItem(label, m_popup);
            item->setData(Qt::UserRole, value);
        }
        m_popup->setCurrentRow(m_highlightFirst && !m_items.isEmpty() ? 0 : -1);
    }
    m_popup->setVisible(!m_loading || !m_loadingWidget && !m_hideLoading);
    if (m_loadingWidget)
        m_loadingWidget->setVisible(m_loading && !m_hideLoading);
    m_popupFrame->setStyleSheet(
        QString("QListWidget { background:transparent;border:0;outline:0; } QListWidget::item { padding:6px 20px; } "
                "QListWidget::item:selected { color:%1;background:%2; }")
            .arg(ETheme::instance()->primary().name(), EControlStyle::tokens().surfaceHover.name()));
    arrangePopup();
    if (!m_popup->count() && !(m_loading && m_loadingWidget && !m_hideLoading))
        m_popupFrame->hide();
}
bool EAutocomplete::getData(const QString &query)
{
    m_fetchTimer.stop();
    if (!m_fetch)
        return false;
    const quint64 revision = ++m_revision;
    if (!m_loading)
    {
        m_loading = true;
        emit loadingChanged(true);
    }
    open();
    QPointer<EAutocomplete> guard(this);
    auto completed = std::make_shared<bool>(false);
    auto done      = [guard, revision, completed](const QVariantList &items)
    {
        if (!guard)
            return;
        QMetaObject::invokeMethod(
            guard,
            [guard, revision, items, completed]
            {
                if (!guard || revision != guard->m_revision || *completed)
                    return;
                *completed       = true;
                guard->m_model   = items;
                guard->m_loading = false;
                guard->refreshSuggestions();
                emit guard->loadingChanged(false);
                if (guard->hasFocus())
                    guard->open();
            },
            Qt::QueuedConnection);
    };
    try
    {
        m_fetch(query, done);
        return true;
    }
    catch (const std::exception &error)
    {
        if (revision == m_revision)
        {
            m_loading = false;
            refreshSuggestions();
            emit loadingChanged(false);
            emit searchFailed(QString::fromUtf8(error.what()));
        }
    }
    catch (...)
    {
        if (revision == m_revision)
        {
            m_loading = false;
            refreshSuggestions();
            emit loadingChanged(false);
            emit searchFailed(tr("Suggestion search failed"));
        }
    }
    return false;
}
bool EAutocomplete::choose(int index)
{
    if (!isEnabled() || isReadOnly() || m_loading || index < 0 || index >= m_items.size())
        return false;
    const QVariant item = m_items[index];
    m_selecting         = true;
    setText(item.userType() == QMetaType::QVariantMap ? item.toMap().value(m_textRole).toString() : item.toString());
    m_selecting = false;
    close();
    emit selected(item);
    return true;
}
bool EAutocomplete::highlight(int index)
{
    if (!m_popupFrame->isVisible() || m_loading || m_items.isEmpty())
        return false;
    const int last = m_items.size() - 1;
    index          = index < 0 ? (m_loopNavigation ? last : -1) : index > last ? (m_loopNavigation ? 0 : last) : index;
    m_popup->setCurrentRow(index);
    if (index >= 0)
        m_popup->scrollToItem(m_popup->item(index));
    return true;
}
void EAutocomplete::keyPressEvent(QKeyEvent *event)
{
    const int key = event->key();
    if ((key == Qt::Key_Down || key == Qt::Key_Up) && !isReadOnly())
    {
        if (!m_popupFrame->isVisible())
            open();
        highlight(highlightedIndex() + (key == Qt::Key_Down ? 1 : -1));
        event->accept();
        return;
    }
    if (key == Qt::Key_Return || key == Qt::Key_Enter)
    {
        if (m_popupFrame->isVisible() && choose(highlightedIndex()))
            return;
        if (isEnabled() && !isReadOnly() && !m_loading && m_selectUnmatched)
        {
            close();
            emit selected(text());
            return;
        }
    }
    if (key == Qt::Key_Escape || key == Qt::Key_Tab)
        close();
    else if (m_popupFrame->isVisible() &&
             (key == Qt::Key_Home || key == Qt::Key_End || key == Qt::Key_PageUp || key == Qt::Key_PageDown))
    {
        highlight(key == Qt::Key_Home ? 0
                  : key == Qt::Key_End
                      ? m_items.size() - 1
                      : qBound(0, highlightedIndex() + (key == Qt::Key_PageUp ? -10 : 10), m_items.size() - 1));
        return;
    }
    EInput::keyPressEvent(event);
}
bool EAutocomplete::event(QEvent *event)
{
    const bool result = EInput::event(event);
    if (event->type() == QEvent::FocusIn && m_triggerOnFocus)
    {
        open();
        if (m_fetch)
            m_fetchTimer.start();
    }
    else if (event->type() == QEvent::FocusOut || event->type() == QEvent::Hide ||
             event->type() == QEvent::EnabledChange && !isEnabled())
        close();
    return result;
}
void EAutocomplete::resizeEvent(QResizeEvent *event)
{
    EInput::resizeEvent(event);
    if (m_popupFrame->isVisible())
        open();
}
void EAutocomplete::setOffset(int offset)
{
    m_offset = qMax(0, offset);
    arrangePopup();
}
void EAutocomplete::setPopupWidth(int width)
{
    m_popupWidth = qMax(0, width);
    arrangePopup();
}
void EAutocomplete::setPopupMaxHeight(int height)
{
    m_popupMaxHeight = qMax(24, height);
    arrangePopup();
}
void EAutocomplete::setFitInputWidth(bool enabled)
{
    m_fitInputWidth = enabled;
    arrangePopup();
}
void EAutocomplete::setPlacement(const QString &placement)
{
    m_placement = placement;
    arrangePopup();
}
void EAutocomplete::setShowArrow(bool visible)
{
    if (m_showArrow == visible)
        return;
    m_showArrow = visible;
    arrangePopup();
}
void EAutocomplete::setHideLoading(bool hidden)
{
    m_hideLoading = hidden;
    refreshSuggestions();
}
void EAutocomplete::setOptionDelegate(QAbstractItemDelegate *delegate)
{
    if (delegate)
    {
        m_popup->setItemDelegate(delegate);
        refreshSuggestions();
    }
}
void EAutocomplete::setPopupSlot(QPointer<QWidget> &slot, QWidget *widget)
{
    if (slot == widget || widget == this || widget && widget->isAncestorOf(this))
        return;
    if (slot)
    {
        m_popupFrame->layout()->removeWidget(slot);
        slot->hide();
        slot->setParent(nullptr);
    }
    slot = widget;
    if (widget)
    {
        widget->setParent(m_popupFrame);
        auto *box = qobject_cast<QVBoxLayout *>(m_popupFrame->layout());
        box->insertWidget(&slot == &m_header ? 0 : box->count(), widget);
        widget->show();
    }
    refreshSuggestions();
}
void EAutocomplete::setHeaderWidget(QWidget *widget)
{
    setPopupSlot(m_header, widget);
}
void EAutocomplete::setFooterWidget(QWidget *widget)
{
    setPopupSlot(m_footer, widget);
}
void EAutocomplete::setLoadingWidget(QWidget *widget)
{
    setPopupSlot(m_loadingWidget, widget);
}
void EAutocomplete::arrangePopup()
{
    int contentHeight = 0;
    for (int row = 0; row < m_popup->count() && contentHeight < m_popupMaxHeight; ++row)
        contentHeight += qMax(24, m_popup->sizeHintForRow(row));
    m_popup->setFixedHeight(qMin(m_popupMaxHeight, contentHeight));
    int total = (m_popup->isHidden() ? 0 : m_popup->height()) + 12;
    for (auto *slot : {m_header.data(), m_footer.data(), m_loadingWidget.data()})
        if (slot && !slot->isHidden())
            total += slot->sizeHint().height();
    const int popupWidth = qMax(1, m_fitInputWidth ? width() : qMax(width(), m_popupWidth));
    const int arrow      = m_showArrow ? 6 : 0;
    const int x          = m_placement.endsWith("end")     ? width() - popupWidth
                           : m_placement.endsWith("start") ? 0
                                                           : (width() - popupWidth) / 2;
    const QPoint origin = mapToGlobal(QPoint(x, 0));
    auto *screen = QGuiApplication::screenAt(origin);
    if (!screen)
        screen = QGuiApplication::primaryScreen();
    const int bottom = origin.y() + height() + m_offset;
    const bool above = m_placement.startsWith("top") ||
                       (screen && bottom + total > screen->availableGeometry().bottom() + 1);
    m_popupFrame->setContentsMargins(0, above ? 0 : arrow, 0, above ? arrow : 0);
    m_popupFrame->resize(popupWidth, total + arrow);
    QPoint position(origin.x(), above ? origin.y() - total - m_offset : bottom - arrow);
    if (screen)
    {
        const auto area = screen->availableGeometry();
        position.setX(qBound(area.left(), position.x(), qMax(area.left(), area.right() - popupWidth + 1)));
        position.setY(qMax(area.top(), position.y()));
    }
    m_popupFrame->move(position);
}
bool EAutocomplete::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_popupFrame && event->type() == QEvent::Paint)
    {
        QPainter painter(m_popupFrame);
        const auto tokens = EControlStyle::tokens();
        const auto body   = m_popupFrame->contentsRect();
        EControlStyle::drawSurface(painter, body, 4, tokens.surface, tokens.border);
        if (m_showArrow)
        {
            painter.setRenderHint(QPainter::Antialiasing);
            painter.translate(qRound(body.width() / 2.), body.top() ? body.top() : body.bottom() + 1);
            painter.rotate(45);
            painter.fillRect(QRectF(-4, -4, 8, 8), tokens.surface);
        }
        return true;
    }
    if (event->type() == QEvent::MouseButtonPress)
    {
        auto *mouse = static_cast<QMouseEvent *>(event);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        const QPoint global = mouse->globalPosition().toPoint();
#else
        const QPoint global = mouse->globalPos();
#endif
        if (m_popupFrame->isVisible() && !m_popupFrame->frameGeometry().contains(global) &&
            !QRect(mapToGlobal(QPoint(0, 0)), size()).contains(global))
            close();
    }
    return EInput::eventFilter(object, event);
}

EInputGroup::EInputGroup(QWidget *parent) : ESpace(parent)
{
    setWrap(false);
    setSpacing(8);
}
namespace
{
thread_local const QMouseEvent *forwardedLabelEvent = nullptr;
}

class LabelOverflowEffect : public QGraphicsEffect
{
public:
    explicit LabelOverflowEffect(QWidget *owner) : QGraphicsEffect(owner)
    {
        owner->installEventFilter(this);
        syncHost();
    }
    ~LabelOverflowEffect() override
    {
        if (m_host)
            m_host->removeEventFilter(this);
    }
    void refresh()
    {
        syncHost();
        updateBoundingRect();
        update();
    }

protected:
    QRectF boundingRectFor(const QRectF &rect) const override
    {
        if (auto *label = qobject_cast<ELabel *>(parent()))
            return rect.united(label->contentBounds().translated(rect.topLeft()));
        if (auto *label = qobject_cast<EFloatLabel *>(parent()))
            return rect.united(label->contentBounds().translated(rect.topLeft()));
        return rect;
    }
    void sourceChanged(ChangeFlags flags) override
    {
        updateBoundingRect();
        QGraphicsEffect::sourceChanged(flags);
    }
    void draw(QPainter *painter) override
    {
        QPointer<QWidget> owner(qobject_cast<ELabel *>(parent()));
        if (!owner)
            owner = qobject_cast<EFloatLabel *>(parent());
        if (!owner)
            return;
        if (auto *label = qobject_cast<ELabel *>(owner))
            label->paintLabel(*painter);
        if (!owner)
            return;
        QList<QPointer<QWidget>> children;
        for (auto *child : owner->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
            children.append(child);
        for (const auto &child : children)
        {
            if (!child || child->isHidden() || child->isWindow())
                continue;
            painter->save();
            painter->translate(child->pos());
            auto *label = qobject_cast<ELabel *>(child);
            if (label && (!label->graphicsEffect() || dynamic_cast<LabelOverflowEffect *>(label->graphicsEffect())))
                label->paintLabel(*painter);
            else
                child->render(painter, QPoint(), QRegion(), QWidget::DrawChildren);
            painter->restore();
            if (!owner)
                return;
        }
    }
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        auto *owner     = qobject_cast<EFloatLabel *>(parent());
        const auto type = event->type();
        if (owner && watched == owner && (type == QEvent::Hide || type == QEvent::EnabledChange))
        {
            if (!owner->isVisible() || !owner->isEnabled())
                m_grab.clear();
            return false;
        }
        if (!owner || watched != m_host || m_forwarding || !owner->isVisible() || !owner->isEnabled())
            return false;
        if (type != QEvent::MouseMove && type != QEvent::MouseButtonPress && type != QEvent::MouseButtonRelease &&
            type != QEvent::MouseButtonDblClick)
            return false;
        auto *mouse = static_cast<QMouseEvent *>(event);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        const auto global          = mouse->globalPosition().toPoint();
        const auto forwardedGlobal = forwardedLabelEvent ? forwardedLabelEvent->globalPosition().toPoint() : QPoint();
#else
        const auto global          = mouse->globalPos();
        const auto forwardedGlobal = forwardedLabelEvent ? forwardedLabelEvent->globalPos() : QPoint();
#endif
        // QApplication copies ignored mouse events while propagating them to parents.
        if (forwardedLabelEvent &&
            (mouse == forwardedLabelEvent ||
             (mouse->type() == forwardedLabelEvent->type() && mouse->timestamp() == forwardedLabelEvent->timestamp() &&
              mouse->button() == forwardedLabelEvent->button() && mouse->buttons() == forwardedLabelEvent->buttons() &&
              global == forwardedGlobal)))
            return false;
        if (!m_grab && owner->rect().contains(owner->mapFromGlobal(global)))
            return false;
        if (m_grab && (!m_grab->isVisible() || !m_grab->isEnabled()))
            m_grab.clear();
        if (type == QEvent::MouseButtonRelease && !m_grab)
            return false;
        const auto siblings = m_host->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly);
        for (auto *sibling : siblings)
            if (auto *effect = dynamic_cast<LabelOverflowEffect *>(sibling->graphicsEffect()))
                if (effect != this && effect->m_grab && effect->m_grab->isVisible() && effect->m_grab->isEnabled())
                    return false;
        QPointer<QWidget> target(m_grab);
        if (!target)
        {
            for (int index = siblings.size() - 1; index >= 0; --index)
            {
                auto *sibling = qobject_cast<EFloatLabel *>(siblings[index]);
                if (!sibling || sibling->isHidden() || !sibling->isEnabled() ||
                    sibling->testAttribute(Qt::WA_TransparentForMouseEvents))
                    continue;
                const auto children = sibling->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly);
                for (int childIndex = children.size() - 1; childIndex >= 0; --childIndex)
                {
                    auto *child      = children[childIndex];
                    const auto local = child->mapFromGlobal(global);
                    if (!child->isHidden() && !child->isWindow() && child->isEnabled() &&
                        !child->testAttribute(Qt::WA_TransparentForMouseEvents) && child->rect().contains(local))
                    {
                        if (sibling != owner)
                            return false;
                        target = child->childAt(local) ? child->childAt(local) : child;
                        break;
                    }
                }
                if (target)
                    break;
            }
        }
        if (!target)
            return false;
        const QPointer<LabelOverflowEffect> guard(this);
        m_forwarding = true;
        if (type == QEvent::MouseButtonPress || type == QEvent::MouseButtonDblClick)
        {
            m_grab = target;
            if (target->focusPolicy() & Qt::ClickFocus)
                target->setFocus(Qt::MouseFocusReason);
        }
        if (guard && target)
        {
            QMouseEvent forwarded(type,
                                  target->mapFromGlobal(global),
                                  target->window()->mapFromGlobal(global),
                                  global,
                                  mouse->button(),
                                  mouse->buttons(),
                                  mouse->modifiers(),
                                  mouse->source());
            forwarded.setTimestamp(mouse->timestamp());
            QScopedValueRollback<const QMouseEvent *> forwarding(forwardedLabelEvent, &forwarded);
            QApplication::sendEvent(target, &forwarded);
        }
        if (guard)
        {
            if (type == QEvent::MouseButtonRelease)
                m_grab.clear();
            m_forwarding = false;
        }
        return true;
    }

private:
    void syncHost()
    {
        const auto *owner = qobject_cast<QWidget *>(parent());
        auto *host        = owner ? owner->parentWidget() : nullptr;
        if (host == m_host)
            return;
        if (m_host)
            m_host->removeEventFilter(this);
        m_host = host;
        if (host)
            host->installEventFilter(this);
    }

    bool m_forwarding = false;
    QPointer<QWidget> m_grab;
    QPointer<QWidget> m_host;
};
QRectF ELabel::contentBounds() const
{
    if (truncated() || lineClamp() > 0)
        return rect();
    const auto area  = contentsRect().adjusted(margin(), margin(), -margin(), -margin());
    const auto size  = layoutText(nullptr, area.width(), area.height());
    const qreal left = alignment().testFlag(Qt::AlignRight)     ? area.x() + area.width() - size.width()
                       : alignment().testFlag(Qt::AlignHCenter) ? area.x() + (area.width() - size.width()) / 2
                                                                : area.x();
    const qreal top  = alignment().testFlag(Qt::AlignBottom)    ? area.bottom() + 1 - size.height()
                       : alignment().testFlag(Qt::AlignVCenter) ? area.y() + (area.height() - size.height()) / 2
                                                                : area.y();
    return QRectF(rect()).united(QRectF(
        QPointF(left + property("euiTextOffsetX").toDouble(), top + property("euiTextOffsetY").toDouble()), size));
}
void ELabel::paintLabel(QPainter &painter) const
{
    painter.save();
    painter.setFont(font());
    painter.setPen(m_color.isValid() || !m_type.isEmpty() ? color() : palette().color(QPalette::WindowText));
    const auto area = contentsRect().adjusted(margin(), margin(), -margin(), -margin());
    const qreal height = layoutText(nullptr, area.width(), area.height()).height();
    const qreal top = alignment().testFlag(Qt::AlignBottom) ? area.bottom() + 1 - height
                      : alignment().testFlag(Qt::AlignVCenter) ? area.y() + (area.height() - height) / 2
                                                              : area.y();
    if (truncated() || lineClamp() > 0)
        painter.setClipRect(area, Qt::IntersectClip);
    painter.translate(area.x() + property("euiTextOffsetX").toDouble(), top + property("euiTextOffsetY").toDouble());
    layoutText(&painter, area.width(), area.height());
    painter.restore();
}
void ELabel::refreshOverflow()
{
    auto *effect = dynamic_cast<LabelOverflowEffect *>(graphicsEffect());
    if (graphicsEffect() && !effect)
        return;
    if (QRectF(rect()).contains(contentBounds()))
    {
        if (effect)
            setGraphicsEffect(nullptr);
        return;
    }
    if (!effect)
        setGraphicsEffect(new LabelOverflowEffect(this));
    else
        effect->refresh();
}
QRectF EFloatLabel::contentBounds() const
{
    QRectF bounds(rect());
    for (auto *child : findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
    {
        if (child->isHidden() || child->isWindow())
            continue;
        const auto childBounds = child->graphicsEffect() && child->graphicsEffect()->isEnabled()
                                     ? child->graphicsEffect()->boundingRectFor(child->rect()) : QRectF(child->rect());
        bounds = bounds.united(childBounds.translated(child->pos()));
    }
    return bounds;
}
void EFloatLabel::refreshOverflow()
{
    auto *effect = dynamic_cast<LabelOverflowEffect *>(graphicsEffect());
    if (graphicsEffect() && !effect)
        return;
    if (QRectF(rect()).contains(contentBounds()))
    {
        if (effect)
            setGraphicsEffect(nullptr);
        return;
    }
    if (!effect)
        setGraphicsEffect(new LabelOverflowEffect(this));
    else
        effect->refresh();
}
bool EFloatLabel::event(QEvent *event)
{
    const QPointer<EFloatLabel> guard(this);
    const bool result = QWidget::event(event);
    if (guard && (event->type() == QEvent::Show || event->type() == QEvent::ParentChange))
        refreshOverflow();
    return result;
}

ELabel::ELabel(QWidget *parent) : EText(parent)
{
}
QWidget *ELabel::target() const
{
    return buddy();
}
void ELabel::setText(const QString &text)
{
    if (text == this->text())
        return;
    const QString value = text;
    const QPointer<ELabel> guard(this);
    EText::setText(value);
    if (!guard)
        return;
    if (buddy())
        buddy()->setAccessibleName(value);
    if (guard)
        refreshOverflow();
    if (guard)
        emit textChanged(value);
}
void ELabel::setTarget(QWidget *target)
{
    if (target == buddy())
        return;
    const QPointer<ELabel> guard(this);
    const QPointer<QWidget> previous(buddy());
    const QPointer<QWidget> next(target);
    if (previous)
        previous->setAccessibleName(m_targetName);
    if (!guard || buddy() != previous)
        return;
    if (previous)
        disconnect(previous, &QObject::destroyed, this, &ELabel::clearTarget);
    setBuddy(next);
    if (!guard || buddy() != next)
        return;
    if (next)
        connect(next, &QObject::destroyed, this, &ELabel::clearTarget);
    m_targetName = next ? next->accessibleName() : QString();
    setCursor(next ? Qt::PointingHandCursor : Qt::ArrowCursor);
    if (next)
        next->setAccessibleName(text());
    if (guard && buddy() == next)
        emit targetChanged(next);
}
void ELabel::clearTarget()
{
    if (!qobject_cast<ELabel *>(this) || buddy())
        return;
    const QPointer<ELabel> guard(this);
    setCursor(Qt::ArrowCursor);
    if (guard)
        emit targetChanged(nullptr);
}
bool ELabel::activate()
{
    if (!isEnabled() || !buddy() || !buddy()->isEnabled() || !buddy()->isVisible())
        return false;
    const QPointer<ELabel> guard(this);
    QPointer<QWidget> target(buddy());
    target->setFocus(Qt::MouseFocusReason);
    if (!guard)
        return true;
    target = buddy();
    const auto checkable = target ? target->property("checkable") : QVariant();
    if (checkable.userType() == QMetaType::Bool && checkable.toBool()
        && target->metaObject()->indexOfMethod("toggle()") >= 0)
        QMetaObject::invokeMethod(target, "toggle", Qt::DirectConnection);
    if (guard)
        emit activated();
    return true;
}
bool ELabel::event(QEvent *event)
{
    if (event->type() == QEvent::Shortcut)
        return activate();
    const QPointer<ELabel> guard(this);
    const bool result = EText::event(event);
    if (guard && (event->type() == QEvent::Show || event->type() == QEvent::Polish))
        setColor(color());
    if (guard && (event->type() == QEvent::Show || event->type() == QEvent::Resize
                  || event->type() == QEvent::FontChange || event->type() == QEvent::ContentsRectChange
                  || event->type() == QEvent::ParentChange || event->type() == QEvent::DynamicPropertyChange))
        refreshOverflow();
    return result;
}
void ELabel::mouseReleaseEvent(QMouseEvent *event)
{
    const QPointer<ELabel> guard(this);
    if (event->button() == Qt::LeftButton && rect().contains(event->pos()))
        activate();
    if (guard)
        QLabel::mouseReleaseEvent(event);
}
EFloatLabel::EFloatLabel(QWidget *parent) : QWidget(parent), m_label(new ELabel(this))
{
    m_yAnimation.setParent(this);
    m_fontAnimation.setParent(this);
    m_yAnimation.setDuration(120);
    m_fontAnimation.setDuration(120);
    connect(&m_yAnimation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_labelY = value.toReal();
                placeLabel();
            });
    connect(&m_fontAnimation,
            &QVariantAnimation::valueChanged,
            this,
            [this](const QVariant &value)
            {
                m_fontSize = value.toReal();
                arrangeLabel();
            });
    connect(ETheme::instance(), &ETheme::changed, this, &EFloatLabel::refreshLabel);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    refreshLabel();
}
EFloatLabel::~EFloatLabel()
{
    if (dynamic_cast<LabelOverflowEffect *>(graphicsEffect()))
        setGraphicsEffect(nullptr);
    m_yAnimation.stop();
    m_fontAnimation.stop();
    if (m_target)
    {
        m_target->removeEventFilter(this);
        disconnect(m_target, nullptr, this, nullptr);
        if (!isAncestorOf(m_target))
            releaseTargetPadding();
    }
}
QString EFloatLabel::text() const
{
    return m_label->text();
}
bool EFloatLabel::fixed() const
{
    return m_fixed;
}
QWidget *EFloatLabel::target() const
{
    return m_target;
}
void EFloatLabel::setText(const QString &text)
{
    setLabel(text);
}
void EFloatLabel::setLabel(const QString &label)
{
    if (label == m_label->text())
        return;
    const QString value = label;
    const QPointer<EFloatLabel> guard(this);
    m_label->setText(value);
    if (!guard)
        return;
    arrangeLabel();
    if (guard)
        emit textChanged(value);
}
void EFloatLabel::setFilled(bool filled)
{
    m_filledOverride = filled;
    refreshLabel();
}
bool EFloatLabel::filled() const
{
    if (m_filledOverride.isValid())
        return m_filledOverride.toBool();
    if (!m_target)
        return false;
    const auto stringify = [](const QVariant &value, const auto &self) -> QString
    {
        if (value.userType() == QMetaType::QVariantList || value.userType() == QMetaType::QStringList)
        {
            QStringList parts;
            for (const auto &part : value.toList())
                parts.append(!part.isValid() || part.isNull() ? QString() : self(part, self));
            return parts.join(',');
        }
        if (value.userType() == QMetaType::QVariantMap || value.userType() == QMetaType::QVariantHash)
            return QStringLiteral("[object Object]");
        if (value.userType() == QMetaType::Nullptr || value.userType() == QMetaType::QObjectStar && value.isNull())
            return QStringLiteral("null");
        return value.toString();
    };
    const QVariant text = m_target->property("text");
    if (text.isValid())
        return !stringify(text, stringify).isEmpty();
    if (auto *editor = qobject_cast<QTextEdit *>(m_target))
        return !editor->toPlainText().isEmpty();
    const QVariant value = m_target->property("value");
    return value.isValid() && !value.isNull() && !stringify(value, stringify).isEmpty();
}
bool EFloatLabel::raised() const
{
    return m_raised;
}
QSize EFloatLabel::sizeHint() const
{
    QSize hint = m_target ? m_target->sizeHint() : QSize(180, 32);
    if (m_paddingActive && (qobject_cast<EInput *>(m_target) || qobject_cast<ESelect *>(m_target)))
    {
        const int current  = m_target->property("euiLabelPadding").toInt();
        const int previous = m_originalLabelPadding.toInt();
        hint.rheight() -= current ? current + 2 : 0;
        hint.rheight() += previous ? previous + 2 : 0;
    }
    hint.rheight() += 20;
    return hint;
}
void EFloatLabel::setFixed(bool fixed)
{
    if (m_fixed == fixed)
        return;
    m_fixed = fixed;
    const QPointer<EFloatLabel> guard(this);
    updateTargetPadding();
    if (!guard)
        return;
    refreshLabel();
    if (!guard)
        return;
    updateGeometry();
    emit fixedChanged(m_fixed);
}
void EFloatLabel::setTarget(QWidget *target)
{
    m_targetExplicit = true;
    bindTarget(target);
}
void EFloatLabel::setControl(QWidget *control)
{
    if (control == m_control || control == this || control && control->isAncestorOf(this))
        return;
    const QPointer<EFloatLabel> guard(this);
    const QPointer<QWidget> next(control);
    const QPointer<QWidget> previous(m_control);
    m_control = next;
    if (!m_targetExplicit)
        bindTarget(next);
    if (!guard || m_control != next)
        return;
    if (previous)
    {
        previous->hide();
        if (!guard || m_control != next)
            return;
        previous->setParent(nullptr);
    }
    if (!guard || m_control != next)
        return;
    if (next)
    {
        next->setParent(this);
        if (!guard || m_control != next)
            return;
        next->show();
    }
    if (!guard || m_control != next)
        return;
    arrangeLabel();
    if (guard)
        updateGeometry();
}
void EFloatLabel::bindTarget(QWidget *target)
{
    if (target == m_target)
        return;
    const QPointer<EFloatLabel> guard(this);
    const QPointer<QWidget> previous(m_target);
    const QPointer<QWidget> next(target);
    if (previous)
    {
        previous->removeEventFilter(this);
        disconnect(previous, nullptr, this, nullptr);
        releaseTargetPadding();
    }
    if (!guard || m_target != previous)
        return;
    m_target        = next;
    m_paddingActive = false;
    if (next)
    {
        next->installEventFilter(this);
        for (const char *name : {"text", "value"})
        {
            const int index = next->metaObject()->indexOfProperty(name);
            if (index >= 0 && next->metaObject()->property(index).hasNotifySignal())
                connect(next,
                        next->metaObject()->property(index).notifySignal(),
                        this,
                        metaObject()->method(metaObject()->indexOfSlot("refreshLabel()")));
        }
        if (auto *editor = qobject_cast<QTextEdit *>(next))
            connect(editor, &QTextEdit::textChanged, this, &EFloatLabel::refreshLabel);
        connect(next,
                &QObject::destroyed,
                this,
                [this]
                {
                    m_paddingActive = false;
                    const QPointer<EFloatLabel> guard(this);
                    refreshLabel();
                    if (guard)
                    {
                        updateGeometry();
                        emit targetChanged(nullptr);
                    }
                });
    }
    m_label->setTarget(next);
    if (!guard || m_target != next)
        return;
    updateTargetPadding();
    if (!guard || m_target != next)
        return;
    refreshLabel();
    if (!guard || m_target != next)
        return;
    updateGeometry();
    emit targetChanged(next);
}
void EFloatLabel::updateTargetPadding()
{
    if (!m_target || !m_fixed || !qobject_cast<EIftaLabel *>(this))
    {
        releaseTargetPadding();
        return;
    }
    const QPointer<EFloatLabel> guard(this);
    const QPointer<QWidget> target(m_target);
    if (!m_paddingActive)
    {
        m_originalHeight       = target->height();
        m_originalMinimum      = target->minimumSize();
        m_originalMaximum      = target->maximumSize();
        m_originalTopPadding   = target->property("topPadding");
        m_originalLabelPadding = target->property("euiLabelPadding");
        if (auto *editor = qobject_cast<QLineEdit *>(target))
            m_originalMargins = editor->textMargins();
        m_paddingActive = true;
    }
    const bool updating = m_updating;
    m_updating = true;
    const auto current = [this, guard, target, updating]
    {
        if (!guard)
            return false;
        if (target && m_target == target)
            return true;
        m_updating = updating;
        if (!updating)
            refreshLabel();
        return false;
    };
    if (qobject_cast<EInput *>(target) || qobject_cast<ESelect *>(target) || qobject_cast<ETextArea *>(target))
        target->setProperty("euiLabelPadding", 18);
    else if (auto *editor = qobject_cast<QLineEdit *>(target))
        editor->setTextMargins(m_originalMargins.left(), 18, m_originalMargins.right(), m_originalMargins.bottom());
    if (!current())
        return;
    if (m_originalTopPadding.isValid())
        target->setProperty("topPadding", 18);
    if (!current())
        return;
    target->setMinimumHeight(0);
    if (!current())
        return;
    target->setMaximumHeight(QWIDGETSIZE_MAX);
    if (!current())
        return;
    target->resize(target->width(), height());
    if (guard)
        m_updating = updating;
}
void EFloatLabel::releaseTargetPadding()
{
    if (!m_paddingActive || !m_target)
        return;
    const QPointer<EFloatLabel> guard(this);
    const QPointer<QWidget> target(m_target);
    const bool updating = m_updating;
    m_paddingActive     = false;
    m_updating = true;
    const auto current = [this, guard, target, updating]
    {
        if (!guard)
            return false;
        if (target && m_target == target)
            return true;
        m_updating = updating;
        if (!updating)
            refreshLabel();
        return false;
    };
    if (qobject_cast<EInput *>(target) || qobject_cast<ESelect *>(target) || qobject_cast<ETextArea *>(target))
        target->setProperty("euiLabelPadding", m_originalLabelPadding);
    if (!current())
        return;
    if (auto *editor = qobject_cast<QLineEdit *>(target))
        editor->setTextMargins(m_originalMargins);
    if (!current())
        return;
    if (m_originalTopPadding.isValid())
        target->setProperty("topPadding", m_originalTopPadding);
    if (!current())
        return;
    target->setMinimumSize(m_originalMinimum);
    if (!current())
        return;
    target->setMaximumSize(m_originalMaximum);
    if (!current())
        return;
    target->resize(target->width(), m_originalHeight);
    if (guard)
        m_updating = updating;
}
void EFloatLabel::refreshLabel()
{
    if (m_updating)
        return;
    const QPointer<EFloatLabel> guard(this);
    const bool value = filled();
    if (m_lastFilled != value)
    {
        m_lastFilled = value;
        emit filledChanged(value);
        if (!guard)
            return;
    }
    const bool raised = m_fixed || filled() || m_target && m_target->hasFocus();
    if (raised != m_raised)
    {
        m_raised = raised;
        m_fontAnimation.stop();
        if (isVisible())
        {
            m_fontAnimation.setStartValue(m_fontSize);
            m_fontAnimation.setEndValue(raised ? 11. : 14.);
            m_fontAnimation.start();
        }
        else
            m_fontSize = raised ? 11 : 14;
        emit raisedChanged(raised);
        if (!guard)
            return;
    }
    m_label->setColor(m_target && m_target->hasFocus() ? ETheme::instance()->primary()
                                                       : EControlStyle::tokens().textSecondary);
    if (guard)
        arrangeLabel();
}
void EFloatLabel::placeLabel()
{
    const QPointer<EFloatLabel> guard(this);
    const int y = qFloor(m_labelY);
    m_label->move(m_fixed ? 12 : 8, y);
    if (!guard)
        return;
    m_label->setProperty("euiTextOffsetY", m_labelY - y);
    if (guard)
        m_label->update();
    if (guard)
        refreshOverflow();
}
void EFloatLabel::arrangeLabel()
{
    const QPointer<EFloatLabel> guard(this);
    if (m_control)
    {
        const int y      = m_fixed ? 0 : 18;
        const int height = m_paddingActive && m_target == m_control ? this->height() : m_control->sizeHint().height();
        m_control->setGeometry(0, y, width(), qMax(0, height));
        if (!guard)
            return;
    }
    QFont labelFont = font();
    labelFont.setPixelSize(qRound(m_fontSize));
    m_label->setFont(labelFont);
    if (!guard)
        return;
    m_label->adjustSize();
    if (!guard)
        return;
    const qreal y = m_raised ? m_fixed ? 5 : 0 : 18 + (qMax(0, height() - (m_fixed ? 0 : 18)) - m_label->height()) / 2.;
    if (y != m_targetY)
    {
        m_targetY = y;
        m_yAnimation.stop();
        if (isVisible())
        {
            m_yAnimation.setStartValue(m_labelY);
            m_yAnimation.setEndValue(y);
            m_yAnimation.start();
        }
        else
            m_labelY = y;
    }
    placeLabel();
    if (guard)
        m_label->raise();
}
bool EFloatLabel::eventFilter(QObject *watched, QEvent *event)
{
    const QPointer<EFloatLabel> guard(this);
    if (watched == m_target)
    {
        if (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut ||
            event->type() == QEvent::DynamicPropertyChange)
            refreshLabel();
    }
    return guard ? QWidget::eventFilter(watched, event) : true;
}
void EFloatLabel::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    const QPointer<EFloatLabel> guard(this);
    updateTargetPadding();
    if (guard)
        arrangeLabel();
}
EIftaLabel::EIftaLabel(QWidget *parent) : EFloatLabel(parent)
{
    setFixed(true);
}
}
