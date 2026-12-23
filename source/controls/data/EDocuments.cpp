#include <QDir>
#include <QCache>
#include <QLabel>
#include <QStyle>
#include <QTimer>
#include <QPainter>
#include <QSpinBox>
#include <QFileInfo>
#include <QLineEdit>
#include <QSplitter>
#include <QBoxLayout>
#include <QScrollBar>
#include <QTabWidget>
#include <QListWidget>
#include <QScrollArea>
#include <QToolButton>
#include <QTreeWidget>
#include <QPlainTextEdit>
#include <QSignalBlocker>
#include <QStyledItemDelegate>

#include "EDocuments.h"
#include "EPdfPages_p.h"
#include "EDocumentIO_p.h"
#include "EFileBrowser_p.h"
#include "../effects/EEffects.h"
#include "../form/EFormControls.h"

namespace EUI
{
namespace
{
QToolButton *tool(QBoxLayout *row, const QString &label, const QString &hint)
{
    auto *button = new QToolButton;
    button->setText(label);
    button->setToolTip(hint);
    button->setAccessibleName(hint);
    row->addWidget(button);
    return button;
}

template <typename Viewer> void pageTools(Viewer *view, QBoxLayout *row, QSpinBox *&number, QLabel *&scale)
{
    auto *back = tool(row, QStringLiteral("‹"), EConfigProvider::textFor(view, "Previous"));
    number     = new QSpinBox(view);
    number->setRange(1, 1);
    row->addWidget(number);
    auto *next = tool(row, QStringLiteral("›"), EConfigProvider::textFor(view, "Next"));
    row->addStretch();
    auto *minus = tool(row, QStringLiteral("−"), "− 25%");
    scale       = new QLabel(view);
    row->addWidget(scale);
    auto *plus = tool(row, "+", "＋ 25%");
    QObject::connect(back, &QToolButton::clicked, view, [view] { view->goToPage(view->page() - 1); });
    QObject::connect(next, &QToolButton::clicked, view, [view] { view->goToPage(view->page() + 1); });
    QObject::connect(minus, &QToolButton::clicked, view, [view] { view->setZoom(view->zoom() - 0.25); });
    QObject::connect(plus, &QToolButton::clicked, view, [view] { view->setZoom(view->zoom() + 0.25); });
    QObject::connect(number, qOverload<int>(&QSpinBox::valueChanged), view, [view](int page) { view->goToPage(page); });
}

void updateTools(QSpinBox *number, QLabel *scale, int page, int count, qreal zoom)
{
    const QSignalBlocker block(number);
    number->setEnabled(count > 0);
    number->setRange(count > 0 ? 1 : 0, count);
    number->setSuffix(QString(" / %1").arg(count));
    number->setValue(page);
    scale->setText(QString::number(qRound(zoom * 100)) + "%");
}
}

EPrintPreview::EPrintPreview(QWidget *parent) : QWidget(parent)
{
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    auto *row = new QHBoxLayout;
    box->addLayout(row);
    pageTools(this, row, m_number, m_scale);
    auto *area = new QScrollArea(this);
    area->setAlignment(Qt::AlignCenter);
    m_paper = new QLabel;
    area->setWidget(m_paper);
    box->addWidget(area, 1);
    refresh();
}

QString EPrintPreview::html() const
{
    return m_content.value("html").toString();
}
QString EPrintPreview::header() const
{
    return m_content.value("header").toString();
}
QString EPrintPreview::footer() const
{
    return m_content.value("footer").toString();
}
int EPrintPreview::page() const
{
    return m_page;
}
int EPrintPreview::pageCount() const
{
    return m_count;
}
qreal EPrintPreview::zoom() const
{
    return m_zoom;
}
QImage EPrintPreview::pageImage() const
{
    return m_image;
}

void EPrintPreview::setHtml(const QString &value)
{
    if (html() == value)
        return;
    m_content["html"] = value;
    refresh();
}

void EPrintPreview::setHeader(const QString &value)
{
    if (header() == value)
        return;
    m_content["header"] = value;
    refresh();
}

void EPrintPreview::setFooter(const QString &value)
{
    if (footer() == value)
        return;
    m_content["footer"] = value;
    refresh();
}

bool EPrintPreview::refresh()
{
    const auto result = EDocumentIO().render(m_content, m_page, m_zoom, {});
    m_image           = result.value("image").value<QImage>();
    m_page            = result.value("page").toInt();
    m_count           = result.value("pages").toInt();
    const bool ok     = !m_image.isNull();
    if (ok)
        m_paper->setPixmap(QPixmap::fromImage(m_image));
    else
        m_paper->setText(EConfigProvider::textFor(this, "PrintFailure"));
    m_paper->adjustSize();
    updateTools(m_number, m_scale, m_page, m_count, m_zoom);
    emit previewChanged();
    return ok;
}

bool EPrintPreview::goToPage(int value)
{
    if (value < 1 || value > m_count)
        return false;
    m_page = value;
    return refresh();
}

bool EPrintPreview::setZoom(qreal value)
{
    if (!qIsFinite(value) || value < 0.25 || value > 3)
        return false;
    m_zoom = value;
    return refresh();
}

bool EPrintPreview::exportPdf(const QUrl &output) const
{
    return !output.isEmpty() && EDocumentIO().render(m_content, 1, 1, output).value("ok").toBool();
}

bool EPrintPreview::printTo(const QString &printer) const
{
    auto content       = m_content;
    content["printer"] = printer;
    return !printer.isEmpty() && EDocumentIO().render(content, 1, 1, {}).value("ok").toBool();
}

EDocumentEditor::EDocumentEditor(QWidget *parent) : QWidget(parent)
{
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    auto *tabs     = new QTabWidget(this);
    auto *edit     = new QWidget;
    auto *contents = new QVBoxLayout(edit);
    m_header       = new EInput(edit);
    m_footer       = new EInput(edit);
    m_header->setPlaceholderText(EConfigProvider::textFor(this, "DocHeader"));
    m_footer->setPlaceholderText(EConfigProvider::textFor(this, "DocFooter"));
    m_notice = new QLabel(this);
    m_notice->setWordWrap(true);
    m_notice->hide();
    m_editor  = new ETextEditor(edit);
    m_preview = new EPrintPreview(tabs);
    contents->addWidget(m_header);
    contents->addWidget(m_editor, 1);
    contents->addWidget(m_footer);
    tabs->addTab(edit, EConfigProvider::textFor(this, "DocEdit"));
    tabs->addTab(m_preview, EConfigProvider::textFor(this, "DocPreview"));
    box->addWidget(tabs);
    box->addWidget(m_notice);
    connect(m_header, &QLineEdit::textChanged, this, &EDocumentEditor::documentChanged);
    connect(m_footer, &QLineEdit::textChanged, this, &EDocumentEditor::documentChanged);
    connect(m_editor, &ETextEditor::textChanged, this, &EDocumentEditor::documentChanged);
    connect(tabs, &QTabWidget::currentChanged, this, &EDocumentEditor::updatePreview);
    connect(this,
            &EDocumentEditor::documentChanged,
            this,
            [this, tabs]
            {
                if (tabs->currentWidget() == m_preview)
                    updatePreview();
            });
}

QString EDocumentEditor::html() const
{
    return m_editor->html();
}
QString EDocumentEditor::header() const
{
    return m_header->text();
}
QString EDocumentEditor::footer() const
{
    return m_footer->text();
}
bool EDocumentEditor::partialImport() const
{
    return m_partial;
}
bool EDocumentEditor::isReadOnly() const
{
    return m_editor->isReadOnly();
}
ETextEditor *EDocumentEditor::editor() const
{
    return m_editor;
}
EPrintPreview *EDocumentEditor::preview() const
{
    m_preview->setHeader(header());
    m_preview->setFooter(footer());
    m_preview->setHtml(html());
    return m_preview;
}
void EDocumentEditor::updatePreview()
{
    preview();
}
void EDocumentEditor::setHeader(const QString &value)
{
    m_header->setText(value);
}
void EDocumentEditor::setFooter(const QString &value)
{
    m_footer->setText(value);
}
void EDocumentEditor::setHtml(const QString &value)
{
    m_editor->setHtml(value);
}
void EDocumentEditor::setReadOnly(bool value)
{
    m_header->setReadOnly(value);
    m_footer->setReadOnly(value);
    m_editor->setReadOnly(value);
}

bool EDocumentEditor::openDocx(const QUrl &file)
{
    const auto result = EDocumentIO().readDocx(file);
    if (!result.value("ok").toBool())
    {
        m_notice->setText(EConfigProvider::textFor(this, "DocOpenFailure"));
        m_notice->show();
        return false;
    }
    {
        const QSignalBlocker block(this);
        setHtml(result.value("html").toString());
        setHeader(result.value("header").toString());
        setFooter(result.value("footer").toString());
        m_partial = result.value("partial").toBool();
        m_notice->setText(EConfigProvider::textFor(this, "DocPartial"));
        m_notice->setVisible(m_partial);
    }
    emit documentChanged();
    return true;
}

bool EDocumentEditor::saveDocx(const QUrl &file, bool overwrite)
{
    if (isReadOnly())
        return false;
    const QVariantMap content{
        {"html", html()}, {"header", header()}, {"footer", footer()}, {"overwrite", overwrite && !m_partial}};
    const bool ok = EDocumentIO().writeDocx(file, content).value("ok").toBool();
    m_notice->setText(EConfigProvider::textFor(this, ok ? "DocPartial" : "DocSaveFailure"));
    m_notice->setVisible(!ok || m_partial);
    return ok;
}

namespace
{
class PdfPageDelegate : public QStyledItemDelegate
{
public:
    explicit PdfPageDelegate(EPdfPages *pages);

