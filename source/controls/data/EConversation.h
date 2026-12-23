#pragma once

#include <QListWidget>
#include <QTreeWidget>
#include <QPlainTextEdit>

class QHBoxLayout;
class QToolButton;

namespace EUI
{
class EChatView : public QListWidget
{
    Q_OBJECT

    Q_PROPERTY(QString ownRole READ ownRole WRITE setOwnRole)
    Q_PROPERTY(QVariantList messages READ messages WRITE setMessages)

public:
    explicit EChatView(QWidget *parent = nullptr);

    QString ownRole() const;
    bool grouped(int index) const;
    QVariantList messages() const;
    QVariantMap messageAt(int row) const;
    void setOwnRole(const QString &role);
    bool append(const QVariantMap &message);
    bool prepend(const QVariantList &older);
    void setMessages(const QVariantList &messages);

signals:
    void historyRequested();
    void messageClicked(int row, const QVariantMap &message);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void insertMessage(int index, const QVariant &message);

    QString m_role = "user";
};

class EChatInput : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(bool busy READ busy WRITE setBusy)
    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(bool sendOnEnter READ sendOnEnter WRITE setSendOnEnter)

public:
    explicit EChatInput(QWidget *parent = nullptr);

    bool send();
    bool busy() const;
    bool canSend() const;
    QString text() const;
    bool sendOnEnter() const;
    void setBusy(bool value);
    QPlainTextEdit *input() const;
    QVariantList attachments() const;
    bool removeAttachment(int index);
    bool attach(const QVariant &file);
    void setClearOnSend(bool enabled);
    void setSendOnEnter(bool enabled);
    void setText(const QString &text);

signals:
    void stopped();
    void attachmentRequested();
    void submitted(const QString &text, const QVariantList &attachments);

protected:
    bool eventFilter(QObject *target, QEvent *event) override;

private:
    void refresh();
    void updateFiles();

    bool m_busy  = false;
    bool m_clear = true;
    bool m_enter = true;
    QToolButton *m_send;
    QHBoxLayout *m_files;
    bool m_preedit = false;
    QPlainTextEdit *m_input;
    QVariantList m_attachments;
};

class EComment : public QTreeWidget
{
    Q_OBJECT

    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(QString author READ author WRITE setAuthor)
    Q_PROPERTY(QVariantList replies READ replies WRITE setReplies)

public:
    explicit EComment(QWidget *parent = nullptr);

    QString text() const;
    QString author() const;
    QVariantList replies() const;
    void setText(const QString &text);
    void setTime(const QString &time);
    void setAuthor(const QString &author);
    void setActions(const QStringList &actions);
    void setReplies(const QVariantList &replies);

signals:
    void actionTriggered(const QVariantList &path, const QString &action);

private:
    void rebuild();
    void addComment(QTreeWidgetItem *parent, const QVariantMap &comment, const QVariantList &path);

    QVariantMap m_thread;
    QStringList m_actions;
};
}
