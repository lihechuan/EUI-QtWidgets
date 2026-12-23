#pragma once

#include <QUrl>
#include <QImage>
#include <QWidget>
#include <QVariantMap>

class QLabel;
class QTimer;
class QSpinBox;
class QLineEdit;
class QListWidget;
class QTreeWidget;
class QPlainTextEdit;
class QTreeWidgetItem;

namespace EUI
{
class EPdfPages;
class ETextEditor;
class EFileBrowser;

class EPrintPreview : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QString html READ html WRITE setHtml)
    Q_PROPERTY(int page READ page NOTIFY previewChanged)
    Q_PROPERTY(QString footer READ footer WRITE setFooter)
    Q_PROPERTY(QString header READ header WRITE setHeader)
    Q_PROPERTY(qreal zoom READ zoom NOTIFY previewChanged)
    Q_PROPERTY(int pageCount READ pageCount NOTIFY previewChanged)

public:
    explicit EPrintPreview(QWidget *parent = nullptr);

    bool refresh();
    int page() const;
    qreal zoom() const;
    QString html() const;
    int pageCount() const;
    QString footer() const;
    QString header() const;
    bool goToPage(int page);
    QImage pageImage() const;
    bool setZoom(qreal zoom);
    void setHtml(const QString &html);
    void setFooter(const QString &footer);
    void setHeader(const QString &header);
    bool exportPdf(const QUrl &output) const;
    bool printTo(const QString &printer) const;

signals:
    void previewChanged();

private:
    QImage m_image;
    int m_page  = 1;
    int m_count = 0;
    QLabel *m_paper;
    QLabel *m_scale;
    QSpinBox *m_number;
    qreal m_zoom = 0.5;
    QVariantMap m_content;
};

class EDocumentEditor : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(bool partialImport READ partialImport)
    Q_PROPERTY(bool readOnly READ isReadOnly WRITE setReadOnly)
    Q_PROPERTY(QString html READ html WRITE setHtml NOTIFY documentChanged)
    Q_PROPERTY(QString footer READ footer WRITE setFooter NOTIFY documentChanged)
    Q_PROPERTY(QString header READ header WRITE setHeader NOTIFY documentChanged)

public:
    explicit EDocumentEditor(QWidget *parent = nullptr);

    QString html() const;
    QString footer() const;
    QString header() const;
    bool isReadOnly() const;
    bool partialImport() const;
    ETextEditor *editor() const;
    EPrintPreview *preview() const;
    bool openDocx(const QUrl &file);
    void setReadOnly(bool readOnly);
    void setHtml(const QString &html);
    void setFooter(const QString &footer);
    void setHeader(const QString &header);
    bool saveDocx(const QUrl &file, bool overwrite = false);

signals:
    void documentChanged();

private:
    void updatePreview();

    QLabel *m_notice;
    QLineEdit *m_footer;
    QLineEdit *m_header;
    ETextEditor *m_editor;
    bool m_partial = false;
    EPrintPreview *m_preview;
};

class EPdfViewer : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(int page READ page NOTIFY pageChanged)
    Q_PROPERTY(bool supported READ supported CONSTANT)
    Q_PROPERTY(qreal zoom READ zoom NOTIFY pageChanged)
    Q_PROPERTY(int pageCount READ pageCount NOTIFY pageChanged)

public:
    explicit EPdfViewer(QWidget *parent = nullptr);

    bool findNext();
    int page() const;
    qreal zoom() const;
    int pageCount() const;
    bool supported() const;
    bool goToPage(int page);
    bool setZoom(qreal zoom);
    bool open(const QUrl &source);
    QVariantList search(const QString &text);

signals:
    void pageChanged();

private:
    void updatePages();
    void setPage(int page);

    int m_page = 0;
    QLabel *m_scale;
    int m_match = -1;
    EPdfPages *m_pdf;
    qreal m_zoom = 1;
    QLineEdit *m_find;
    QSpinBox *m_number;
    QListWidget *m_pages;
    QVariantList m_matches;
};

class EFileExplorer : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QString errorString READ errorString)
    Q_PROPERTY(QUrl rootFolder READ rootFolder WRITE setRootFolder)
    Q_PROPERTY(QString preview READ preview NOTIFY selectionChanged)
    Q_PROPERTY(QUrl currentFolder READ currentFolder NOTIFY folderChanged)
    Q_PROPERTY(QUrl selectedFile READ selectedFile NOTIFY selectionChanged)

public:
    explicit EFileExplorer(QWidget *parent = nullptr);

    bool up();
    bool refresh();
    QString preview() const;
    QUrl rootFolder() const;
    QUrl selectedFile() const;
    QUrl currentFolder() const;
    bool open(const QUrl &url);
    QString errorString() const;
    QVariantList entries() const;
    void setRootFolder(const QUrl &root);

signals:
    void folderChanged();
    void selectionChanged();

private:
    void selectDirectory();
    void fill(QTreeWidgetItem *parent, const QVariantList &entries);

    QUrl m_file;
    QUrl m_root;
    QUrl m_folder;
    QUrl m_parent;
    QLabel *m_error;
    QLineEdit *m_path;
    QTreeWidget *m_tree;
    QTreeWidget *m_files;
    QVariantList m_entries;
    EFileBrowser *m_browser;
    QPlainTextEdit *m_preview;
};
}