    void clear();
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
    EPdfPages *m_pages;
    mutable QCache<int, QImage> m_cache;
};

PdfPageDelegate::PdfPageDelegate(EPdfPages *pages) : QStyledItemDelegate(pages), m_pages(pages), m_cache(64 * 1024)
{
}

void PdfPageDelegate::clear()
{
    m_cache.clear();
}

void PdfPageDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    const int page  = index.row() + 1;
    const auto size = index.data(Qt::SizeHintRole).toSize();
    QRect pageRect(option.rect.topLeft(), size);
    pageRect.translate(qMax(0, (option.rect.width() - size.width()) / 2), 0);
    painter->fillRect(pageRect, Qt::white);
    if (!m_cache.contains(page))
    {
        auto *image = new QImage(m_pages->image(page, size.width()));
        m_cache.insert(page, image, int(image->sizeInBytes() / 1024) + 1);
    }
    if (const auto *image = m_cache.object(page))
        painter->drawImage(pageRect, *image);
    if (index.data(Qt::UserRole).toBool())
    {
        painter->save();
        painter->setPen(QPen(option.palette.highlight(), 3));
        painter->drawRect(pageRect.adjusted(1, 1, -2, -2));
        painter->restore();
    }
}
}

EPdfViewer::EPdfViewer(QWidget *parent) : QWidget(parent)
{
    m_pdf     = new EPdfPages(this);
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    auto *row = new QHBoxLayout;
    box->addLayout(row);
    pageTools(this, row, m_number, m_scale);
    m_find = new EInput(this);
    m_find->setPlaceholderText(EConfigProvider::textFor(this, "Search"));
    row->addWidget(m_find, 1);
    auto *next = tool(row, QStringLiteral("↓"), EConfigProvider::textFor(this, "SearchAgain"));
    m_pages    = new QListWidget(this);
    m_pages->setItemDelegate(new PdfPageDelegate(m_pdf));
    m_pages->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_pages->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_pages->setSelectionMode(QAbstractItemView::NoSelection);
    m_pages->setFocusPolicy(Qt::NoFocus);
    m_pages->setSpacing(4);
    box->addWidget(m_pages, 1);
    updateTools(m_number, m_scale, 0, 0, m_zoom);
    connect(m_pages->verticalScrollBar(), &QScrollBar::valueChanged, this, &EPdfViewer::updatePages);
    connect(m_find,
            &QLineEdit::textEdited,
            this,
            [this]
            {
                m_matches.clear();
                m_match = -1;
            });
    connect(m_find, &QLineEdit::returnPressed, next, &QToolButton::click);
    connect(next,
            &QToolButton::clicked,
            this,
            [this]
            {
                if (m_matches.isEmpty())
                    search(m_find->text());
                else
                    findNext();
            });
}

