#include <QMap>
#include <QSet>
#include <cmath>
#include <QTimer>
#include <QtMath>
#include <limits>
#include <QLocale>
#include <QWindow>
#include <QPainter>
#include <typeinfo>
#include <QKeyEvent>
#include <algorithm>
#include <QScrollBar>
#include <QTextBlock>
#include <QMouseEvent>
#include <QTextLayout>
#include <QApplication>
#include <QFontMetricsF>
#include <QTextDocument>
#include <QGraphicsEffect>
#include <QAccessibleWidget>
#include <QInputMethodEvent>
#include <QRegularExpression>
#include <QAbstractTextDocumentLayout>
#include <QDynamicPropertyChangeEvent>

#include "../../EIcons.h"
#include "../data/EData.h"
#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../feedback/EFeedback.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
const QColor textAreaPlaceholder("#a8abb2");

ETextArea::ETextArea(QWidget *parent) : QTextEdit(parent)
{
    setAcceptRichText(false);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    setFrameShape(QFrame::NoFrame);
    setMouseTracking(true);
    setAttribute(Qt::WA_Hover);
    setWordWrapMode(QTextOption::WrapAnywhere);
    document()->setDocumentMargin(0);
    document()->setUseDesignMetrics(true);
    setFont(EControlStyle::font(int(m_size)));
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    connect(horizontalScrollBar(), &QScrollBar::valueChanged, this, [this]
            {
                if (lineWrapMode() != QTextEdit::NoWrap && horizontalScrollBarPolicy() == Qt::ScrollBarAlwaysOff)
                    horizontalScrollBar()->setValue(0);
            });
    connect(verticalScrollBar(), &QScrollBar::valueChanged, this, [this]
            {
                if (verticalScrollBarPolicy() == Qt::ScrollBarAlwaysOff)
                    verticalScrollBar()->setValue(0);
            });
    connect(this,
            &QTextEdit::textChanged,
            this,
            [this]
            {
                const QPointer<ETextArea> guard(this);
                enforceLength();
                if (guard)
                    updateHeight();
            });
    connect(document()->documentLayout(),
            &QAbstractTextDocumentLayout::documentSizeChanged,
            this,
            [this] { updateHeight(); });
    connect(ETheme::instance(), &ETheme::changed, this, &ETextArea::refreshStyle);
    connect(&m_cursorTimer, &QTimer::timeout, this, [this]
            {
                m_cursorVisible = !m_cursorVisible;
                viewport()->update();
            });
    connect(this, &QTextEdit::cursorPositionChanged, this, [this]
            {
                m_cursorVisible = true;
                viewport()->update();
            });
    refreshStyle();
}
void ETextArea::setRows(int rows)
{
    m_rows = rows;
    updateHeight();
}
void ETextArea::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    auto value = font();
    value.setPixelSize(EControlStyle::fontSize(int(size)));
    setFont(value);
    refreshStyle();
}
void ETextArea::setAdaptiveHeight(bool adaptive)
{
    if (!adaptive && m_adaptive)
    {
        setMinimumHeight(0);
        setMaximumHeight(QWIDGETSIZE_MAX);
    }
    m_adaptive = adaptive;
    if (adaptive)
        m_userSize = QSize();
    updateHeight();
}
void ETextArea::setAutosize(int minimumRows, int maximumRows)
{
    setAutosize(QVariantMap{{"minRows", minimumRows}, {"maxRows", maximumRows}});
}
void ETextArea::setMaximumLength(int maximum)
{
    m_maximumLength = maximum;
    const QPointer<ETextArea> guard(this);
    enforceLength();
    if (guard)
        updateHeight();
}
void ETextArea::setShowWordLimit(bool visible)
{
    m_wordLimit = visible;
    refreshStyle();
}
void ETextArea::setResizeMode(const QString &mode)
{
    m_resizeMode = mode;
    update();
}
int ETextArea::rows() const
{
    return m_rows;
}
int ETextArea::maximumLength() const
{
    return m_maximumLength;
}
bool ETextArea::showWordLimit() const
{
    return m_wordLimit;
}
bool ETextArea::adaptiveHeight() const
{
    return m_adaptive;
}
QString ETextArea::resizeMode() const
{
    return m_resizeMode;
}
int ETextArea::validationState() const
{
    return m_validationState;
}
QString ETextArea::validationMessage() const
{
    return m_validationMessage;
}
QColor ETextArea::textColor() const
{
    return m_textColor.isValid() ? m_textColor
           : isEnabled() ? EControlStyle::tokens().textRegular : EControlStyle::tokens().textDisabled;
}
ESize ETextArea::controlSize() const
{
    return m_size;
}
EStyle ETextArea::styleType() const
{
    return m_style;
}
void ETextArea::setTextColor(const QColor &color)
{
    m_textColor = color;
    refreshStyle();
}
void ETextArea::setStyleType(EStyle style)
{
    m_style = style;
    update();
}
void ETextArea::setValidationState(int state)
{
    m_validationState = qBound(0, state, 3);
    refreshValidationTooltip();
    update();
}
void ETextArea::setValidationMessage(const QString &message)
{
    m_validationMessage = message;
    setAccessibleDescription(message);
    refreshValidationTooltip();
}
void ETextArea::setAutosize(bool enabled)
{
    setAutosize(QVariant(enabled));
}
void ETextArea::setAutosize(const QVariant &value)
{
    if (value.userType() == QMetaType::Bool && !value.toBool())
    {
        setMinimumHeight(0);
        setMaximumHeight(QWIDGETSIZE_MAX);
    }
    m_autosize = value;
    updateHeight();
}
QVariant ETextArea::autosize() const
{
    return m_autosize;
}
bool ETextArea::validateEvent() const
{
    return m_validateEvent;
}
void ETextArea::setValidateEvent(bool enabled)
{
    m_validateEvent = enabled;
}
bool ETextArea::hasValidationError() const
{
    return m_validationState == 3;
}
int ETextArea::minimumRows() const
{
    const qreal minimum = m_autosize.toMap().value("minRows").toDouble();
    return std::isfinite(minimum) && minimum
               ? int(qBound(qreal(1), minimum, qreal(std::numeric_limits<int>::max()))) : qMax(1, m_rows);
}
qreal ETextArea::maximumRows() const
{
    const auto values = m_autosize.toMap();
    bool valid = values.contains("maxRows") && values.value("maxRows").isNull();
    const qreal value = valid ? 0 : values.value("maxRows").toDouble(&valid);
    return valid && std::isfinite(value) ? qMax(qreal(minimumRows()), value) : std::numeric_limits<qreal>::infinity();
}
qreal ETextArea::lineHeight() const
{
    return qMax(qreal(1), QFontMetricsF(font()).boundingRect(QStringLiteral("Ag")).height());
}
int ETextArea::wordCount() const
{
    return toPlainText().toUcs4().size();
}
void ETextArea::enforceLength()
{
    if (m_enforcingLength)
        return;
    m_enforcingLength = true;
    const QPointer<ETextArea> guard(this);
    while (toPlainText().size() > qMax(0, m_maximumLength))
    {
        const QString text = toPlainText();
        int end = qMax(0, m_maximumLength);
        if (end > 0 && text[end - 1].isHighSurrogate())
            --end;
        setPlainText(text.left(end));
        if (!guard)
            return;
    }
    m_enforcingLength = false;
}
void ETextArea::refreshStyle()
{
    if (m_updating)
        return;
    m_updating        = true;
    const auto tokens = EControlStyle::tokens();
    const auto labelPadding = property("euiLabelPadding");
    const int top = labelPadding.isValid() ? qMax(0, labelPadding.toInt())
                                          : m_size == ESize::Small ? 4 : m_size == ESize::Large ? 10 : 7;
    const QColor color =
        isEnabled() ? m_textColor.isValid() && m_textColor.alpha() > 0 ? m_textColor : tokens.textRegular
                    : EControlStyle::mix(tokens.textDisabled, ETheme::instance()->background(), .5);
    setStyleSheet(
        QStringLiteral("EUI--ETextArea,EUI--ETextArea:focus,EUI--ETextArea:disabled "
                       "{border:0;min-height:0;padding:0;background:transparent;color:%1;}")
            .arg(color.name(QColor::HexArgb)));
    setViewportMargins(EControlStyle::padding(int(m_size)), top, EControlStyle::padding(int(m_size)),
                       top + (m_wordLimit ? 22 : 0));
    document()->setDefaultFont(font());
    viewport()->setAutoFillBackground(false);
    QPalette colors = palette();
    colors.setColor(QPalette::PlaceholderText, textAreaPlaceholder);
    setPalette(colors);
    m_updating = false;
    updateHeight();
    update();
}
qreal ETextArea::automaticHeight() const
{
    const auto labelPadding = property("euiLabelPadding");
    const int padding = labelPadding.isValid() ? qMax(0, labelPadding.toInt()) * 2
                                               : m_size == ESize::Small ? 8 : m_size == ESize::Large ? 20 : 14;
    const qreal content     = document()->isEmpty() ? 0 : document()->documentLayout()->documentSize().height();
    return qMax(qreal(EControlStyle::height(int(m_size))),
                qMin(maximumRows() * lineHeight(), qMax(minimumRows() * lineHeight(), content))
                    + padding + (m_wordLimit ? 22 : 0));
}
QSize ETextArea::minimumSizeHint() const
{
    return QSize(80, !m_adaptive && m_userSize.isValid() ? EControlStyle::height(int(m_size)) : qRound(automaticHeight()));
}
QSize ETextArea::sizeHint() const
{
    if (!m_adaptive && m_userSize.isValid())
        return m_userSize;
    qreal width = 0;
    for (const auto &line : placeholderText().split('\n'))
        width = qMax(width, EControlStyle::textSizeF(line, font()).width());
    document()->documentLayout()->documentSize();
    for (auto block = document()->begin(); block.isValid(); block = block.next())
        for (int index = 0; index < block.layout()->lineCount(); ++index)
            width = qMax(width, block.layout()->lineAt(index).naturalTextWidth());
    return QSize(qCeil(width) + EControlStyle::padding(int(m_size)) * 2, qRound(automaticHeight()));
}
void ETextArea::updateHeight()
{
    if (m_updating)
        return;
    m_updating = true;
    updateGeometry();
    const QPointer<ETextArea> guard(this);
    if (width() <= EControlStyle::padding(int(m_size)) * 2)
        document()->setTextWidth(-1);
    if (!guard)
        return;
    if (m_adaptive && (m_autosize.userType() != QMetaType::Bool || m_autosize.toBool()))
        setFixedHeight(qRound(automaticHeight()));
    if (!guard)
        return;
    m_updating = false;
    update();
}
void ETextArea::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(viewport());
    painter.setFont(font());
    painter.translate(-horizontalScrollBar()->value(), -verticalScrollBar()->value());
    if (toPlainText().isEmpty() && !placeholderText().isEmpty())
    {
        // Some styles copy the stylesheet text color into the placeholder role during polish.
        const auto hint = palette().color(QPalette::PlaceholderText);
        painter.setPen(hint == palette().color(QPalette::Text) ? textAreaPlaceholder : hint);
        const QFontMetrics metrics(font());
        auto area = viewport()->rect();
        for (const auto &line : placeholderText().split('\n'))
        {
            EControlStyle::drawText(painter, area, Qt::AlignLeft | Qt::AlignTop,
                                    metrics.elidedText(line, Qt::ElideRight, area.width()));
            area.translate(0, metrics.height());
            if (area.top() >= viewport()->height())
                break;
        }
    }
    document()->documentLayout()->documentSize();
    const auto cursor = textCursor();
    auto colors = palette();
    colors.setColor(QPalette::Highlight, QColor("#409eff"));
    colors.setColor(QPalette::HighlightedText, Qt::white);
    for (auto block = document()->begin(); block.isValid(); block = block.next())
    {
        const auto *layout = block.layout();
        const auto formats = layout->formats();
        bool styled = false;
        for (const auto &range : formats)
            styled = styled || range.format.foreground().style() != Qt::NoBrush
                     || range.format.background().style() != Qt::NoBrush || range.format.fontUnderline()
                     || range.format.fontOverline() || range.format.fontStrikeOut();
        if (!styled || cursor.hasSelection())
        {
            EControlStyle::drawTextSelection(painter, *layout, layout->position(),
                                             cursor.selectionStart() - block.position(),
                                             cursor.selectionEnd() - block.position(), colors,
                                             QT_VERSION < QT_VERSION_CHECK(6, 0, 0));
            continue;
        }
        for (int index = 0; index < layout->lineCount(); ++index)
        {
            const auto line = layout->lineAt(index);
            const auto origin = layout->position();
            const int last = line.textStart() + line.textLength();
            QList<int> boundaries{line.textStart(), last};
            for (const auto &range : formats)
            {
                boundaries.append(qBound(line.textStart(), range.start, last));
                boundaries.append(qBound(line.textStart(), range.start + range.length, last));
            }
            std::sort(boundaries.begin(), boundaries.end());
            for (int part = 1; part < boundaries.size(); ++part)
            {
                const int begin = boundaries[part - 1];
                const int end = boundaries[part];
                if (begin == end)
                    continue;
                QTextCharFormat format;
                for (const auto &range : formats)
                    if (begin >= range.start && begin < range.start + range.length)
                        format.merge(range.format);
                painter.save();
                painter.setPen(format.foreground().style() == Qt::NoBrush ? QPen(colors.color(QPalette::Text))
                                                                         : QPen(format.foreground(), 1));
                auto runs = line.glyphRuns(begin, end - begin);
                for (auto &run : runs)
                {
                    run.setUnderline(false);
                    run.setOverline(false);
                    run.setStrikeOut(false);
                }
                if (format.background().style() != Qt::NoBrush)
                {
                    const qreal first = line.cursorToX(begin);
                    const qreal final = line.cursorToX(end);
                    painter.fillRect(QRectF(origin.x() + qMin(first, final), origin.y() + line.y(),
                                            qAbs(final - first), line.height()), format.background());
                }
                EControlStyle::drawGlyphRuns(painter, runs, origin);
                for (const auto &run : runs)
                {
                    const auto raw = run.rawFont();
                    const auto ink = run.boundingRect();
                    const auto decorate = [&](qreal offset)
                    {
                        painter.fillRect(QRectF(origin.x() + ink.x(),
                                                qRound(origin.y() + line.y() + line.ascent()
                                                       + (line.leadingIncluded() ? line.leading() : 0) + offset),
                                                ink.width(), raw.lineThickness()), painter.pen().brush());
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
    }
    if (hasFocus() && isEnabled() && !isReadOnly() && m_cursorVisible)
    {
        painter.resetTransform();
        painter.fillRect(cursorRect(), palette().color(QPalette::Text));
    }
}
void ETextArea::refreshValidationTooltip()
{
    const bool visible = isVisible() && isEnabled() && m_validationState != 0 && m_validationState != 1
                         && !m_validationMessage.isEmpty()
                         && (testAttribute(Qt::WA_Hover) && underMouse() || hasFocus());
    auto *tooltip = static_cast<EToolTip *>(m_validationTooltip.data());
    if (!tooltip && visible)
    {
        tooltip = new EToolTip(this);
        tooltip->setObjectName("inputValidationTooltip");
        tooltip->setTrigger("manual");
        tooltip->setTriggerKeys({});
        tooltip->setShowAfter(300);
        tooltip->setReference(this);
        m_validationTooltip = tooltip;
    }
    if (!tooltip)
        return;
    tooltip->setText(m_validationMessage);
    if (visible)
        tooltip->show();
    else
        tooltip->hide();
}
bool ETextArea::event(QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress)
    {
        auto *mouse = static_cast<QMouseEvent *>(event);
        if (isEnabled() && !isReadOnly() && m_resizeMode != "none" && mouse->button() == Qt::LeftButton &&
            QRect(width() - 14, height() - 14, 14, 14).contains(mouse->pos()))
        {
            mousePressEvent(mouse);
            return true;
        }
    }
    if (m_resizing && event->type() == QEvent::MouseMove)
    {
        mouseMoveEvent(static_cast<QMouseEvent *>(event));
        return true;
    }
    if (m_resizing && event->type() == QEvent::MouseButtonRelease)
    {
        mouseReleaseEvent(static_cast<QMouseEvent *>(event));
        return true;
    }
    if (event->type() == QEvent::Paint)
    {
        const auto tokens   = EControlStyle::tokens();
        const int state     = property("euiInvalid").toBool() ? 3 : m_validationState;
        const QColor border = state                        ? EControlStyle::seed(state == 1   ? 2
                                                          : state == 2 ? 4
                                                                       : 5)
                              : hasFocus()                 ? EControlStyle::seed(int(m_style))
                              : testAttribute(Qt::WA_Hover) && underMouse() ? tokens.borderHover
                                                           : tokens.border;
        QPainter painter(this);
        EControlStyle::drawSurface(painter,
                                   rect(),
                                   property("euiFieldRadius").toInt(),
                                   isEnabled() ? tokens.surface : tokens.surfaceDisabled,
                                   border);
        if (m_wordLimit)
        {
            QFont font = EControlStyle::font(1);
            font.setPixelSize(11);
            painter.setFont(font);
            painter.setPen(tokens.textSecondary);
            const QString count = QString::number(wordCount()) +
                                  (m_maximumLength < 2147483647 ? "/" + QString::number(m_maximumLength) : QString());
            const auto size = EControlStyle::textSizeF(count, font);
            EControlStyle::drawText(painter,
                                    QRectF(width() - 12 - size.width(), 0, size.width(), height() - 6),
                                    Qt::AlignLeft | Qt::AlignBottom,
                                    count);
        }
        if (m_resizeMode != "none")
        {
            QFont iconFont("EIcons");
            iconFont.setPixelSize(10);
            const int iconHeight = QFontMetrics(iconFont).height();
            painter.save();
            painter.translate(width() - 7., height() - 14. + (14 - iconHeight) / 2 + iconHeight / 2.);
            painter.rotate(-45);
            EControlStyle::drawIcon(
                painter, QRectF(-5, -5, 10, 10), int(EIcons::IconType::CHEVRON_DOWN), tokens.textSecondary, 10);
            painter.restore();
        }
        return true;
    }
    if (!m_adaptive && height() == maximumHeight())
        m_userSize = size();
    const QPointer<ETextArea> guard(this);
    const bool result = QTextEdit::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::Resize)
        updateHeight();
    if (!guard)
        return result;
    if (event->type() == QEvent::FontChange)
        updateHeight();
    if (!guard)
        return result;
    if (event->type() == QEvent::EnabledChange
        || event->type() == QEvent::DynamicPropertyChange
            && static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName() == "euiLabelPadding")
        refreshStyle();
    if (!guard)
        return result;
    if (event->type() == QEvent::FocusIn || event->type() == QEvent::ReadOnlyChange)
    {
        m_cursorVisible = true;
        if (hasFocus() && !isReadOnly() && QApplication::cursorFlashTime() > 0)
            m_cursorTimer.start(qMax(1, QApplication::cursorFlashTime() / 2));
        else
            m_cursorTimer.stop();
    }
    if (event->type() == QEvent::FocusOut || event->type() == QEvent::Hide)
        m_cursorTimer.stop();
    if (event->type() == QEvent::InputMethod)
    {
        m_cursorVisible = true;
        for (const auto &attribute : static_cast<QInputMethodEvent *>(event)->attributes())
            if (attribute.type == QInputMethodEvent::Cursor)
                m_cursorVisible = attribute.length != 0;
        if (hasFocus() && !isReadOnly() && m_cursorVisible && QApplication::cursorFlashTime() > 0)
            m_cursorTimer.start(qMax(1, QApplication::cursorFlashTime() / 2));
        else
            m_cursorTimer.stop();
    }
    if (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave ||
        event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut ||
        event->type() == QEvent::Show || event->type() == QEvent::Hide || event->type() == QEvent::EnabledChange)
        refreshValidationTooltip();
    if (!guard)
        return result;
    if (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave ||
        event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
        update();
    return result;
}
void ETextArea::mousePressEvent(QMouseEvent *event)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const QPoint position = mapFromGlobal(event->globalPosition().toPoint());
#else
    const QPoint position = mapFromGlobal(event->globalPos());
#endif
    if (isEnabled() && !isReadOnly() && m_resizeMode != "none" && event->button() == Qt::LeftButton &&
        QRect(width() - 14, height() - 14, 14, 14).contains(position))
    {
        m_resizing = true;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        m_resizeOrigin = event->globalPosition().toPoint();
#else
        m_resizeOrigin = event->globalPos();
#endif
        m_resizeStart = size();
        m_userSize    = m_resizeStart;
        setAdaptiveHeight(false);
        event->accept();
        return;
    }
    QTextEdit::mousePressEvent(event);
}
void ETextArea::mouseMoveEvent(QMouseEvent *event)
{
    if (m_resizing)
    {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        const QPoint delta = event->globalPosition().toPoint() - m_resizeOrigin;
#else
        const QPoint delta = event->globalPos() - m_resizeOrigin;
#endif
        m_userSize = QSize(m_resizeMode == "horizontal" || m_resizeMode == "both"
                               ? qMax(80, m_resizeStart.width() + delta.x()) : width(),
                           m_resizeMode == "vertical" || m_resizeMode == "both"
                               ? qMax(EControlStyle::height(int(m_size)), m_resizeStart.height() + delta.y()) : height());
        resize(m_userSize);
        updateGeometry();
        event->accept();
        return;
    }
    QTextEdit::mouseMoveEvent(event);
}
void ETextArea::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_resizing)
    {
        m_resizing = false;
        event->accept();
        return;
    }
    QTextEdit::mouseReleaseEvent(event);
}

