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
#include "ERadio.h"
#include "ECheckBox.h"
#include "ERadioButton.h"
#include "ECheckBoxButton.h"
#include "ETextButton.h"
#include "EFloatButton.h"
#include "style/ETheme.h"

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
    if (argc == 3)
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
                                    auto *button = kind == "EButton" ? static_cast<EUI::EButton *>(new EUI::EButton)
                                                   : kind == "ETextButton" ? static_cast<EUI::EButton *>(new EUI::ETextButton) : new EUI::EFloatButton;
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
    if (argc > 3 && QString::fromLocal8Bit(argv[3]) == "preserve")
    {
        auto *platform = QGuiApplicationPrivate::platformIntegration()->accessibility();
        QJsonArray samples;
        for (const QString kind : {"ECheckBox", "ECheckBoxButton", "ERadio", "ERadioButton"})
            for (bool active : {false, true})
                for (bool checked : {false, true})
                    for (bool checkable : {false, true})
                        for (bool enabled : {false, true})
                            for (const QString text : {"Action", "A&ction", ""})
                            {
                                platform->setActive(active);
                                QWidget owner;
                                QAbstractButton *target = kind == "ECheckBox" ? static_cast<QAbstractButton *>(new EUI::ECheckBox(&owner))
                                                          : kind == "ECheckBoxButton" ? static_cast<QAbstractButton *>(new EUI::ECheckBoxButton(&owner))
                                                          : kind == "ERadio" ? static_cast<QAbstractButton *>(new EUI::ERadio(&owner)) : new EUI::ERadioButton(&owner);
                                target->setProperty("text", text);
                                target->setProperty("checked", checked);
                                target->setProperty("checkable", checkable);
                                target->setEnabled(enabled);
                                const auto initial = accessibleSnapshot(target);
                                owner.show();
                                QApplication::processEvents();
                                samples.append(QJsonObject{{"kind", kind}, {"active", active}, {"checked", checked}, {"checkable", checkable},
                                                           {"enabled", enabled}, {"text", text}, {"initial", initial}, {"shown", accessibleSnapshot(target)}});
                                platform->setActive(false);
                            }
        QDir out(QString::fromLocal8Bit(argv[2]));
        QDir().mkpath(out.absolutePath());
        QFile file(out.filePath("report.json"));
        if (!file.open(QIODevice::WriteOnly))
            qFatal("Cannot write preservation report");
        file.write(QJsonDocument(QJsonObject{{"total", samples.size()}, {"samples", samples}}).toJson());
        return 0;
    }
    if (argc > 3 && QString::fromLocal8Bit(argv[3]).split(':').size() == 3)
    {
        const auto parts = QString::fromLocal8Bit(argv[3]).split(':');
        const auto kind = parts[0];
        const auto action = parts[1];
        const auto mode = parts[2];
        QPointer<QWidget> owner(new QWidget);
        auto *button = kind == "EButton" ? static_cast<EUI::EButton *>(new EUI::EButton)
                       : kind == "ETextButton" ? static_cast<EUI::EButton *>(new EUI::ETextButton) : new EUI::EFloatButton;
        button->setParent(owner);
        button->setCheckable(true);
        const QPointer<EUI::EButton> guard(button);
        NotifyAction observer;
        observer.action = [&]
        {
            if (mode == "parent-delete")
                delete owner.data();
            else if (mode == "delete")
                delete guard.data();
            else
                button->setChecked(!button->isChecked());
        };
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        QObject::connect(button, &EUI::EButton::checkedChanged, &observer, &NotifyAction::run);
        const bool skipped = false;
#else
        QObject::connect(button, &QAbstractButton::clicked, &observer, &NotifyAction::run);
        const bool skipped = action == "Toggle";
#endif
        QAccessible::queryAccessibleInterface(button)->actionInterface()->doAction(action);
        const bool matched = skipped ? guard && observer.calls == 0 && !guard->isChecked()
                             : mode == "reenter" ? guard && observer.calls == 1
                                                  : !guard && observer.calls == 1;
        QDir out(QString::fromLocal8Bit(argv[2]));
        QDir().mkpath(out.absolutePath());
        QFile file(out.filePath("report.json"));
        if (!file.open(QIODevice::WriteOnly))
            qFatal("Cannot write action lifecycle report");
        file.write(QJsonDocument(QJsonObject{{"total", 1}, {"failures", int(!matched)}, {"matched", matched},
                                             {"calls", observer.calls}, {"deleted", !guard}}).toJson());
        delete owner.data();
        return int(!matched);
    }
    if (argc > 3)
    {
        const QStringList parts = QString::fromLocal8Bit(argv[3]).split(':');
        const auto kind = parts[0];
        const auto name = parts[1];
        QPointer<QWidget> owner(new QWidget);
        auto *button = kind == "EButton" ? static_cast<EUI::EButton *>(new EUI::EButton)
                       : kind == "ETextButton" ? static_cast<EUI::EButton *>(new EUI::ETextButton) : new EUI::EFloatButton;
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
    return 1;
}

#include "accessibility.moc"
