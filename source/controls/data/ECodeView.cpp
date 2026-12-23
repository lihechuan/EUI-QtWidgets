#include <cmath>
#include <QtMath>
#include <QScreen>
#include <QPainter>
#include <QKeyEvent>
#include <QClipboard>
#include <QScrollBar>
#include <QTextBlock>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QApplication>
#include <QFontDatabase>
#include <QTextDocument>
#include <QSyntaxHighlighter>
#include <QAbstractTextDocumentLayout>

#include "EData.h"
#include "ETextTools.h"
#include "../../EIcons.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
QVector<QTextLayout::FormatRange>
codeFormats(const QString &code, const QVariantMap &colors, bool highlight, const QString &language);

int fontPixelSize(const QFont &font)
{
    if (font.pixelSize() >= 0)
        return font.pixelSize();
    const auto *screen = QGuiApplication::primaryScreen();
    const int dpi      = QCoreApplication::testAttribute(Qt::AA_Use96Dpi) ? 96
                         : screen                                         ? qRound(screen->logicalDotsPerInchY())
                                                                          : 100;
    // QML truncates point-size conversion before sizing paragraphs and gutters.
    return int(font.pointSizeF() * dpi / 72.);
}

class CodeDocumentLayout : public QPlainTextDocumentLayout
{
public:
    explicit CodeDocumentLayout(QTextDocument *document);

    qreal contentHeight() const;
    QTextDocument *textDocument();
    QRectF blockBoundingRect(const QTextBlock &block) const override;
    void refresh(qreal lineHeight, const QVariantMap &colors, bool highlight, const QString &language);

private:
    qreal m_lineHeight    = 22;
    qreal m_contentHeight = 0;
    QTextDocument m_textDocument;
    QVector<qreal> m_linePositions;
};

CodeDocumentLayout::CodeDocumentLayout(QTextDocument *document) : QPlainTextDocumentLayout(document)
{
}
qreal CodeDocumentLayout::contentHeight() const
{
    return m_contentHeight;
}
QTextDocument *CodeDocumentLayout::textDocument()
{
    return &m_textDocument;
}
void CodeDocumentLayout::refresh(qreal lineHeight, const QVariantMap &colors, bool highlight, const QString &language)
{
    m_lineHeight = qMax(qreal(fontPixelSize(document()->defaultFont())), lineHeight);
    QString text = document()->toPlainText().toHtmlEscaped();
    text.replace('\t', "&nbsp;&nbsp;&nbsp;&nbsp;");
    text.replace(' ', "&nbsp;");
    text.replace('\n', "<br/>");
    auto &metrics = m_textDocument;
    metrics.setDocumentMargin(0);
    metrics.setDefaultFont(document()->defaultFont());
    metrics.setUseDesignMetrics(true);
    metrics.setHtml(QString("<p style=\"margin:0;line-height:%1px;-qt-line-height-type:fixed\">%2</p>")
                        .arg(m_lineHeight)
                        .arg(text));
    QTextCursor cursor(&metrics);
    cursor.beginEditBlock();
    for (const auto &range : codeFormats(document()->toPlainText(), colors, highlight, language))
    {
        cursor.setPosition(range.start);
        cursor.setPosition(range.start + range.length, QTextCursor::KeepAnchor);
        cursor.mergeCharFormat(range.format);
    }
    cursor.endEditBlock();
    m_contentHeight =
        metrics.isEmpty() ? qCeil(QFontMetricsF(document()->defaultFont()).height()) : metrics.size().height();
    m_linePositions.clear();
    auto *layout = metrics.firstBlock().layout();
    for (int i = 0; i < layout->lineCount(); ++i)
        m_linePositions.append(layout->lineAt(i).y());
}
QRectF CodeDocumentLayout::blockBoundingRect(const QTextBlock &block) const
{
    auto bounds = QPlainTextDocumentLayout::blockBoundingRect(block);
    if (block.isValid() && block.isVisible())
    {
        const qreal bottom = block.next().isValid() ? 0 : document()->documentMargin();
        const int index    = block.blockNumber();
        auto *layout       = block.layout();
        if (index < m_linePositions.size() && layout->lineCount())
        {
            auto line = layout->lineAt(0);
            line.setPosition(QPointF(line.x(), m_linePositions[index] - index * m_lineHeight));
        }
        bounds.setHeight((document()->isEmpty() ? m_contentHeight : m_lineHeight) + bottom);
    }
    return bounds;
}