namespace
{
class RateAccessible : public QAccessibleWidget, public QAccessibleValueInterface
{
public:
    explicit RateAccessible(ERate *owner)
        : QAccessibleWidget(owner, QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? QAccessible::Client : QAccessible::Slider)
    {
    }

    QVariant currentValue() const override { return static_cast<ERate *>(widget())->value(); }
    QVariant minimumValue() const override { return {}; }
    QVariant maximumValue() const override { return {}; }
    QVariant minimumStepSize() const override { return {}; }
    void setCurrentValue(const QVariant &value) override { object()->setProperty("value", value); }
    void *interface_cast(QAccessible::InterfaceType type) override
    {
        if constexpr (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
            if (type == QAccessible::ValueInterface)
                return static_cast<QAccessibleValueInterface *>(this);
        return QAccessibleWidget::interface_cast(type);
    }
    QAccessible::State state() const override
    {
        auto value = QAccessibleWidget::state();
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        // Qt 5 Quick's generic Control does not publish its disabled state or explicit Slider role.
        value.disabled  = false;
        value.focusable = true;
#else
        value.focusable   = widget()->isEnabled();
#endif
        return value;
    }
    QString text(QAccessible::Text type) const override
    {
        if (type != QAccessible::Name || !widget()->accessibleName().isEmpty())
            return QAccessibleWidget::text(type);
        const auto *rate = static_cast<ERate *>(widget());
        return EConfigProvider::textFor(rate, "Rating12").arg(rate->value()).arg(rate->maximum());
    }
    QStringList actionNames() const override
    {
        QStringList actions;
        if constexpr (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
            actions << increaseAction() << decreaseAction();
        if (state().focusable)
            actions.append(setFocusAction());
        return actions;
    }
    void doAction(const QString &action) override
    {
        if constexpr (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
            if (action == increaseAction() || action == decreaseAction())
            {
                auto *rate = static_cast<ERate *>(widget());
                rate->setValue(rate->value() + (action == increaseAction() ? 1 : -1));
                return;
            }
        QAccessibleWidget::doAction(action);
    }
    QStringList keyBindingsForAction(const QString &) const override { return {}; }
};

QSize rateLabel(QPainter *painter, const QString &text, const QColor &color, qreal left = 0, qreal center = 0)
{
    EText label(text);
    label.setAlignment((text.isRightToLeft() ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignTop);
    label.setFont(EControlStyle::font(1));
    label.setColor(color);
    const auto size = label.sizeHint();
    if (painter)
    {
        label.resize(size);
        painter->save();
        painter->translate(left, qRound(center) - qRound(size.height() / 2.));
        label.render(painter, QPoint(), QRegion(), QWidget::DrawChildren);
        painter->restore();
    }
    return size;
}
}

class RateOverflowEffect : public QGraphicsEffect
{
public:
    explicit RateOverflowEffect(ERate *owner) : QGraphicsEffect(owner)
    {
        qApp->installEventFilter(this);
        syncHost();
    }

    void refresh()
    {
        updateBoundingRect();
        update();
    }

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        auto *owner = qobject_cast<ERate *>(parent());
        if (!owner)
            return false;
        const auto type = event->type();
        if (watched == owner)
        {
            if (type == QEvent::ParentChange || type == QEvent::Show)
                syncHost();
            if (type == QEvent::Hide || type == QEvent::EnabledChange)
                m_grab = false;
            return false;
        }
        if (!m_host || m_forwarding || !owner->isVisible() || !owner->isEnabled() || owner->readOnly() ||
            (type != QEvent::MouseMove && type != QEvent::MouseButtonPress && type != QEvent::MouseButtonRelease &&
             type != QEvent::MouseButtonDblClick))
            return false;
        auto *mouse = static_cast<QMouseEvent *>(event);
        // Observe window hover without changing the parent's mouse-tracking setting.
        const bool windowMove =
            type == QEvent::MouseMove && !mouse->buttons() && watched == m_host->window()->windowHandle();
        if (watched != m_host && !windowMove)
            return false;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        const auto global = mouse->globalPosition();
#else
        const auto global = mouse->screenPos();
#endif
        const QPointF local = global - owner->mapToGlobal(QPoint());
        if (!windowMove && type == QEvent::MouseMove && m_windowMove && m_windowTimestamp == mouse->timestamp() &&
            m_windowPosition == global)
            return false;
        if (!m_grab)
        {
            if (QRectF(owner->rect()).contains(local))
                return false;
            const auto siblings = m_host->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly);
            for (auto *sibling : siblings)
                if (auto *effect = dynamic_cast<RateOverflowEffect *>(sibling->graphicsEffect()))
                    if (effect != this && effect->m_grab)
                        return false;
            bool found = false;
            for (int index = siblings.size() - 1; index >= 0; --index)
            {
                auto *candidate = qobject_cast<ERate *>(siblings[index]);
                if (!candidate || !candidate->isVisible() || !candidate->isEnabled() || candidate->readOnly() ||
                    candidate->testAttribute(Qt::WA_TransparentForMouseEvents) ||
                    candidate->scoreAt(global - candidate->mapToGlobal(QPoint())) < 0)
                    continue;
                found = candidate == owner;
                break;
            }
            if (!found)
            {
                if (windowMove && owner->m_hoverIndex >= 0)
                {
                    owner->m_hoverIndex = -1;
                    owner->resetCurrentValue();
                }
                return false;
            }
        }
        if (windowMove)
        {
            m_windowMove      = true;
            m_windowPosition  = global;
            m_windowTimestamp = mouse->timestamp();
        }
        const QPointer<RateOverflowEffect> guard(this);
        m_forwarding = true;
        if (type == QEvent::MouseButtonPress || type == QEvent::MouseButtonDblClick)
            m_grab = true;
        QMouseEvent forwarded(type,
                              local,
                              global - owner->window()->mapToGlobal(QPoint()),
                              global,
                              mouse->button(),
                              mouse->buttons(),
                              mouse->modifiers(),
                              mouse->source());
        forwarded.setTimestamp(mouse->timestamp());
        QApplication::sendEvent(owner, &forwarded);
        if (guard)
        {
            if (type == QEvent::MouseButtonRelease)
                m_grab = false;
            m_forwarding = false;
        }
        return !windowMove;
    }

    QRectF boundingRectFor(const QRectF &rect) const override
    {
        return rect.united(static_cast<ERate *>(parent())->contentBounds().translated(rect.topLeft()));
    }

    void sourceChanged(ChangeFlags flags) override
    {
        updateBoundingRect();
        QGraphicsEffect::sourceChanged(flags);
    }

    void draw(QPainter *painter) override
    {
        const QPointer<ERate> owner(static_cast<ERate *>(parent()));
        owner->paintRate(*painter);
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
            child->render(painter, QPoint(), QRegion(child->rect()), QWidget::DrawChildren);
            painter->restore();
            if (!owner)
                return;
        }
    }

private:
    void syncHost()
    {
        const auto *owner = qobject_cast<ERate *>(parent());
        auto *host        = owner ? owner->parentWidget() : nullptr;
        if (m_host == host)
            return;
        m_host       = host;
        m_grab       = false;
        m_windowMove = false;
    }

