#include <QDir>
#include <QFile>
#include <QTest>
#include <QJSValue>
#include <QSignalSpy>
#include <QMetaProperty>
#include <QPointer>
#include <QButtonGroup>
#include <QAccessibleWidget>
#include <qpa/qplatformintegration.h>
#include <private/qguiapplication_p.h>
#include <qpa/qplatformaccessibility.h>
#include <memory>
#include <functional>
#include <QJsonArray>
#include <QQmlEngine>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QQuickView>
#include <QQuickItem>

#include "EButton.h"
#include "ETextButton.h"
#include "EFloatButton.h"
#include "style/ETheme.h"
#include "controls/effects/EEffects.h"

namespace EUI { namespace {
class ButtonAccessible : public QAccessibleWidget, public QAccessible::ActivationObserver
{
public:
    explicit ButtonAccessible(EButton *button) : QAccessibleWidget(button, QAccessible::Button)
    {
        QAccessible::installActivationObserver(this);
        if (m_active)
            refreshPublishedState();
    }
    ~ButtonAccessible() override { QAccessible::removeActivationObserver(this); }

    void accessibilityActiveChanged(bool) override
    {
        if (m_active)
            refreshPublishedState();
        m_active = QAccessible::isActive();
        if (m_active)
            refreshPublishedState();
    }
    QAccessible::Role role() const override
    {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        return object()->property("checkable").toBool() ? QAccessible::CheckBox : QAccessible::Button;
#else
        return object()->property("euiLink").toBool() ? QAccessible::Link : QAccessible::Button;
#endif
    }
    QString text(QAccessible::Text type) const override
    {
        const auto *button = static_cast<EButton *>(widget());
        if (type == QAccessible::Name)
            return button->accessibleName();
        if (type == QAccessible::Description && button->accessibleDescription().isEmpty() && button->loading())
            return EConfigProvider::textFor(button, "Loading2");
        return QAccessibleWidget::text(type);
    }
    QStringList actionNames() const override
    {
        QStringList actions;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        if (role() == QAccessible::CheckBox)
            actions.append(toggleAction());
#endif
        actions.append(pressAction());
        if (state().focusable)
            actions.append(setFocusAction());
        return actions;
    }
    QAccessible::State state() const override
    {
        auto state = QAccessibleWidget::state();
        const auto *button = static_cast<EButton *>(widget());
        if (m_active)
            refreshPublishedState();
        state.checkable = m_checkable;
        state.checked = m_checked;
        state.pressed = m_pressed;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        if (role() == QAccessible::CheckBox)
            state.checked = state.checked || button->isChecked();
        state.disabled = false;
        state.focusable = true;
#else
        state.focusable = button->isEnabled();
#endif
        return state;
    }
    void doAction(const QString &action) override
    {
        auto *button = static_cast<EButton *>(widget());
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        if (action == pressAction() || action == toggleAction())
        {
            if (role() == QAccessible::CheckBox)
                button->setProperty("checked", !button->isChecked());
            return;
        }
#else
        if (action == pressAction())
        {
            if (button->isEnabled())
                emit button->clicked(button->isChecked());
            return;
        }
#endif
        if (action == setFocusAction())
            QAccessibleWidget::doAction(action);
    }
    QStringList keyBindingsForAction(const QString &) const override { return {}; }

private:
    void refreshPublishedState() const
    {
        const auto *button = static_cast<EButton *>(widget());
        m_checkable = button->property("checkable").toBool();
        m_checked = button->isChecked();
        m_pressed = button->isDown();
    }