QVector<QTextLayout::FormatRange>
codeFormats(const QString &code, const QVariantMap &colors, bool highlight, const QString &language)
{
    QVector<QTextLayout::FormatRange> formats;
    const auto add = [&](int start, int length, const QString &role)
    {
        const QColor color(colors.value(role).toString());
        if (!color.isValid())
            return;
        QTextLayout::FormatRange range;
        range.start  = start;
        range.length = length;
        range.format.setForeground(color);
        formats.append(range);
    };
    add(0, code.size(), "plain");
    if (!highlight || !QStringList{"qml", "javascript", "js"}.contains(language))
        return formats;
    static const QSet<QString> literals = {"null", "true", "false", "undefined"};
    static const QSet<QString> keywords = {"as",       "if",       "on",      "for",    "let",     "new",
                                           "var",      "else",     "case",    "break",  "const",   "while",
                                           "import",   "return",   "signal",  "switch", "default", "property",
                                           "readonly", "continue", "function"};
    const auto identifierStart          = [](QChar character) { return character.isLetter() || character == '_'; };
    const auto identifierPart = [&](QChar character) { return identifierStart(character) || character.isDigit(); };
    const QString punctuation = "[]{}():,.";
    int position              = 0;
    while (position < code.size())
    {
        const QChar character     = code.at(position);
        const QChar nextCharacter = position + 1 < code.size() ? code.at(position + 1) : QChar();
        int end                   = position + 1;
        QString role;
        if (character.isSpace())
        {
            position = end;
            continue;
        }
        if (character == '/' && (nextCharacter == '/' || nextCharacter == '*'))
        {
            const bool block = nextCharacter == '*';
            end              = block ? code.indexOf("*/", position + 2) : code.indexOf('\n', position + 2);
            end              = end < 0 ? code.size() : end + (block ? 2 : 0);
            role             = "comment";
        }
        else if (character == '"' || character == '\'' || character == '`')
        {
            while (end < code.size())
            {
                if (code.at(end) == '\\')
                {
                    end = qMin(end + 2, int(code.size()));
                    continue;
                }
                if (code.at(end++) == character)
                    break;
            }
            role = "string";
        }
        else if (character.isDigit())
        {
            const bool hexadecimal = character == '0' && (nextCharacter == 'x' || nextCharacter == 'X');
            if (hexadecimal)
                ++end;
            while (end < code.size())
            {
                const QChar digit = code.at(end);
                if (digit.isDigit() || (!hexadecimal && digit == '.') ||
                    (hexadecimal && ((digit >= 'a' && digit <= 'f') || (digit >= 'A' && digit <= 'F'))))
                    ++end;
                else
                    break;
            }
            if (!hexadecimal && end < code.size() && (code.at(end) == 'e' || code.at(end) == 'E'))
            {
                int exponent = end + 1;
                if (exponent < code.size() && (code.at(exponent) == '+' || code.at(exponent) == '-'))
                    ++exponent;
                const int digits = exponent;
                while (exponent < code.size() && code.at(exponent).isDigit())
                    ++exponent;
                if (exponent > digits)
                    end = exponent;
            }
            role = "number";
        }
        else if (identifierStart(character))
        {
            while (end < code.size() && identifierPart(code.at(end)))
                ++end;
            const QString token = code.mid(position, end - position);
            int next            = end;
            int previous        = position - 1;
            while (next < code.size() && code.at(next).isSpace())
                ++next;
            while (previous >= 0 && code.at(previous).isSpace())
                --previous;
            if (keywords.contains(token))
                role = "keyword";
            else if (literals.contains(token))
                role = "literal";
            else if (next < code.size() && code.at(next) == ':')
                role = "property";
            else if (previous >= 0 && code.at(previous) == '.')
                role = "member";
            else if (character.isUpper())
                role = "type";
        }
        else if (punctuation.contains(character))
            role = "punctuation";
        add(position, end - position, role);
        position = end;
    }
    return formats;
}
QVariantMap codeColors()
{
    const bool dark   = ETheme::instance()->dark();
    const auto tokens = EControlStyle::tokens();
    return {{"plain", tokens.textPrimary},
            {"type", QColor(dark ? "#71ced1" : "#087f8c")},
            {"property", QColor(dark ? "#89b4fa" : "#315eb5")},
            {"keyword", QColor(dark ? "#c4a7e7" : "#8255ad")},
            {"literal", QColor(dark ? "#c4a7e7" : "#8255ad")},
            {"string", QColor(dark ? "#a6d3a0" : "#27775b")},
            {"number", QColor(dark ? "#e6b673" : "#a15c21")},
            {"member", QColor(dark ? "#89b4fa" : "#315eb5")},
            {"comment", tokens.textSecondary},
            {"punctuation", tokens.textSecondary}};
}

