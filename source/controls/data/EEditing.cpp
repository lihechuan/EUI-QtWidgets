#include <QUrl>
#include <QPainter>
#include <QShortcut>
#include <QTextBlock>
#include <QHeaderView>
#include <QListWidget>
#include <QToolButton>
#include <QFontDatabase>
#include <QJsonDocument>
#include <QSignalBlocker>
#include <QRegularExpression>
#include <QSyntaxHighlighter>

#include "ETextTools.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../form/EFormControls.h"

namespace EUI
{
bool ECodeEditor::highlight() const
{
    return m_highlight;
}
void ECodeEditor::setHighlight(bool enabled)
{
    m_highlight = enabled;
    m_syntax->rehighlight();
}
void ECodeEditor::updateGutter()
{
    const int width = fontMetrics().horizontalAdvance('9') * QString::number(blockCount()).size() + 28;
    setViewportMargins(width, 0, 0, 0);
    const auto rect = contentsRect();
    m_gutter->setGeometry(rect.left(), rect.top(), width, rect.height());
    m_gutter->update();
}
void ECodeEditor::resizeEvent(QResizeEvent *event)
{
    QPlainTextEdit::resizeEvent(event);
    updateGutter();
}
bool ECodeEditor::eventFilter(QObject *target, QEvent *event)
{
    if (target == m_gutter && event->type() == QEvent::Paint)
    {
        drawGutter();
        return true;
    }
    return QPlainTextEdit::eventFilter(target, event);
}
void ECodeEditor::drawGutter()
{
    QPainter painter(m_gutter);
    painter.fillRect(m_gutter->rect(), palette().alternateBase());
    painter.setPen(palette().color(QPalette::Disabled, QPalette::Text));
    for (auto block = firstVisibleBlock(); block.isValid(); block = block.next())
    {
        const int y = qRound(blockBoundingGeometry(block).translated(contentOffset()).top());
        if (y > height())
            break;
        const int line = block.blockNumber() + 1;
        const int h    = fontMetrics().height();
        painter.drawText(
            QRect(0, y, m_gutter->width() - 9, h), Qt::AlignRight | Qt::AlignVCenter, QString::number(line));
        if (m_diagnostics.contains(line))
        {
            painter.save();
            painter.setBrush(QColor("#e45656"));
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(QPoint(8, y + h / 2), 4, 4);
            painter.restore();
        }
    }
}
void ECodeEditor::setDiagnostics(const QVariantList &items)
{
    m_diagnostics.clear();
    QList<QTextEdit::ExtraSelection> ranges;
    for (const auto &entry : items)
    {
        const auto info = entry.toMap();
        const int line  = info.value("line").toInt();
        if (line < 1 || line > blockCount())
            continue;
        m_diagnostics[line] = info;
        QTextEdit::ExtraSelection mark;
        mark.cursor = QTextCursor(document()->findBlockByNumber(line - 1));
        mark.cursor.select(QTextCursor::LineUnderCursor);
        mark.format.setToolTip(info.value("message").toString().toHtmlEscaped());
        mark.format.setUnderlineColor(QColor("#e45656"));
        mark.format.setUnderlineStyle(QTextCharFormat::WaveUnderline);
        ranges.append(mark);
    }
    setExtraSelections(ranges);
    m_gutter->update();
}
QVariantMap ECodeEditor::diagnosticAt(int line) const
{
    return m_diagnostics.value(line);
}
bool ECodeEditor::goTo(int line, int column)
{
    if (line < 1 || line > blockCount() || column < 1)
        return false;
    const auto block = document()->findBlockByNumber(line - 1);
    if (column > block.length())
        return false;
    QTextCursor cursor(block);
    cursor.setPosition(block.position() + column - 1);
    setTextCursor(cursor);
    centerCursor();
    return true;
}
bool ECodeEditor::findNext(const QString &text, bool matchCase)
{
    if (text.isEmpty())
        return false;
    const Qt::CaseSensitivity mode = matchCase ? Qt::CaseSensitive : Qt::CaseInsensitive;
    const auto source              = toPlainText();
    int start                      = source.indexOf(text, textCursor().selectionEnd(), mode);
    if (start < 0)
        start = source.indexOf(text, 0, mode);
    if (start < 0)
        return false;
    QTextCursor cursor(document());
    cursor.setPosition(start);
    cursor.setPosition(start + text.size(), QTextCursor::KeepAnchor);
    setTextCursor(cursor);
    centerCursor();
    return true;
}
int ECodeEditor::replaceAll(const QString &text, const QString &replacement, bool matchCase)
{
    if (isReadOnly() || text.isEmpty())
        return 0;
    const auto source = toPlainText();
    const auto mode   = matchCase ? Qt::CaseSensitive : Qt::CaseInsensitive;
    int count         = 0;
    int start         = 0;
    int offset        = 0;
    QTextCursor cursor(document());
    cursor.beginEditBlock();
    while ((start = source.indexOf(text, start, mode)) >= 0)
    {
        cursor.setPosition(start + offset);
        cursor.setPosition(start + offset + text.size(), QTextCursor::KeepAnchor);
        cursor.insertText(replacement);
        start += text.size();
        offset = cursor.position() - start;
        ++count;
    }
    cursor.endEditBlock();
    return count;
}

EDiffViewer::EDiffViewer(QWidget *parent) : QTableWidget(parent)
{
    setColumnCount(4);
    verticalHeader()->hide();
    horizontalHeader()->hide();
    setSelectionBehavior(SelectRows);
    setEditTriggers(NoEditTriggers);
    setSelectionMode(SingleSelection);
    setWordWrap(false);
    setShowGrid(false);
    for (int col = 0; col < 4; ++col)
        horizontalHeader()->setSectionResizeMode(col, col % 2 ? QHeaderView::Stretch : QHeaderView::ResizeToContents);
    connect(new QShortcut(QKeySequence(Qt::Key_F7), this), &QShortcut::activated, this, &EDiffViewer::nextChange);
    connect(new QShortcut(QKeySequence("Shift+F7"), this), &QShortcut::activated, this, &EDiffViewer::previousChange);
}
QString EDiffViewer::before() const
{
    return m_before;
}
QString EDiffViewer::after() const
{
    return m_after;
}
bool EDiffViewer::ignoreWhitespace() const
{
    return m_ignore;
}
int EDiffViewer::changeCount() const
{
    return m_changes.size();
}
int EDiffViewer::currentChange() const
{
    return m_current;
}
QString EDiffViewer::rowType(int row) const
{
    return item(row, 0) ? item(row, 0)->data(Qt::UserRole).toString() : QString();
}
void EDiffViewer::setBefore(const QString &text)
{
    compare(text, m_after);
}
void EDiffViewer::setAfter(const QString &text)
{
    compare(m_before, text);
}
void EDiffViewer::setIgnoreWhitespace(bool enabled)
{
    m_ignore = enabled;
    rebuild();
}
void EDiffViewer::compare(const QString &before, const QString &after)
{
    m_before = before;
    m_after  = after;
    rebuild();
}
bool EDiffViewer::nextChange()
{
    return !m_changes.isEmpty() && goToChange((m_current + 1) % changeCount());
}
bool EDiffViewer::previousChange()
{
    return goToChange(m_current <= 0 ? changeCount() - 1 : m_current - 1);
}
bool EDiffViewer::goToChange(int index)
{
    if (index < 0 || index >= changeCount())
        return false;
    m_current = index;
    selectRow(m_changes.at(index));
    scrollToItem(item(m_changes.at(index), 0), PositionAtCenter);
    return true;
}
void EDiffViewer::rebuild()
{
    m_changes.clear();
    m_current = -1;
    setRowCount(0);
    const QRegularExpression newline("\\r\\n?|\\n");
    const auto left  = m_before.isEmpty() ? QStringList() : m_before.split(newline);
    const auto right = m_after.isEmpty() ? QStringList() : m_after.split(newline);
    auto a = left, b = right;
    if (m_ignore)
    {
        for (auto &line : a)
            line = line.simplified();
        for (auto &line : b)
            line = line.simplified();
    }
    int i = 0, j = 0;
    bool changed   = false;
    const auto add = [&](bool useLeft, bool useRight, bool equal)
    {
        const int row = rowCount();
        insertRow(row);
        const QString type = equal ? "equal" : !useLeft ? "added" : !useRight ? "deleted" : "changed";
        if (!equal && !changed)
            m_changes.append(row);
        changed = !equal;
        const QStringList cells{useLeft ? QString::number(i + 1) : QString(),
                                useLeft ? left.value(i) : QString(),
                                useRight ? QString::number(j + 1) : QString(),
                                useRight ? right.value(j) : QString()};
        for (int col = 0; col < 4; ++col)
        {
            auto *cell = new QTableWidgetItem(cells.at(col));
            if (!col)
                cell->setData(Qt::UserRole, type);
            if (col % 2)
                cell->setToolTip(cells.at(col).toHtmlEscaped());
            else
                cell->setForeground(palette().color(QPalette::Disabled, QPalette::Text));
            if (!equal && (col < 2 ? useLeft : useRight))
                cell->setBackground(col < 2 ? QColor(230, 74, 92, 46) : QColor(23, 178, 121, 48));
            setItem(row, col, cell);
        }
        if (useLeft)
            ++i;
        if (useRight)
            ++j;
    };
    while (i < a.size() && j < b.size() && a.at(i) == b.at(j))
        add(true, true, true);
    int endA = a.size(), endB = b.size();
    while (endA > i && endB > j && a.at(endA - 1) == b.at(endB - 1))
    {
        --endA;
        --endB;
    }
    const int start    = i;
    const int cols     = endB - start + 1;
    const qint64 cells = qint64(endA - start + 1) * cols;
    QVector<int> scores;
    if (endA > start && endB > start && cells <= 2000000)
    {
        scores.resize(int(cells));
        for (int r = endA - 1; r >= start; --r)
            for (int c = endB - 1; c >= start; --c)
            {
                const int pos = (r - start) * cols + c - start;
                scores[pos]   = a.at(r) == b.at(c) ? 1 + scores.at(pos + cols + 1)
                                                   : qMax(scores.at(pos + cols), scores.at(pos + 1));
            }
    }
    while (i < endA || j < endB)
    {
        if (i < endA && j < endB && a.at(i) == b.at(j))
        {
            add(true, true, true);
            continue;
        }
        int r = i, c = j;
        while (r < endA && c < endB && a.at(r) != b.at(c))
        {
            if (!scores.isEmpty())
            {
                const int pos = (r - start) * cols + c - start;
                if (scores.at(pos + cols) >= scores.at(pos + 1))
                    ++r;
                else
                    ++c;
            }
            else
            {
                int offset = 1;
                while (offset < 128 && (r + offset >= endA || a.at(r + offset) != b.at(c)) &&
                       (c + offset >= endB || b.at(c + offset) != a.at(r)))
                    ++offset;
                if (offset < 128 && r + offset < endA && a.at(r + offset) == b.at(c))
                    r += offset;
                else if (offset < 128 && c + offset < endB)
                    c += offset;
                else
                {
                    ++r;
                    ++c;
                }
            }
        }
        if (r == endA || c == endB)
        {
            r = endA;
            c = endB;
        }
        while (i < r || j < c)
            add(i < r, j < c, false);
    }
    while (i < a.size())
        add(true, true, true);
}

namespace
{
const QStringList BlockTypes = {"paragraph", "heading", "code", "image"};
bool validBlock(const QVariantMap &block)
{
    const auto type    = block.value("type").toString();
    const auto content = block.value("text");
    if (!BlockTypes.contains(type) || content.userType() != QMetaType::QString)
        return false;
    if (type != "image" || content.toString().isEmpty())
        return true;
    const QUrl url(content.toString());
    return url.isLocalFile() || url.scheme() == "qrc" || content.toString().startsWith("data:image/");
}
}
EBlockEditor::EBlockEditor(QWidget *parent) : QWidget(parent)
{
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    m_tools   = new QWidget(this);
    auto *row = new QHBoxLayout(m_tools);
    row->setContentsMargins(0, 0, 0, 0);
    m_type = new QComboBox(m_tools);
    for (const auto &key : {"BlockParagraph", "BlockHeading", "BlockCode", "Image"})
        m_type->addItem(EConfigProvider::textFor(this, key));
    row->addWidget(m_type, 1);
    box->addWidget(m_tools);
    auto *body = new QHBoxLayout;
    box->addLayout(body, 1);
    m_list = new QListWidget(this);
    m_list->setMaximumWidth(170);
    body->addWidget(m_list, 1);
    auto *content = new QVBoxLayout;
    m_editor      = new QPlainTextEdit(this);
    m_image       = new QLabel(this);
    m_image->setAlignment(Qt::AlignCenter);
    m_image->hide();
    content->addWidget(m_editor, 1);
    content->addWidget(m_image);
    body->addLayout(content, 2);
    for (const auto &action : {QString("+"), QStringLiteral("↑"), QStringLiteral("↓"), QStringLiteral("×")})
    {
        auto *button = new QToolButton(m_tools);
        button->setText(action);
        row->addWidget(button);
        connect(button,
                &QToolButton::clicked,
                this,
                [this, action]
                {
                    const int current = m_list->currentRow();
                    if (action == "+")
                        insert(current + 1, {{"type", BlockTypes.value(m_type->currentIndex())}, {"text", ""}});
                    else if (action == QStringLiteral("×"))
                        remove(current);
                    else
                        move(current, current + (action == QStringLiteral("↑") ? -1 : 1));
                });
    }
    connect(m_list, &QListWidget::currentRowChanged, this, &EBlockEditor::showBlock);
    connect(m_editor,
            &QPlainTextEdit::textChanged,
            this,
            [this]
            {
                const int current = m_list->currentRow();
                if (current < 0 || isReadOnly())
                    return;
                auto block    = m_blocks.at(current).toMap();
                block["text"] = m_editor->toPlainText();
                if (!validBlock(block))
                    return;
                m_blocks[current] = block;
                m_list->item(current)->setText(QString::number(current + 1) + "  " +
                                               m_editor->toPlainText().simplified().left(40));
                emit edited(m_blocks);
            });
    connect(m_type,
            qOverload<int>(&QComboBox::activated),
            this,
            [this](int type)
            {
                const auto index = m_list->currentRow();
                if (index < 0)
                    return;
                auto block    = m_blocks.at(index).toMap();
                block["type"] = BlockTypes.value(type);
                if (!updateBlock(index, block))
                    showBlock(index);
            });
    rebuild(-1);
}
bool EBlockEditor::isReadOnly() const
{
    return m_editor->isReadOnly();
}
QVariantList EBlockEditor::blocks() const
{
    return m_blocks;
}
QByteArray EBlockEditor::serialize() const
{
    return QJsonDocument::fromVariant(m_blocks).toJson(QJsonDocument::Compact);
}
void EBlockEditor::setReadOnly(bool readOnly)
{
    m_editor->setReadOnly(readOnly);
    m_tools->setDisabled(readOnly);
}
void EBlockEditor::showBlock(int index)
{
    const QSignalBlocker block(m_editor);
    const auto record = m_blocks.value(index).toMap();
    const auto type   = record.value("type").toString();
    const auto text   = record.value("text").toString();
    m_editor->setEnabled(index >= 0);
    m_editor->setPlainText(text);
    m_type->setCurrentIndex(qMax(0, int(BlockTypes.indexOf(type))));
    auto face = font();
    if (type == "heading")
    {
        face.setBold(true);
        face.setPointSize(18);
    }
    if (type == "code")
        face = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    m_editor->setFont(face);
    m_image->setVisible(type == "image");
    if (type == "image")
    {
        QPixmap image;
        const QUrl url(text);
        if (url.isLocalFile())
            image.load(url.toLocalFile());
        else if (url.scheme() == "qrc")
            image.load(":" + url.path());
        else if (text.startsWith("data:image/"))
            image.loadFromData(QByteArray::fromBase64(text.section(',', 1).toLatin1()));
        m_image->setPixmap(image.isNull() ? image
                                          : image.scaled(260, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}
void EBlockEditor::rebuild(int selection)
{
    const QSignalBlocker block(m_list);
    m_list->clear();
    for (const auto &value : m_blocks)
        m_list->addItem(QString::number(m_list->count() + 1) + "  " +
                        value.toMap().value("text").toString().simplified().left(40));
    m_list->setCurrentRow(selection);
    showBlock(selection);
    emit edited(m_blocks);
}
bool EBlockEditor::load(const QByteArray &json)
{
    const auto doc = QJsonDocument::fromJson(json);
    if (!doc.isArray())
        return false;
    const auto list = doc.toVariant().toList();
    for (const auto &entry : list)
        if (!validBlock(entry.toMap()))
            return false;
    m_blocks = list;
    rebuild(list.isEmpty() ? -1 : 0);
    return true;
}
bool EBlockEditor::insert(int index, const QVariantMap &block)
{
    if (!isEnabled() || isReadOnly() || index < 0 || index > m_blocks.size() || !validBlock(block))
        return false;
    m_blocks.insert(index, block);
    rebuild(index);
    return true;
}
bool EBlockEditor::updateBlock(int index, const QVariantMap &block)
{
    if (!isEnabled() || isReadOnly() || index < 0 || index >= m_blocks.size() || !validBlock(block))
        return false;
    m_blocks[index] = block;
    rebuild(index);
    return true;
}
bool EBlockEditor::remove(int index)
{
    if (!isEnabled() || isReadOnly() || index < 0 || index >= m_blocks.size())
        return false;
    m_blocks.removeAt(index);
    rebuild(qMin(index, int(m_blocks.size()) - 1));
    return true;
}
bool EBlockEditor::move(int from, int to)
{
    if (!isEnabled() || isReadOnly() || from < 0 || from >= m_blocks.size() || to < 0 || to >= m_blocks.size() ||
        from == to)
        return false;
    m_blocks.move(from, to);
    rebuild(to);
    return true;
}
}
