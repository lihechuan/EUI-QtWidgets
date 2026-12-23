#pragma once

#include <QLabel>
#include <QTreeWidget>
#include <QTableWidget>
#include <QTextBrowser>
#include <QPlainTextEdit>

class QComboBox;
class QLineEdit;
class QListWidget;
class QToolButton;
class QSyntaxHighlighter;

namespace EUI
{
class EHighlight : public QLabel
{
    Q_OBJECT

    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(QStringList keywords READ keywords WRITE setKeywords)
    Q_PROPERTY(bool caseSensitive READ caseSensitive WRITE setCaseSensitive)

public:
    explicit EHighlight(QWidget *parent = nullptr);

    QString text() const;
    int matchCount() const;
    bool caseSensitive() const;
    QStringList keywords() const;
    QString renderedText() const;
    void setText(const QString &text);
    void setCaseSensitive(bool sensitive);
    void setKeywords(const QStringList &keywords);

private:
    void refresh();

    QString m_text;
    int m_count = 0;
    QStringList m_keywords;
    bool m_sensitive = false;
};

class EJsonViewer : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QString parseError READ parseError)
    Q_PROPERTY(QString sourceText READ sourceText WRITE setSourceText)

public:
    explicit EJsonViewer(QWidget *parent = nullptr);

    bool copyPath() const;
    QTreeWidget *tree() const;
    QString parseError() const;
    QString sourceText() const;
    QString currentPath() const;
    bool toggle(const QString &path);
    void setValue(const QVariant &json);
    void setFilterText(const QString &text);
    void setSourceText(const QString &text);

private:
    void filter();
    void append(QTreeWidgetItem *parent, const QString &key, const QJsonValue &value, const QString &path, int depth);

    QString m_text;
    QLabel *m_error;
    QLineEdit *m_search;
    QTreeWidget *m_tree;
};

class ELogViewer : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(int pendingCount READ pendingCount)
    Q_PROPERTY(bool follow READ follow WRITE setFollow)
    Q_PROPERTY(int historyLimit READ historyLimit WRITE setHistoryLimit)

public:
    explicit ELogViewer(QWidget *parent = nullptr);

    void clear();
    void resume();
    void copy() const;
    bool follow() const;
    int historyLimit() const;
    int pendingCount() const;
    QVariantList entries() const;
    void setFollow(bool enabled);
    QPlainTextEdit *view() const;
    void setHistoryLimit(int count);
    void setLevel(const QString &level);
    QVariantList filteredEntries() const;
    void setFilterText(const QString &text);
    void appendBatch(const QVariantList &entries);
    void append(const QString &text, const QString &level = QStringLiteral("info"));

private:
    void refresh();
    void updateStatus();
    bool accepts(const QVariantMap &entry) const;

    int m_pending = 0;
    int m_limit   = 2000;
    QComboBox *m_levels;
    QLineEdit *m_search;
    bool m_follow = true;
    QToolButton *m_pause;
    QVariantList m_entries;
    QPlainTextEdit *m_view;
    bool m_adjusting = false;
};

class EMarkdown : public QTextBrowser
{
    Q_OBJECT

    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(bool follow READ follow WRITE setFollow)

public:
    explicit EMarkdown(QWidget *parent = nullptr);

    bool follow() const;
    QString text() const;
    void setFollow(bool enabled);
    QStringList codeBlocks() const;
    bool copyCode(int index) const;
    void append(const QString &chunk);
    void setText(const QString &markdown);

protected:
    void contextMenuEvent(QContextMenuEvent *event) override;
    QVariant loadResource(int type, const QUrl &name) override;

private:
    QString m_text;
    bool m_follow = true;
};

class ECodeEditor : public QPlainTextEdit
{
    Q_OBJECT

    Q_PROPERTY(bool highlight READ highlight WRITE setHighlight)
    Q_PROPERTY(int lineCount READ blockCount NOTIFY textChanged)
    Q_PROPERTY(QString text READ toPlainText WRITE setPlainText NOTIFY textChanged)

public:
    explicit ECodeEditor(QWidget *parent = nullptr);

    bool highlight() const;
    void setHighlight(bool enabled);
    bool goTo(int line, int column = 1);
    QVariantMap diagnosticAt(int line) const;
    void setDiagnostics(const QVariantList &items);
    bool findNext(const QString &text, bool matchCase = false);
    int replaceAll(const QString &text, const QString &replacement, bool matchCase = false);

protected:
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *target, QEvent *event) override;

private:
    void drawGutter();
    void updateGutter();

    QWidget *m_gutter;
    bool m_highlight = true;
    QSyntaxHighlighter *m_syntax;
    QMap<int, QVariantMap> m_diagnostics;
};

class EDiffViewer : public QTableWidget
{
    Q_OBJECT

    Q_PROPERTY(int changeCount READ changeCount)
    Q_PROPERTY(QString after READ after WRITE setAfter)
    Q_PROPERTY(QString before READ before WRITE setBefore)
    Q_PROPERTY(bool ignoreWhitespace READ ignoreWhitespace WRITE setIgnoreWhitespace)

public:
    explicit EDiffViewer(QWidget *parent = nullptr);

    bool nextChange();
    QString after() const;
    bool previousChange();
    QString before() const;
    int changeCount() const;
    int currentChange() const;
    bool goToChange(int index);
    bool ignoreWhitespace() const;
    QString rowType(int row) const;
    void setAfter(const QString &text);
    void setBefore(const QString &text);
    void setIgnoreWhitespace(bool enabled);
    void compare(const QString &before, const QString &after);

private:
    void rebuild();

    QString m_after;
    QString m_before;
    int m_current = -1;
    QList<int> m_changes;
    bool m_ignore = false;
};

class EBlockEditor : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QVariantList blocks READ blocks NOTIFY edited)
    Q_PROPERTY(bool readOnly READ isReadOnly WRITE setReadOnly)

public:
    explicit EBlockEditor(QWidget *parent = nullptr);

    bool remove(int index);
    bool isReadOnly() const;
    QVariantList blocks() const;
    bool move(int from, int to);
    QByteArray serialize() const;
    void setReadOnly(bool readOnly);
    bool load(const QByteArray &json);
    bool insert(int index, const QVariantMap &block);
    bool updateBlock(int index, const QVariantMap &block);

signals:
    void edited(const QVariantList &blocks);

private:
    void showBlock(int row);
    void rebuild(int selection);

    QLabel *m_image;
    QWidget *m_tools;
    QComboBox *m_type;
    QListWidget *m_list;
    QVariantList m_blocks;
    QPlainTextEdit *m_editor;
};
}
