#include <QMenu>
#include <algorithm>
#include <QClipboard>
#include <QJsonArray>
#include <QScrollBar>
#include <QHeaderView>
#include <QJsonObject>
#include <QToolButton>
#include <QApplication>
#include <QJsonDocument>
#include <QContextMenuEvent>
#include <QRegularExpression>
#include <QScopedValueRollback>

#include "ETextTools.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../form/EFormControls.h"

namespace EUI
{
namespace
{
QString escape(const QString &text)
{
    return text.toHtmlEscaped().replace("\n", "<br>");
}

QString jsonText(const QJsonValue &value)
{
    const auto bytes = QJsonDocument(QJsonArray{value}).toJson(QJsonDocument::Compact);
    return QString::fromUtf8(bytes.mid(1, bytes.size() - 2));
}

bool filterItem(QTreeWidgetItem *item, const QString &text)
{
    bool visible = text.isEmpty() || item->text(0).contains(text, Qt::CaseInsensitive) ||
                   item->text(1).contains(text, Qt::CaseInsensitive);
    for (int i = 0; i < item->childCount(); ++i)
        visible = filterItem(item->child(i), text) || visible;
    if (!text.isEmpty())
    {
        if (!item->data(0, Qt::UserRole + 1).isValid())
            item->setData(0, Qt::UserRole + 1, item->isExpanded());
        item->setExpanded(visible);
    }
    else if (item->data(0, Qt::UserRole + 1).isValid())
    {
        item->setExpanded(item->data(0, Qt::UserRole + 1).toBool());
        item->setData(0, Qt::UserRole + 1, {});
    }
    item->setHidden(!visible);
    return visible;
}

QString logLine(const QVariantMap &entry)
{
    return "[" + entry.value("level").toString() + "] " + entry.value("text").toString();
}
}

EHighlight::EHighlight(QWidget *parent) : QLabel(parent)
{
    setTextFormat(Qt::RichText);
    setTextInteractionFlags(Qt::TextSelectableByMouse);
    setWordWrap(true);
    connect(ETheme::instance(), &ETheme::changed, this, &EHighlight::refresh);
}
QString EHighlight::text() const
{
    return m_text;
}
QString EHighlight::renderedText() const
{
    return QLabel::text();
}
QStringList EHighlight::keywords() const
{
    return m_keywords;
}
int EHighlight::matchCount() const
{
    return m_count;
}
bool EHighlight::caseSensitive() const
{
    return m_sensitive;
}
void EHighlight::setText(const QString &text)
{
    m_text = text;
    refresh();
}
void EHighlight::setCaseSensitive(bool sensitive)
{
    m_sensitive = sensitive;
    refresh();
}
void EHighlight::setKeywords(const QStringList &keywords)
{
    m_keywords = keywords;
    refresh();
}
void EHighlight::refresh()
{
    m_count    = 0;
    auto words = m_keywords;
    words.removeAll(QString());
    words.removeDuplicates();
    if (words.isEmpty())
    {
        QLabel::setText(escape(m_text));
        return;
    }
    std::stable_sort(
        words.begin(), words.end(), [](const QString &a, const QString &b) { return a.size() > b.size(); });
    for (auto &word : words)
        word = QRegularExpression::escape(word);
    const QRegularExpression pattern(
        words.join('|'), m_sensitive ? QRegularExpression::NoPatternOption : QRegularExpression::CaseInsensitiveOption);
    if (!pattern.isValid())
    {
        QLabel::setText(escape(m_text));
        return;
    }
    auto matches = pattern.globalMatch(m_text);
    const auto style =
        ETheme::instance()->dark() ? "background-color:#80521a;color:white" : "background-color:#ffe69a;color:#492600";
    QString html;
    int start = 0;
    while (matches.hasNext())
    {
        const auto match = matches.next();
        html += escape(m_text.mid(start, match.capturedStart() - start)) + "<b style=\"" + style + "\">" +
                escape(match.captured()) + "</b>";
        start = match.capturedEnd();
        ++m_count;
    }
    QLabel::setText(html + escape(m_text.mid(start)));
}

EJsonViewer::EJsonViewer(QWidget *parent) : QWidget(parent)
{
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    auto *row = new QHBoxLayout;
    m_search  = new EInput(this);
    m_search->setPlaceholderText(EConfigProvider::textFor(this, "JsonSearch"));
    auto *copy = new EButton(EConfigProvider::textFor(this, "CopyPath"), this);
    row->addWidget(m_search, 1);
    row->addWidget(copy);
    box->addLayout(row);
    m_error = new QLabel(this);
    m_error->hide();
    m_error->setTextFormat(Qt::PlainText);
    box->addWidget(m_error);
    m_tree = new QTreeWidget(this);
    m_tree->setColumnCount(2);
    m_tree->setHeaderHidden(true);
    m_tree->setAlternatingRowColors(true);
    m_tree->header()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    box->addWidget(m_tree, 1);
    connect(m_search, &QLineEdit::textChanged, this, &EJsonViewer::filter);
    connect(copy, &EButton::clicked, this, &EJsonViewer::copyPath);
}
QTreeWidget *EJsonViewer::tree() const
{
    return m_tree;
}
QString EJsonViewer::sourceText() const
{
    return m_text;
}
QString EJsonViewer::parseError() const
{
    return m_error->text();
}
void EJsonViewer::setValue(const QVariant &value)
{
    setSourceText(jsonText(QJsonValue::fromVariant(value)));
}
void EJsonViewer::setFilterText(const QString &text)
{
    m_search->setText(text);
}
void EJsonViewer::filter()
{
    if (auto *top = m_tree->topLevelItem(0))
        filterItem(top, m_search->text());
}
QString EJsonViewer::currentPath() const
{
    auto *item = m_tree->currentItem();
    return item ? item->data(0, Qt::UserRole).toString() : QString();
}
bool EJsonViewer::copyPath() const
{
    const auto path = currentPath();
    if (path.isEmpty())
        return false;
    QApplication::clipboard()->setText(path);
    return true;
}
bool EJsonViewer::toggle(const QString &path)
{
    for (QTreeWidgetItemIterator it(m_tree); *it; ++it)
    {
        auto *item = *it;
        if (item->data(0, Qt::UserRole) == path && item->childCount())
        {
            item->setExpanded(!item->isExpanded());
            return true;
        }
    }
    return false;
}
void EJsonViewer::setSourceText(const QString &text)
{
    m_text = text;
    m_tree->clear();
    QJsonParseError error;
    const auto values = QJsonDocument::fromJson("[" + text.toUtf8() + "]", &error).array();
    if (values.size() != 1)
    {
        m_error->setText(error.error == QJsonParseError::NoError ? QStringLiteral("JSON · 1 value")
                                                                 : error.errorString());
        m_error->show();
        return;
    }
    m_error->clear();
    m_error->hide();
    append(m_tree->invisibleRootItem(), "$", values.first(), "$", 0);
    m_tree->expandAll();
    filter();
}
void EJsonViewer::append(
    QTreeWidgetItem *parent, const QString &key, const QJsonValue &value, const QString &path, int depth)
{
    auto *item = new QTreeWidgetItem(parent);
    item->setText(0, key);
    item->setData(0, Qt::UserRole, path);
    item->setToolTip(0, path.toHtmlEscaped());
    if (depth >= 64 && (value.isArray() || value.isObject()))
    {
        item->setText(1, QStringLiteral("…"));
        return;
    }
    if (value.isObject())
    {
        static const QRegularExpression safe("^[a-zA-Z_$][a-zA-Z_$0-9]*$");
        const auto object = value.toObject();
        item->setText(1, QString("{%1}").arg(object.size()));
        for (auto i = object.constBegin(); i != object.constEnd(); ++i)
        {
            const auto suffix = safe.match(i.key()).hasMatch() ? "." + i.key() : "[" + jsonText(i.key()) + "]";
            append(item, i.key(), i.value(), path + suffix, depth + 1);
        }
    }
    else if (value.isArray())
    {
        const auto array = value.toArray();
        item->setText(1, QString("[%1]").arg(array.size()));
        for (int i = 0; i < array.size(); ++i)
        {
            const auto suffix = QString("[%1]").arg(i);
            append(item, suffix, array.at(i), path + suffix, depth + 1);
        }
    }
    else
    {
        item->setText(1, jsonText(value));
        const bool dark = ETheme::instance()->dark();
        if (value.isString())
            item->setForeground(1, QColor(dark ? "#8cd6af" : "#197454"));
        else if (value.isDouble())
            item->setForeground(1, QColor(dark ? "#ffc57e" : "#975017"));
        else
            item->setForeground(1, QColor(dark ? "#bcb3ff" : "#7953ab"));
    }
}

ELogViewer::ELogViewer(QWidget *parent) : QWidget(parent)
{
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    auto *row = new QHBoxLayout;
    m_levels  = new QComboBox(this);
    m_levels->addItem(EConfigProvider::textFor(this, "LogAll"), "");
    for (const auto &s : {"debug", "info", "warning", "error"})
        m_levels->addItem(s, s);
    m_search = new EInput(this);
    m_search->setPlaceholderText(EConfigProvider::textFor(this, "LogSearch"));
    m_pause    = new QToolButton(this);
    auto *copy = new QToolButton(this);
    copy->setText(QStringLiteral("⧉"));
    copy->setToolTip(EConfigProvider::textFor(this, "CopySource"));
    row->addWidget(m_levels);
    row->addWidget(m_search, 1);
    row->addWidget(m_pause);
    row->addWidget(copy);
    box->addLayout(row);
    m_view = new QPlainTextEdit(this);
    m_view->setReadOnly(true);
    m_view->setLineWrapMode(QPlainTextEdit::NoWrap);
    box->addWidget(m_view, 1);
    connect(m_levels, qOverload<int>(&QComboBox::currentIndexChanged), this, &ELogViewer::refresh);
    connect(m_search, &QLineEdit::textChanged, this, &ELogViewer::refresh);
    connect(copy, &QToolButton::clicked, this, &ELogViewer::copy);
    connect(m_pause, &QToolButton::clicked, this, [this] { setFollow(!m_follow); });
    auto *bar = m_view->verticalScrollBar();
    connect(bar,
            &QScrollBar::valueChanged,
            this,
            [this, bar](int value)
            {
                if (!m_adjusting && value < bar->maximum() && m_follow)
                    setFollow(false);
            });
    updateStatus();
}
bool ELogViewer::follow() const
{
    return m_follow;
}
int ELogViewer::pendingCount() const
{
    return m_pending;
}
int ELogViewer::historyLimit() const
{
    return m_limit;
}
QPlainTextEdit *ELogViewer::view() const
{
    return m_view;
}
QVariantList ELogViewer::entries() const
{
    return m_entries;
}
void ELogViewer::setFilterText(const QString &text)
{
    m_search->setText(text);
}
void ELogViewer::setLevel(const QString &level)
{
    const auto i = m_levels->findData(level);
    if (i >= 0)
        m_levels->setCurrentIndex(i);
}
void ELogViewer::setHistoryLimit(int count)
{
    m_limit = qMax(1, count);
    while (m_entries.size() > m_limit)
        m_entries.removeFirst();
    refresh();
}
void ELogViewer::setFollow(bool enabled)
{
    m_follow = enabled;
    if (enabled)
    {
        m_pending = 0;
        auto *bar = m_view->verticalScrollBar();
        bar->setValue(bar->maximum());
    }
    updateStatus();
}
void ELogViewer::resume()
{
    setFollow(true);
}
void ELogViewer::clear()
{
    m_entries.clear();
    m_pending = 0;
    refresh();
}
void ELogViewer::copy() const
{
    if (m_view->textCursor().hasSelection())
        m_view->copy();
    else
        QApplication::clipboard()->setText(m_view->toPlainText());
}
bool ELogViewer::accepts(const QVariantMap &entry) const
{
    return (!m_levels->currentIndex() || m_levels->currentData() == entry.value("level")) &&
           entry.value("text").toString().contains(m_search->text(), Qt::CaseInsensitive);
}
QVariantList ELogViewer::filteredEntries() const
{
    QVariantList result;
    for (const auto &entry : m_entries)
        if (accepts(entry.toMap()))
            result.append(entry);
    return result;
}
void ELogViewer::append(const QString &text, const QString &level)
{
    appendBatch({QVariantMap{{"text", text}, {"level", level}}});
}
void ELogViewer::appendBatch(const QVariantList &entries)
{
    auto *bar = m_view->verticalScrollBar();
    const QScopedValueRollback<bool> block(m_adjusting, true);
    const int previous = bar->value();
    int removed        = 0;
    QStringList added;
    for (const auto &entry : entries)
    {
        auto record = entry.toMap();
        if (!record.contains("text"))
            record = {{"text", entry.toString()}};
        if (!record.contains("level"))
            record["level"] = "info";
        m_entries.append(record);
        if (accepts(record))
            added.append(logLine(record));
        if (!m_follow)
            ++m_pending;
        if (m_entries.size() > m_limit)
        {
            const auto old = m_entries.takeFirst().toMap();
            if (accepts(old))
                removed += old.value("text").toString().count('\n') + 1;
        }
    }
    if (!added.isEmpty())
        m_view->appendPlainText(added.join('\n'));
    if (removed)
    {
        auto cursor = m_view->textCursor();
        cursor.movePosition(QTextCursor::Start);
        if (!cursor.movePosition(QTextCursor::NextBlock, QTextCursor::KeepAnchor, removed))
            cursor.movePosition(QTextCursor::End, QTextCursor::KeepAnchor);
        cursor.removeSelectedText();
    }
    bar->setValue(m_follow ? bar->maximum() : qMax(0, previous - removed));
    updateStatus();
}
void ELogViewer::updateStatus()
{
    m_pause->setText(EConfigProvider::textFor(this, m_follow ? "LogPause" : "LogFollow") +
                     (m_pending ? QString(" (%1)").arg(m_pending) : QString()));
}
void ELogViewer::refresh()
{
    auto *bar = m_view->verticalScrollBar();
    const QScopedValueRollback<bool> block(m_adjusting, true);
    const int previous = bar->value();
    QStringList lines;
    const auto records = filteredEntries();
    for (const auto &entry : records)
        lines.append(logLine(entry.toMap()));
    m_view->setPlainText(lines.join('\n'));
    bar->setValue(m_follow ? bar->maximum() : previous);
    updateStatus();
}

EMarkdown::EMarkdown(QWidget *parent) : QTextBrowser(parent)
{
    setOpenLinks(false);
    setOpenExternalLinks(false);
}
QVariant EMarkdown::loadResource(int, const QUrl &)
{
    return {};
}
QString EMarkdown::text() const
{
    return m_text;
}
bool EMarkdown::follow() const
{
    return m_follow;
}
void EMarkdown::setFollow(bool enabled)
{
    m_follow = enabled;
}
void EMarkdown::append(const QString &chunk)
{
    setText(m_text + chunk);
}
void EMarkdown::setText(const QString &markdown)
{
    m_text        = markdown;
    auto *bar     = verticalScrollBar();
    const int top = bar->value();
    document()->setMarkdown(markdown,
                            QTextDocument::MarkdownFeatures(QTextDocument::MarkdownDialectGitHub) |
                                QTextDocument::MarkdownNoHTML);
    bar->setValue(m_follow ? bar->maximum() : top);
}
QStringList EMarkdown::codeBlocks() const
{
    QStringList result;
    static const QRegularExpression fence("^ {0,3}(\x60{3,}|~{3,})(.*)$");
    const auto lines = m_text.split('\n');
    QString opening;
    QStringList code;
    for (const auto &line : lines)
    {
        const auto found = fence.match(line);
        const auto mark  = found.captured(1);
        if (opening.isEmpty())
        {
            if (found.hasMatch())
                opening = mark;
        }
        else if (mark.size() >= opening.size() && mark.at(0) == opening.at(0) && found.captured(2).trimmed().isEmpty())
        {
            result.append(code.join('\n'));
            code.clear();
            opening.clear();
        }
        else
            code.append(line);
    }
    if (!opening.isEmpty())
        result.append(code.join('\n'));
    return result;
}
bool EMarkdown::copyCode(int index) const
{
    const auto blocks = codeBlocks();
    if (index < 0 || index >= blocks.size())
        return false;
    QApplication::clipboard()->setText(blocks.at(index));
    return true;
}
void EMarkdown::contextMenuEvent(QContextMenuEvent *event)
{
    auto *menu = createStandardContextMenu();
    menu->setAttribute(Qt::WA_DeleteOnClose);
    const auto blocks = codeBlocks();
    if (!blocks.isEmpty())
        menu->addSeparator();
    for (int i = 0; i < blocks.size(); ++i)
        menu->addAction(
            EConfigProvider::textFor(this, "CopySource") + QString(" %1").arg(i + 1), this, [this, i] { copyCode(i); });
    menu->popup(event->globalPos());
}
}