bool EPdfViewer::supported() const
{
    return m_pdf->supported();
}
int EPdfViewer::page() const
{
    return m_page;
}
int EPdfViewer::pageCount() const
{
    return m_pages->count();
}
qreal EPdfViewer::zoom() const
{
    return m_zoom;
}

bool EPdfViewer::open(const QUrl &source)
{
    m_matches.clear();
    m_match = -1;
    m_pages->clear();
    const int count = m_pdf->open(source);
    if (!count)
    {
        m_find->setPlaceholderText(EConfigProvider::textFor(this, "PdfReadError"));
        setPage(0);
        return false;
    }
    m_find->clear();
    m_find->setPlaceholderText(EConfigProvider::textFor(this, "Search"));
    for (int i = 0; i < count; ++i)
    {
        auto *item = new QListWidgetItem(m_pages);
        item->setFlags(Qt::ItemIsEnabled);
    }
    m_page = 1;
    return setZoom(m_zoom);
}

void EPdfViewer::setPage(int value)
{
    m_page = value;
    updateTools(m_number, m_scale, m_page, pageCount(), m_zoom);
    emit pageChanged();
}

bool EPdfViewer::setZoom(qreal value)
{
    if (!qIsFinite(value) || value < 0.25 || value > 3)
        return false;
    m_zoom            = value;
    const int current = m_page;
    static_cast<PdfPageDelegate *>(m_pages->itemDelegate())->clear();
    for (int i = 0; i < pageCount(); ++i)
    {
        auto *item  = m_pages->item(i);
        auto points = m_pdf->size(i + 1);
        const auto size =
            points.isEmpty()
                ? QSize(1, 1)
                : (points * qMin(m_zoom * 4 / 3, qMin(2400. / points.width(), 3200. / points.height()))).toSize();
        item->setSizeHint(size);
    }
    m_pages->doItemsLayout();
    if (!pageCount())
    {
        setPage(0);
        return true;
    }
    return goToPage(current);
}

