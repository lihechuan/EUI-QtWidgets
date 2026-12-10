#include <QFile>
#include <QEvent>
#include <QTimer>
#include <QLocale>
#include <algorithm>
#include <QJsonObject>
#include <QJsonDocument>
#include <QCoreApplication>

#include "EEffects.h"
#include "../data/EData.h"
#include "../../style/ETheme.h"
#include "../feedback/EFeedback.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
QVariantMap defaultsFor(const QObject *control, const QString &group)
{
    QVariantMap result;
    for (auto *ancestor = control ? control->parent() : nullptr; ancestor; ancestor = ancestor->parent())
        if (const auto *provider = qobject_cast<const EConfigProvider *>(ancestor))
        {
            const auto values = provider->defaults(group);
            for (auto it = values.cbegin(); it != values.cend(); ++it)
                if (!result.contains(it.key()))
                    result.insert(it.key(), it.value());
        }
    return result;
}
QVariantMap textsFor(const QString &language)
{
    ETheme::instance();
    static const auto load = [](const QString &name)
    {
        QFile file(QStringLiteral(":/eui/i18n/%1.json").arg(name));
        return file.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(file.readAll()).object().toVariantMap()
                                              : QVariantMap();
    };
    static const auto english = load("en");
    static const auto chinese = load("zh");
    return language.startsWith("zh", Qt::CaseInsensitive) ? chinese : english;
}
}
EConfigProvider::EConfigProvider(QWidget *parent) : EContainer(parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    setSpacing(0);
    scheduleRefresh();
}
void EConfigProvider::setDisabled(bool disabled)
{
    setEnabled(!disabled);
}
void EConfigProvider::setControlSize(int size)
{
    auto font = this->font();
    font.setPixelSize(qBound(10, size, 30));
    setFont(font);
}
void EConfigProvider::setControlSize(ESize size)
{
    m_controlSize = qBound(0, int(size), 2);
    refresh();
}
QVariant EConfigProvider::locale() const
{
    return m_locale;
}
void EConfigProvider::setLocale(const QVariant &locale)
{
    m_locale = locale;
    const auto name =
        locale.userType() == QMetaType::QVariantMap ? locale.toMap().value("name").toString() : locale.toString();
    if (name.isEmpty())
        unsetLocale();
    else
        EContainer::setLocale(QLocale(name));
    refresh();
}
void EConfigProvider::scheduleRefresh()
{
    if (m_refreshPending)
        return;
    m_refreshPending = true;
    QTimer::singleShot(0, this, [this] { refresh(); });
}
void EConfigProvider::refresh()
{
    m_refreshPending = false;
    QList<QPointer<QWidget>> widgets;
    for (auto *widget : findChildren<QWidget *>())
        widgets.append(widget);
    const QPointer<EConfigProvider> guard(this);
    for (const auto &widget : widgets)
        if (widget)
        {
            widget->installEventFilter(this);
            applyConfiguration(widget);
            if (!guard)
                return;
        }
}
void EConfigProvider::applyConfiguration(QWidget *widget)
{
    const int size          = valueFor(widget, "size", -1).toInt();
    const QVariant language = valueFor(widget, "effectiveLocale");
    const auto buttons      = defaultsFor(widget, "button");
    const auto cards        = defaultsFor(widget, "card");
    widget->setProperty("euiApplyingConfig", true);
    const int targetSize     = size < 0 ? int(ESize::Medium) : size;
    const auto inheritedSize = widget->property("euiInheritedSize");
    if (!widget->property("euiOwnSize").isValid() && (size >= 0 || inheritedSize.isValid()) &&
        (!inheritedSize.isValid() || inheritedSize.toInt() != targetSize))
    {
        const auto value = size < 0 ? ESize::Medium : ESize(size);
        widget->setProperty("euiInheritedSize", int(value));
        EControlStyle::applySize(widget, int(value));
    }
    if (auto *button = qobject_cast<EButton *>(widget))
    {
        if (!button->property("euiInheritedButtonDefaults").isValid())
            button->setProperty("euiInheritedButtonDefaults",
                                QVariantMap{{"plain", button->plain()},
                                            {"round", button->round()},
                                            {"dashed", button->dashed()},
                                            {"text", button->textButton()},
                                            {"autoInsertSpace", button->autoInsertSpace()},
                                            {"type", int(button->styleType())}});
        const auto original = button->property("euiInheritedButtonDefaults").toMap();
        const int options   = button->property("euiOwnOptions").toInt();
        if (!(options & 2))
            button->setPlain(buttons.value("plain", original.value("plain")).toBool());
        if (!(options & 4))
            button->setRound(buttons.value("round", original.value("round")).toBool());
        if (!(options & 16))
            button->setDashed(buttons.value("dashed", original.value("dashed")).toBool());
        if (!(options & 64))
            button->setTextButton(buttons.value("text", original.value("text")).toBool());
        if (!(options & 256))
            button->setAutoInsertSpace(buttons.value("autoInsertSpace", original.value("autoInsertSpace")).toBool());
        if (auto *link = qobject_cast<ELink *>(button))
        {
            if (!link->property("euiOwnUnderline").toBool())
                link->setUnderline(optionFor(link, "link", "underline", true));
        }
        if (!button->property("euiOwnStyle").isValid())
        {
            const QStringList styles{"default", "primary", "success", "info", "warning", "danger"};
            const auto type = button->property("euiLink").toBool()
                                  ? optionFor(button, "link", "type", original.value("type"))
                                  : buttons.value("type", original.value("type"));
            const int index = type.userType() == QMetaType::QString ? styles.indexOf(type.toString()) : type.toInt();
            button->setStyleType(EStyle(qBound(0, index, 5)));
        }
    }
    if (auto *card = qobject_cast<ECard *>(widget))
    {
        if (!card->property("euiOwnShadow").isValid())
        {
            if (!card->property("euiBaseShadow").isValid())
                card->setProperty("euiBaseShadow", card->shadow());
            card->setShadow(cards.value("shadow", card->property("euiBaseShadow")).toString());
        }
    }
    if (auto *empty = qobject_cast<EEmpty *>(widget))
    {
        if (!empty->property("euiOwnDescription").isValid() &&
            (language.isValid() || empty->property("euiInheritedLocale").toBool()))
        {
            if (!empty->property("euiBaseDescription").isValid())
                empty->setProperty("euiBaseDescription", empty->description());
            empty->setDescription(language.isValid() ? textFor(empty, "NoData")
                                                     : empty->property("euiBaseDescription").toString());
            empty->setProperty("euiInheritedLocale", language.isValid());
        }
    }
    if (auto *dialog = qobject_cast<EDialog *>(widget))
    {
        if (!dialog->property("euiOwnAlignCenter").toBool())
            dialog->setAlignCenter(optionFor(dialog, "dialog", "alignCenter", true).toBool());
        if (!dialog->property("euiOwnDraggable").toBool())
            dialog->setDraggable(optionFor(dialog, "dialog", "draggable", false).toBool());
        if (!dialog->property("euiOwnOverflow").toBool())
            dialog->setOverflow(optionFor(dialog, "dialog", "overflow", false).toBool());
        if (!dialog->property("euiOwnConfirmText").toBool())
            dialog->setConfirmText(textFor(dialog, qobject_cast<EMessageBox *>(dialog) ? "Confirm" : "Confirm2"));
        if (!dialog->property("euiOwnCancelText").toBool())
            dialog->setCancelText(textFor(dialog, qobject_cast<EMessageBox *>(dialog) ? "Cancel" : "Cancel2"));
    }
    widget->setProperty("euiConfigZIndex", valueFor(widget, "zIndex", 0));
    widget->setProperty("euiApplyingConfig", false);
    const auto previousLocale = widget->property("euiInheritedTextLocale");
    if (previousLocale != language)
    {
        widget->setProperty("euiInheritedTextLocale", language);
        QEvent changed(QEvent::LocaleChange);
        const QPointer<QWidget> guard(widget);
        QCoreApplication::sendEvent(widget, &changed);
        if (guard)
            widget->update();
    }
}
bool EConfigProvider::event(QEvent *event)
{
    const bool result = EContainer::event(event);
    if (event->type() == QEvent::ChildAdded || event->type() == QEvent::Polish)
        scheduleRefresh();
    return result;
}
bool EConfigProvider::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::ChildAdded || event->type() == QEvent::Polish)
        scheduleRefresh();
    if (event->type() == QEvent::ParentChange)
    {
        const QPointer<QWidget> widget = qobject_cast<QWidget *>(watched);
        QTimer::singleShot(0,
                           this,
                           [this, widget]
                           {
                               if (widget)
                               {
                                   const QPointer<EConfigProvider> provider(this);
                                   applyConfiguration(widget);
                                   if (!provider || !widget)
                                       return;
                                   QList<QPointer<QWidget>> children;
                                   for (auto *child : widget->findChildren<QWidget *>())
                                       children.append(child);
                                   for (const auto &child : children)
                                   {
                                       if (child)
                                           applyConfiguration(child);
                                       if (!provider)
                                           return;
                                   }
                               }
                           });
    }
    return EContainer::eventFilter(watched, event);
}
QVariantMap EConfigProvider::defaults(const QString &group) const
{
    return m_defaults.value(group).toMap();
}
QVariant
EConfigProvider::optionFor(const QObject *control, const QString &group, const QString &key, const QVariant &fallback)
{
    return defaultsFor(control, group).value(key, fallback);
}
QVariant EConfigProvider::valueFor(const QObject *control, const QString &key, const QVariant &fallback)
{
    for (auto *ancestor = control ? control->parent() : nullptr; ancestor; ancestor = ancestor->parent())
        if (const auto *provider = qobject_cast<const EConfigProvider *>(ancestor))
        {
            if (key == "size" && provider->m_controlSize >= 0)
                return provider->m_controlSize;
            if (key == "effectiveLocale" && provider->m_locale.isValid() && !provider->m_locale.isNull())
                return provider->m_locale;
            if (provider->m_values.contains(key))
                return provider->m_values.value(key);
        }
    return fallback;
}
QVariant EConfigProvider::effectiveLocale() const
{
    return m_locale.isValid() && !m_locale.isNull() ? m_locale
                                                    : valueFor(this, "effectiveLocale", QWidget::locale().name());
}
QString EConfigProvider::language() const
{
    const auto language = effectiveLocale();
    const auto name =
        language.userType() == QMetaType::QVariantMap ? language.toMap().value("name").toString() : language.toString();
    return name.isEmpty() ? QWidget::locale().name() : name;
}
QVariantMap EConfigProvider::localizedTexts() const
{
    auto result          = textsFor(language());
    const auto overrides = effectiveLocale().toMap().value("texts").toMap();
    for (auto it = overrides.cbegin(); it != overrides.cend(); ++it)
        result.insert(it.key(), it.value());
    return result;
}
QString EConfigProvider::textFor(const QObject *control, const QString &key)
{
    for (auto *ancestor = control ? control->parent() : nullptr; ancestor; ancestor = ancestor->parent())
        if (const auto *provider = qobject_cast<const EConfigProvider *>(ancestor))
        {
            const auto overrides = provider->effectiveLocale().toMap().value("texts").toMap();
            return overrides.value(key, textsFor(provider->language()).value(key, key)).toString();
        }
    const auto *widget = qobject_cast<const QWidget *>(control);
    return textsFor(widget ? widget->locale().name() : QLocale().name()).value(key, key).toString();
}
int EConfigProvider::zIndex() const
{
    return m_values.value("zIndex", valueFor(this, "zIndex", 0)).toInt();
}
void EConfigProvider::setZIndex(int index)
{
    m_values.insert("zIndex", index);
    refresh();
}
QVariant EConfigProvider::valueOnClear() const
{
    return m_values.value("valueOnClear", valueFor(this, "valueOnClear"));
}
QVariantList EConfigProvider::emptyValues() const
{
    return m_values.value("emptyValues", valueFor(this, "emptyValues", QVariantList{QVariant(), QString()})).toList();
}
bool EConfigProvider::resolveValueOnClear(const QVariant &value, QVariant &resolved)
{
    try
    {
        if (value.userType() == qMetaTypeId<EValueOnClear>())
        {
            const auto factory = value.value<EValueOnClear>();
            resolved           = factory ? factory() : QVariant();
        }
        else
        {
            resolved = value;
        }
        return true;
    }
    catch (...)
    {
        return false;
    }
}
void EConfigProvider::setValueOnClear(EValueOnClear factory)
{
    setValueOnClear(QVariant::fromValue(std::move(factory)));
}
void EConfigProvider::setValueOnClear(const QVariant &value)
{
    m_values.insert("valueOnClear", value);
    refresh();
}
void EConfigProvider::setEmptyValues(const QVariantList &values)
{
    m_values.insert("emptyValues", values);
    refresh();
}
void EConfigProvider::setDefaults(const QString &group, const QVariantMap &values)
{
    m_defaults.insert(group, values);
    refresh();
}
void EConfigProvider::setCardDefaults(const QVariantMap &values)
{
    setDefaults("card", values);
}
void EConfigProvider::setLinkDefaults(const QVariantMap &values)
{
    setDefaults("link", values);
}
void EConfigProvider::setTableDefaults(const QVariantMap &values)
{
    setDefaults("table", values);
}
void EConfigProvider::setButtonDefaults(const QVariantMap &values)
{
    setDefaults("button", values);
}
void EConfigProvider::setDialogDefaults(const QVariantMap &values)
{
    setDefaults("dialog", values);
}
void EConfigProvider::setMessageDefaults(const QVariantMap &values)
{
    setDefaults("message", values);
}
void EConfigProvider::stackOverlay(QWidget *widget, int zIndex)
{
    if (!widget)
        return;
    widget->setProperty("euiOverlayZIndex", zIndex);
    auto widgets = widget->parentWidget()
                       ? widget->parentWidget()->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly)
                       : QList<QWidget *>{widget};
    widgets.erase(std::remove_if(widgets.begin(),
                                 widgets.end(),
                                 [](QWidget *item)
                                 { return !item->isVisible() || !item->property("euiOverlayZIndex").isValid(); }),
                  widgets.end());
    std::stable_sort(
        widgets.begin(),
        widgets.end(),
        [](QWidget *left, QWidget *right)
        { return left->property("euiOverlayZIndex").toInt() < right->property("euiOverlayZIndex").toInt(); });
    for (auto *item : widgets)
        item->raise();
}
EApp::EApp(QWidget *parent)
    : EConfigProvider(parent), m_message(new EMessage(this)), m_modal(new EMessageBox(this)),
      m_notification(new ENotification(this)), m_dialogService(new EDialogService(this))
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
}
EApp *EApp::useApp()
{
    return this;
}
EMessage *EApp::message() const
{
    return m_message;
}
EMessageBox *EApp::modal() const
{
    return m_modal;
}
ENotification *EApp::notification() const
{
    return m_notification;
}
EDialogService *EApp::dialog() const
{
    return m_dialogService;
}
EDialogService *EApp::dialogService() const
{
    return m_dialogService;
}
QVariantMap EApp::messageConfig() const
{
    return defaults("message");
}
QVariantMap EApp::dialogConfig() const
{
    return defaults("dialog");
}
void EApp::setMessageConfig(const QVariantMap &values)
{
    setMessageDefaults(values);
}
void EApp::setDialogConfig(const QVariantMap &values)
{
    setDialogDefaults(values);
}
QWidget *EApp::showMessage(const QString &text)
{
    if (!isEnabled())
        return nullptr;
    const auto key = m_message->open(text);
    return m_message->widgetFor(key);
}
ENotification *EApp::notify(const QString &title, const QString &text, int duration)
{
    if (!isEnabled())
        return nullptr;
    m_notification->notify(title, text, duration);
    return m_notification;
}
EMessageBox *EApp::alert(const QString &title, const QString &text)
{
    return isEnabled() && m_modal->alert(text, title) ? m_modal : nullptr;
}
bool EApp::event(QEvent *event)
{
    const auto result = EConfigProvider::event(event);
    if (event->type() == QEvent::EnabledChange && m_dialogService)
        m_dialogService->setEnabled(isEnabled());
    return result;
}
}