    bool m_grab = false;
    QPointer<QWidget> m_host;
    QPointF m_windowPosition;
    bool m_forwarding       = false;
    bool m_windowMove       = false;
    ulong m_windowTimestamp = 0;
};

ERate::ERate(QWidget *parent)
    : QWidget(parent), m_halfIcon(int(EIcons::IconType::STAR_FILL)), m_voidIcon(int(EIcons::IconType::STAR))
{
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    if (auto *previous = QAccessible::queryAccessibleInterface(this))
        QAccessible::deleteAccessibleInterface(QAccessible::uniqueId(previous));
    QAccessible::registerAccessibleInterface(new RateAccessible(this));
    connect(ETheme::instance(),
            &ETheme::changed,
            this,
            [this]
            {
                updateGeometry();
                update();
                refreshOverflow();
            });
    refreshOverflow();
}
ERate::~ERate()
{
    setGraphicsEffect(nullptr);
}
bool ERate::allowHalf() const
{
    return m_allowHalf;
}
bool ERate::clearable() const
{
    return m_clearable;
}
bool ERate::showText() const
{
    return m_showText;
}
bool ERate::showScore() const
{
    return m_showScore;
}
qreal ERate::spacing() const
{
    return m_spacing;
}
int ERate::halfIcon() const
{
    return m_halfIcon;
}
int ERate::voidIcon() const
{
    return m_voidIcon;
}
QStringList ERate::texts() const
{
    return m_texts;
}
qreal ERate::hoverValue() const
{
    return m_hoverValue;
}
qreal ERate::lowThreshold() const
{
    return m_lowThreshold;
}
qreal ERate::highThreshold() const
{
    return m_highThreshold;
}
ESize ERate::controlSize() const
{
    return m_size;
}
QColor ERate::textColor() const
{
    return m_textColor.isValid() ? m_textColor : EControlStyle::tokens().textRegular;
}
QColor ERate::voidColor() const
{
    return m_voidColor.isValid() ? m_voidColor : EControlStyle::tokens().textDisabled;
}
QColor ERate::activeColor() const
{
    return m_activeColor.isValid() ? m_activeColor : EControlStyle::seed(int(EStyle::Warning));
}
QString ERate::scoreTemplate() const
{
    return m_scoreTemplate;
}
bool ERate::validateEvent() const
{
    return m_validateEvent;
}
void ERate::setHoverValue(qreal value)
{
    m_hoverValue = value;
    update();
}
void ERate::setLowThreshold(qreal value)
{
    m_lowThreshold = value;
    update();
}
void ERate::setHighThreshold(qreal value)
{
    m_highThreshold = value;
    update();
}
void ERate::setValidateEvent(bool enabled)
{
    m_validateEvent = enabled;
}
qreal ERate::currentScore() const
{
    return m_hoverValue >= 0 ? m_hoverValue : m_value;
}
int ERate::disabledVoidIcon() const
{
    return m_disabledVoidIcon < 0 ? m_voidIcon : m_disabledVoidIcon;
}
QColor ERate::disabledVoidColor() const
{
    return m_disabledVoidColor.isValid() ? m_disabledVoidColor
                                         : (m_voidColor.isValid() ? m_voidColor : EControlStyle::tokens().textDisabled);
}
void ERate::setDisabledVoidIcon(int source)
{
    m_disabledVoidIcon = source;
    update();
}
void ERate::setDisabledVoidColor(const QColor &color)
{
    m_disabledVoidColor = color;
    update();
}
QVariant ERate::colorSettings() const
{
    if (!m_colorThresholds.isEmpty())
        return m_colorThresholds;
    QVariantList values;
    for (const auto &color : m_colors)
        values.append(color);
    return values;
}
QVariant ERate::iconSettings() const
{
    if (!m_iconThresholds.isEmpty())
        return m_iconThresholds;
    QVariantList values;
    for (int icon : m_icons)
        values.append(icon);
    return values;
}
void ERate::setColorSettings(const QVariant &settings)
{
    m_colors.clear();
    m_colorThresholds.clear();
    if (settings.userType() == QMetaType::QVariantMap)
        m_colorThresholds = settings.toMap();
    else if (settings.userType() == QMetaType::QVariantList)
        for (const auto &value : settings.toList())
            m_colors.append(value.value<QColor>());
    update();
}
void ERate::setIconSettings(const QVariant &settings)
{
    m_icons.clear();
    m_iconThresholds.clear();
    if (settings.userType() == QMetaType::QVariantMap)
        m_iconThresholds = settings.toMap();
    else if (settings.userType() == QMetaType::QVariantList)
        for (const auto &value : settings.toList())
            m_icons.append(value.toInt());
    update();
}
QVariant ERate::thresholdValue(const QVariantMap &settings, const QVariant &fallback) const
{
    QMap<double, QVariant> ordered;
    for (auto it = settings.cbegin(); it != settings.cend(); ++it)
    {
        bool valid       = false;
        const double key = it.key().toDouble(&valid);
        if (valid && std::isfinite(key))
            ordered.insert(key, it.value());
    }
    for (auto it = ordered.cbegin(); it != ordered.cend(); ++it)
    {
        const auto entry = it.value().toMap();
        if (entry.value(QStringLiteral("excluded")).toBool() ? currentScore() < it.key() : currentScore() <= it.key())
            return entry.isEmpty() ? it.value() : entry.value(QStringLiteral("value"));
    }
    return fallback;
}
QColor ERate::currentColor() const
{
    const QColor fallback = m_activeColor.isValid() ? m_activeColor : EControlStyle::seed(int(EStyle::Warning));
    const QColor value =
        m_colorThresholds.isEmpty()
            ? (m_colors.isEmpty() ? fallback : m_colors.value(thresholdIndex(m_colors.size()), fallback))
            : thresholdValue(m_colorThresholds, fallback).value<QColor>();
    return value.isValid() ? value : fallback;
}
int ERate::currentIcon() const
{
    const int fallback = int(EIcons::IconType::STAR_FILL);
    return m_iconThresholds.isEmpty()
               ? (m_icons.isEmpty() ? fallback : m_icons.value(thresholdIndex(m_icons.size()), fallback))
               : thresholdValue(m_iconThresholds, fallback).toInt();
}
qreal ERate::value() const
{
    return m_value;
}
int ERate::maximum() const
{
    return m_maximum;
}
bool ERate::readOnly() const
{
    return m_readOnly;
}
void ERate::setMaximum(int maximum)
{
    if (m_maximum == maximum)
        return;
    m_maximum = maximum;
    const QPointer<ERate> guard(this);
    if (m_value > qMax(0, maximum))
        setValue(qMax(0, maximum));
    if (!guard)
        return;
    updateGeometry();
    update();
    refreshOverflow();
}
void ERate::setReadOnly(bool readOnly)
{
    if (m_readOnly == readOnly)
        return;
    m_readOnly = readOnly;
    if (readOnly)
    {
        m_pressIndex = -1;
        resetCurrentValue();
    }
    setCursor(readOnly ? Qt::ArrowCursor : Qt::PointingHandCursor);
}
void ERate::setValue(qreal value)
{
    if (m_value == value)
        return;
    m_value               = qIsFinite(value) ? qBound(qreal(0), value, qreal(qMax(0, m_maximum))) : 0;
    const bool normalized = m_value != value;
    updateGeometry();
    update();
    const QPointer<ERate> guard(this);
    refreshOverflow();
    if (!guard)
        return;
    emit valueChanged(m_value);
    if (guard && normalized)
        emit valueChanged(m_value);
}
void ERate::resetCurrentValue()
{
    m_hoverValue = -1;
    update();
}
bool ERate::setCurrentValue(qreal value)
{
    if (!isEnabled() || m_readOnly || !qIsFinite(value))
        return false;
    m_hoverValue = qBound(qreal(0), value, qreal(qMax(0, m_maximum)));
    update();
    return true;
}
bool ERate::setRating(qreal value)
{
    if (!isEnabled() || m_readOnly || !qIsFinite(value))
        return false;
    value = qBound(qreal(0), value, qreal(qMax(0, m_maximum)));
    QPointer<ERate> guard(this);
    setValue(m_clearable && m_value == value ? 0 : value);
    if (guard)
        emit rated(m_value);
    return true;
}
int ERate::starWidth() const
{
    return (m_size == ESize::Small ? 12 : 14) + 6;
}
QString ERate::displayText() const
{
    if (m_showScore)
    {
        QString text    = m_scoreTemplate;
        const int index = text.indexOf("{value}");
        if (index >= 0)
        {
            QString value = QLocale::c().toString(
                m_value, m_value != 0 && m_value < 1e-6 ? 'e' : 'f', QLocale::FloatingPointShortest);
            value.replace(QRegularExpression("e([+-])0+"), "e\\1");
            text.replace(index, 7, value);
        }
        return text;
    }
    return m_showText ? m_texts.value(qMax(0, int(std::ceil(m_value)) - 1)) : QString();
}
QSize ERate::sizeHint() const
{
    const int count   = qMax(0, m_maximum);
    const qreal stars = count * qreal(starWidth()) + qMax(0, count - 1) * m_spacing;
    return QSize(
        qCeil(stars +
              (m_showScore || m_showText ? rateLabel(nullptr, displayText(), textColor()).width() + m_spacing : 0)),
        EControlStyle::height(int(m_size)));
}
void ERate::setSize(ESize size)
{
    const QPointer<ERate> guard(this);
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    if (!guard)
        return;
    m_size = size;
    updateGeometry();
    update();
    refreshOverflow();
}
void ERate::setSpacing(int spacing)
{
    setSpacing(qreal(spacing));
}
void ERate::setSpacing(qreal spacing)
{
    if (!std::isfinite(spacing))
        return;
    m_spacing = spacing;
    updateGeometry();
    update();
    refreshOverflow();
}
void ERate::setAllowHalf(bool allowHalf)
{
    m_allowHalf = allowHalf;
}
void ERate::setClearable(bool clearable)
{
    m_clearable = clearable;
}
void ERate::setShowText(bool visible)
{
    m_showText = visible;
    updateGeometry();
    update();
    refreshOverflow();
}
void ERate::setShowScore(bool visible)
{
    m_showScore = visible;
    updateGeometry();
    update();
    refreshOverflow();
}
void ERate::setVoidIcon(int source)
{
    m_voidIcon = source;
    update();
}
void ERate::setHalfIcon(int source)
{
    m_halfIcon = source;
    update();
}
void ERate::setVoidColor(const QColor &color)
{
    m_voidColor = color;
    update();
}
void ERate::setTextColor(const QColor &color)
{
    m_textColor = color;
    update();
}
void ERate::setActiveColor(const QColor &color)
{
    m_activeColor = color;
    update();
}
void ERate::setTexts(const QStringList &texts)
{
    m_texts = texts;
    updateGeometry();
    update();
    refreshOverflow();
}
void ERate::setColors(const QList<QColor> &colors)
{
    m_colorThresholds.clear();
    m_colors = colors;
    update();
}
void ERate::setIcons(const QList<int> &icons)
{
    m_iconThresholds.clear();
    m_icons = icons;
    update();
}
void ERate::setScoreTemplate(const QString &text)
{
    m_scoreTemplate = text;
    updateGeometry();
    update();
    refreshOverflow();
}
void ERate::setThresholds(qreal low, qreal high)
{
    if (qIsFinite(low) && qIsFinite(high))
    {
        m_lowThreshold  = low;
        m_highThreshold = high;
        update();
    }
}
int ERate::thresholdIndex(int count) const
{
    const qreal score = m_hoverValue >= 0 ? m_hoverValue : m_value;
    return count == 3 ? score <= m_lowThreshold    ? 0
                        : score >= m_highThreshold ? 2
                                                   : 1
                      : int(qBound(qreal(0), std::ceil(score) - 1, qreal(qMax(0, count - 1))));
}
void ERate::drawOverflow(QPainter &painter, QWidget *host) const
{
    if (!isVisibleTo(host) || graphicsEffect() && graphicsEffect()->isEnabled())
        return;
    const QWidget *child = this;
    while (child->parentWidget() != host && qobject_cast<const EContainer *>(child->parentWidget()))
        child = child->parentWidget();
    if (child->parentWidget() != host)
        return;
    painter.save();
    painter.setClipRegion(QRegion(host->rect()).subtracted(QRegion(child->geometry())));
    painter.translate(mapTo(host, QPoint()));
    paintRate(painter);
    painter.restore();
}
void ERate::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    if (!graphicsEffect() || !graphicsEffect()->isEnabled())
        paintRate(painter);
}
QRectF ERate::contentBounds() const
{
    const int count   = qMax(0, m_maximum);
    const qreal stars = count * qreal(starWidth()) + qMax(0, count - 1) * m_spacing;
    const qreal last  = qMax(0, count - 1) * (starWidth() + m_spacing);
    QRectF bounds(
        qMin(qreal(0), last), 0, count ? qAbs(last) + starWidth() : 0, count ? EControlStyle::height(int(m_size)) : 0);
    if (m_showText || m_showScore)
    {
        const auto size = rateLabel(nullptr, displayText(), textColor());
        bounds          = bounds.united(
            QRectF(stars + m_spacing, qRound(height() / 2.) - qRound(size.height() / 2.), size.width(), size.height()));
    }
    return bounds;
}
void ERate::refreshOverflow()
{
    const QPointer<ERate> guard(this);
    auto *effect = dynamic_cast<RateOverflowEffect *>(graphicsEffect());
    if (!graphicsEffect())
    {
        effect = new RateOverflowEffect(this);
        setGraphicsEffect(effect);
        if (!guard)
            return;
    }
    if (effect)
    {
        effect->setEnabled(!QRectF(rect()).contains(contentBounds()));
        if (guard)
            effect->refresh();
    }
}
void ERate::paintRate(QPainter &painter) const
{
    const auto tokens   = EControlStyle::tokens();
    const qreal score   = m_hoverValue >= 0 ? m_hoverValue : m_value;
    const int diameter  = starWidth();
    const bool inactive = !isEnabled() || m_readOnly;
    const QColor empty  = inactive ? disabledVoidColor() : (m_voidColor.isValid() ? m_voidColor : tokens.textDisabled);
    const QColor active = currentColor();
    const int icon      = currentIcon();
    for (int index = 0; index < m_maximum; ++index)
    {
        const int implicitHeight = EControlStyle::height(int(m_size));
        const QRectF box(index * (diameter + m_spacing), 0, diameter, implicitHeight);
        QFont glyphFont("EIcons");
        glyphFont.setWeight(QFont::Normal);
        glyphFont.setPixelSize(diameter);
        const int glyphHeight = QFontMetrics(glyphFont).height();
        const QRectF emptyBox(box.x(), qRound(implicitHeight / 2.) - qRound(glyphHeight / 2.), diameter, glyphHeight);
        EControlStyle::drawIcon(painter, emptyBox, inactive ? disabledVoidIcon() : m_voidIcon, empty, diameter);
        const qreal fraction = qBound(qreal(0), score - index, qreal(1));
        if (fraction > 0)
        {
            painter.save();
            painter.setClipRegion(
                QRegion(QRect(0, 0, qRound(diameter * fraction), implicitHeight)).translated(qRound(box.x()), 0),
                Qt::IntersectClip);
            painter.setOpacity(isEnabled() ? 1 : .5);
            EControlStyle::drawIcon(painter, box, fraction < 1 ? m_halfIcon : icon, active, diameter);
            painter.restore();
        }
    }
    if (m_showText || m_showScore)
    {
        const int count  = qMax(0, m_maximum);
        const qreal left = count * qreal(diameter) + qMax(0, count - 1) * m_spacing + m_spacing;
        rateLabel(&painter, displayText(), textColor(), left, height() / 2.);
    }
}
qreal ERate::scoreAt(const QPointF &point) const
{
    if (!std::isfinite(point.x()) || !std::isfinite(point.y()) || point.y() < 0 ||
        point.y() >= EControlStyle::height(int(m_size)))
        return -1;
    for (int index = qMax(0, m_maximum) - 1; index >= 0; --index)
    {
        const qreal x = point.x() - qreal(index) * (starWidth() + m_spacing);
        if (x >= 0 && x < starWidth())
            return index + (m_allowHalf && x < starWidth() / 2. ? .5 : 1);
    }
    return -1;
}
void ERate::mouseMoveEvent(QMouseEvent *event)
{
    const auto point = event->localPos();
    if (m_pressIndex >= 0)
    {
        const qreal x = point.x() - qreal(m_pressIndex) * (starWidth() + m_spacing);
        setCurrentValue(m_pressIndex + (m_allowHalf && x < starWidth() / 2. ? .5 : 1));
        return;
    }
    const qreal score  = scoreAt(point);
    const int index    = score < 0 ? -1 : int(std::ceil(score)) - 1;
    const bool entered = index != m_hoverIndex;
    if (entered)
    {
        m_hoverIndex = index;
        resetCurrentValue();
    }
    if (score >= 0 && (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0) || !entered))
        setCurrentValue(score);
}
void ERate::mousePressEvent(QMouseEvent *event)
{
    const qreal score = scoreAt(event->localPos());
    m_pressIndex =
        isEnabled() && !m_readOnly && event->button() == Qt::LeftButton && score >= 0 ? int(std::ceil(score)) - 1 : -1;
}
void ERate::mouseReleaseEvent(QMouseEvent *event)
{
    const qreal score = scoreAt(event->localPos());
    const int pressed = m_pressIndex;
    m_pressIndex      = -1;
    if (event->button() != Qt::LeftButton || score < 0 || pressed != int(std::ceil(score)) - 1 || !isEnabled() ||
        m_readOnly)
        return;
    const QPointer<ERate> guard(this);
    setFocus(Qt::MouseFocusReason);
    if (guard)
        setRating(score);
}
void ERate::keyPressEvent(QKeyEvent *event)
{
    const qreal step = m_allowHalf ? .5 : 1;
    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_Down)
        setRating(m_value - step);
    else if (event->key() == Qt::Key_Right || event->key() == Qt::Key_Up)
        setRating(m_value + step);
    else
        QWidget::keyPressEvent(event);
}
bool ERate::event(QEvent *event)
{
    if (event->type() == QEvent::Leave || event->type() == QEvent::EnabledChange)
    {
        m_hoverIndex = -1;
        resetCurrentValue();
    }
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    if (event->type() == QEvent::Enter)
    {
        const qreal score = scoreAt(static_cast<QEnterEvent *>(event)->position());
        m_hoverIndex      = score < 0 ? -1 : int(std::ceil(score)) - 1;
        if (score >= 0)
            setCurrentValue(score);
    }
#endif
    if (event->type() == QEvent::EnabledChange && !isEnabled() || event->type() == QEvent::Hide ||
        event->type() == QEvent::UngrabMouse)
        m_pressIndex = -1;
    if (event->type() == QEvent::Resize || event->type() == QEvent::Show)
    {
        const QPointer<ERate> guard(this);
        refreshOverflow();
        if (!guard)
            return true;
    }
    return QWidget::event(event);
}
EInputTag::EInputTag(QWidget *parent) : QWidget(parent), m_input(new EInput(this)), m_clear(new ETextButton(this))
{
    setAttribute(Qt::WA_Hover);
    setFocusProxy(m_input);
    m_input->setSurfaceVisible(false);
    m_input->setObjectName(QStringLiteral("inputTagEditor"));
    m_input->installEventFilter(this);
    m_clear->setIconSource(int(EIcons::IconType::XMARK));
    m_clear->setIconSize(12);
    m_clear->setFixedSize(24, 24);
    m_clear->setProperty("euiButtonBackground", QColor(Qt::transparent));
    m_clear->setAccessibleName(EConfigProvider::textFor(this, "ClearAll"));
    connect(m_clear, &QPushButton::clicked, this, [this] { clear(); });
    connect(m_input,
            &QLineEdit::textEdited,
            this,
            [this](const QString &text)
            {
                if (!m_delimiter.isEmpty() && text.contains(m_delimiter))
                {
                    const QStringList parts = text.split(m_delimiter);
                    QPointer<EInputTag> guard(this);
                    for (int index = 0; index + 1 < parts.size(); ++index)
                    {
                        addTag(parts[index]);
                        if (!guard)
                            return;
                    }
                    m_input->setText(parts.last());
                }
            });
    connect(ETheme::instance(), &ETheme::changed, this, [this] { refreshEditor(); });
    rebuildTags();
}
EInput *EInputTag::editor() const
{
    return m_input;
}
int EInputTag::maximum() const
{
    return m_maximum;
}
bool EInputTag::closable() const
{
    return m_closable;
}
bool EInputTag::clearable() const
{
    return m_clearable;
}
bool EInputTag::draggable() const
{
    return m_draggable;
}
QString EInputTag::delimiter() const
{
    return m_delimiter;
}
int EInputTag::validationState() const
{
    return m_validationState;
}
QString EInputTag::validationMessage() const
{
    return m_validationMessage;
}
void EInputTag::setValidationState(int state)
{
    m_validationState = qBound(0, state, 3);
    update();
}
void EInputTag::setValidationMessage(const QString &message)
{
    m_validationMessage = message;
    setToolTip(message);
    setAccessibleDescription(message);
}
QStringList EInputTag::values() const
{
    return m_values;
}
void EInputTag::setValues(const QStringList &values)
{
    if (m_values == values)
        return;
    m_values = values;
    QPointer<EInputTag> guard(this);
    const auto current = m_values;
    rebuildTags();
    if (guard && m_values == current)
        emit valuesChanged(current);
}
bool EInputTag::addTag(const QString &text)
{
    const QString tag = text.trimmed();
    if (!isEnabled() || tag.isEmpty() || m_values.contains(tag) || m_maximum > 0 && m_values.size() >= m_maximum)
        return false;
    QPointer<EInputTag> guard(this);
    setValues(m_values + QStringList{tag});
    if (guard)
        emit added(tag);
    return true;
}
bool EInputTag::removeTag(int index)
{
    if (!isEnabled() || !m_closable || index < 0 || index >= m_values.size())
        return false;
    auto values       = m_values;
    const QString tag = values.takeAt(index);
    QPointer<EInputTag> guard(this);
    setValues(values);
    if (guard)
        emit removed(tag);
    return true;
}
bool EInputTag::moveTag(int from, int to)
{
    if (!isEnabled() || from < 0 || to < 0 || from >= m_values.size() || to >= m_values.size())
        return false;
    auto values = m_values;
    values.move(from, to);
    QPointer<EInputTag> guard(this);
    setValues(values);
    if (guard)
        emit reordered(from, to);
    return true;
}
bool EInputTag::clear()
{
    if (!isEnabled() || !m_clearable)
        return false;
    QPointer<EInputTag> guard(this);
    setValues({});
    if (guard)
        emit cleared();
    return true;
}
void EInputTag::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    rebuildTags();
}
void EInputTag::setMaximum(int maximum)
{
    m_maximum = maximum;
    refreshEditor();
}
void EInputTag::setClosable(bool closable)
{
    m_closable = closable;
    rebuildTags();
}
void EInputTag::setDraggable(bool draggable)
{
    m_draggable = draggable;
}
void EInputTag::setClearable(bool clearable)
{
    m_clearable = clearable;
    refreshEditor();
}
void EInputTag::setTrigger(Qt::Key key)
{
    m_trigger = key;
}
void EInputTag::setDelimiter(const QString &delimiter)
{
    m_delimiter = delimiter;
}
void EInputTag::setPlaceholderText(const QString &text)
{
    m_input->setPlaceholderText(text);
}
void EInputTag::setCollapseTags(bool collapse, int maximum)
{
    m_collapse        = collapse;
    m_maxCollapseTags = qMax(1, maximum);
    rebuildTags();
}
void EInputTag::setPrefixWidget(QWidget *widget)
{
    if (m_prefix == widget)
        return;
    if (widget && (widget == this || widget->isAncestorOf(this) || widget == m_input || widget == m_clear ||
                   widget == m_suffix || m_tags.contains(widget) || m_input->isAncestorOf(widget) ||
                   m_clear->isAncestorOf(widget) || m_prefix && m_prefix->isAncestorOf(widget)))
        return;
    const QPointer<EInputTag> guard(this);
    const QPointer<QWidget> incoming(widget);
    delete m_prefix.data();
    if (!guard)
        return;
    m_prefix = incoming;
    if (m_prefix)
        m_prefix->setParent(this);
    if (guard)
        rebuildTags();
}
void EInputTag::setSuffixWidget(QWidget *widget)
{
    if (m_suffix == widget)
        return;
    if (widget && (widget == this || widget->isAncestorOf(this) || widget == m_input || widget == m_clear ||
                   widget == m_prefix || m_tags.contains(widget) || m_input->isAncestorOf(widget) ||
                   m_clear->isAncestorOf(widget) || m_suffix && m_suffix->isAncestorOf(widget)))
        return;
    const QPointer<EInputTag> guard(this);
    const QPointer<QWidget> incoming(widget);
    delete m_suffix.data();
    if (!guard)
        return;
    m_suffix = incoming;
    if (m_suffix)
        m_suffix->setParent(this);
    if (guard)
        rebuildTags();
}
void EInputTag::setTagDelegate(std::function<QWidget *(const QString &, int, QWidget *)> factory)
{
    m_factory = std::move(factory);
    rebuildTags();
}
void EInputTag::rebuildTags()
{
    const auto revision = ++m_tagRevision;
    if (m_rebuilding)
        return;
    m_rebuilding = true;
    const QPointer<EInputTag> guard(this);
    const auto stale = [&]
    {
        if (!guard)
            return true;
        if (revision == m_tagRevision)
            return false;
        m_rebuilding = false;
        QTimer::singleShot(0, this, &EInputTag::rebuildTags);
        return true;
    };
    const auto values  = m_values;
    const auto factory = m_factory;
    QSet<QWidget *> existingWidgets;
    for (auto *widget : findChildren<QWidget *>())
        existingWidgets.insert(widget);
    for (auto *widget = static_cast<QWidget *>(this); widget; widget = widget->parentWidget())
        existingWidgets.insert(widget);
    const auto oldTags = m_tags;
    m_tags.clear();
    m_flow.clear();
    for (const auto &tag : oldTags)
    {
        if (!tag)
            continue;
        tag->removeEventFilter(this);
        disconnect(tag, nullptr, this, nullptr);
        tag->deleteLater();
    }
    for (const auto &tag : oldTags)
    {
        if (!tag)
            continue;
        tag->setProperty("tagIndex", QVariant());
        if (stale())
            return;
        if (tag)
            tag->hide();
        if (stale())
            return;
    }
    if (m_prefix)
        m_flow.append(m_prefix);
    const int shown = m_collapse ? qMin(values.size(), m_maxCollapseTags) : values.size();
    for (int index = 0; index < shown; ++index)
    {
        QWidget *created = nullptr;
        try
        {
            if (factory)
                created = factory(values[index], index, this);
        }
        catch (...)
        {
        }
        if (!guard)
        {
            if (created && !existingWidgets.contains(created))
                created->deleteLater();
            return;
        }
        QPointer<QWidget> widget(created);
        if (stale())
        {
            if (widget && !existingWidgets.contains(widget))
                widget->deleteLater();
            return;
        }
        if (widget && (existingWidgets.contains(widget) || m_tags.contains(widget) || widget->isAncestorOf(this)))
            widget = nullptr;
        if (!widget)
        {
            auto *tag = new ETag(this);
            tag->setText(values[index]);
            tag->setSize(m_size);
            tag->setClosable(m_closable);
            connect(tag, &ETag::closed, this, [this, index] { removeTag(index); });
            widget = tag;
        }
        m_tags.append(widget);
        widget->setParent(this);
        if (stale())
            return;
        if (!widget)
            continue;
        widget->setProperty("tagIndex", index);
        if (stale())
            return;
        if (!widget)
            continue;
        widget->installEventFilter(this);
        widget->show();
        if (stale())
            return;
        if (widget)
            m_flow.append(widget);
    }
    if (shown < values.size())
    {
        auto *tag = new ETag(this);
        tag->setText("+" + QString::number(values.size() - shown));
        m_tags.append(tag);
        m_flow.append(tag);
        tag->show();
        if (stale())
            return;
    }
    if (m_suffix)
        m_flow.append(m_suffix);
    m_flow.append(m_input);
    m_rebuilding = false;
    refreshEditor();
}
void EInputTag::refreshEditor()
{
    const QPointer<EInputTag> guard(this);
    const auto revision = m_tagRevision;
    const auto stale    = [&] { return !guard || revision != m_tagRevision; };
    m_input->setSize(m_size);
    if (stale())
        return;
    const int height = m_size == ESize::Small ? 20 : m_size == ESize::Large ? 32 : 24;
    m_input->setStyleSheet(m_input->styleSheet() +
                           QStringLiteral("EUI--EInput {min-height:%1px;max-height:%1px;}").arg(height - 2));
    if (stale())
        return;
    m_input->setEnabled(m_maximum <= 0 || m_values.size() < m_maximum);
    if (stale())
        return;
    m_clear->setVisible(m_clearable && !m_values.isEmpty());
    if (stale())
        return;
    arrange(width(), true);
    if (stale())
        return;
    updateGeometry();
    update();
}
int EInputTag::arrange(int width, bool apply) const
{
    const bool clear    = m_clearable && !m_values.isEmpty();
    const int available = qMax(0, width - 4 - (clear ? 32 : 4));
    const int rowHeight = m_size == ESize::Small ? 20 : m_size == ESize::Large ? 32 : 24;
    const QPointer<const EInputTag> guard(this);
    const auto revision = m_tagRevision;
    const auto flow     = m_flow;
    const auto stale    = [&] { return !guard || revision != m_tagRevision; };
    qreal x             = 0;
    int y               = 0;
    int height          = 0;
    for (const auto &widget : flow)
    {
        if (!widget)
            continue;
        // Keep the unrounded tag width through wrapping. Custom delegates retain their own size hints.
        auto *tag       = typeid(*widget.data()) == typeid(ETag) ? static_cast<ETag *>(widget.data()) : nullptr;
        const auto hint = tag ? tag->implicitSize() : QSizeF(widget->sizeHint());
        if (stale())
            return 0;
        if (!widget)
            continue;
        const qreal w = widget == m_input ? qMin(120, available) : qBound<qreal>(0, hint.width(), available);
        const int h =
            widget == m_input || widget == m_prefix || widget == m_suffix ? rowHeight : qMax(0, int(hint.height()));
        if (x > 0 && x + w > available)
        {
            x = 0;
            y += height + 6;
            height = 0;
        }
        if (apply)
        {
            if (tag)
            {
                tag->m_label->setProperty("euiTextOffsetX", x - qRound(x));
                if (stale() || !widget)
                    return 0;
                tag->m_close->setProperty("euiTextOffsetX", x - qRound(x) + w - qCeil(w));
                if (stale() || !widget)
                    return 0;
            }
            widget->setGeometry(qRound(x) + 4, y + 4, qCeil(w), h);
            if (stale())
                return 0;
            if (widget)
                widget->show();
            if (stale())
                return 0;
        }
        height = qMax(height, h);
        x += w + 6;
    }
    if (apply)
        m_clear->move(width - 28, (this->height() - 24) / 2);
    return y + height + 8;
}
QSize EInputTag::sizeHint() const
{
    return QSize(320, heightForWidth(320));
}
bool EInputTag::hasHeightForWidth() const
{
    return true;
}
int EInputTag::heightForWidth(int width) const
{
    return arrange(width, false);
}
bool EInputTag::event(QEvent *event)
{
    const QPointer<EInputTag> guard(this);
    const bool result = QWidget::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::Resize)
        arrange(width(), true);
    if (!guard)
        return result;
    if (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave)
        update();
    return result;
}
void EInputTag::paintEvent(QPaintEvent *)
{
    const auto tokens = EControlStyle::tokens();
    QPainter painter(this);
    const int state     = property("euiInvalid").toBool() ? 3 : m_validationState;
    const QColor border = !isEnabled()          ? tokens.borderDisabled
                          : state               ? EControlStyle::seed(state == 1   ? 2
                                                        : state == 2 ? 4
                                                                     : 5)
                          : m_input->hasFocus() ? ETheme::instance()->primary()
                          : underMouse()        ? tokens.borderHover
                                                : tokens.border;
    EControlStyle::drawSurface(painter, rect(), 4, isEnabled() ? tokens.surface : tokens.surfaceDisabled, border);
}
bool EInputTag::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_input)
    {
        if (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
            update();
        if (event->type() == QEvent::KeyPress)
        {
            const auto *key = static_cast<QKeyEvent *>(event);
            if (key->key() == m_trigger || m_trigger == Qt::Key_Return && key->key() == Qt::Key_Enter)
            {
                QPointer<EInputTag> guard(this);
                if (addTag(m_input->text()) && guard)
                    m_input->clear();
                return true;
            }
            if (key->key() == Qt::Key_Backspace && m_input->text().isEmpty() && !m_values.isEmpty())
            {
                removeTag(m_values.size() - 1);
                return true;
            }
        }
    }
    auto *tag = qobject_cast<QWidget *>(object);
    if (tag && tag->property("tagIndex").isValid() && m_draggable && isEnabled())
    {
        const int index = tag->property("tagIndex").toInt();
        if (event->type() == QEvent::MouseButtonPress)
        {
            const auto *mouse = static_cast<QMouseEvent *>(event);
            if (mouse->button() == Qt::LeftButton)
            {
                m_dragFrom  = index;
                m_dragStart = tag->mapTo(this, mouse->pos());
                m_dragging  = false;
            }
        }
        if (event->type() == QEvent::MouseMove && m_dragFrom >= 0)
        {
            const auto *mouse = static_cast<QMouseEvent *>(event);
            m_dragging        = m_dragging || (tag->mapTo(this, mouse->pos()) - m_dragStart).manhattanLength() >=
                                           QApplication::startDragDistance();
            if (m_dragging)
                return true;
        }
        if (event->type() == QEvent::MouseButtonRelease && m_dragFrom >= 0)
        {
            const int from = m_dragFrom;
            m_dragFrom     = -1;
            if (m_dragging)
            {
                m_dragging         = false;
                const QPoint point = tag->mapTo(this, static_cast<QMouseEvent *>(event)->pos());
                const auto targets = m_tags;
                for (const auto &target : targets)
                    if (target && target->property("tagIndex").isValid() && target->geometry().contains(point))
                    {
                        moveTag(from, target->property("tagIndex").toInt());
                        break;
                    }
                return true;
            }
        }
    }
    return QWidget::eventFilter(object, event);
}
EInputOtp::EInputOtp(QWidget *parent) : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    connect(ETheme::instance(), &ETheme::changed, this, &EInputOtp::refreshCells);
    refreshCells();
}
int EInputOtp::length() const
{
    return m_length;
}
bool EInputOtp::masked() const
{
    return m_masked;
}
bool EInputOtp::numericOnly() const
{
    return m_numericOnly;
}
QString EInputOtp::text() const
{
    return m_value;
}
QString EInputOtp::value() const
{
    return m_value;
}
void EInputOtp::clear()
{
    setValue(QString());
}
QString EInputOtp::normalized(const QString &text) const
{
    QString value = text;
    if (m_numericOnly)
        value.remove(QRegularExpression(QStringLiteral("[^0-9]")));
    return value.left(qMax(1, m_length));
}
void EInputOtp::setText(const QString &text)
{
    setValue(text);
}
void EInputOtp::setValue(const QString &value)
{
    const QString result = normalized(value);
    if (m_value == result)
        return;
    m_value = result;
    QPointer<EInputOtp> guard(this);
    refreshCells();
    if (guard && m_value == result)
        emit valueChanged(m_value);
}
void EInputOtp::setLength(int length)
{
    m_length = length;
    QPointer<EInputOtp> guard(this);
    setValue(m_value);
    if (guard)
        refreshCells();
}
void EInputOtp::setNumericOnly(bool numericOnly)
{
    m_numericOnly = numericOnly;
    QPointer<EInputOtp> guard(this);
    setValue(m_value);
    if (guard)
        refreshCells();
}
void EInputOtp::setMasked(bool masked)
{
    m_masked = masked;
    refreshCells();
}
void EInputOtp::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    refreshCells();
}
QSize EInputOtp::sizeHint() const
{
    const int height = EControlStyle::height(int(m_size));
    const int count  = qMax(1, m_length);
    return QSize(count * height + (count - 1) * 8, height);
}
bool EInputOtp::inputAt(int index, const QString &text)
{
    if (!isEnabled() || index < 0 || index >= qMax(1, m_length))
        return false;
    const QString token = normalized(text);
    if (!text.isEmpty() && token.isEmpty())
        return false;
    const int position = qMin(index, m_value.size());
    QPointer<EInputOtp> guard(this);
    setValue(m_value.left(position) + token + m_value.mid(position + qMax(1, token.size())));
    if (!guard)
        return true;
    const int next = qMin(qMax(1, m_length) - 1, position + token.size());
    if (!m_cells[next])
        refreshCells();
    if (!guard)
        return true;
    const int target = qMin(qMax(1, m_length) - 1, position + token.size());
    if (target < m_cells.size() && m_cells[target])
        m_cells[target]->setFocus();
    if (guard && m_value.size() == qMax(1, m_length))
        emit completed(m_value);
    return true;
}
void EInputOtp::refreshCells()
{
    QPointer<EInputOtp> guard(this);
    const int revision = ++m_cellRevision;
    const auto current = [&] { return guard && m_cellRevision == revision; };
    const int count    = qMax(1, m_length);
    while (m_cells.size() > count)
    {
        auto input = m_cells.takeLast();
        if (input)
        {
            input->removeEventFilter(this);
            input->deleteLater();
            input->hide();
            if (input)
                input->setObjectName(QString());
        }
        if (!current())
            return;
    }
    while (m_cells.size() < count)
        m_cells.append(nullptr);
    const int height = EControlStyle::height(int(m_size));
    for (int index = 0; index < count; ++index)
    {
        if (!m_cells[index])
        {
            auto *input = new EInput(this);
            input->setObjectName(QStringLiteral("otpDigit%1").arg(index));
            input->setAlignment(Qt::AlignCenter);
            input->installEventFilter(this);
            connect(input,
                    &QLineEdit::textEdited,
                    this,
                    [this, index](const QString &text)
                    {
                        QPointer<EInputOtp> owner(this);
                        inputAt(index, text);
                        if (owner)
                            refreshCells();
                    });
            m_cells[index] = input;
        }
        const auto input = m_cells[index];
        const auto alive = [&] { return current() && input; };
        input->setSize(m_size);
        if (!alive())
            return;
        input->setStyleSheet(input->styleSheet() +
                             QStringLiteral("EUI--EInput,EUI--EInput:hover,EUI--EInput:focus,EUI--EInput:disabled "
                                            "{padding-left:4px;padding-right:4px;}"));
        if (!alive())
            return;
        input->setGeometry(index * (height + 8), 0, height, height);
        if (!alive())
            return;
        input->setMaxLength(count);
        if (!alive())
            return;
        input->setEchoMode(m_masked ? QLineEdit::Password : QLineEdit::Normal);
        if (!alive())
            return;
        input->setInputMethodHints(m_numericOnly ? Qt::ImhDigitsOnly : Qt::ImhNone);
        if (!alive())
            return;
        input->setText(m_value.mid(index, 1));
        if (!alive())
            return;
        input->show();
        if (!alive())
            return;
    }
    setFocusProxy(m_cells.first());
    if (current())
        updateGeometry();
}
bool EInputOtp::event(QEvent *event)
{
    QPointer<EInputOtp> guard(this);
    const bool result = QWidget::event(event);
    if (guard && event->type() == QEvent::Resize)
        refreshCells();
    return result;
}
bool EInputOtp::eventFilter(QObject *object, QEvent *event)
{
    auto *input     = qobject_cast<EInput *>(object);
    const int index = m_cells.indexOf(input);
    if (index >= 0 && event->type() == QEvent::FocusIn)
    {
        QPointer<EInput> cell(input);
        QPointer<EInputOtp> guard(this);
        input->selectAll();
        if (!guard || !cell)
            return true;
    }
    if (index > 0 && event->type() == QEvent::KeyPress && input->text().isEmpty() &&
        static_cast<QKeyEvent *>(event)->key() == Qt::Key_Backspace)
    {
        if (m_cells[index - 1])
            m_cells[index - 1]->setFocus();
        return true;
    }
    return QWidget::eventFilter(object, event);
}
}
