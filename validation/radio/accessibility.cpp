#include <QFile>
#include <QTest>
#include <cstdio>
#include <limits>
#include <QJSValue>
#include <QPointer>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <functional>
#include <QAccessible>
#include <QJsonObject>
#include <QPushButton>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <qpa/qplatformintegration.h>
#include <private/qguiapplication_p.h>
#include <qpa/qplatformaccessibility.h>

#include "ERadio.h"
#include "ERadioGroup.h"
#include "ERadioButton.h"

QJsonObject snapshot(QObject *object)
{
    auto *accessible = QAccessible::queryAccessibleInterface(object);
    if (!accessible)
        return {{"available", false}};
    QJsonArray actions;
    QJsonObject keys;
    if (auto *action = accessible->actionInterface())
        for (const auto &name : action->actionNames())
        {
            actions.append(name);
            keys.insert(name, QJsonArray::fromStringList(action->keyBindingsForAction(name)));
        }
    const auto state = accessible->state();
    return {{"available", true},
            {"active", QAccessible::isActive()},
            {"role", int(accessible->role())},
            {"name", accessible->text(QAccessible::Name)},
            {"description", accessible->text(QAccessible::Description)},
            {"checked", bool(state.checked)},
            {"checkable", bool(state.checkable)},
            {"pressed", bool(state.pressed)},
            {"disabled", bool(state.disabled)},
            {"focusable", bool(state.focusable)},
            {"focused", bool(state.focused)},
            {"children", accessible->childCount()},
            {"actions", actions},
            {"keyBindings", keys}};
}

std::function<void(QAccessibleEvent *)> updateAction;

void accessibilityUpdate(QAccessibleEvent *event)
{
    if (updateAction)
        updateAction(event);
}

class ActivationAction : public QAccessible::ActivationObserver
{
public:
    ActivationAction() { QAccessible::installActivationObserver(this); }
    ~ActivationAction() override { QAccessible::removeActivationObserver(this); }

    void accessibilityActiveChanged(bool active) override
    {
        if (action)
            action(active);
    }

    std::function<void(bool)> action;
};

QJsonObject publishedState(QObject *object)
{
    const auto state = QAccessible::queryAccessibleInterface(object)->state();
    return {{"active", QAccessible::isActive()},
            {"checkable", bool(state.checkable)},
            {"pressed", bool(state.pressed)},
            {"checked", bool(state.checked)},
            {"disabled", bool(state.disabled)}};
}

int safety(const QString &name, const QString &output)
{
    const auto fields = name.split(':');
    if (fields.size() != 3)
        qFatal("Invalid accessible safety case");
    auto *platform = QGuiApplicationPrivate::platformIntegration()->accessibility();
    if (!platform)
        qFatal("Missing accessibility platform");
    platform->setActive(false);
    ActivationAction activation;
    auto *owner = new QWidget;
    const QPointer<QWidget> ownerGuard(owner);
    auto *radio             = fields[0] == "ERadio" ? new EUI::ERadio(owner) : nullptr;
    auto *button            = fields[0] == "ERadioButton" ? new EUI::ERadioButton(owner) : nullptr;
    QAbstractButton *target = radio ? static_cast<QAbstractButton *>(radio) : button;
    if (!target)
        qFatal("Invalid accessible safety control");
    const QPointer<QAbstractButton> guard(target);
    target->setProperty("value", "key");
    int calls = 0;
    if (fields[1] == "Activation" || fields[1] == "StateChange")
    {
        const auto setCheckable = [&](bool checkable)
        {
            if (radio)
                radio->setCheckable(checkable);
            else
                button->setCheckable(checkable);
        };
        if (fields[1] == "Activation")
        {
            setCheckable(false);
            activation.action = [&](bool active)
            {
                ++calls;
                if (calls != 1 || !active)
                    return;
                if (fields[2] == "delete")
                    delete target;
                else
                    platform->setActive(false);
            };
            platform->setActive(true);
        }
        else
        {
            platform->setActive(true);
            updateAction = [&](QAccessibleEvent *event)
            {
                if (event->object() != target || event->type() != QAccessible::StateChanged ||
                    !static_cast<QAccessibleStateChangeEvent *>(event)->changedStates().checkable)
                    return;
                if (++calls != 1)
                    return;
                if (fields[2] == "delete")
                    delete target;
                else
                    setCheckable(true);
            };
            const auto previous = QAccessible::installUpdateHandler(accessibilityUpdate);
            setCheckable(false);
            QAccessible::installUpdateHandler(previous);
            updateAction = {};
        }
        const bool matched =
            fields[2] == "delete"
                ? !guard && calls > 0
                : guard && calls > 0 &&
                      (fields[1] == "Activation" ? !QAccessible::isActive() : target->property("checkable").toBool());
        activation.action = {};
        if (ownerGuard)
            delete owner;
        platform->setActive(false);
        QFile file(output);
        if (!file.open(QIODevice::WriteOnly))
            qFatal("Cannot write activation safety report");
        file.write(
            QJsonDocument(
                QJsonObject{
                    {"case", name}, {"matched", matched}, {"total", 1}, {"failures", int(!matched)}, {"calls", calls}})
                .toJson());
        return int(!matched);
    }
    const auto callback = [&]
    {
        if (++calls > 1)
            return;
        if (fields[2] == "delete")
            delete target;
        else if (fields[2] == "parent-delete")
            delete owner;
        else
            target->setProperty("checked", false);
    };
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    if (fields[1] == "Press")
        QObject::connect(target, &QAbstractButton::clicked, owner, callback);
    else
#endif
        if (radio)
        QObject::connect(radio, &EUI::ERadio::modelValueChanged, owner, callback);
    else
        QObject::connect(button, &EUI::ERadioButton::modelValueChanged, owner, callback);
    QAccessible::queryAccessibleInterface(target)->actionInterface()->doAction(fields[1]);
    const bool matched = calls > 0 && (fields[2] == "reenter" ? guard && !target->isChecked() : !guard);
    QFile file(output);
    if (!file.open(QIODevice::WriteOnly))
        qFatal("Cannot write safety report");
    file.write(
        QJsonDocument(
            QJsonObject{
                {"case", name}, {"matched", matched}, {"total", 1}, {"failures", int(!matched)}, {"calls", calls}})
            .toJson());
    if (ownerGuard)
        delete owner;
    return int(!matched);
}