class CodeHighlighter : public QSyntaxHighlighter
{
public:
    explicit CodeHighlighter(ECodeEditor *editor);

protected:
    void highlightBlock(const QString &text) override;

private:
    ECodeEditor *m_editor;
};

CodeHighlighter::CodeHighlighter(ECodeEditor *editor) : QSyntaxHighlighter(editor->document()), m_editor(editor)
{
    connect(ETheme::instance(), &ETheme::changed, this, &QSyntaxHighlighter::rehighlight);
}

void CodeHighlighter::highlightBlock(const QString &text)
{
    if (!m_editor->highlight())
        return;
    const auto ranges = codeFormats(text, codeColors(), true, "qml");
    for (const auto &range : ranges)
        setFormat(range.start, range.length, range.format);
}

}
ECodeEditor::ECodeEditor(QWidget *parent) : QPlainTextEdit(parent)
{
    setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    setLineWrapMode(NoWrap);
    m_gutter = new QWidget(this);
    m_gutter->installEventFilter(this);
    m_syntax = new CodeHighlighter(this);
    connect(this, &QPlainTextEdit::blockCountChanged, this, &ECodeEditor::updateGutter);
    connect(this, &QPlainTextEdit::updateRequest, m_gutter, qOverload<>(&QWidget::update));
    updateGutter();
}

ECodeView::ECodeView(QWidget *parent)
    : QPlainTextEdit(parent), m_gutter(new QWidget(this)), m_copy(new ETextButton(this))
{
    setReadOnly(true);
    setFrameShape(QFrame::NoFrame);
    setLineWrapMode(QPlainTextEdit::NoWrap);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto codeFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);
#if defined(Q_OS_WIN)
    codeFont.setFamily("Consolas");
#elif defined(Q_OS_MACOS)
    codeFont.setFamily("Menlo");