    mutable bool m_checked = false;
    mutable bool m_pressed = false;
    mutable bool m_checkable = false;
    bool m_active = QAccessible::isActive();
};

QAccessibleInterface *buttonAccessibleFactory(const QString &name, QObject *object)
{
    if (name != "EUI::EButton" || object->inherits("EUI::ECheckBoxButton"))
        return nullptr;
    return new ButtonAccessible(static_cast<EButton *>(object));
}
void initializeButtonAccessible(EButton *button)
{
    static const bool installed = [] { QAccessible::installFactory(buttonAccessibleFactory); return true; }();
    Q_UNUSED(installed)
    if (auto *previous = QAccessible::queryAccessibleInterface(button))
        QAccessible::deleteAccessibleInterface(QAccessible::uniqueId(previous));
}
bool publishButtonCheckable(EButton *button)
{
    const QPointer<EButton> guard(button);
    if (QAccessible::isActive())
    {
        QAccessible::State changed;
        changed.checkable = true;
        QAccessibleStateChangeEvent event(button, changed);
        QAccessible::updateAccessibility(&event);
    }
    return guard;
}

}}

class ButtonProbe : public EUI::EButton
{
    Q_OBJECT
    Q_PROPERTY(bool checkable READ isCheckable WRITE setCheckable NOTIFY checkableChanged)
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)

public:
    ButtonProbe()
    {
        QAbstractButton::setCheckable(true);
        if (auto *previous = QAccessible::queryAccessibleInterface(this))
            QAccessible::deleteAccessibleInterface(QAccessible::uniqueId(previous));
        QAccessible::registerAccessibleInterface(new EUI::ButtonAccessible(this));
        connect(this, &QAbstractButton::toggled, this, [this] { emit checkedChanged(); });
    }
    bool isCheckable() const { return m_checkable; }
    void setCheckable(bool value)
    {
        if (m_checkable == value) return;
        m_checkable = value;
        if (EUI::publishButtonCheckable(this)) emit checkableChanged();
    }
    void setChecked(bool value)
    {
        if (isChecked() == value) return;
        const QPointer<ButtonProbe> guard(this);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        if (value && !isCheckable()) setCheckable(true);
        if (!guard) return;
#endif
        const bool exclusive = autoExclusive();
        const QPointer<QButtonGroup> buttons(group());
        const bool groupExclusive = buttons && buttons->exclusive();
        if (!value)
        {
            setAutoExclusive(false);
            if (buttons) buttons->setExclusive(false);
        }
        QAbstractButton::setChecked(value);
        if (guard && !value)
        {
            setAutoExclusive(exclusive);
            if (buttons) buttons->setExclusive(groupExclusive);
        }
    }
    Q_INVOKABLE void toggle() { setChecked(!isChecked()); }

signals:
    void checkableChanged();
    void checkedChanged();

protected:
    void nextCheckState() override
    {
        const auto *buttons = group();
        const bool exclusive = buttons ? buttons->exclusive() : autoExclusive();
        if (isCheckable() && (!exclusive || !isChecked() || (buttons && buttons->checkedButton() != this))) setChecked(!isChecked());
    }

private:
    bool m_checkable = false;
};

class TextButtonProbe : public EUI::ETextButton
{
    Q_OBJECT
    Q_PROPERTY(bool checkable READ isCheckable WRITE setCheckable NOTIFY checkableChanged)
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)

public:
    TextButtonProbe()
    {
        QAbstractButton::setCheckable(true);
        if (auto *previous = QAccessible::queryAccessibleInterface(this))
            QAccessible::deleteAccessibleInterface(QAccessible::uniqueId(previous));
        QAccessible::registerAccessibleInterface(new EUI::ButtonAccessible(this));
        connect(this, &QAbstractButton::toggled, this, [this] { emit checkedChanged(); });
    }
    bool isCheckable() const { return m_checkable; }
    void setCheckable(bool value)
    {
        if (m_checkable == value) return;
        m_checkable = value;
        if (EUI::publishButtonCheckable(this)) emit checkableChanged();
    }
    void setChecked(bool value)
    {
        if (isChecked() == value) return;
        const QPointer<TextButtonProbe> guard(this);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        if (value && !isCheckable()) setCheckable(true);
        if (!guard) return;
#endif
        const bool exclusive = autoExclusive();
        const QPointer<QButtonGroup> buttons(group());
        const bool groupExclusive = buttons && buttons->exclusive();
        if (!value)
        {
            setAutoExclusive(false);
            if (buttons) buttons->setExclusive(false);
        }
        QAbstractButton::setChecked(value);
        if (guard && !value)
        {
            setAutoExclusive(exclusive);
            if (buttons) buttons->setExclusive(groupExclusive);
        }
    }
    Q_INVOKABLE void toggle() { setChecked(!isChecked()); }