bool EPdfViewer::goToPage(int value)
{
    if (value < 1 || value > pageCount())
        return false;
    auto *bar         = m_pages->verticalScrollBar();
    const auto target = m_pages->visualItemRect(m_pages->item(value - 1));
    bar->setValue(bar->value() + target.top() - m_pages->spacing());
    m_pages->horizontalScrollBar()->setValue(0);
    setPage(value);
    return true;
}

void EPdfViewer::updatePages()
{
    if (!pageCount())
        return;
    const auto *bar = m_pages->verticalScrollBar();
    int row         = m_pages->indexAt(QPoint(8, 8)).row();
    if (bar->maximum() > 0 && bar->value() == bar->maximum())
        row = pageCount() - 1;
    if (row >= 0 && row + 1 != m_page)
        setPage(row + 1);
}

QVariantList EPdfViewer::search(const QString &text)
{
    m_find->setText(text);
    m_matches = m_pdf->search(text);
    for (int i = 0; i < pageCount(); ++i)
        m_pages->item(i)->setData(Qt::UserRole, m_matches.contains(i + 1));
    m_match = -1;
    findNext();
    return m_matches;
}

bool EPdfViewer::findNext()
{
    if (m_matches.isEmpty())
        return false;
    m_match = (m_match + 1) % m_matches.size();
    return goToPage(m_matches.at(m_match).toInt());
}

EFileExplorer::EFileExplorer(QWidget *parent) : QWidget(parent)
{
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    auto *row = new QHBoxLayout;
    box->addLayout(row);
    auto *home         = tool(row, QStringLiteral("⌂"), EConfigProvider::textFor(this, "FileRoot"));
    auto *parentButton = tool(row, QStringLiteral("↑"), EConfigProvider::textFor(this, "FileParent"));
    m_path             = new EInput(this);
    row->addWidget(m_path, 1);
    auto *reload = tool(row, QStringLiteral("↻"), EConfigProvider::textFor(this, "FileRefresh"));
    auto *split  = new QSplitter(this);
    box->addWidget(split, 1);
    m_browser = new EFileBrowser(this);
    m_tree    = new QTreeWidget(split);
    m_tree->setHeaderHidden(true);
    m_tree->setMinimumWidth(60);
    m_files = new QTreeWidget(split);
    m_files->setHeaderHidden(true);
    m_files->setRootIsDecorated(false);
    m_preview = new QPlainTextEdit(split);
    m_preview->setReadOnly(true);
    m_preview->setPlaceholderText(EConfigProvider::textFor(this, "FilePreview"));
    split->setSizes({140, 200, 280});
    m_error = new QLabel(this);
    m_error->hide();
    box->addWidget(m_error);
    connect(home, &QToolButton::clicked, this, [this] { open(m_root); });
    connect(reload, &QToolButton::clicked, this, &EFileExplorer::refresh);
    connect(parentButton, &QToolButton::clicked, this, &EFileExplorer::up);
    connect(m_path, &QLineEdit::returnPressed, this, [this] { open(QUrl::fromLocalFile(m_path->text())); });
    connect(m_tree,
            &QTreeWidget::itemExpanded,
            this,
            [this](QTreeWidgetItem *item)
            {
                if (!item->childCount())
                    fill(item,
                         m_browser->inspect(m_root, item->data(0, Qt::UserRole).toUrl()).value("entries").toList());
            });
    connect(m_tree,
            &QTreeWidget::itemClicked,
            this,
            [this](QTreeWidgetItem *item) { open(item->data(0, Qt::UserRole).toUrl()); });
    connect(m_files,
            &QTreeWidget::itemActivated,
            this,
            [this](QTreeWidgetItem *item)
            {
                if (item->data(0, Qt::UserRole + 1).toBool())
                    open(item->data(0, Qt::UserRole).toUrl());
            });
    connect(m_files,
            &QTreeWidget::currentItemChanged,
            this,
            [this](QTreeWidgetItem *item)
            {
                if (item && !item->data(0, Qt::UserRole + 1).toBool())
                    open(item->data(0, Qt::UserRole).toUrl());
            });
}