#endif
    codeFont.setStyleHint(QFont::Monospace);
    codeFont.setPixelSize(14);
    setFont(codeFont);
    setTabStopDistance(QFontMetricsF(codeFont).horizontalAdvance(' ') * 4);
    document()->setDocumentLayout(new CodeDocumentLayout(document()));
    document()->setDocumentMargin(20);
    document()->setUseDesignMetrics(true);
    m_gutter->setObjectName("codeLineNumbers");
    m_gutter->installEventFilter(this);
    m_copy->setObjectName("codeCopyButton");
    m_copy->setIconSource(int(EIcons::IconType::COPY));
    m_copy->setIconSize(14);
    m_copy->setAccessibleName(EConfigProvider::textFor(this, "CopySource"));
    m_copy->setFixedSize(m_copy->sizeHint().width(), 28);
    connect(m_copy, &ETextButton::clicked, this, [this] { copy(); });
    connect(this,
            &QPlainTextEdit::textChanged,
            this,
            [this]
            {
                if (!m_settingCode)
                {
                    m_code = toPlainText();
                    refreshGutter();
                }
            });
    connect(this, &QPlainTextEdit::updateRequest, m_gutter, QOverload<>::of(&QWidget::update));
    connect(ETheme::instance(), &ETheme::changed, this, &ECodeView::refreshStyle);
    refreshStyle();
    refreshGutter();
    EControlStyle::installScrollHandles(this);
    connect(verticalScrollBar(),
            &QScrollBar::rangeChanged,
            this,
            [this]
            {
                if (m_refreshing || m_scrollRefreshPending)
                    return;
                m_scrollRefreshPending = true;
                QTimer::singleShot(0,
                                   this,
                                   [this]
                                   {
                                       m_scrollRefreshPending = false;
                                       refreshGutter();
                                   });
            });
}
qreal ECodeView::contentHeight() const
{
    return static_cast<CodeDocumentLayout *>(document()->documentLayout())->contentHeight() + 40;
}
QSize ECodeView::sizeHint() const
{
    return QSize(480, 240);
}
void ECodeView::setCode(const QString &code)
{
    if (m_code == code)
        return;
    m_code               = code;
    const int generation = ++m_codeGeneration;
    m_settingCode        = true;
    QString display      = code;
    display.replace("\r\n", "\n");
    display.replace('\r', '\n');
    display.replace('\t', "    ");
    const int previousBlocks     = blockCount();
    const int previousPosition   = textCursor().position();
    const bool previousSelection = textCursor().hasSelection();
    const bool blocked           = signalsBlocked();
    QPointer<ECodeView> guard(this);
    blockSignals(true);
    setPlainText(display);
    if (!guard)
        return;
    blockSignals(blocked);
    if (generation != m_codeGeneration)
        return;
    resetScroll();
    if (!guard || generation != m_codeGeneration)
        return;
    refreshGutter();
    if (!guard || generation != m_codeGeneration || blocked)
    {
        if (guard && generation == m_codeGeneration)
            m_settingCode = false;
        return;
    }
    if (previousBlocks != blockCount())
        emit blockCountChanged(blockCount());
    if (!guard || generation != m_codeGeneration)
        return;
    if (previousPosition != textCursor().position())
        emit cursorPositionChanged();
    if (!guard || generation != m_codeGeneration)
        return;
    if (previousSelection)
        emit selectionChanged();
    if (!guard || generation != m_codeGeneration)
        return;
    emit textChanged();
    if (guard && generation == m_codeGeneration)
        m_settingCode = false;
}
bool ECodeView::copy()
{
    if (!QApplication::clipboard())
        return false;
    const auto source = code();
    QPointer<ECodeView> guard(this);
    QApplication::clipboard()->setText(source);
    if (guard)
        emit copied(source);
    return true;
}
void ECodeView::refreshStyle()
{
    const bool dark = ETheme::instance()->dark();
    setStyleSheet(QString("QPlainTextEdit { min-height:0; border:0; border-radius:0; padding:0; "
                          "background:%1; color:%2; selection-background-color:%3; }")
                      .arg(backgroundColor().name(QColor::HexArgb),
                           ETheme::instance()->text().name(),
                           dark ? "#2b3650" : "#e7eeff"));
    refreshGutter();
}
void ECodeView::refreshGutter()
{
    if (m_refreshing)
        return;
    m_refreshing = true;
    QPointer<ECodeView> guard(this);
    auto *layout = static_cast<CodeDocumentLayout *>(document()->documentLayout());
    layout->refresh(m_lineHeight, syntaxColors(), m_highlight, m_language);
    m_copy->move(width() - m_copy->width(), 0);
    m_copy->raise();
    m_gutter->setVisible(m_lineNumbers);
    const int width = qMax(qreal(52), QString::number(lineCount()).size() * fontPixelSize(font()) * .65 + 24);
    setViewportMargins(m_lineNumbers ? width : 0, 1, 1, 1);
    m_gutter->setGeometry(contentsRect().x(), contentsRect().y(), width, height());
    if (!guard)
        return;
    verticalScrollBar()->setRange(0, qMax(0, qCeil(contentHeight() - viewport()->height())));
    if (!guard)
        return;
    verticalScrollBar()->setPageStep(viewport()->height());
    verticalScrollBar()->setSingleStep(60);
    horizontalScrollBar()->setRange(0, qMax(0, qCeil(layout->textDocument()->idealWidth() + 40) - viewport()->width()));
    if (!guard)
        return;
    horizontalScrollBar()->setPageStep(viewport()->width());
    horizontalScrollBar()->setSingleStep(60);
    m_gutter->update();
    viewport()->update();
    m_refreshing = false;
}
void ECodeView::resizeEvent(QResizeEvent *event)
{
    const int x = horizontalScrollBar()->value(), y = verticalScrollBar()->value();
    QPointer<ECodeView> guard(this);
    QPlainTextEdit::resizeEvent(event);
    if (!guard)
        return;
    refreshGutter();
    if (!guard)
        return;
    horizontalScrollBar()->setValue(x);
    if (guard)
        verticalScrollBar()->setValue(y);
}
void ECodeView::showEvent(QShowEvent *event)
{
    const int x = horizontalScrollBar()->value(), y = verticalScrollBar()->value();
    QPointer<ECodeView> guard(this);
    QPlainTextEdit::showEvent(event);
    if (!guard)
        return;
    refreshGutter();
    if (!guard)
        return;
    horizontalScrollBar()->setValue(x);
    if (guard)
        verticalScrollBar()->setValue(y);
}
void ECodeView::changeEvent(QEvent *event)
{
    QPointer<ECodeView> guard(this);
    QPlainTextEdit::changeEvent(event);
    if (!guard)
        return;
    if (m_copy && event->type() == QEvent::LocaleChange)
        m_copy->setAccessibleName(EConfigProvider::textFor(this, "CopySource"));
    if (event->type() == QEvent::FontChange && dynamic_cast<CodeDocumentLayout *>(document()->documentLayout()))
        refreshGutter();
}
void ECodeView::scrollContentsBy(int, int)
{
    viewport()->update();
    m_gutter->update();
}
void ECodeView::wheelEvent(QWheelEvent *event)
{
    int dx = event->pixelDelta().x(), dy = event->pixelDelta().y();
    if (!dx)
        dx = event->angleDelta().x() / 2;
    if (!dy)
        dy = event->angleDelta().y() / 2;
    if (event->modifiers().testFlag(Qt::ShiftModifier) && !dx)
    {
        dx = dy;
        dy = 0;
    }
    QPointer<ECodeView> guard(this);
    horizontalScrollBar()->setValue(horizontalScrollBar()->value() - dx);
    if (guard)
        verticalScrollBar()->setValue(verticalScrollBar()->value() - dy);
    event->accept();
}
void ECodeView::paintEvent(QPaintEvent *)
{
    QPainter painter(viewport());
    painter.translate(20 - horizontalScrollBar()->value(), 20 - verticalScrollBar()->value());
    auto *document = static_cast<CodeDocumentLayout *>(this->document()->documentLayout())->textDocument();
    QAbstractTextDocumentLayout::PaintContext context;
    context.palette = palette();
    if (textCursor().hasSelection())
    {
        QAbstractTextDocumentLayout::Selection selection;
        selection.cursor = QTextCursor(document);
        selection.cursor.setPosition(textCursor().selectionStart());
        selection.cursor.setPosition(textCursor().selectionEnd(), QTextCursor::KeepAnchor);
        auto *layout = document->firstBlock().layout();
        for (int i = 0; i < layout->lineCount(); ++i)
        {
            const auto line = layout->lineAt(i);
            const int first = qMax(selection.cursor.selectionStart(), line.textStart());
            const int last  = qMin(selection.cursor.selectionEnd(), line.textStart() + line.textLength());
            if (last > first)
            {
                const qreal left = line.cursorToX(first), right = line.cursorToX(last);
                painter.fillRect(QRectF(left, line.y(), right - left, line.height()).toAlignedRect(),
                                 QColor("#409eff"));
            }
        }
        selection.format.setForeground(Qt::white);
        selection.format.setBackground(Qt::transparent);
        context.selections.append(selection);
    }
    document->documentLayout()->draw(&painter, context);
}
void ECodeView::updateSelection(const QPoint &position, bool keepAnchor, bool word)
{
    auto *document = static_cast<CodeDocumentLayout *>(this->document()->documentLayout())->textDocument();
    const int hit  = document->documentLayout()->hitTest(
        position - QPoint(20, 20) + QPoint(horizontalScrollBar()->value(), verticalScrollBar()->value()), Qt::FuzzyHit);
    if (hit < 0)
        return;
    auto cursor = textCursor();
    cursor.setPosition(qMin(hit, this->document()->characterCount() - 1),
                       keepAnchor ? QTextCursor::KeepAnchor : QTextCursor::MoveAnchor);
    if (word)
        cursor.select(QTextCursor::WordUnderCursor);
    const int x = horizontalScrollBar()->value(), y = verticalScrollBar()->value();
    QPointer<ECodeView> guard(this);
    setTextCursor(cursor);
    if (!guard)
        return;
    horizontalScrollBar()->setValue(x);
    if (guard)
        verticalScrollBar()->setValue(y);
}
void ECodeView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
    {
        event->ignore();
        return;
    }
    m_selecting = true;
    QPointer<ECodeView> guard(this);
    setFocus(Qt::MouseFocusReason);
    if (guard)
        updateSelection(event->pos(), event->modifiers().testFlag(Qt::ShiftModifier));
    event->accept();
}
void ECodeView::mouseMoveEvent(QMouseEvent *event)
{
    if (m_selecting && event->buttons().testFlag(Qt::LeftButton))
        updateSelection(event->pos(), true);
    event->accept();
}
void ECodeView::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_selecting && event->button() == Qt::LeftButton)
    {
        m_selecting = false;
        updateSelection(event->pos(), true);
    }
    event->accept();
}
void ECodeView::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        updateSelection(event->pos(), false, true);
    event->accept();
}
void ECodeView::keyPressEvent(QKeyEvent *event)
{
    const int x = horizontalScrollBar()->value(), y = verticalScrollBar()->value();
    QPointer<ECodeView> guard(this);
    QPlainTextEdit::keyPressEvent(event);
    if (!guard)
        return;
    horizontalScrollBar()->setValue(x);
    if (guard)
        verticalScrollBar()->setValue(y);
}
void ECodeView::focusOutEvent(QFocusEvent *event)
{
    QPointer<ECodeView> guard(this);
    QPlainTextEdit::focusOutEvent(event);
    if (!guard || !textCursor().hasSelection())
        return;
    const int x = horizontalScrollBar()->value(), y = verticalScrollBar()->value();
    auto cursor = textCursor();
    cursor.clearSelection();
    setTextCursor(cursor);
    if (!guard)
        return;
    horizontalScrollBar()->setValue(x);
    if (guard)
        verticalScrollBar()->setValue(y);
}