signals:
    void checkableChanged();
    void checkedChanged();

protected:
    void nextCheckState() override
    {
        const auto *buttons = group();
        const bool exclusive = buttons ? buttons->exclusive() : autoExclusive();
        if (isCheckable() && (!exclusive || !isChecked() || (buttons && buttons->checkedButton() != this))) setChecked(!isChecked());
    }

private:
    bool m_checkable = false;
};

class FloatButtonProbe : public EUI::EFloatButton
{
    Q_OBJECT
    Q_PROPERTY(bool checkable READ isCheckable WRITE setCheckable NOTIFY checkableChanged)
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)

public:
    FloatButtonProbe()
    {
        QAbstractButton::setCheckable(true);
        if (auto *previous = QAccessible::queryAccessibleInterface(this))
            QAccessible::deleteAccessibleInterface(QAccessible::uniqueId(previous));
        QAccessible::registerAccessibleInterface(new EUI::ButtonAccessible(this));
        connect(this, &QAbstractButton::toggled, this, [this] { emit checkedChanged(); });
    }
    bool isCheckable() const { return m_checkable; }
    void setCheckable(bool value)
    {
        if (m_checkable == value) return;
        m_checkable = value;
        if (EUI::publishButtonCheckable(this)) emit checkableChanged();
    }
    void setChecked(bool value)
    {
        if (isChecked() == value) return;
        const QPointer<FloatButtonProbe> guard(this);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        if (value && !isCheckable()) setCheckable(true);
        if (!guard) return;
#endif
        const bool exclusive = autoExclusive();
        const QPointer<QButtonGroup> buttons(group());
        const bool groupExclusive = buttons && buttons->exclusive();
        if (!value)
        {
            setAutoExclusive(false);
            if (buttons) buttons->setExclusive(false);
        }
        QAbstractButton::setChecked(value);
        if (guard && !value)
        {
            setAutoExclusive(exclusive);
            if (buttons) buttons->setExclusive(groupExclusive);
        }
    }
    Q_INVOKABLE void toggle() { setChecked(!isChecked()); }

signals:
    void checkableChanged();
    void checkedChanged();

protected:
    void nextCheckState() override
    {
        const auto *buttons = group();
        const bool exclusive = buttons ? buttons->exclusive() : autoExclusive();
        if (isCheckable() && (!exclusive || !isChecked() || (buttons && buttons->checkedButton() != this))) setChecked(!isChecked());
    }

private:
    bool m_checkable = false;
};

class NotifyAction : public QObject
{
    Q_OBJECT

public:
    int calls = 0;
    std::function<void()> action;

public slots:
    void run()
    {
        if (!action)
            return;
        const auto callback = action;
        action = {};
        ++calls;
        callback();
    }
};

