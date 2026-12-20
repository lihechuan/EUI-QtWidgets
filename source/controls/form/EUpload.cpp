#include <QDir>
#include <QFile>
#include <cmath>
#include <QEvent>
#include <QTimer>
#include <atomic>
#include <memory>
#include <QPixmap>
#include <QPainter>
#include <QFileInfo>
#include <QMimeData>
#include <exception>
#include <QDropEvent>
#include <QFileDialog>
#include <QMouseEvent>
#include <QDirIterator>
#include <QJsonDocument>
#include <QMimeDatabase>
#include <QNetworkReply>
#include <QHttpMultiPart>
#include <QDragEnterEvent>
#include <QNetworkAccessManager>

#include "../../EIcons.h"
#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../effects/EEffects.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
bool isLocalFileUrl(const QUrl &url)
{
    return url.isValid() && url.isLocalFile() && !url.hasQuery() && !url.hasFragment();
}
}

EUpload::EUpload(QWidget *parent)
    : QWidget(parent), m_tip(new EText(this)), m_error(new QLabel(this)), m_send(new EButton(this)),
      m_cancel(new EButton(this)), m_choose(new EButton(this)), m_actions(new QWidget(this)),
      m_list(new QListWidget(this)), m_network(new QNetworkAccessManager(this))
{
    auto *column = new QVBoxLayout(this);
    column->setContentsMargins(0, 0, 0, 0);
    column->setSpacing(8);
    auto *actions = new QHBoxLayout(m_actions);
    actions->setContentsMargins(0, 0, 0, 0);
    actions->addWidget(m_choose, 1);
    actions->addWidget(m_send);
    actions->addWidget(m_cancel);
    m_choose->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_choose->setStyleType(EStyle::Primary);
    m_choose->setObjectName("uploadSelectButton");
    m_list->setObjectName("uploadFileList");
    m_list->setSelectionMode(QAbstractItemView::NoSelection);
    m_list->setFrameShape(QFrame::NoFrame);
    m_list->setResizeMode(QListView::Adjust);
    m_list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_list->setMovement(QListView::Static);
    m_tip->setWordWrap(true);
    m_error->setWordWrap(true);
    column->addWidget(m_actions);
    column->addWidget(m_list);
    column->addWidget(m_tip);
    column->addWidget(m_error);
    connect(m_choose, &EButton::clicked, this, &EUpload::open);
    connect(m_send, &EButton::clicked, this, &EUpload::submit);
    connect(m_cancel, &EButton::clicked, this, &EUpload::abort);
    connect(ETheme::instance(), &ETheme::changed, this, &EUpload::refreshAppearance);
    refreshAppearance();
}
EUpload::~EUpload()
{
    ++m_revision;
    if (m_reply)
        m_reply->disconnect(this);
    if (m_abort)
    {
        try
        {
            m_abort();
        }
        catch (...)
        {
        }
    }
}
bool EUpload::busy() const
{
    return m_busy;
}
QVariantList EUpload::fileList() const
{
    return m_files;
}
QString EUpload::lastError() const
{
    return m_lastError;
}
QSize EUpload::sizeHint() const
{
    constexpr int naturalWidth = 360;
    const int height =
        layout()->hasHeightForWidth() ? layout()->totalHeightForWidth(naturalWidth) : layout()->sizeHint().height();
    return QSize(naturalWidth, height);
}
QStringList EUpload::files() const
{
    QStringList paths;
    for (const auto &entry : m_files)
    {
        const auto url = QUrl(entry.toMap().value("url").toString());
        paths.append(url.isLocalFile() ? url.toLocalFile() : url.toString());
    }
    return paths;
}
int EUpload::fileIndex(quint64 uid) const
{
    for (int index = 0; index < m_files.size(); ++index)
        if (m_files.at(index).toMap().value("uid").toULongLong() == uid)
            return index;
    return -1;
}
void EUpload::setAction(const QUrl &url)
{
    m_action = url;
    refreshAppearance();
}
void EUpload::setLimit(int limit)
{
    m_limit = qMax(0, limit);
    refreshFiles();
}
void EUpload::setMaxFileSize(qint64 bytes)
{
    m_maxSize = qMax(qint64(0), bytes);
}
void EUpload::setHeaders(const QMap<QByteArray, QByteArray> &headers)
{
    m_headers = headers;
}
void EUpload::setData(const QVariantMap &data)
{
    m_data = data;
}
void EUpload::setMethod(const QString &method)
{
    m_method = method.trimmed().toUpper();
}
void EUpload::setFieldName(const QString &name)
{
    m_fieldName = name;
}
void EUpload::setWithCredentials(bool enabled)
{
    m_withCredentials = enabled;
}
void EUpload::setAccept(const QString &accept)
{
    m_accept = accept;
}
void EUpload::setMultiple(bool enabled)
{
    m_multiple = enabled;
}
void EUpload::setDirectory(bool enabled)
{
    m_directory = enabled;
    refreshAppearance();
}
void EUpload::setNameFilters(const QStringList &filters)
{
    m_filters = filters;
}
void EUpload::setAutoUpload(bool enabled)
{
    m_autoUpload = enabled;
}
void EUpload::setDrag(bool enabled)
{
    m_drag = enabled;
    setAcceptDrops(enabled);
    refreshAppearance();
}
void EUpload::setShowFileList(bool visible)
{
    m_showFileList = visible;
    refreshFiles();
}
void EUpload::setPictureCardSize(int size)
{
    m_pictureCardSize = qMax(80, size);
    refreshFiles();
}
void EUpload::setListType(const QString &type)
{
    if (!QStringList{"text", "picture", "picture-card"}.contains(type))
        return;
    m_listType = type;
    refreshFiles();
}
void EUpload::setBeforeUpload(std::function<bool(const QVariantMap &)> before)
{
    m_beforeUpload = std::move(before);
}
void EUpload::setBeforeRemove(std::function<bool(const QVariantMap &, const QVariantList &)> before)
{
    m_beforeRemove = std::move(before);
}
void EUpload::setBeforeUploadAsync(
    std::function<void(const QVariantMap &, std::function<void(bool, const QVariantMap &, const QString &)>)> before)
{
    m_beforeUploadAsync = std::move(before);
}
void EUpload::setBeforeRemoveAsync(
    std::function<void(const QVariantMap &, const QVariantList &, std::function<void(bool, const QString &)>)> before)
{
    m_beforeRemoveAsync = std::move(before);
}
void EUpload::setDataProvider(
    std::function<void(const QVariantMap &, std::function<void(const QVariantMap &, const QString &)>)> provider)
{
    m_dataProvider = std::move(provider);
}
void EUpload::setHttpRequest(std::function<std::function<void()>(const EUploadRequest &)> request)
{
    m_httpRequest = std::move(request);
    refreshAppearance();
}
void EUpload::setFileDelegate(std::function<QWidget *(const QVariantMap &, int, QWidget *)> factory)
{
    m_fileFactory = std::move(factory);
    refreshFiles();
}
void EUpload::setSlot(QPointer<QWidget> &slot, QWidget *widget, int position)
{
    if (slot == widget || widget == this || widget && widget->isAncestorOf(this))
        return;
    if (slot)
    {
        layout()->removeWidget(slot);
        slot->hide();
        slot->setParent(this);
    }
    slot = widget;
    if (widget)
    {
        widget->setParent(this);
        qobject_cast<QVBoxLayout *>(layout())->insertWidget(position, widget);
        widget->show();
    }
    refreshAppearance();
}
void EUpload::setTriggerWidget(QWidget *widget)
{
    setSlot(m_trigger, widget, 0);
}
void EUpload::setContentWidget(QWidget *widget)
{
    setSlot(m_content, widget, m_trigger ? 2 : 1);
}
void EUpload::setTipWidget(QWidget *widget)
{
    setSlot(m_tipWidget, widget, layout()->indexOf(m_tip));
}
void EUpload::setBusy(bool busy)
{
    if (m_busy == busy)
        return;
    m_busy = busy;
    refreshFiles();
    emit busyChanged(busy);
}
void EUpload::setError(const QString &message)
{
    m_lastError = message;
    m_error->setText(message);
    m_error->setVisible(!message.isEmpty());
}
void EUpload::notifyFiles(const QVariantMap &file)
{
    refreshFiles();
    emit fileListChanged(m_files);
    emit changed();
    if (!file.isEmpty() && m_files.contains(file))
        emit fileChanged(file, m_files);
}
void EUpload::setFileList(const QVariantList &files)
{
    abort();
    QVariantList normalized;
    QList<quint64> used;
    for (const auto &entry : files)
    {
        if (entry.userType() != QMetaType::QVariantMap)
            continue;
        auto file = entry.toMap();
        if (file.value("url").toString().isEmpty())
            continue;
        quint64 uid = file.value("uid").toULongLong();
        if (!uid || used.contains(uid))
            uid = ++m_nextUid;
        m_nextUid = qMax(m_nextUid, uid);
        used.append(uid);
        file.insert("uid", QVariant::fromValue(uid));
        if (!file.contains("name"))
            file.insert("name", QFileInfo(QUrl(file.value("url").toString()).path()).fileName());
        if (!QStringList{"ready", "uploading", "success", "error"}.contains(file.value("status").toString()))
            file.insert("status", "ready");
        if (file.value("status") == "uploading")
            file.insert("status", "ready");
        if (!file.contains("percentage"))
            file.insert("percentage", file.value("status") == "success" ? 100 : 0);
        normalized.append(file);
    }
    m_files = normalized;
    notifyFiles();
}
QVariantMap EUpload::localFile(const QVariant &entry) const
{
    const auto map      = entry.toMap();
    const QString input = map.isEmpty() ? entry.toString() : map.value("url").toString();
    QUrl url(input);
    if (QFileInfo(input).isAbsolute() && !input.startsWith("file:", Qt::CaseInsensitive))
        url = QUrl::fromLocalFile(input);
    if (!isLocalFileUrl(url))
        return {};
    const QFileInfo info(url.toLocalFile());
    if (!info.isFile() || !info.isReadable())
        return {};
    return {{"url", QUrl::fromLocalFile(info.absoluteFilePath()).toString(QUrl::FullyEncoded)},
            {"name", info.fileName()},
            {"size", info.size()},
            {"mimeType", QMimeDatabase().mimeTypeForFile(info).name()},
            {"relativePath", map.value("relativePath", "")}};
}
bool EUpload::acceptsFile(const QVariantMap &file) const
{
    if (file.isEmpty() || m_maxSize > 0 && file.value("size").toLongLong() > m_maxSize)
        return false;
    if (m_accept.trimmed().isEmpty())
        return true;
    const auto name = file.value("name").toString().toLower();
    const auto mime = file.value("mimeType").toString().toLower();
    for (const auto &type : m_accept.split(','))
    {
        const auto token = type.trimmed().toLower();
        if (token.startsWith('.') && name.endsWith(token) || token == mime ||
            token.endsWith("/*") && mime.startsWith(token.left(token.size() - 1)))
            return true;
    }
    return false;
}
bool EUpload::addFiles(const QStringList &paths)
{
    QVariantList entries;
    for (const auto &path : paths)
        entries.append(path);
    return addFileEntries(entries);
}
bool EUpload::addFileEntries(const QVariantList &entries)
{
    if (!isEnabled())
        return false;
    QVariantList added;
    for (const auto &entry : entries)
    {
        auto file      = localFile(entry);
        bool duplicate = false;
        for (const auto &current : m_files)
            if (current.toMap().value("url") == file.value("url"))
            {
                duplicate = true;
                break;
            }
        if (duplicate)
            continue;
        if (m_limit > 0 && m_files.size() >= m_limit)
        {
            QStringList paths;
            for (const auto &candidate : entries)
                paths.append(candidate.toMap().isEmpty() ? candidate.toString()
                                                         : candidate.toMap().value("url").toString());
            emit exceeded(paths, m_files);
            setError(EConfigProvider::textFor(this, "TheNumberOfFilesExceedsTheLimit"));
            emit rejected(m_lastError);
            break;
        }
        if (!acceptsFile(file))
        {
            setError(tr("The file is unreadable, has an unsupported type, or exceeds the size limit"));
            emit rejected(m_lastError);
            continue;
        }
        file.insert("uid", QVariant::fromValue(++m_nextUid));
        file.insert("status", "ready");
        file.insert("percentage", 0);
        file.insert("error", "");
        m_files.append(file);
        added.append(file);
        if (!m_multiple)
            break;
    }
    if (added.isEmpty())
        return false;
    notifyFiles();
    emit selected(added);
    for (const auto &file : added)
        if (m_files.contains(file))
            emit fileChanged(file.toMap(), m_files);
    if (m_autoUpload)
    {
        for (const auto &file : added)
        {
            const quint64 uid = file.toMap().value("uid").toULongLong();
            const int index   = fileIndex(uid);
            if (index >= 0 && uid != m_activeUid && !m_queue.contains(uid) &&
                m_files.at(index).toMap().value("status") == "ready")
                m_queue.append(uid);
        }
        uploadNext();
    }
    return true;
}
bool EUpload::addDirectories(const QStringList &paths)
{
    if (!isEnabled())
        return false;
    QVariantList entries;
    for (const auto &input : paths)
    {
        const QUrl url(input);
        if (url.isLocalFile() && !isLocalFileUrl(url))
            continue;
        const QFileInfo root(url.isLocalFile() ? url.toLocalFile() : input);
        if (!root.isDir() || !root.isReadable() || root.isSymLink())
            continue;
        const QDir directory(root.absoluteFilePath());
        QDirIterator iterator(
            directory.absolutePath(), QDir::Files | QDir::Readable | QDir::NoSymLinks, QDirIterator::Subdirectories);
        while (iterator.hasNext())
        {
            const QString path = iterator.next();
            entries.append(QVariantMap{{"url", QUrl::fromLocalFile(path).toString()},
                                       {"relativePath", directory.relativeFilePath(path)}});
        }
    }
    return addFileEntries(entries);
}
void EUpload::open()
{
    if (!isEnabled())
        return;
    if (!m_dialog)
    {
        m_dialog = new QFileDialog(this);
        connect(m_dialog,
                &QFileDialog::filesSelected,
                this,
                [this](const QStringList &paths)
                {
                    if (m_directory)
                        addDirectories(paths);
                    else
                        addFiles(paths);
                });
    }
    m_dialog->setWindowTitle(m_choose->text());
    m_dialog->setFileMode(m_directory  ? QFileDialog::Directory
                          : m_multiple ? QFileDialog::ExistingFiles
                                       : QFileDialog::ExistingFile);
    m_dialog->setOption(QFileDialog::ShowDirsOnly, m_directory);
    m_dialog->setNameFilters(m_filters);
    m_dialog->open();
}
void EUpload::clearFiles()
{
    clearFiles({});
}
bool EUpload::clearFiles(const QStringList &statuses)
{
    if (busy())
        return false;
    if (statuses.isEmpty())
    {
        m_files.clear();
        m_queue.clear();
    }
    else
    {
        for (int index = m_files.size() - 1; index >= 0; --index)
        {
            const auto file = m_files.at(index).toMap();
            if (!statuses.contains(file.value("status").toString()))
                continue;
            m_queue.removeAll(file.value("uid").toULongLong());
            m_files.removeAt(index);
        }
    }
    notifyFiles();
    return true;
}
void EUpload::removeUid(quint64 uid)
{
    int index = fileIndex(uid);
    if (index < 0)
        return;
    const auto file = m_files.at(index).toMap();
    if (m_activeUid == uid)
        abortFile(index);
    m_queue.removeAll(uid);
    index = fileIndex(uid);
    if (index < 0)
        return;
    m_files.removeAt(index);
    notifyFiles();
    emit removed(file);
}
bool EUpload::removeFile(int index)
{
    if (!isEnabled() || index < 0 || index >= m_files.size())
        return false;
    const auto file   = m_files.at(index).toMap();
    const quint64 uid = file.value("uid").toULongLong();
    if (m_beforeRemoveAsync)
    {
        const QPointer<EUpload> guard(this);
        const auto done    = std::make_shared<std::atomic_bool>(false);
        const auto resolve = [guard, done, uid, file](bool allowed, const QString &error)
        {
            if (done->exchange(true) || !guard)
                return;
            QMetaObject::invokeMethod(
                guard.data(),
                [guard, uid, file, allowed, error]
                {
                    if (!guard || guard->fileIndex(uid) < 0)
                        return;
                    if (!error.isEmpty())
                    {
                        guard->setError(error);
                        return;
                    }
                    if (allowed && guard->m_files.at(guard->fileIndex(uid)).toMap().value("url") == file.value("url"))
                        guard->removeUid(uid);
                },
                Qt::QueuedConnection);
        };
        try
        {
            m_beforeRemoveAsync(file, m_files, resolve);
        }
        catch (const std::exception &error)
        {
            resolve(false, QString::fromUtf8(error.what()));
        }
        catch (...)
        {
            resolve(false, tr("Remove hook failed"));
        }
        return true;
    }
    try
    {
        if (m_beforeRemove && !m_beforeRemove(file, m_files))
            return false;
    }
    catch (const std::exception &error)
    {
        setError(QString::fromUtf8(error.what()));
        return false;
    }
    catch (...)
    {
        setError(tr("Remove hook failed"));
        return false;
    }
    removeUid(uid);
    return true;
}
bool EUpload::preview(int index)
{
    if (!isEnabled() || index < 0 || index >= m_files.size())
        return false;
    emit previewed(m_files.at(index).toMap());
    return true;
}
void EUpload::abort()
{
    m_queue.clear();
    abortActive();
}
void EUpload::abortActive()
{
    const quint64 revision = ++m_revision;
    const int index        = fileIndex(m_activeUid);
    m_activeUid            = 0;
    if (index >= 0)
    {
        auto file = m_files.at(index).toMap();
        file.insert("status", "ready");
        file.insert("percentage", 0);
        m_files[index] = file;
    }
    auto abort  = std::move(m_abort);
    m_abort     = {};
    auto *reply = m_reply.data();
    m_reply.clear();
    if (reply)
        reply->abort();
    if (abort)
    {
        try
        {
            abort();
        }
        catch (...)
        {
        }
    }
    if (revision != m_revision)
        return;
    setBusy(false);
    notifyFiles();
    if (!m_queue.isEmpty())
        QTimer::singleShot(0, this, &EUpload::uploadNext);
}
bool EUpload::abortFile(int index)
{
    if (index < 0 || index >= m_files.size())
        return false;
    const quint64 uid = m_files.at(index).toMap().value("uid").toULongLong();
    m_queue.removeAll(uid);
    if (m_activeUid == uid)
        abortActive();
    return true;
}
bool EUpload::submit()
{
    if (!isEnabled() || busy())
        return false;
    m_queue.clear();
    for (const auto &entry : m_files)
    {
        const auto file = entry.toMap();
        if (file.value("status") == "ready" || file.value("status") == "error")
            m_queue.append(file.value("uid").toULongLong());
    }
    if (m_queue.isEmpty())
        return false;
    return uploadNext();
}
bool EUpload::uploadNext()
{
    if (busy() || !isEnabled())
        return false;
    while (!m_queue.isEmpty())
    {
        const quint64 uid = m_queue.takeFirst();
        const int index   = fileIndex(uid);
        if (index >= 0)
            return upload(index);
    }
    return false;
}
bool EUpload::upload(int index)
{
    if (!isEnabled() || busy() || index < 0 || index >= m_files.size())
        return false;
    const auto file        = m_files.at(index).toMap();
    const quint64 uid      = file.value("uid").toULongLong();
    const quint64 revision = ++m_revision;
    m_activeUid            = uid;
    setBusy(true);
    if (revision != m_revision || uid != m_activeUid)
        return false;
    setError(QString());
    if (m_beforeUploadAsync)
    {
        const QPointer<EUpload> guard(this);
        const auto done = std::make_shared<std::atomic_bool>(false);
        const auto resolve =
            [guard, done, uid, revision](bool allowed, const QVariantMap &replacement, const QString &error)
        {
            if (done->exchange(true) || !guard)
                return;
            QMetaObject::invokeMethod(
                guard.data(),
                [guard, uid, revision, allowed, replacement, error]
                {
                    if (guard)
                        guard->prepareUpload(uid, revision, allowed, replacement, error);
                },
                Qt::QueuedConnection);
        };
        try
        {
            m_beforeUploadAsync(file, resolve);
        }
        catch (const std::exception &error)
        {
            resolve(false, {}, QString::fromUtf8(error.what()));
        }
        catch (...)
        {
            resolve(false, {}, tr("Upload hook failed"));
        }
        return true;
    }
    bool allowed = true;
    try
    {
        if (m_beforeUpload)
            allowed = m_beforeUpload(file);
    }
    catch (const std::exception &error)
    {
        prepareUpload(uid, revision, false, {}, QString::fromUtf8(error.what()));
        return false;
    }
    catch (...)
    {
        prepareUpload(uid, revision, false, {}, tr("Upload hook failed"));
        return false;
    }
    prepareUpload(uid, revision, allowed, {}, QString());
    return allowed && m_activeUid == uid;
}
void EUpload::prepareUpload(
    quint64 uid, quint64 revision, bool allowed, const QVariantMap &replacement, const QString &error)
{
    if (revision != m_revision || uid != m_activeUid)
        return;
    if (!error.isEmpty())
    {
        finishUpload(uid, revision, false, {}, error);
        return;
    }
    if (!allowed)
    {
        m_activeUid = 0;
        setBusy(false);
        if (!m_queue.isEmpty())
            QTimer::singleShot(0, this, &EUpload::uploadNext);
        return;
    }
    const int index = fileIndex(uid);
    if (index < 0)
    {
        abort();
        return;
    }
    if (replacement.contains("url"))
    {
        auto next = localFile(replacement);
        if (!acceptsFile(next))
        {
            finishUpload(uid, revision, false, {}, tr("The replacement file is invalid"));
            return;
        }
        auto file = m_files.at(index).toMap();
        for (auto it = next.cbegin(); it != next.cend(); ++it)
            file.insert(it.key(), it.value());
        m_files[index] = file;
        notifyFiles(file);
    }
    prepareData(uid, revision);
}
void EUpload::prepareData(quint64 uid, quint64 revision)
{
    if (revision != m_revision || uid != m_activeUid)
        return;
    if (!m_dataProvider)
    {
        startRequest(uid, revision, m_data);
        return;
    }
    const QPointer<EUpload> guard(this);
    const auto done    = std::make_shared<std::atomic_bool>(false);
    const auto resolve = [guard, done, uid, revision](const QVariantMap &fields, const QString &error)
    {
        if (done->exchange(true) || !guard)
            return;
        QMetaObject::invokeMethod(
            guard.data(),
            [guard, uid, revision, fields, error]
            {
                if (!guard || revision != guard->m_revision || uid != guard->m_activeUid)
                    return;
                if (error.isEmpty())
                    guard->startRequest(uid, revision, fields);
                else
                    guard->finishUpload(uid, revision, false, {}, error);
            },
            Qt::QueuedConnection);
    };
    const int index = fileIndex(uid);
    if (index < 0)
    {
        abort();
        return;
    }
    try
    {
        m_dataProvider(m_files.at(index).toMap(), resolve);
    }
    catch (const std::exception &error)
    {
        resolve({}, QString::fromUtf8(error.what()));
    }
    catch (...)
    {
        resolve({}, tr("Upload data hook failed"));
    }
}
void EUpload::updateProgress(quint64 uid, quint64 revision, qreal percentage)
{
    if (revision != m_revision || uid != m_activeUid || !std::isfinite(percentage))
        return;
    const int index = fileIndex(uid);
    if (index < 0)
        return;
    auto file = m_files.at(index).toMap();
    file.insert("percentage", qBound(qreal(0), percentage, qreal(100)));
    file.insert("status", "uploading");
    m_files[index] = file;
    notifyFiles(file);
    if (revision == m_revision && uid == m_activeUid)
        emit uploadProgress(file, file.value("percentage").toReal());
}
void EUpload::finishUpload(
    quint64 uid, quint64 revision, bool success, const QByteArray &response, const QString &error)
{
    if (revision != m_revision || uid != m_activeUid)
        return;
    const int index = fileIndex(uid);
    m_activeUid     = 0;
    m_abort         = {};
    if (index < 0)
    {
        setBusy(false);
        return;
    }
    auto file = m_files.at(index).toMap();
    file.insert("status", success ? "success" : "error");
    file.insert("percentage", success ? 100 : 0);
    file.insert("response", response);
    file.insert("error", error);
    m_files[index] = file;
    setError(error);
    setBusy(false);
    notifyFiles(file);
    const QUrl url(file.value("url").toString());
    const QString path = url.isLocalFile() ? url.toLocalFile() : url.toString();
    if (success)
        emit succeeded(path, response);
    else
        emit failed(path, error);
    if (!m_queue.isEmpty())
        QTimer::singleShot(0, this, &EUpload::uploadNext);
}
bool EUpload::startRequest(quint64 uid, quint64 revision, const QVariantMap &fields)
{
    if (revision != m_revision || uid != m_activeUid)
        return false;
    const int index = fileIndex(uid);
    if (index < 0)
    {
        abort();
        return false;
    }
    auto file = m_files.at(index).toMap();
    file.insert("status", "uploading");
    file.insert("percentage", 0);
    file.insert("error", "");
    m_files[index] = file;
    notifyFiles(file);
    if (revision != m_revision || uid != m_activeUid)
        return false;
    if (m_httpRequest)
    {
        const QPointer<EUpload> guard(this);
        const auto done   = std::make_shared<std::atomic_bool>(false);
        const auto finish = [guard, done, uid, revision](bool success, const QByteArray &response, const QString &error)
        {
            if (done->exchange(true) || !guard)
                return;
            QMetaObject::invokeMethod(
                guard.data(),
                [guard, uid, revision, success, response, error]
                {
                    if (guard)
                        guard->finishUpload(uid, revision, success, response, error);
                },
                Qt::QueuedConnection);
        };
        EUploadRequest request;
        request.file            = file;
        request.action          = m_action;
        request.filename        = m_fieldName;
        request.headers         = m_headers;
        request.method          = m_method;
        request.withCredentials = m_withCredentials;
        request.data            = fields;
        request.onSuccess       = [finish](const QByteArray &response) { finish(true, response, QString()); };
        request.onError         = [finish](const QString &error) { finish(false, {}, error); };
        request.onProgress      = [guard, done, uid, revision](qreal percentage)
        {
            if (done->load() || !guard)
                return;
            QMetaObject::invokeMethod(
                guard.data(),
                [guard, done, uid, revision, percentage]
                {
                    if (guard)
                        guard->updateProgress(uid, revision, percentage);
                },
                Qt::QueuedConnection);
        };
        try
        {
            auto cancel = m_httpRequest(request);
            if (revision != m_revision || uid != m_activeUid)
            {
                if (cancel)
                    cancel();
            }
            else if (!done->load())
                m_abort = std::move(cancel);
        }
        catch (const std::exception &error)
        {
            finish(false, {}, QString::fromUtf8(error.what()));
            return false;
        }
        catch (...)
        {
            finish(false, {}, tr("Custom upload request failed"));
            return false;
        }
        return true;
    }
    const auto reject = [this, uid, revision](const QString &error)
    {
        finishUpload(uid, revision, false, {}, error);
        return false;
    };
    if (!m_action.isValid() || m_action.host().isEmpty() ||
        (m_action.scheme() != "http" && m_action.scheme() != "https"))
        return reject(tr("A valid HTTP or HTTPS upload URL is required"));
    if (m_method != "POST" && m_method != "PUT")
        return reject(tr("Upload method must be POST or PUT"));
    const auto validField = [](const QString &name)
    {
        return !name.isEmpty() && !name.contains('"') && !name.contains('\r') && !name.contains('\n') &&
               !name.contains(QChar(0));
    };
    if (!validField(m_fieldName))
        return reject(tr("Invalid multipart field name"));
    for (auto it = fields.cbegin(); it != fields.cend(); ++it)
        if (!validField(it.key()))
            return reject(tr("Invalid multipart data field name"));
    for (auto it = m_headers.cbegin(); it != m_headers.cend(); ++it)
        if (it.key().isEmpty() || it.key().contains('\r') || it.key().contains('\n') || it.key().contains('\0') ||
            it.value().contains('\r') || it.value().contains('\n') || it.value().contains('\0'))
            return reject(tr("Invalid request header"));
    const auto url = QUrl(file.value("url").toString());
    if (!isLocalFileUrl(url))
        return reject(tr("A readable local file is required"));
    auto *multipart = new QHttpMultiPart(QHttpMultiPart::FormDataType);
    auto *body      = new QFile(url.toLocalFile(), multipart);
    if (!body->open(QIODevice::ReadOnly))
    {
        const QString error = body->errorString();
        delete multipart;
        return reject(error);
    }
    QString filename = QFileInfo(*body).fileName();
    filename.replace('"', '_');
    filename.replace('\r', '_');
    filename.replace('\n', '_');
    QHttpPart part;
    part.setHeader(QNetworkRequest::ContentTypeHeader, QMimeDatabase().mimeTypeForFile(QFileInfo(*body)).name());
    part.setHeader(QNetworkRequest::ContentDispositionHeader,
                   QString("form-data; name=\"%1\"; filename=\"%2\"").arg(m_fieldName, filename));
    part.setBodyDevice(body);
    multipart->append(part);
    for (auto it = fields.cbegin(); it != fields.cend(); ++it)
    {
        QHttpPart field;
        field.setHeader(QNetworkRequest::ContentDispositionHeader, QString("form-data; name=\"%1\"").arg(it.key()));
        field.setBody(it.value().userType() == QMetaType::QVariantMap ||
                              it.value().userType() == QMetaType::QVariantList
                          ? QJsonDocument::fromVariant(it.value()).toJson(QJsonDocument::Compact)
                          : it.value().toString().toUtf8());
        multipart->append(field);
    }
    QNetworkRequest request(m_action);
    request.setTransferTimeout(60000);
    if (!m_withCredentials)
    {
        request.setAttribute(QNetworkRequest::CookieLoadControlAttribute, QNetworkRequest::Manual);
        request.setAttribute(QNetworkRequest::CookieSaveControlAttribute, QNetworkRequest::Manual);
    }
    for (auto it = m_headers.cbegin(); it != m_headers.cend(); ++it)
        request.setRawHeader(it.key(), it.value());
    auto *reply = m_method == "PUT" ? m_network->put(request, multipart) : m_network->post(request, multipart);
    m_reply     = reply;
    multipart->setParent(reply);
    connect(reply,
            &QNetworkReply::uploadProgress,
            this,
            [this, uid, revision, url](qint64 sent, qint64 total)
            {
                if (revision != m_revision || uid != m_activeUid)
                    return;
                emit progress(url.toLocalFile(), sent, total);
                updateProgress(uid, revision, total > 0 ? 100. * sent / total : 0);
            });
    connect(reply,
            &QNetworkReply::finished,
            this,
            [this, reply, body, uid, revision]
            {
                body->close();
                const int status          = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
                const bool success        = reply->error() == QNetworkReply::NoError && status >= 200 && status < 300;
                const QByteArray response = reply->isReadable() ? reply->readAll() : QByteArray();
                const QString error       = success ? QString()
                                            : reply->error() != QNetworkReply::NoError
                                                ? reply->errorString()
                                                : tr("HTTP upload failed with status %1").arg(status);
                if (m_reply == reply)
                    m_reply.clear();
                reply->deleteLater();
                finishUpload(uid, revision, success, response, error);
            });
    return true;
}
void EUpload::refreshFiles()
{
    m_list->clear();
    const bool card = m_listType == "picture-card";
    m_list->setFlow(card ? QListView::LeftToRight : QListView::TopToBottom);
    m_list->setWrapping(card);
    m_list->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_list->setSpacing(0);
    m_list->setGridSize(card ? QSize(m_pictureCardSize + 8, m_pictureCardSize + 8) : QSize());
    m_list->setStyleSheet(QString("QListWidget{background:transparent;border:0;color:%1;}"
                                  "QListWidget::item{margin:0;padding:0;border:0;}")
                              .arg(EControlStyle::tokens().textRegular.name()));
    for (int index = 0; m_showFileList && index < m_files.size(); ++index)
    {
        const auto file   = m_files.at(index).toMap();
        const quint64 uid = file.value("uid").toULongLong();
        auto *item        = new QListWidgetItem(m_list);
        item->setData(Qt::UserRole, file);
        QWidget *widget = nullptr;
        if (m_fileFactory)
        {
            try
            {
                widget = m_fileFactory(file, index, m_list);
            }
            catch (...)
            {
            }
        }
        if (!widget)
        {
            widget = new QFrame(m_list);
            if (card)
            {
                widget->setObjectName("uploadFileCard");
                const auto tokens = EControlStyle::tokens();
                widget->setStyleSheet(QString("#uploadFileCard{border:1px solid %1;border-radius:6px;background:%2;}")
                                          .arg(tokens.border.name(), tokens.surface.name()));
            }
            auto *outer = new QVBoxLayout(widget);
            outer->setContentsMargins(0, card ? 7 : 2, 0, card ? 3 : 2);
            outer->setSpacing(card ? 0 : 4);
            auto *row = new QHBoxLayout;
            row->setSpacing(card ? 4 : 6);
            if (card)
                row->setAlignment(Qt::AlignCenter);
            if (m_listType != "text")
            {
                auto *picture = new QLabel(widget);
                picture->setAlignment(Qt::AlignCenter);
                picture->setFixedSize(card ? QSize(m_pictureCardSize - 16, m_pictureCardSize - 56) : QSize(40, 40));
                const auto url = QUrl(file.value("url").toString());
                const QPixmap pixmap(url.isLocalFile()       ? url.toLocalFile()
                                     : url.scheme() == "qrc" ? ":" + url.path()
                                                             : QString());
                if (!pixmap.isNull())
                {
                    const auto size = QSizeF(pixmap.size()).scaled(picture->size(), Qt::KeepAspectRatio);
                    QPixmap scaled(picture->size() * picture->devicePixelRatioF());
                    scaled.setDevicePixelRatio(picture->devicePixelRatioF());
                    scaled.fill(Qt::transparent);
                    QPainter painter(&scaled);
                    painter.setRenderHint(QPainter::SmoothPixmapTransform);
                    const QPoint top(int((picture->width() - size.width()) / 2.),
                                     int((picture->height() - size.height()) / 2.));
                    painter.drawPixmap(QRectF(top, size), pixmap, pixmap.rect());
                    painter.end();
                    picture->setPixmap(scaled);
                }
                else
                    picture->setText(QStringLiteral("▧"));
                picture->setProperty("uploadUid", QVariant::fromValue(uid));
                picture->installEventFilter(this);
                picture->setCursor(Qt::PointingHandCursor);
                if (card)
                {
                    outer->addWidget(picture, 0, Qt::AlignHCenter);
                    outer->addSpacing(2);
                }
                else
                    row->addWidget(picture);
            }
            auto *name = new EText(file.value("name").toString(), widget);
            name->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
            name->setToolTip(file.value("error").toString().isEmpty() ? file.value("name").toString()
                                                                      : file.value("error").toString());
            if (card)
            {
                name->setContentsMargins(7, 0, 7, 0);
                name->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
                name->setTruncated(true);
                name->setFixedHeight(18);
                outer->addWidget(name);
            }
            else
                row->addWidget(name, 1);
            const auto status  = file.value("status").toString();
            auto *send         = new ETextButton(widget);
            const bool chinese = locale().language() == QLocale::Chinese;
            send->setText(status == "success"     ? (chinese ? QStringLiteral("已上传") : QString("Uploaded"))
                          : status == "error"     ? (chinese ? QStringLiteral("重试") : QString("Retry"))
                          : status == "uploading" ? QString::number(qRound(file.value("percentage").toReal())) + "%"
                                                  : (chinese ? QStringLiteral("上传") : QString("Upload")));
            send->setEnabled(!busy() && status != "success");
            send->setSize(ESize::Small);
            auto *remove = new ETextButton(chinese ? QStringLiteral("删除") : QString("Remove"), widget);
            remove->setSize(ESize::Small);
            row->addWidget(send);
            row->addWidget(remove);
            outer->addLayout(row);
            connect(send, &EButton::clicked, this, [this, uid] { upload(fileIndex(uid)); });
            connect(remove, &EButton::clicked, this, [this, uid] { removeFile(fileIndex(uid)); });
        }
        item->setSizeHint(card ? QSize(m_pictureCardSize, m_pictureCardSize)
                               : QSize(qMax(120, m_list->viewport()->width()), qMax(40, widget->sizeHint().height())));
        m_list->setItemWidget(item, widget);
    }
    const bool canAdd = m_limit <= 0 || m_files.size() < m_limit;
    if (card && !m_trigger && canAdd)
    {
        auto *item = new QListWidgetItem(m_list);
        item->setSizeHint(QSize(m_pictureCardSize, m_pictureCardSize));
        auto *add = new EButton(m_list);
        add->setIconSource(int(EIcons::IconType::PLUS));
        add->setAccessibleName(m_choose->text());
        add->setObjectName("uploadPictureTrigger");
        m_list->setItemWidget(item, add);
        connect(add, &EButton::clicked, this, &EUpload::open);
    }
    if (card)
        updateCardHeight();
    else
    {
        m_list->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        m_list->setMaximumHeight(QWIDGETSIZE_MAX);
        m_list->setMinimumHeight(qMin(260, qMax(1, m_list->count()) * (m_listType == "picture" ? 48 : 40)));
    }
    m_list->setVisible(m_showFileList && !m_files.isEmpty() || card && canAdd && !m_trigger);
    m_choose->setEnabled(m_limit <= 0 || m_files.size() < m_limit);
    m_choose->setVisible(!m_trigger && !card);
    m_send->setVisible(!m_content && !busy() && !m_files.isEmpty() && (!card || m_httpRequest || !m_action.isEmpty()));
    m_cancel->setVisible(!m_content && busy());
    m_actions->setVisible(!m_choose->isHidden() || !m_send->isHidden() || !m_cancel->isHidden());
    updateGeometry();
}
void EUpload::refreshAppearance()
{
    const bool chinese = locale().language() == QLocale::Chinese;
    m_choose->setText(m_directory ? (chinese ? QStringLiteral("选择文件夹") : QString("Select folder"))
                                  : (chinese ? QStringLiteral("选择文件") : QString("Select files")));
    m_send->setText(chinese ? QStringLiteral("上传") : QString("Upload"));
    m_cancel->setText(chinese ? QStringLiteral("中止") : QString("Abort"));
    m_tip->setText(EConfigProvider::textFor(this, "SelectFilesAndSetTheActionUpload"));
    m_tip->setVisible(!m_tipWidget && m_action.isEmpty() && !m_httpRequest);
    m_tip->setColor(EControlStyle::tokens().textSecondary);
    m_error->setStyleSheet("color:" + EControlStyle::seed(5).name());
    m_error->setVisible(!m_lastError.isEmpty());
    refreshFiles();
}
void EUpload::updateCardHeight()
{
    const int cell    = m_pictureCardSize + 8;
    const int columns = qMax(1, width() / cell);
    const int rows    = qMax(1, (m_list->count() + columns - 1) / columns);
    const int height  = rows * cell - 8;
    m_list->setVerticalScrollBarPolicy(height <= 360 ? Qt::ScrollBarAlwaysOff : Qt::ScrollBarAsNeeded);
    m_list->setFixedHeight(qMin(360, height));
}
bool EUpload::event(QEvent *event)
{
    const bool result = QWidget::event(event);
    if (event->type() == QEvent::Resize && m_listType == "picture-card")
        updateCardHeight();
    if (event->type() == QEvent::LocaleChange || event->type() == QEvent::LanguageChange)
        refreshAppearance();
    if (event->type() == QEvent::EnabledChange && !isEnabled() && m_dialog)
        m_dialog->close();
    return result;
}
void EUpload::dragEnterEvent(QDragEnterEvent *event)
{
    if (isEnabled() && m_drag && event->mimeData()->hasUrls())
        event->acceptProposedAction();
}
void EUpload::dropEvent(QDropEvent *event)
{
    if (!isEnabled() || !m_drag || !event->mimeData()->hasUrls())
        return;
    QStringList paths;
    for (const auto &url : event->mimeData()->urls())
        if (isLocalFileUrl(url))
            paths.append(url.toLocalFile());
    if (m_directory ? addDirectories(paths) : addFiles(paths))
        event->acceptProposedAction();
}
bool EUpload::eventFilter(QObject *object, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonRelease && static_cast<QMouseEvent *>(event)->button() == Qt::LeftButton)
    {
        const quint64 uid = object->property("uploadUid").toULongLong();
        if (uid)
            return preview(fileIndex(uid));
    }
    return QWidget::eventFilter(object, event);
}
}
