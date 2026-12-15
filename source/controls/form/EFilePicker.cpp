#include <QDir>
#include <QEvent>
#include <QFileInfo>
#include <QKeyEvent>
#include <QFileDialog>
#include <QResizeEvent>

#include "../../EIcons.h"
#include "EFormControls.h"
#include "EPickerFormats.h"
#include "../effects/EEffects.h"

namespace EUI
{
namespace
{
bool pickerTruthy(const QVariant &value)
{
    if (!value.isValid() || value.isNull())
        return false;
    if (value.userType() == QMetaType::Bool)
        return value.toBool();
    if (value.userType() == QMetaType::QString)
        return !value.toString().isEmpty();
    if (value.canConvert<double>() && value.userType() != QMetaType::QUrl)
        return value.toDouble() != 0 && !qIsNaN(value.toDouble());
    return true;
}

QString pickerString(const QVariant &value)
{
    if (value.userType() == QMetaType::QString || value.userType() == QMetaType::QUrl)
        return value.toString();
    if (!value.isValid())
        return QStringLiteral("undefined");
    if (value.isNull())
        return QStringLiteral("null");
    if (value.userType() == QMetaType::QVariantMap || value.userType() == QMetaType::QVariantHash)
        return QStringLiteral("[object Object]");
    if (value.userType() == QMetaType::QVariantList || value.userType() == QMetaType::QStringList)
    {
        QStringList parts;
        for (const auto &part : value.toList())
            parts.append(!part.isValid() || part.isNull() ? QString() : pickerString(part));
        return parts.join(QLatin1Char(','));
    }
    return value.toString();
}
}

EFilePicker::EFilePicker(QWidget *parent) : EInput(parent)
{
    setReadOnly(true);
    setClearable(true);
    auto *browse = new ETextButton(this);
    browse->setObjectName(QStringLiteral("filePickerBrowse"));
    browse->setIconSource(int(EIcons::IconType::ELLIPSIS));
    browse->setMinHeight(0);
    browse->setFixedWidth(34);
    browse->setProperty("euiButtonBackground", QColor(Qt::transparent));
    browse->setAccessibleName(EConfigProvider::textFor(this, "PickerBrowse"));
    setAppendWidget(browse);
    connect(browse, &EButton::clicked, this, &EFilePicker::browse);
    connect(this, &EInput::cleared, this, &EFilePicker::clear);
    refreshTitle();
}
QString EFilePicker::path() const
{
    const auto urls = selectedUrls();
    return urls.isEmpty()               ? QString()
           : urls.first().isLocalFile() ? QDir::toNativeSeparators(urls.first().toLocalFile())
                                        : urls.first().toDisplayString();
}
QString EFilePicker::mode() const
{
    return m_mode;
}
bool EFilePicker::multiple() const
{
    return m_multiple;
}
QVariant EFilePicker::value() const
{
    return m_value;
}
QUrl EFilePicker::folder() const
{
    return m_folder;
}
QStringList EFilePicker::nameFilters() const
{
    return m_filters;
}
QString EFilePicker::dialogTitle() const
{
    return m_titleExplicit ? m_title
                           : EConfigProvider::textFor(this,
                                                      m_mode == "save"     ? "PickerSaveFile"
                                                      : m_mode == "folder" ? "PickerSelectFolder"
                                                                           : "SelectFiles");
}
QString EFilePicker::lastError() const
{
    return m_lastError;
}
bool EFilePicker::popupVisible() const
{
    return m_dialog && m_dialog->isVisible();
}
QFileDialog *EFilePicker::dialog() const
{
    return m_dialog.data();
}
QVariantList EFilePicker::selectedValues() const
{
    if (!pickerTruthy(m_value))
        return {};
    if (m_value.userType() == QMetaType::QVariantList || m_value.userType() == QMetaType::QStringList)
        return m_value.toList();
    return pickerString(m_value).isEmpty() ? QVariantList() : QVariantList{m_value};
}
QList<QUrl> EFilePicker::selectedUrls() const
{
    QList<QUrl> urls;
    for (const auto &value : selectedValues())
        urls.append(value.userType() == QMetaType::QUrl ? value.toUrl() : QUrl(pickerString(value)));
    return urls;
}
QSize EFilePicker::sizeHint() const
{
    return QSize(320, EInput::sizeHint().height());
}
void EFilePicker::setValue(const QVariant &value)
{
    m_value = value;
    const QPointer<EFilePicker> guard(this);
    refreshDisplay();
    if (!guard)
        return;
    const auto current = m_value;
    emit valueChanged(current);
    if (!guard)
        return;
    emit selectedUrlsChanged();
    if (guard)
        emit pathChanged(path());
}
void EFilePicker::setPath(const QString &path)
{
    setValue(path.isEmpty() ? QString() : QUrl::fromLocalFile(path).toString(QUrl::FullyEncoded));
}
void EFilePicker::setDirectory(bool directory)
{
    setMode(directory ? "folder" : "open");
}
void EFilePicker::setMode(const QString &mode)
{
    if (m_mode == mode)
        return;
    const auto previousTitle = dialogTitle();
    m_mode                   = mode;
    const QPointer<EFilePicker> guard(this);
    resetDialog();
    if (!guard)
        return;
    refreshTitle();
    if (!guard)
        return;
    emit modeChanged();
    if (guard && previousTitle != dialogTitle())
        emit dialogTitleChanged();
}
void EFilePicker::setMultiple(bool multiple)
{
    if (m_multiple == multiple)
        return;
    m_multiple = multiple;
    const QPointer<EFilePicker> guard(this);
    resetDialog();
    if (guard)
        emit multipleChanged();
}
void EFilePicker::setFolder(const QUrl &folder)
{
    if (m_folder == folder)
        return;
    m_folder = folder;
    const QPointer<EFilePicker> guard(this);
    refreshDialog();
    if (guard)
        emit folderChanged();
}
void EFilePicker::setDialogTitle(const QString &title)
{
    const auto previous = dialogTitle();
    m_titleExplicit     = true;
    m_title             = title;
    const QPointer<EFilePicker> guard(this);
    refreshTitle();
    if (guard && previous != dialogTitle())
        emit dialogTitleChanged();
}
void EFilePicker::setFilter(const QString &filter)
{
    setNameFilters(filter.split(";;", Qt::SkipEmptyParts));
}
void EFilePicker::setNameFilters(const QStringList &filters)
{
    m_filters = filters;
    const QPointer<EFilePicker> guard(this);
    refreshDialog();
    if (guard)
        emit nameFiltersChanged();
}
void EFilePicker::setLastError(const QString &error)
{
    if (m_lastError == error)
        return;
    m_lastError = error;
    emit lastErrorChanged();
}
void EFilePicker::refreshDisplay()
{
    QStringList display;
    for (const auto &value : selectedValues())
    {
        const QUrl url(pickerString(value));
        display.append(url.isLocalFile() ? QDir::toNativeSeparators(url.toLocalFile()) : url.toDisplayString());
    }
    setText(display.join("; "));
}
void EFilePicker::refreshTitle()
{
    const QPointer<EFilePicker> guard(this);
    setPlaceholderText(dialogTitle());
    if (!guard)
        return;
    if (auto *browse = findChild<ETextButton *>(QStringLiteral("filePickerBrowse")))
        browse->setAccessibleName(EConfigProvider::textFor(this, "PickerBrowse"));
    if (guard)
        refreshDialog();
}
void EFilePicker::refreshDialog()
{
    const QPointer<EFilePicker> guard(this);
    const QPointer<QFileDialog> dialog(m_dialog);
    const auto current = [&] { return guard && dialog && m_dialog == dialog; };
    if (!current())
        return;
    dialog->setWindowTitle(dialogTitle());
    if (!current())
        return;
    dialog->setAcceptMode(m_mode == "save" ? QFileDialog::AcceptSave : QFileDialog::AcceptOpen);
    if (!current())
        return;
    dialog->setFileMode(m_mode == "folder" ? QFileDialog::Directory
                        : m_mode == "save" ? QFileDialog::AnyFile
                        : m_multiple       ? QFileDialog::ExistingFiles
                                           : QFileDialog::ExistingFile);
    if (!current())
        return;
    dialog->setOption(QFileDialog::ShowDirsOnly, m_mode == "folder");
    if (!current())
        return;
    dialog->setNameFilters(m_filters);
    if (current() && !m_folder.isEmpty())
        dialog->setDirectoryUrl(m_folder);
}
void EFilePicker::browse()
{
    open();
}
bool EFilePicker::open()
{
    if (!isEnabled())
        return false;
    const QPointer<EFilePicker> guard(this);
    if (!QStringList{"open", "save", "folder"}.contains(m_mode))
    {
        setLastError("invalid-mode");
        if (guard)
        {
            const auto error = m_lastError;
            emit selectionRejected(error);
        }
        return false;
    }
    if (!m_dialog)
    {
        m_dialog = new QFileDialog(this);
        m_dialog->installEventFilter(this);
        connect(m_dialog, &QFileDialog::rejected, this, &EFilePicker::rejected);
        connect(m_dialog,
                &QFileDialog::urlsSelected,
                this,
                [this](const QList<QUrl> &urls)
                {
                    QVariantList values;
                    for (const auto &url : urls)
                        values.append(url);
                    acceptSelection(values);
                });
        emit dialogChanged();
        if (!guard || !m_dialog)
            return false;
    }
    const QPointer<QFileDialog> dialog(m_dialog);
    setLastError(QString());
    if (!guard || !dialog || m_dialog != dialog)
        return false;
    refreshDialog();
    if (!guard || !dialog || m_dialog != dialog)
        return false;
    if (!selectedUrls().isEmpty())
        dialog->selectUrl(selectedUrls().first());
    if (!guard || !dialog || m_dialog != dialog)
        return false;
    if (!dialog->isVisible())
        dialog->open();
    return true;
}
void EFilePicker::close()
{
    const QPointer<QFileDialog> dialog(m_dialog);
    if (!dialog)
        return;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    // Qt 5 Quick FileDialog.close() hides without publishing QDialog's rejection result.
    const bool blocked = dialog->blockSignals(true);
#endif
    dialog->close();
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    if (dialog)
        dialog->blockSignals(blocked);
#endif
}
void EFilePicker::resetDialog()
{
    if (!m_dialog)
        return;
    const QPointer<EFilePicker> guard(this);
    const QPointer<QFileDialog> dialog(m_dialog);
    close();
    if (!guard || m_dialog != dialog)
        return;
    m_dialog.clear();
    if (dialog)
        dialog->deleteLater();
    emit dialogChanged();
}
void EFilePicker::clear()
{
    const QPointer<EFilePicker> guard(this);
    setValue(m_multiple && m_mode == "open" ? QVariant(QVariantList()) : QVariant(""));
    if (guard)
        setLastError(QString());
}
void EFilePicker::clearInput()
{
    clear();
}
bool EFilePicker::acceptSelection(const QVariant &urls)
{
    if (!isEnabled())
        return false;
    QVariantList values = EPickerFormats::list(urls);
    if (values.isEmpty() && urls.userType() != QMetaType::QVariantList && urls.userType() != QMetaType::QStringList)
        values.append(urls);
    QString error;
    QVariantList result;
    if (!QStringList{"open", "save", "folder"}.contains(m_mode))
        error = "invalid-mode";
    else if (values.isEmpty())
        error = "empty-selection";
    for (const auto &value : values)
    {
        if (!error.isEmpty())
            break;
        const QUrl url(value.toString());
        if (!url.isValid() || !url.isLocalFile() || url.hasQuery() || url.hasFragment())
            error = "invalid-url";
        else
        {
            const QFileInfo file(url.toLocalFile());
            if (!file.isAbsolute() || (file.fileName().isEmpty() && m_mode != "folder"))
                error = "invalid-path";
            else if (m_mode == "open" && !file.isFile())
                error = "not-a-file";
            else if (m_mode == "folder" && !file.isDir())
                error = "not-a-folder";
            else if (m_mode == "save" && (file.isDir() || !QFileInfo(file.absolutePath()).isDir()))
                error = "invalid-save-target";
            else
            {
                const QString normalized =
                    QUrl::fromLocalFile(QDir::cleanPath(file.absoluteFilePath())).toString(QUrl::FullyEncoded);
                if (!result.contains(normalized))
                    result.append(normalized);
            }
        }
    }
    if (error.isEmpty() && result.size() > 1 && (m_mode != "open" || !m_multiple))
        error = "multiple-not-allowed";
    const QPointer<EFilePicker> guard(this);
    setLastError(error);
    if (!guard)
        return false;
    if (!error.isEmpty())
    {
        emit selectionRejected(error);
        return false;
    }
    setValue(m_multiple && m_mode == "open" ? QVariant(result) : result.first());
    if (guard)
    {
        const auto current = m_value;
        emit picked(current);
    }
    return true;
}
void EFilePicker::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter)
    {
        open();
        event->accept();
        return;
    }
    EInput::keyPressEvent(event);
}
void EFilePicker::resizeEvent(QResizeEvent *event)
{
    const QPointer<EFilePicker> guard(this);
    if (auto *browse = findChild<ETextButton *>(QStringLiteral("filePickerBrowse")))
        browse->setFixedHeight(height());
    if (guard)
        EInput::resizeEvent(event);
}
bool EFilePicker::eventFilter(QObject *object, QEvent *event)
{
    const QPointer<EFilePicker> guard(this);
    const QPointer<QObject> watched(object);
    if (object == m_dialog && (event->type() == QEvent::Show || event->type() == QEvent::Hide))
        emit popupVisibleChanged(event->type() == QEvent::Show);
    return !guard || !watched ? true : EInput::eventFilter(object, event);
}
bool EFilePicker::event(QEvent *event)
{
    const QPointer<EFilePicker> guard(this);
    const auto previousTitle = placeholderText();
    const bool result        = EInput::event(event);
    if (!guard)
        return result;
    if (event->type() == QEvent::EnabledChange && !isEnabled())
        close();
    if (!guard)
        return result;
    if (event->type() == QEvent::LocaleChange || event->type() == QEvent::LanguageChange ||
        event->type() == QEvent::ParentChange)
    {
        refreshTitle();
        if (guard && previousTitle != dialogTitle())
            emit dialogTitleChanged();
    }
    return result;
}
EFolderPicker::EFolderPicker(QWidget *parent) : EFilePicker(parent)
{
    setDirectory(true);
}
}