bool ECodeView::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_gutter && event->type() == QEvent::Wheel)
    {
        wheelEvent(static_cast<QWheelEvent *>(event));
        return true;
    }
    if (object == m_gutter && event->type() == QEvent::Paint)
    {
        paintGutter();
        return true;
    }
    return QPlainTextEdit::eventFilter(object, event);
}
void ECodeView::paintGutter()
{
    QPainter painter(m_gutter);
    const bool dark = ETheme::instance()->dark();
    painter.fillRect(QRect(m_gutter->width() - 1, 12, 1, m_gutter->height() - 24), EControlStyle::tokens().border);
    QStringList numbers;
    for (int i = 1; i <= lineCount(); ++i)
        numbers.append(QString::number(i));
    QTextDocument document;
    document.setDocumentMargin(0);
    document.setDefaultFont(font());
    document.setUseDesignMetrics(true);
    auto option = document.defaultTextOption();
    option.setAlignment(Qt::AlignRight);
    document.setDefaultTextOption(option);
    document.setHtml(QString("<p style=\"margin:0;line-height:%1px;-qt-line-height-type:fixed\">%2</p>")
                         .arg(qMax(qreal(fontPixelSize(font())), m_lineHeight))
                         .arg(numbers.join("<br/>")));
    document.setTextWidth(m_gutter->width() - 22);
    painter.translate(8, viewport()->y() + 20 - verticalScrollBar()->value());
    QAbstractTextDocumentLayout::PaintContext context;
    context.palette.setColor(QPalette::Text, QColor(dark ? "#777f8f" : "#8992a3"));
    document.documentLayout()->draw(&painter, context);
}
void ECodeView::drawOverflow(QPainter &painter, QWidget *host) const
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
    for (auto *part : {m_gutter, static_cast<QWidget *>(m_copy)})
        if (!part->isHidden() && !rect().contains(part->geometry()))
        {
            const qreal ratio = host->devicePixelRatioF();
            QImage image(part->size() * ratio, QImage::Format_ARGB32_Premultiplied);
            image.setDevicePixelRatio(ratio);
            image.fill(Qt::transparent);
            part->render(&image, QPoint(), {}, QWidget::DrawChildren);
            painter.drawImage(part->mapTo(host, QPoint()), image);
        }
    painter.restore();
}