QJsonObject accessibleSnapshot(QObject *object)
{
    auto *accessible = QAccessible::queryAccessibleInterface(object);
    if (!accessible)
        qFatal("Missing accessible interface");
    const auto state = accessible->state();
    QJsonArray actions;
    QJsonObject keys;
    if (auto *action = accessible->actionInterface())
        for (const auto &name : action->actionNames())
        {
            actions.append(name);
            keys[name] = QJsonArray::fromStringList(action->keyBindingsForAction(name));
        }
    return {{"role", int(accessible->role())}, {"name", accessible->text(QAccessible::Name)},
            {"description", accessible->text(QAccessible::Description)}, {"checkable", bool(state.checkable)},
            {"checked", bool(state.checked)}, {"pressed", bool(state.pressed)}, {"disabled", bool(state.disabled)},
            {"focusable", bool(state.focusable)}, {"actions", actions}, {"keys", keys}, {"children", accessible->childCount()}};
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc > 3 && QString::fromLocal8Bit(argv[3]) == "accessible")
    {
        auto *platform = QGuiApplicationPrivate::platformIntegration()->accessibility();
        QJsonArray samples;
        int failures = 0;
        for (const QString kind : {"EButton", "ETextButton", "EFloatButton"})
            for (bool active : {false, true})
                for (bool enabled : {false, true})
                    for (bool pressed : {false, true})
                        for (bool checked : {false, true})
                            for (bool checkable : {false, true})
                                for (const QString action : {"None", "Press", "Toggle"})
                                {
                                    platform->setActive(active);
                                    QQuickView view;
                                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                                    QQmlComponent component(view.engine());
                                    component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{width:200;height:80;" + kind.toUtf8() +
                                                      "{objectName:'control';x:10;y:10;width:160;height:32;text:'Action'}}", QUrl());
                                    auto *root = component.create();
                                    if (!root)
                                        qFatal("%s", qPrintable(component.errorString()));
                                    auto *reference = root->findChild<QObject *>("control");
                                    reference->setProperty("checked", checked);
                                    reference->setProperty("checkable", checkable);
                                    reference->setProperty("enabled", enabled);
                                    view.setContent(QUrl(), &component, root);
                                    view.show();
                                    QTest::qWait(1);
                                    QSignalSpy sourceClicked(reference, SIGNAL(clicked()));
                                    QSignalSpy sourceChecked(reference, reference->metaObject()->property(reference->metaObject()->indexOfProperty("checked")).notifySignal());
                                    if (pressed)
                                        QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, QPoint(40, 25));
                                    const auto sourceBefore = accessibleSnapshot(reference);
                                    if (action != "None")
                                        QAccessible::queryAccessibleInterface(reference)->actionInterface()->doAction(action);
                                    QJsonObject expected{{"before", sourceBefore}, {"after", accessibleSnapshot(reference)},
                                                         {"clicked", sourceClicked.size()}, {"checkedEvents", sourceChecked.size()},
                                                         {"checkedProperty", reference->property("checked").toBool()}, {"checkableProperty", reference->property("checkable").toBool()}};
                                    platform->setActive(false);
                                    if (pressed)
                                        QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(40, 25));
                                    reference->setProperty("checked", !reference->property("checked").toBool());
                                    reference->setProperty("checkable", !checkable);
                                    expected["deactivated"] = accessibleSnapshot(reference);
                                    view.hide();
                                    platform->setActive(active);
                                    QWidget owner;
                                    owner.resize(200, 80);
                                    auto *button = kind == "EButton" ? static_cast<EUI::EButton *>(new ButtonProbe)
                                                   : kind == "ETextButton" ? static_cast<EUI::EButton *>(new TextButtonProbe) : new FloatButtonProbe;
                                    button->setParent(&owner);
                                    button->setText("Action");
                                    button->setProperty("checked", checked);
                                    button->setProperty("checkable", checkable);
                                    button->setEnabled(enabled);
                                    button->setGeometry(10, 10, 160, 32);
                                    owner.show();
                                    QTest::qWait(1);
                                    QSignalSpy targetClicked(button, &QAbstractButton::clicked);
                                    QSignalSpy targetChecked(button, &QAbstractButton::toggled);
                                    if (pressed)
                                        QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, QPoint(40, 25));
                                    const auto targetBefore = accessibleSnapshot(button);
                                    if (action != "None")
                                        QAccessible::queryAccessibleInterface(button)->actionInterface()->doAction(action);
                                    QJsonObject actual{{"before", targetBefore}, {"after", accessibleSnapshot(button)},
                                                       {"clicked", targetClicked.size()}, {"checkedEvents", targetChecked.size()},
                                                       {"checkedProperty", button->property("checked").toBool()}, {"checkableProperty", button->property("checkable").toBool()}};
                                    platform->setActive(false);
                                    if (pressed)
                                        QTest::mouseRelease(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, QPoint(40, 25));
                                    button->setProperty("checked", !button->property("checked").toBool());
                                    button->setProperty("checkable", !checkable);
                                    actual["deactivated"] = accessibleSnapshot(button);
                                    const bool matched = expected == actual;
                                    failures += !matched;
                                    samples.append(QJsonObject{{"kind", kind}, {"active", active}, {"enabled", enabled}, {"pressed", pressed},
                                                               {"checked", checked}, {"checkable", checkable}, {"action", action},
                                                               {"matched", matched}, {"reference", expected}, {"widgets", actual}});
                                }
        QDir out(QString::fromLocal8Bit(argv[2]));
        QDir().mkpath(out.absolutePath());
        QFile file(out.filePath("report.json"));
        if (!file.open(QIODevice::WriteOnly))
            qFatal("Cannot write accessible report");
        file.write(QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
        return int(failures != 0);
    }
    if (argc > 3)
    {
        const QStringList parts = QString::fromLocal8Bit(argv[3]).split(':');
        const auto kind = parts[0];
        const auto name = parts[1];
        QPointer<QWidget> owner(new QWidget);
        auto *button = kind == "EButton" ? static_cast<EUI::EButton *>(new ButtonProbe)
                       : kind == "ETextButton" ? static_cast<EUI::EButton *>(new TextButtonProbe) : new FloatButtonProbe;
        button->setParent(owner);
        const QPointer<EUI::EButton> guard(button);
        NotifyAction observer;
        observer.action = [&]
        {
            if (name.endsWith("parent-delete"))
                delete owner.data();
            else if (name.endsWith("delete"))
                delete guard.data();
            else if (name.startsWith("checked-"))
                button->setProperty("checked", false);
            else
                button->setProperty("checkable", false);
        };
        QObject::connect(button, name.startsWith("checked-") ? SIGNAL(checkedChanged()) : SIGNAL(checkableChanged()),
                         &observer, SLOT(run()));
        const bool forced = name.startsWith("forced-");
        const bool checked = name.startsWith("checked-");
        button->setProperty(forced || checked ? "checked" : "checkable", true);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        const bool skipped = forced;
#else
        const bool skipped = false;
#endif
        const bool reenter = name.endsWith("reenter");
        const bool matched = skipped ? guard && observer.calls == 0 && guard->isChecked() && !guard->property("checkable").toBool()
                             : reenter ? guard && observer.calls == 1 && !guard->property(checked ? "checked" : "checkable").toBool()
                                       : !guard && observer.calls == 1;
        QDir out(QString::fromLocal8Bit(argv[2]));
        QDir().mkpath(out.absolutePath());
        QFile file(out.filePath("report.json"));
        if (!file.open(QIODevice::WriteOnly))
            qFatal("Cannot write lifecycle report");
        file.write(QJsonDocument(QJsonObject{{"total", 1}, {"matched", matched}, {"failures", int(!matched)},
                                             {"calls", observer.calls}, {"deleted", !guard}}).toJson());
        delete owner.data();
        return int(!matched);
    }
    QJsonArray samples;
    int failures = 0;
    for (const QString kind : {"EButton", "ETextButton", "EFloatButton"})
        for (const QString sequence : {"checked", "checkable-checked", "checked-uncheckable", "checked-uncheckable-true",
                                       "checked-uncheckable-false", "checked-toggle", "checked-uncheckable-toggle"})
        {
            QQmlEngine engine;
            engine.addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(&engine);
            component.setData("import EUI 1.0\nimport QtQuick 2.15\n" + kind.toUtf8() + "{text:'Action'}", QUrl());
            QScopedPointer<QObject> reference(component.create());
            if (!reference)
                qFatal("%s", qPrintable(component.errorString()));
            QScopedPointer<EUI::EButton> widget(kind == "EButton" ? new ButtonProbe
                                               : kind == "ETextButton" ? static_cast<EUI::EButton *>(new TextButtonProbe)
                                                                        : new FloatButtonProbe);
            QSignalSpy expectedChecked(reference.data(), SIGNAL(checkedChanged()));
            QSignalSpy expectedCheckable(reference.data(), SIGNAL(checkableChanged()));
            QSignalSpy actualChecked(widget.data(), &QAbstractButton::toggled);
            std::unique_ptr<QSignalSpy> actualCheckable;
            const auto index = widget->metaObject()->indexOfProperty("checkable");
            const auto meta = widget->metaObject()->property(index);
            if (meta.hasNotifySignal())
                actualCheckable.reset(new QSignalSpy(widget.data(), meta.notifySignal()));
            auto set = [&](const char *name, bool value)
            {
                reference->setProperty(name, value);
                widget->setProperty(name, value);
            };
            if (sequence != "checked")
                set("checkable", true);
            set("checked", true);
            if (sequence.contains("uncheckable"))
                set("checkable", false);
            if (sequence.endsWith("-true"))
                set("checked", true);
            if (sequence.endsWith("-false"))
                set("checked", false);
            if (sequence.endsWith("-toggle"))
            {
                QMetaObject::invokeMethod(reference.data(), "toggle");
                QMetaObject::invokeMethod(widget.data(), "toggle");
            }
            QJsonObject expected{{"checked", reference->property("checked").toBool()},
                                 {"checkable", reference->property("checkable").toBool()},
                                 {"checkedNotifications", expectedChecked.size()}, {"checkableNotifications", expectedCheckable.size()}};
            QJsonObject actual{{"checked", widget->property("checked").toBool()}, {"checkable", widget->property("checkable").toBool()},
                               {"checkedNotifications", actualChecked.size()}, {"checkableNotifications", actualCheckable ? actualCheckable->size() : 0}};
            const bool matched = expected == actual;
            failures += !matched;
            samples.append(QJsonObject{{"case", kind + '/' + sequence}, {"matched", matched}, {"reference", expected}, {"widgets", actual}});
        }
    for (const QString kind : {"EButton", "ETextButton", "EFloatButton"})
    {
        QQmlEngine engine;
        engine.addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(&engine);
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem {property alias a:a;property alias b:b;" +
                          kind.toUtf8() + "{id:a;checkable:true;autoExclusive:true}" +
                          kind.toUtf8() + "{id:b;checkable:true;autoExclusive:true}}", QUrl());
        QScopedPointer<QObject> reference(component.create());
        if (!reference)
            qFatal("%s", qPrintable(component.errorString()));
        QWidget owner;
        auto create = [&]() -> EUI::EButton *
        {
            return kind == "EButton" ? static_cast<EUI::EButton *>(new ButtonProbe)
                   : kind == "ETextButton" ? static_cast<EUI::EButton *>(new TextButtonProbe) : new FloatButtonProbe;
        };
        auto *a = create();
        auto *b = create();
        for (auto *button : {a, b})
        {
            button->setParent(&owner);
            button->setProperty("checkable", true);
            button->setAutoExclusive(true);
        }
        int step = 0;
        for (const QString action : {"a.checked=true", "b.checked=true", "b.checked=false", "a.checked=true", "a.checked=false"})
        {
            QQmlExpression expression(qmlContext(reference.data()), reference.data(), action);
            expression.evaluate();
            if (expression.hasError())
                qFatal("%s", qPrintable(expression.error().toString()));
            auto *button = action.startsWith('a') ? a : b;
            button->setProperty("checked", action.endsWith("true"));
            QQmlExpression snapshot(qmlContext(reference.data()), reference.data(), "[a.checked,b.checked]");
            auto value = snapshot.evaluate();
            if (value.userType() == qMetaTypeId<QJSValue>())
                value = value.value<QJSValue>().toVariant();
            const auto expected = QJsonValue::fromVariant(value);
            const QJsonArray actual{a->isChecked(), b->isChecked()};
            const bool matched = expected == actual;
            failures += !matched;
            samples.append(QJsonObject{{"case", kind + "/exclusive/" + QString::number(step++)}, {"matched", matched},
                                       {"reference", expected}, {"widgets", actual}});
        }
    }
    QDir out(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(out.absolutePath());
    QFile file(out.filePath("report.json"));
    if (!file.open(QIODevice::WriteOnly))
        qFatal("Cannot write standard property report");
    file.write(QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return int(failures != 0);
}

#include "checkable-prototype.moc"
