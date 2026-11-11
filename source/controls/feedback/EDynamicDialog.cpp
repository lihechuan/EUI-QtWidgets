#include <QLayout>
#include <QShowEvent>

#include "EFeedback.h"

namespace EUI
{
EDynamicDialog::EDynamicDialog(QWidget *parent) : EDialog(parent)
{
    setShowFooter(false);
    setDestroyOnClose(true);
    connect(this, &QDialog::accepted, this, [this] { finish(true); });
    connect(this, &QDialog::rejected, this, [this] { finish(false); });
    connect(this, &EDialog::closed, this, [this] { finish(false); });
}
QWidget *EDynamicDialog::instance() const
{
    return loadedContent();
}
QVariant EDynamicDialog::resultData() const
{
    return m_resultData;
}
QVariantMap EDynamicDialog::parameters() const
{
    return m_parameters;
}
void EDynamicDialog::setResultData(const QVariant &value)
{
    m_resultData = value;
}
void EDynamicDialog::setCallback(std::function<void(const QVariant &, bool)> callback)
{
    m_callback = std::move(callback);
}
void EDynamicDialog::setParameters(const QVariantMap &parameters)
{
    m_parameters = parameters;
    refreshComponent();
}
void EDynamicDialog::setComponent(std::function<QWidget *(QWidget *, const QVariantMap &)> factory)
{
    m_factory = std::move(factory);
    refreshComponent();
}
void EDynamicDialog::refreshComponent()
{
    const auto factory    = m_factory;
    const auto parameters = m_parameters;
    // Preserve an explicitly enlarged window while following content changes at the natural height.
    const bool fitContent = isVisible() && height() == minimumSizeHint().height();
    QPointer<EDynamicDialog> guard(this);
    setContentFactory(factory ? std::function<QWidget *(QWidget *)>(
                                    [factory, parameters, guard](QWidget *parent)
                                    {
                                        QWidget *created = factory(parent, parameters);
                                        if (!guard)
                                            return static_cast<QWidget *>(nullptr);
                                        QPointer<QWidget> widget(created);
                                        if (guard && widget && widget != guard && !widget->isAncestorOf(guard) &&
                                            widget != parent)
                                        {
                                            if (parent->layout())
                                                parent->layout()->setAlignment(Qt::AlignTop);
                                            widget->setProperty("dialogRef", QVariant::fromValue<QObject *>(guard));
                                        }
                                        return widget.data();
                                    })
                              : std::function<QWidget *(QWidget *)>());
    if (guard && fitContent)
    {
        layout()->activate();
        resize(width(), minimumSizeHint().height());
        resetPosition();
    }
}
bool EDynamicDialog::openComponent(std::function<QWidget *(QWidget *, const QVariantMap &)> factory,
                                   const QVariantMap &parameters)
{
    if (!isEnabled() || !factory)
        return false;
    m_parameters = parameters;
    m_factory    = std::move(factory);
    m_resultData.clear();
    QPointer<EDynamicDialog> guard(this);
    refreshComponent();
    return guard && openDialog();
}
void EDynamicDialog::resolve(const QVariant &value)
{
    m_resultData = value;
    accept();
}
void EDynamicDialog::finish(bool accepted)
{
    if (m_finished)
        return;
    m_finished          = true;
    const auto value    = m_resultData;
    const auto callback = m_callback;
    QPointer<EDynamicDialog> guard(this);
    emit finished(value, accepted);
    if (!guard || !callback)
        return;
    try
    {
        callback(value, accepted);
    }
    catch (...)
    {
        if (guard)
            emit loadFailed(QStringLiteral("Dialog callback failed"));
    }
}
void EDynamicDialog::showEvent(QShowEvent *event)
{
    m_finished = false;
    EDialog::showEvent(event);
}
EDialogService::EDialogService(QObject *parent) : QObject(parent)
{
}
EDialogService::~EDialogService()
{
    const auto snapshot = m_dialogs;
    for (const auto &dialog : snapshot)
        if (dialog)
        {
            disconnect(dialog, nullptr, this, nullptr);
            delete dialog;
        }
}
bool EDialogService::isEnabled() const
{
    return m_enabled;
}
void EDialogService::setEnabled(bool enabled)
{
    m_enabled = enabled;
}
QList<EDynamicDialog *> EDialogService::dialogs() const
{
    QList<EDynamicDialog *> result;
    for (const auto &dialog : m_dialogs)
        if (dialog)
            result.append(dialog);
    return result;
}
void EDialogService::registerDialog(EDynamicDialog *dialog)
{
    m_dialogs.append(dialog);
    connect(dialog, &EDynamicDialog::finished, this, &EDialogService::closed);
    connect(dialog,
            &EDialog::closed,
            this,
            [this, dialog]
            {
                m_dialogs.removeAll(dialog);
                dialog->deleteLater();
            });
    connect(dialog,
            &QObject::destroyed,
            this,
            [this, dialog]
            {
                for (int index = m_dialogs.size() - 1; index >= 0; --index)
                    if (!m_dialogs[index] || m_dialogs[index].data() == dialog)
                        m_dialogs.removeAt(index);
            });
}
EDynamicDialog *EDialogService::open(QWidget *parent, const QString &title, QWidget *content)
{
    if (!isEnabled() || !content || content == parent || parent && content->isAncestorOf(parent))
        return nullptr;
    QPointer<QWidget> guardedContent(content);
    return open(parent,
                [guardedContent](QWidget *, const QVariantMap &) { return guardedContent.data(); },
                {},
                {{"title", title}});
}
EDynamicDialog *EDialogService::open(QWidget *parent,
                                     std::function<QWidget *(QWidget *, const QVariantMap &)> factory,
                                     const QVariantMap &parameters,
                                     const QVariantMap &options,
                                     std::function<void(const QVariant &, bool)> callback)
{
    if (!isEnabled() || !factory)
        return nullptr;
    auto *dialog = new EDynamicDialog(parent);
    dialog->setTitle(options.value("title").toString());
    dialog->resize(qMax(0, options.value("width", 480).toInt()), qMax(0, options.value("height", 0).toInt()));
    dialog->setCallback(std::move(callback));
    registerDialog(dialog);
    QPointer<EDynamicDialog> guard(dialog);
    QPointer<EDialogService> service(this);
    if (!dialog->openComponent(std::move(factory), parameters))
    {
        if (service)
            m_dialogs.removeAll(guard);
        delete guard;
        return nullptr;
    }
    if (!service || !guard)
        return nullptr;
    emit opened(dialog);
    return guard.data();
}
void EDialogService::closeAll()
{
    const auto snapshot = m_dialogs;
    for (const auto &dialog : snapshot)
        if (dialog)
            dialog->reject();
}
}
