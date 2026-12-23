#pragma once

#include <QFrame>
#include <QMdiArea>
#include <QPointer>
#include <QUndoView>
#include <QStatusBar>
#include <QTabWidget>
#include <QMainWindow>
#include <QSystemTrayIcon>

class QMenu;
class QLabel;
class QToolBar;
class QUndoStack;
class QHBoxLayout;
class QButtonGroup;

namespace EUI
{
class EDockManager : public QMainWindow
{
    Q_OBJECT

public:
    explicit EDockManager(QWidget *parent = nullptr);

    QByteArray saveLayout() const;
    QDockWidget *panel(const QString &id) const;
    bool restoreLayout(const QByteArray &layout);
    bool dock(const QString &id, Qt::DockWidgetArea area);
    bool merge(const QString &first, const QString &second);
    bool floatPanel(const QString &id, const QPoint &position);
    bool addPanel(const QString &id,
                  const QString &title,
                  QWidget *content,
                  Qt::DockWidgetArea area = Qt::LeftDockWidgetArea);
};

class EMdiArea : public QMdiArea
{
    Q_OBJECT

public:
    explicit EMdiArea(QWidget *parent = nullptr);

    QString activeId() const;
    bool activate(const QString &id);
    bool arrange(const QString &mode);
    bool closeDocument(const QString &id);
    QMdiSubWindow *document(const QString &id) const;
    bool setDocumentGeometry(const QString &id, const QRect &rect);
    bool add(const QString &id, const QString &title, QWidget *content);
};

class EStatusBar : public QStatusBar
{
    Q_OBJECT

    Q_PROPERTY(QString text READ text WRITE setText)

public:
    explicit EStatusBar(QWidget *parent = nullptr);

    QString text() const;
    QString displayText() const;
    void setText(const QString &text);
    bool showMessage(const QString &message, int timeout = 0);

private:
    QLabel *m_label;
};

class EUndoView : public QUndoView
{
    Q_OBJECT

    Q_PROPERTY(int position READ position)
    Q_PROPERTY(QVariant currentValue READ currentValue NOTIFY valueChanged)

public:
    ~EUndoView() override;
    explicit EUndoView(QWidget *parent = nullptr);

    bool redo();
    bool undo();
    bool goTo(int step);
    int position() const;
    bool setLimit(int limit);
    QVariant currentValue() const;
    void reset(const QVariant &initial = QVariant());
    bool push(const QString &name, const QVariant &value);

signals:
    void valueChanged(const QVariant &value);

private:
    QVariant m_initial;
    QUndoStack *m_history;
};

class ERibbon : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QVariantList pages READ pages WRITE setPages)
    Q_PROPERTY(QString context READ context WRITE setContext)
    Q_PROPERTY(QVariantList quickActions READ quickActions WRITE setQuickActions)

public:
    explicit ERibbon(QWidget *parent = nullptr);

    bool select(int index);
    QString context() const;
    int currentIndex() const;
    QVariantList pages() const;
    QVariantMap currentPage() const;
    QVariantList quickActions() const;
    QVariantList visiblePages() const;
    bool invoke(const QVariantMap &action);
    void setContext(const QString &context);
    void setPages(const QVariantList &pages);
    void setQuickActions(const QVariantList &actions);

signals:
    void pageChanged(int index);
    void triggered(const QVariant &id);

private:
    void refresh();
    void populate(QToolBar *bar, const QVariantList &actions);

    QToolBar *m_bar;
    QString m_context;
    QTabWidget *m_tabs;
    QVariantList m_pages;
    QVariantList m_actions;
    QVariantList m_visible;
};

class ESystemTrayIcon : public QSystemTrayIcon
{
    Q_OBJECT

    Q_PROPERTY(bool available READ available CONSTANT)
    Q_PROPERTY(QVariantList actions READ actions WRITE setActions)

public:
    ~ESystemTrayIcon() override;
    explicit ESystemTrayIcon(QObject *parent = nullptr);

    bool shown() const;
    bool available() const;
    bool invoke(int index);
    QVariantList actions() const;
    void setActions(const QVariantList &actions);
    bool notify(const QString &title, const QString &message, int duration = 5000);

signals:
    void actionTriggered(const QVariant &id);

private:
    QMenu *m_menu;
    QVariantList m_actions;
};

class ETrigger : public QFrame
{
    Q_OBJECT

    Q_PROPERTY(QWidget *target READ target WRITE setTarget)

public:
    explicit ETrigger(QWidget *parent = nullptr);

    bool open();
    QWidget *target() const;
    void setTarget(QWidget *target);
    void setContent(QWidget *content);

protected:
    bool eventFilter(QObject *target, QEvent *event) override;

private:
    QPointer<QWidget> m_target;
    QPointer<QWidget> m_content;
};

class EBottomNavigation : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QVariantList items READ items WRITE setItems)
    Q_PROPERTY(int currentIndex READ currentIndex NOTIFY currentChanged)

public:
    explicit EBottomNavigation(QWidget *parent = nullptr);

    bool step(int delta);
    bool select(int index);
    int currentIndex() const;
    QVariantList items() const;
    void setItems(const QVariantList &items);

signals:
    void currentChanged(int index);

private:
    QVariantList m_items;
    QButtonGroup *m_group;
};
}
