#include <QUrl>
#include <QEvent>
#include <QPainter>
#include <QTextList>
#include <QTextCursor>
#include <QTextDocument>
#include <QSignalBlocker>

#include "../../EIcons.h"
#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
ETextEditor::ETextEditor(QWidget *parent)
    : QWidget(parent), m_toolbar(new ESpace(this)), m_editor(new QTextEdit(this)), m_redo(new ETextButton(this)),
      m_undo(new ETextButton(this))
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(16);
    m_toolbar->setSize(4);
    m_toolbar->setWrap(true);
    m_toolbar->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    layout->addWidget(m_toolbar);
    layout->addWidget(m_editor, 1);
    m_editor->setFrameStyle(QFrame::NoFrame);
    m_editor->setFont(EControlStyle::font(1));
    m_editor->document()->setDocumentMargin(0);
    const auto styleEditor = [this]
    {
        const auto tokens = EControlStyle::tokens();
        m_editor->setStyleSheet(
            QString("QTextEdit {border:0;min-height:0;padding:8px;background:transparent;color:%1;selection-background-color:%2;}")
                .arg(tokens.textPrimary.name(), ETheme::instance()->primary().name()));
        update();
    };
    styleEditor();
    const QStringList operations{"bold", "italic", "underline", "strike", "align", "align", "list", "list", "clear"};
    const QStringList english{"Bold",
                              "Italic",
                              "Underline",
                              "Strike through",
                              "Align left",
                              "Align center",
                              "Ordered list",
                              "Bullet list",
                              "Clear format"};
    const QStringList chinese{QStringLiteral("加粗"),
                              QStringLiteral("斜体"),
                              QStringLiteral("下划线"),
                              QStringLiteral("删除线"),
                              QStringLiteral("左对齐"),
                              QStringLiteral("居中"),
                              QStringLiteral("有序列表"),
                              QStringLiteral("无序列表"),
                              QStringLiteral("清除格式")};
    const int icons[]{int(EIcons::IconType::BOLD),
                      int(EIcons::IconType::ITALIC),
                      int(EIcons::IconType::UNDERLINE),
                      int(EIcons::IconType::STRIKETHROUGH),
                      int(EIcons::IconType::TEXT_ALIGN_LEFT),
                      int(EIcons::IconType::TEXT_ALIGN_CENTER),
                      int(EIcons::IconType::LIST_OL),
                      int(EIcons::IconType::LIST_UL),
                      int(EIcons::IconType::ERASER)};
    const QVariantList values{QVariant(),
                              QVariant(),
                              QVariant(),
                              QVariant(),
                              int(Qt::AlignLeft),
                              int(Qt::AlignHCenter),
                              "ordered",
                              "bullet",
                              true};
    for (int index = 0; index < operations.size(); ++index)
    {
        auto *button = new ETextButton(this);
        button->setFixedSize(32, 32);
        button->setIconSize(18);
        button->setIconSource(icons[index]);
        button->setCheckable(index < 4);
        button->setObjectName("textEditorFormat_" + operations.at(index));
        button->setFocusPolicy(Qt::NoFocus);
        button->setProperty("euiFormatOperation", operations.at(index));
        button->setProperty("euiTitleEnglish", english.at(index));
        button->setProperty("euiTitleChinese", chinese.at(index));
        const auto operation = operations.at(index);
        const auto value     = values.at(index);
        connect(button,
                &ETextButton::clicked,
                this,
                [this, button, operation, value] {
                    applyFormat(operation,
                                button->isCheckable() ? QVariant(!currentFormat().value(operation).toBool()) : value);
                });
        m_actions.append(button);
        m_toolbar->addWidget(button);
    }
    auto *separator = new EDivider(m_toolbar);
    separator->setVertical(true);
    separator->setVerticalHeight(20);
    m_toolbar->addWidget(separator);
    for (auto *button : {m_undo, m_redo})
    {
        button->setFixedSize(32, 32);
        button->setIconSize(18);
        button->setFocusPolicy(Qt::NoFocus);
        m_toolbar->addWidget(button);
    }
    m_undo->setIconSource(int(EIcons::IconType::ARROW_ROTATE_LEFT));
    m_redo->setIconSource(int(EIcons::IconType::ARROW_ROTATE_RIGHT));
    m_undo->setObjectName("textEditorUndo");
    m_redo->setObjectName("textEditorRedo");
    connect(m_undo, &ETextButton::clicked, this, &ETextEditor::undo);
    connect(m_redo, &ETextButton::clicked, this, &ETextEditor::redo);
    connect(m_editor,
            &QTextEdit::textChanged,
            this,
            [this]
            {
                refreshToolbar();
                emit textChanged();
            });
    connect(m_editor,
            &QTextEdit::cursorPositionChanged,
            this,
            [this]
            {
                refreshToolbar();
                emit currentFormatChanged();
            });
    connect(m_editor,
            &QTextEdit::currentCharFormatChanged,
            this,
            [this]
            {
                refreshToolbar();
                emit currentFormatChanged();
            });
    connect(m_editor,
            &QTextEdit::undoAvailable,
            this,
            [this](bool available)
            {
                refreshToolbar();
                emit undoAvailable(available);
            });
    connect(m_editor,
            &QTextEdit::redoAvailable,
            this,
            [this](bool available)
            {
                refreshToolbar();
                emit redoAvailable(available);
            });
    connect(ETheme::instance(), &ETheme::changed, this, styleEditor);
    refreshToolbar();
}
QSize ETextEditor::sizeHint() const
{
    return QSize(560, 300);
}
QString ETextEditor::html() const
{
    return m_editor->toHtml();
}
QString ETextEditor::plainText() const
{
    return m_editor->toPlainText();
}
QTextEdit *ETextEditor::editor() const
{
    return m_editor;
}
bool ETextEditor::isReadOnly() const
{
    return m_editor->isReadOnly();
}
bool ETextEditor::showToolbar() const
{
    return m_showToolbar;
}
bool ETextEditor::canUndo() const
{
    return m_editor->document()->isUndoAvailable();
}
bool ETextEditor::canRedo() const
{
    return m_editor->document()->isRedoAvailable();
}
void ETextEditor::setHtml(const QString &html)
{
    m_editor->setHtml(html);
    m_editor->setTextCursor(QTextCursor(m_editor->document()));
}
void ETextEditor::setText(const QString &text)
{
    m_editor->setText(text);
    m_editor->setTextCursor(QTextCursor(m_editor->document()));
}
void ETextEditor::setPlaceholderText(const QString &text)
{
    m_editor->setPlaceholderText(text);
}
void ETextEditor::setReadOnly(bool readOnly)
{
    m_editor->setReadOnly(readOnly);
    refreshToolbar();
}
void ETextEditor::setShowToolbar(bool visible)
{
    m_showToolbar = visible;
    m_toolbar->setVisible(visible);
    updateGeometry();
    update();
}
void ETextEditor::undo()
{
    if (isEnabled() && !isReadOnly())
        m_editor->undo();
}
void ETextEditor::redo()
{
    if (isEnabled() && !isReadOnly())
        m_editor->redo();
}
QVariantMap ETextEditor::currentFormat() const
{
    const auto cursor = m_editor->textCursor();
    const auto format = cursor.charFormat();
    return {{"bold", format.fontWeight() >= QFont::Bold},
            {"italic", format.fontItalic()},
            {"underline", format.fontUnderline()},
            {"strike", format.fontStrikeOut()},
            {"color", format.foreground().color()},
            {"size", format.fontPointSize()},
            {"alignment", int(cursor.blockFormat().alignment())}};
}
bool ETextEditor::applyFormat(const QString &operation, const QVariant &value)
{
    if (!isEnabled() || isReadOnly())
        return false;
    auto cursor          = m_editor->textCursor();
    const auto selection = cursor;
    QTextCharFormat format;
    const bool toggle = value.isValid() ? value.toBool() : !currentFormat().value(operation).toBool();
    if (operation == "bold")
        format.setFontWeight(toggle ? QFont::Bold : QFont::Normal);
    else if (operation == "italic")
        format.setFontItalic(toggle);
    else if (operation == "underline")
        format.setFontUnderline(toggle);
    else if (operation == "strike")
        format.setFontStrikeOut(toggle);
    else if (operation == "color")
    {
        const QColor color = value.value<QColor>();
        if (!color.isValid())
            return false;
        format.setForeground(color);
    }
    else if (operation == "size")
    {
        const double size = value.toDouble();
        if (!(size >= 6 && size <= 144))
            return false;
        format.setFontPointSize(size);
    }
    else if (operation == "family")
        format.setFontFamily(value.toString());
    else if (operation == "link")
    {
        const QUrl url(value.toString());
        if (!url.isValid() || (url.scheme() != "http" && url.scheme() != "https" && url.scheme() != "mailto"))
            return false;
        format.setAnchor(true);
        format.setAnchorHref(url.toString());
        format.setFontUnderline(true);
    }
    else if (operation == "align")
    {
        const int alignment = value.toInt();
        if (alignment != Qt::AlignLeft && alignment != Qt::AlignRight && alignment != Qt::AlignHCenter &&
            alignment != Qt::AlignJustify)
            return false;
        QTextBlockFormat block;
        block.setAlignment(Qt::Alignment(alignment));
        cursor.beginEditBlock();
        cursor.mergeBlockFormat(block);
        cursor.endEditBlock();
    }
    else if (operation == "list")
    {
        QTextListFormat list;
        list.setStyle(value.toString() == "ordered" ? QTextListFormat::ListDecimal : QTextListFormat::ListDisc);
        cursor.beginEditBlock();
        cursor.createList(list);
        cursor.endEditBlock();
    }
    else if (operation == "clear")
    {
        cursor.beginEditBlock();
        cursor.setCharFormat(QTextCharFormat());
        cursor.endEditBlock();
        if (!selection.hasSelection())
            m_editor->setCurrentCharFormat(QTextCharFormat());
    }
    else
        return false;
    if (!format.isEmpty())
    {
        if (!cursor.hasSelection())
            cursor.select(QTextCursor::WordUnderCursor);
        cursor.beginEditBlock();
        cursor.mergeCharFormat(format);
        cursor.endEditBlock();
        m_editor->setTextCursor(selection);
        if (!selection.hasSelection())
            m_editor->mergeCurrentCharFormat(format);
    }
    m_editor->setFocus(Qt::OtherFocusReason);
    refreshToolbar();
    emit currentFormatChanged();
    emit formatApplied(operation);
    return true;
}
void ETextEditor::refreshToolbar()
{
    const auto format  = currentFormat();
    const bool enabled = isEnabled() && !isReadOnly();
    const bool chinese = locale().language() == QLocale::Chinese;
    for (auto *button : m_actions)
    {
        const QSignalBlocker blocker(button);
        button->setEnabled(enabled);
        const QString title = button->property(chinese ? "euiTitleChinese" : "euiTitleEnglish").toString();
        button->setToolTip(title);
        button->setAccessibleName(title);
        if (button->isCheckable())
        {
            button->setChecked(format.value(button->property("euiFormatOperation").toString()).toBool());
            button->setStyleType(button->isChecked() ? EStyle::Primary : EStyle::Default);
        }
    }
    m_undo->setEnabled(enabled && canUndo());
    m_redo->setEnabled(enabled && canRedo());
    m_undo->setToolTip(chinese ? QStringLiteral("撤销") : QString("Undo"));
    m_redo->setToolTip(chinese ? QStringLiteral("重做") : QString("Redo"));
    m_undo->setAccessibleName(m_undo->toolTip());
    m_redo->setAccessibleName(m_redo->toolTip());
    update();
}
bool ETextEditor::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (event->type() == QEvent::EnabledChange || event->type() == QEvent::LocaleChange)
        refreshToolbar();
    return result;
}
void ETextEditor::paintEvent(QPaintEvent *)
{
    const auto tokens = EControlStyle::tokens();
    QPainter painter(this);
    EControlStyle::drawSurface(painter, rect(), 6, tokens.surface, tokens.border);
    if (m_showToolbar)
    {
        EControlStyle::drawSurface(
            painter, QRectF(1, 1, width() - 2, m_toolbar->height() + 16), 5, tokens.surfaceHover);
        auto accent = ETheme::instance()->primary();
        accent.setAlphaF(ETheme::instance()->dark() ? .24 : .12);
        for (auto *button : m_actions)
            if (button->isChecked())
                EControlStyle::drawSurface(painter, QRectF(button->mapTo(this, QPoint()), button->size()), 4, accent);
        painter.fillRect(QRect(1, m_toolbar->geometry().bottom() + 9, width() - 2, 1), tokens.border);
    }
}
}
