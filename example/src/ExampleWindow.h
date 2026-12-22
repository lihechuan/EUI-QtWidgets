#pragma once

#include <QMainWindow>
#include <QTreeWidget>

#include "../../source/EUI.h"

class ExampleUpdater;

void installGalleryStyle();
void applyGalleryTextMetrics(EUI::EText *text, qreal spacing = 1);

class ExampleWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit ExampleWindow(bool chinese = true, QWidget *parent = nullptr);

    void setChinese(bool chinese);
    void renderAll(const QString &directory);
    bool selectComponent(const QString &name);

signals:
    void languageChanged(bool chinese);

protected:
    void changeEvent(QEvent *event) override;
    void showEvent(QShowEvent *event) override;
#ifdef Q_OS_WIN
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    bool nativeEvent(const QByteArray &eventType, void *message, qintptr *result) override;
#else
    bool nativeEvent(const QByteArray &eventType, void *message, long *result) override;
#endif
#endif

private:
    void rebuildTree();
    void showOverview();
    void updateStatus();
    void updateNavigation();
    void updateWindowControls();
    void showComponent(const QString &name);

    QString m_selected;
    QTreeWidget *m_tree;
    bool m_chinese = true;
    EUI::EInput *m_search;
    EUI::EAppBar *m_appBar;
    EUI::EScrollbar *m_content;
    EUI::ETextButton *m_language;
    EUI::EBreadcrumb *m_breadcrumb;
    bool m_navigationExpanded      = true;
    ExampleUpdater *m_updater      = nullptr;
    EUI::EPopover *m_updateDetails = nullptr;
};