QUrl EFileExplorer::rootFolder() const
{
    return m_root;
}
QUrl EFileExplorer::currentFolder() const
{
    return m_folder;
}
QUrl EFileExplorer::selectedFile() const
{
    return m_file;
}
QString EFileExplorer::preview() const
{
    return m_preview->toPlainText();
}
QString EFileExplorer::errorString() const
{
    return m_error->text();
}
QVariantList EFileExplorer::entries() const
{
    return m_entries;
}

void EFileExplorer::setRootFolder(const QUrl &root)
{
    m_root   = root;
    m_folder = m_parent = m_file = QUrl();
    m_tree->clear();
    m_files->clear();
    m_entries.clear();
    m_path->clear();
    m_preview->clear();
    if (!open(root))
        return;
    m_root    = m_folder;
    auto *top = new QTreeWidgetItem(m_tree, {QDir(m_root.toLocalFile()).dirName()});
    top->setData(0, Qt::UserRole, m_root);
    fill(top, m_entries);
    top->setExpanded(true);
    m_tree->setCurrentItem(top);
}

void EFileExplorer::fill(QTreeWidgetItem *parent, const QVariantList &list)
{
    for (const auto &value : list)
    {
        const auto entry = value.toMap();
        if (!entry.value("directory").toBool())
            continue;
        auto *item = new QTreeWidgetItem(parent, {entry.value("label").toString()});
        item->setData(0, Qt::UserRole, entry.value("url"));
        item->setChildIndicatorPolicy(QTreeWidgetItem::ShowIndicator);
    }
}

void EFileExplorer::selectDirectory()
{
    auto *current = m_tree->topLevelItem(0);
    if (!current)
        return;
    const auto relative = QDir(m_root.toLocalFile()).relativeFilePath(m_folder.toLocalFile());
    if (relative != ".")
    {
        const auto parts = relative.split('/');
        for (const auto &name : parts)
        {
            current->setExpanded(true);
            int i = 0;
            while (i < current->childCount() && current->child(i)->text(0) != name)
                ++i;
            if (i == current->childCount())
                break;
            current = current->child(i);
        }
    }
    m_tree->setCurrentItem(current);
}

bool EFileExplorer::open(const QUrl &url)
{
    const auto info = m_browser->inspect(m_root, url);
    if (info.isEmpty())
    {
        m_error->setText(EConfigProvider::textFor(this, "FileUnavailable"));
        m_error->show();
        return false;
    }
    m_error->clear();
    m_error->hide();
    if (info.value("file").toBool())
    {
        const auto target = info.value("url").toUrl();
        const auto dir    = QUrl::fromLocalFile(QFileInfo(target.toLocalFile()).absolutePath());
        if (dir != m_folder && !open(dir))
            return false;
        m_file = target;
        const auto text =
            info.value("binary").toBool()
                ? EConfigProvider::textFor(this, "BinaryFile").arg(info.value("size").toLongLong())
                : info.value("text").toString() + (info.value("truncated").toBool() ? QStringLiteral("…") : QString());
        m_preview->setPlainText(text);
        emit selectionChanged();
        return true;
    }
    m_folder = info.value("url").toUrl();
    m_parent = info.value("parentUrl").toUrl();
    m_path->setText(info.value("path").toString());
    m_entries = info.value("entries").toList();
    m_file    = QUrl();
    m_preview->clear();
    m_files->clear();
    for (const auto &value : m_entries)
    {
        const auto entry = value.toMap();
        auto *item       = new QTreeWidgetItem(m_files, {entry.value("label").toString()});
        item->setData(0, Qt::UserRole, entry.value("url"));
        item->setData(0, Qt::UserRole + 1, entry.value("directory"));
        item->setIcon(
            0, style()->standardIcon(entry.value("directory").toBool() ? QStyle::SP_DirIcon : QStyle::SP_FileIcon));
    }
    selectDirectory();
    emit selectionChanged();
    emit folderChanged();
    return true;
}
bool EFileExplorer::refresh()
{
    const auto current = m_folder;
    setRootFolder(m_root);
    return !m_folder.isEmpty() && (current.isEmpty() || current == m_root || open(current));
}
bool EFileExplorer::up()
{
    return !m_parent.isEmpty() && open(m_parent);
}
}