int main(int argc, char **argv)
{
    qInstallMessageHandler(
        [](QtMsgType, const QMessageLogContext &, const QString &message)
        {
            fprintf(stderr, "%s\n", qPrintable(message));
            fflush(stderr);
        });
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QPA_FONTDIR", "C:/Windows/Fonts");
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QV4_FORCE_INTERPRETER", "1");
    QApplication app(argc, argv);
    auto *platform = QGuiApplicationPrivate::platformIntegration()->accessibility();
    if (!platform)
        qFatal("Missing accessibility platform");
    platform->setActive(false);
    if (argc > 3)
        return safety(QString::fromLocal8Bit(argv[3]), QString::fromLocal8Bit(argv[2]));
    QJsonArray results;
    int failures = 0;
    for (const QString kind : {"ERadio", "ERadioButton"})
        for (bool exclusive : {true, false})
            for (bool checked : {true, false})
                for (bool enabled : {true, false})
                    for (bool checkable : {true, false})
                        for (const QString action : {"none", "Toggle", "Press", "SetFocus"})
                        {
                            QQuickView view;
                            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                            QQmlComponent component(view.engine());
                            component.setData(
                                "import EUI 1.0\nimport QtQuick 2.15\nItem{width:200;height:80;"
                                "property var changes:[];property int clicks:0;" +
                                    kind.toUtf8() + "{objectName:'choice';x:10;y:10;value:'key';text:'A & B';checked:" +
                                    QByteArray(checked ? "true" : "false") +
                                    ";enabled:" + QByteArray(enabled ? "true" : "false") +
                                    ";autoExclusive:" + QByteArray(exclusive ? "true" : "false") +
                                    ";onChanged:parent.changes.push(value===undefined?'<undefined>':value);"
                                    "onClicked:parent.clicks++}}",
                                QUrl());
                            auto *root = component.create();
                            if (!root)
                                qFatal("%s", qPrintable(component.errorString()));
                            view.setContent(QUrl(), &component, root);
                            view.show();
                            QTest::qWait(1);
                            auto *reference = root->findChild<QObject *>("choice");
                            reference->setProperty("checkable", checkable);
                            root->setProperty("changes", QVariantList());
                            if (action != "none")
                                QAccessible::queryAccessibleInterface(reference)->actionInterface()->doAction(action);
                            auto referenceState = snapshot(reference);
                            referenceState["modelValue"] =
                                reference->property("modelValue").isValid()
                                    ? QJsonValue(reference->property("modelValue").toString())
                                    : QJsonValue("<undefined>");
                            referenceState["changes"] = QJsonArray::fromVariantList(root->property("changes").toList());
                            referenceState["clicks"]  = root->property("clicks").toInt();
                            view.hide();
                            QWidget owner;
                            owner.resize(200, 80);
                            auto *radio             = kind == "ERadio" ? new EUI::ERadio("A & B", &owner) : nullptr;
                            auto *button            = kind == "ERadioButton" ? new EUI::ERadioButton(&owner) : nullptr;
                            QAbstractButton *target = radio ? static_cast<QAbstractButton *>(radio) : button;
                            target->setProperty("text", "A & B");
                            target->setProperty("value", "key");
                            target->setAutoExclusive(exclusive);
                            target->setProperty("checked", checked);
                            target->setEnabled(enabled);
                            if (radio)
                                radio->setCheckable(checkable);
                            else
                                button->setCheckable(checkable);
                            target->setGeometry(10, 10, 160, 32);
                            QJsonArray changes;
                            int clicks        = 0;
                            const auto record = [&](const QVariant &value) {
                                changes.append(value.isValid() ? QJsonValue(value.toString())
                                                               : QJsonValue("<undefined>"));
                            };
                            if (radio)
                                QObject::connect(radio, &EUI::ERadio::changed, &owner, record);
                            else
                                QObject::connect(button, &EUI::ERadioButton::changed, &owner, record);
                            QObject::connect(target, &QAbstractButton::clicked, &owner, [&] { ++clicks; });
                            owner.show();
                            QTest::qWait(1);
                            target->clearFocus();
                            if (action != "none")
                                QAccessible::queryAccessibleInterface(target)->actionInterface()->doAction(action);
                            auto widgetState          = snapshot(target);
                            widgetState["modelValue"] = target->property("modelValue").isValid()
                                                            ? QJsonValue(target->property("modelValue").toString())
                                                            : QJsonValue("<undefined>");
                            widgetState["changes"]    = changes;
                            widgetState["clicks"]     = clicks;
                            const bool matched        = referenceState == widgetState;
                            failures += !matched;
                            results.append(QJsonObject{{"kind", kind},
                                                       {"exclusive", exclusive},
                                                       {"checked", checked},
                                                       {"enabled", enabled},
                                                       {"checkable", checkable},
                                                       {"action", action},
                                                       {"matched", matched},
                                                       {"reference", referenceState},
                                                       {"widgets", widgetState}});
                        }
    for (bool buttons : {false, true})
        for (bool selected : {false, true})
            for (bool enabled : {false, true})
                for (const QString action : {"Toggle", "Press"})
                {
                    QQuickView view;
                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                    QQmlComponent component(view.engine());
                    component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{id:scene;width:300;height:120;"
                                      "property var changes:[];ERadioGroup{objectName:'group';options:['A','B'];"
                                      "value:'" +
                                          QByteArray(selected ? "B" : "A") +
                                          "';buttonStyle:" + QByteArray(buttons ? "true" : "false") +
                                          ";enabled:" + QByteArray(enabled ? "true" : "false") +
                                          ";onChanged:scene.changes.push(value)}}",
                                      QUrl());
                    auto *root = component.create();
                    if (!root)
                        qFatal("%s", qPrintable(component.errorString()));
                    view.setContent(QUrl(), &component, root);
                    view.show();
                    QTest::qWait(1);
                    QObject *choice = nullptr;
                    auto *content = root->findChild<QObject *>("group")->property("contentItem").value<QQuickItem *>();
                    for (auto *loader : content->childItems())
                    {
                        auto *object = loader->property("item").value<QObject *>();
                        if (object && object->property("text").toString() == "B")
                            choice = object;
                    }
                    if (!choice)
                        qFatal("Missing reference group choice");
                    QAccessible::queryAccessibleInterface(choice)->actionInterface()->doAction(action);
                    auto reference          = snapshot(choice);
                    reference["groupValue"] = root->findChild<QObject *>("group")->property("value").toString();
                    reference["changes"] =
                        QJsonArray::fromVariantList(root->property("changes").value<QJSValue>().toVariant().toList());
                    view.hide();
                    QWidget owner;
                    owner.resize(300, 120);
                    auto *group = new EUI::ERadioGroup(&owner);
                    group->setButtonStyle(buttons);
                    group->setModel({"A", "B"});
                    group->setSelectedValue(selected ? "B" : "A");
                    group->setEnabled(enabled);
                    group->setGeometry(0, 0, 200, 100);
                    QJsonArray changes;
                    QObject::connect(group,
                                     &EUI::ERadioGroup::changed,
                                     &owner,
                                     [&](const QVariant &value) { changes.append(value.toString()); });
                    owner.show();
                    QTest::qWait(1);
                    QAbstractButton *target = nullptr;
                    for (auto *button : group->findChildren<QAbstractButton *>())
                    {
                        button->clearFocus();
                        if (button->text() == "B")
                            target = button;
                    }
                    if (!target)
                        qFatal("Missing widgets group choice");
                    QAccessible::queryAccessibleInterface(target)->actionInterface()->doAction(action);
                    auto widgets          = snapshot(target);
                    widgets["groupValue"] = group->selectedValue().toString();
                    widgets["changes"]    = changes;
                    const bool matched    = reference == widgets;
                    failures += !matched;
                    results.append(QJsonObject{{"kind", "ERadioGroup"},
                                               {"buttons", buttons},
                                               {"selected", selected},
                                               {"enabled", enabled},
                                               {"action", action},
                                               {"matched", matched},
                                               {"reference", reference},
                                               {"widgets", widgets}});
                }
    for (const QString kind : {"ERadio", "ERadioButton"})
    {
        QWidget owner;
        owner.resize(200, 80);
        QAbstractButton *target =
            kind == "ERadio" ? static_cast<QAbstractButton *>(new EUI::ERadio(&owner)) : new EUI::ERadioButton(&owner);
        target->setGeometry(0, 0, 180, 60);
        auto *child = new QPushButton("Child", target);
        child->setObjectName("radioLabel");
        child->setGeometry(100, 25, 60, 25);
        owner.show();
        QTest::qWait(1);
        auto *accessible      = QAccessible::queryAccessibleInterface(target);
        auto *childInterface  = QAccessible::queryAccessibleInterface(child);
        const auto center     = child->mapToGlobal(child->rect().center());
        const bool lowerValid = !accessible->child(-1) && !accessible->child(std::numeric_limits<int>::min());
        const bool upperValid =
            !accessible->child(accessible->childCount()) && !accessible->child(std::numeric_limits<int>::max());
        const bool matched = lowerValid && upperValid && accessible->childCount() == 1 &&
                             accessible->child(0) == childInterface && accessible->indexOfChild(childInterface) == 0 &&
                             accessible->childAt(center.x(), center.y()) == childInterface;
        failures += !matched;
        results.append(QJsonObject{{"kind", kind},
                                   {"case", "external-child"},
                                   {"matched", matched},
                                   {"negativeChildrenNull", lowerValid},
                                   {"upperChildrenNull", upperValid},
                                   {"children", accessible->childCount()}});
    }
    for (const QString kind : {"ERadio", "ERadioButton"})
        for (bool active : {false, true})
            for (bool checkable : {false, true})
                for (bool pressed : {false, true})
                    for (bool enabled : {false, true})
                    {
                        platform->setActive(active);
                        QQuickView view;
                        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                        QQmlComponent component(view.engine());
                        component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{width:200;height:80;" +
                                              kind.toUtf8() +
                                              "{objectName:'choice';x:10;y:10;width:160;height:32;text:'Option';"
                                              "checked:true;enabled:" +
                                              QByteArray(enabled ? "true" : "false") + "}}",
                                          QUrl());
                        auto *root = component.create();
                        if (!root)
                            qFatal("%s", qPrintable(component.errorString()));
                        auto *reference = root->findChild<QObject *>("choice");
                        reference->setProperty("checkable", checkable);
                        view.setContent(QUrl(), &component, root);
                        view.show();
                        QTest::qWait(1);
                        if (pressed)
                            QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, QPoint(40, 25));
                        const auto referenceBefore = publishedState(reference);
                        platform->setActive(false);
                        if (pressed)
                            QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, QPoint(40, 25));
                        const auto referenceAfter = publishedState(reference);
                        view.hide();
                        platform->setActive(active);
                        QWidget owner;
                        owner.resize(200, 80);
                        auto *radio             = kind == "ERadio" ? new EUI::ERadio("Option", &owner) : nullptr;
                        auto *button            = kind == "ERadioButton" ? new EUI::ERadioButton(&owner) : nullptr;
                        QAbstractButton *target = radio ? static_cast<QAbstractButton *>(radio) : button;
                        target->setProperty("checked", true);
                        target->setProperty("checkable", checkable);
                        target->setEnabled(enabled);
                        target->setGeometry(10, 10, 160, 32);
                        owner.show();
                        QTest::qWait(1);
                        if (pressed)
                            QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, QPoint(40, 25));
                        const auto widgetsBefore = publishedState(target);
                        platform->setActive(false);
                        if (pressed)
                            QTest::mouseRelease(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, QPoint(40, 25));
                        const auto widgetsAfter = publishedState(target);
                        const bool matched      = referenceBefore == widgetsBefore && referenceAfter == widgetsAfter;
                        failures += !matched;
                        results.append(QJsonObject{{"kind", kind},
                                                   {"case", "activation"},
                                                   {"active", active},
                                                   {"checkable", checkable},
                                                   {"pressed", pressed},
                                                   {"enabled", enabled},
                                                   {"matched", matched},
                                                   {"reference", referenceBefore},
                                                   {"widgets", widgetsBefore},
                                                   {"referenceAfterDeactivation", referenceAfter},
                                                   {"widgetsAfterDeactivation", widgetsAfter}});
                    }
    QFile output(QString::fromLocal8Bit(argv[2]));
    if (!output.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    output.write(
        QJsonDocument(QJsonObject{{"total", results.size()}, {"failures", failures}, {"samples", results}}).toJson());
    return bool(failures);
}