QString ECodeView::code() const
{
    return m_code;
}
bool ECodeView::showCopy() const
{
    return !m_copy->isHidden();
}
bool ECodeView::highlight() const
{
    return m_highlight;
}
int ECodeView::lineCount() const
{
    return 1 + m_code.count('\n') + m_code.count('\r') - m_code.count("\r\n");
}
QString ECodeView::language() const
{
    return m_language;
}
qreal ECodeView::lineHeight() const
{
    return m_lineHeight;
}
bool ECodeView::showLineNumbers() const
{
    return m_lineNumbers;
}
QVariantMap ECodeView::syntaxColors() const
{
    if (m_syntaxColorsSet)
        return m_syntaxColors;
    return codeColors();
}
QString ECodeView::selectedText() const
{
    return textCursor()
        .selectedText()
        .replace(' ', QChar::Nbsp)
        .replace(QChar::ParagraphSeparator, QChar::LineSeparator);
}
QColor ECodeView::backgroundColor() const
{
    return m_backgroundColor.isValid() ? m_backgroundColor : QColor(ETheme::instance()->dark() ? "#1d2129" : "#f6f8fc");
}
void ECodeView::resetScroll()
{
    QPointer<ECodeView> guard(this);
    if (textCursor().hasSelection())
    {
        auto cursor = textCursor();
        cursor.clearSelection();
        setTextCursor(cursor);
    }
    if (!guard)
        return;
    verticalScrollBar()->setValue(0);
    if (guard)
        horizontalScrollBar()->setValue(0);
}
void ECodeView::setShowCopy(bool show)
{
    m_copy->setVisible(show);
}
void ECodeView::setHighlight(bool highlight)
{
    m_highlight = highlight;
    refreshStyle();
}
void ECodeView::setLanguage(const QString &language)
{
    m_language = language;
    refreshStyle();
}
void ECodeView::setShowLineNumbers(bool show)
{
    m_lineNumbers = show;
    refreshGutter();
}
void ECodeView::setBackgroundColor(const QColor &color)
{
    m_backgroundColor = color;
    refreshStyle();
}
void ECodeView::setSyntaxColors(const QVariantMap &colors)
{
    m_syntaxColorsSet = true;
    m_syntaxColors    = colors;
    refreshStyle();
}
void ECodeView::setLineHeight(qreal height)
{
    if (!std::isfinite(height) || height < 0 || height > 4096)
        return;
    m_lineHeight = height;
    document()->markContentsDirty(0, document()->characterCount());
    refreshGutter();
    updateGeometry();
    viewport()->update();
}
}
