#include <QDir>
#include <QMap>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QJSValue>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QQuickWindow>
#include <QJsonDocument>
#include <QMetaProperty>
#include <QQmlComponent>
#include <QScopedPointer>

#include "EFilePicker.h"
#include "style/ETheme.h"
#include "EFolderPicker.h"

struct PickerStep
{
    QString name;
    QVariant value;
    bool method = false;
};

struct PickerCase
{
    QString name;
    QList<PickerStep> steps;
};

QJsonObject snapshot(const EUI::EFilePicker &picker, QQmlEngine &engine)
{
    QJsonArray urls;
    for (const auto &value : picker.property("selectedUrls").toList())
        urls.append(engine.toScriptValue(value).toString());
    QJsonObject result{
        {"value",
         picker.value().isValid() ? QJsonValue::fromVariant(picker.value()) : QJsonValue(QJsonValue::Undefined)},
        {"mode", picker.mode()},
        {"multiple", picker.multiple()},
            {"folder", picker.folder().toString()},
            {"nameFilters", QJsonArray::fromStringList(picker.nameFilters())},
            {"dialogTitle", picker.dialogTitle()},
        {"selectedUrls", urls},
        {"lastError", picker.lastError()},
        {"popupVisible", picker.popupVisible()},
        {"dialog", picker.dialog() != nullptr},
        {"text", picker.text()},
        {"placeholderText", picker.placeholderText()},
        {"readOnly", picker.isReadOnly()},
        {"enabled", picker.isEnabled()}};
    return result;
}

QJsonObject expression(QObject *root, const char *method)
{
    QVariant result;
    if (!QMetaObject::invokeMethod(root, method, Q_RETURN_ARG(QVariant, result)))
        qFatal("Cannot invoke picker fixture %s", method);
    return QJsonDocument::fromJson(result.toString().toUtf8()).object();
}

QVariant apply(EUI::EFilePicker &picker, const PickerStep &step)
{
    if (step.method)
    {
        if (step.name == "acceptSelection")
            return picker.acceptSelection(step.value);
        if (step.name == "open")
            return picker.open();
        if (step.name == "clear")
            picker.clear();
        else if (step.name == "resetDialog")
            picker.resetDialog();
        else if (step.name == "close")
            picker.close();
        else
            qFatal("Unknown picker method");
        return {};
    }
    if (step.name == "value")
        picker.setValue(step.value);
    else if (step.name == "mode")
        picker.setMode(step.value.toString());
    else if (step.name == "multiple")
        picker.setMultiple(step.value.toBool());
    else if (step.name == "dialogTitle")
        picker.setDialogTitle(step.value.toString());
    else if (step.name == "enabled")
        picker.setEnabled(step.value.toBool());
    else if (step.name == "folder")
        picker.setFolder(step.value.toUrl());
    else if (step.name == "nameFilters")
        picker.setNameFilters(step.value.toStringList());
    else if (step.name == "language")
        picker.setLocale(QLocale(step.value.toString().startsWith("zh") ? "zh_CN" : "en_US"));
    else
        qFatal("Unknown picker property");
    return {};
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QV4_FORCE_INTERPRETER", "1");
    qputenv("QT_FORCE_STDERR_LOGGING", "1");
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("file_picker imports output [filter] [reference|widgets]");
    const QString backend = argc > 4 ? QString::fromLocal8Bit(argv[4]) : QString();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absoluteFilePath("fixtures/sub"));
    for (const auto &name : {QString("one.txt"), QString::fromUtf8("space # 中文 %.txt")})
    {
        QFile file(output.absoluteFilePath("fixtures/" + name));
        if (!file.open(QIODevice::WriteOnly) || file.write("picker fixture\n") <= 0)
            qFatal("Cannot prepare picker file");
    }
    const auto local = [&](const QString &name)
    { return QUrl::fromLocalFile(output.absoluteFilePath("fixtures/" + name)).toString(QUrl::FullyEncoded); };
    const QString one = local("one.txt"), two = local(QString::fromUtf8("space # 中文 %.txt"));
    const QString folder = local("sub"), missing = local("new.txt");
    const QVariantList oneList{one}, both{one, two};
    const QList<PickerCase> cases{
        {"defaults", {}},
        {"value-file", {{"value", one}}},
        {"value-multiple", {{"value", both}}},
        {"value-empty-list", {{"value", QVariantList()}}},
        {"value-null", {{"value", QVariant()}}},
        {"value-zero", {{"value", 0}}},
        {"value-false", {{"value", false}}},
        {"value-number", {{"value", 42}}},
        {"value-map", {{"value", QVariantMap{{"value", one}}}}},
        {"value-mixed-list", {{"value", QVariantList{one, 0, false, QVariant(), two}}}},
        {"value-relative", {{"value", "relative name.txt"}}},
        {"value-remote", {{"value", "https://example.invalid/one%20two.txt"}}},
        {"value-repeated-string", {{"value", one}, {"value", one}}},
        {"value-repeated-list", {{"value", oneList}, {"value", oneList}}},
        {"accept-file", {{"acceptSelection", one, true}}},
        {"accept-url-type", {{"acceptSelection", QUrl(one), true}}},
        {"accept-one-list", {{"acceptSelection", oneList, true}}},
        {"accept-duplicate", {{"acceptSelection", QVariantList{one, one}, true}}},
        {"accept-two-rejected", {{"acceptSelection", both, true}}},
        {"accept-two", {{"multiple", true}, {"acceptSelection", both, true}}},
        {"accept-repeated-string", {{"acceptSelection", one, true}, {"acceptSelection", one, true}}},
        {"accept-repeated-list",
         {{"multiple", true}, {"acceptSelection", oneList, true}, {"acceptSelection", oneList, true}}},
        {"accept-empty", {{"acceptSelection", QVariantList(), true}}},
        {"accept-empty-string", {{"acceptSelection", "", true}}},
        {"accept-null", {{"acceptSelection", QVariant(), true}}},
        {"accept-relative", {{"acceptSelection", "one.txt", true}}},
        {"accept-remote", {{"acceptSelection", "https://example.invalid/a", true}}},
        {"accept-query", {{"acceptSelection", one + "?query=1", true}}},
        {"accept-fragment", {{"acceptSelection", one + "#part", true}}},
        {"accept-missing", {{"acceptSelection", missing, true}}},
        {"accept-directory", {{"acceptSelection", folder, true}}},
        {"folder-accept", {{"mode", "folder"}, {"acceptSelection", folder, true}}},
        {"folder-reject-file", {{"mode", "folder"}, {"acceptSelection", one, true}}},
        {"folder-reject-two",
         {{"mode", "folder"}, {"multiple", true}, {"acceptSelection", QVariantList{folder, local("")}, true}}},
        {"save-new", {{"mode", "save"}, {"acceptSelection", missing, true}}},
        {"save-existing", {{"mode", "save"}, {"acceptSelection", two, true}}},
        {"save-directory", {{"mode", "save"}, {"acceptSelection", folder, true}}},
        {"save-missing-parent", {{"mode", "save"}, {"acceptSelection", local("absent/new.txt"), true}}},
        {"invalid-mode", {{"mode", "invalid"}, {"acceptSelection", one, true}}},
        {"invalid-open", {{"mode", "invalid"}, {"open", {}, true}}},
        {"invalid-mode-empty", {{"mode", "invalid"}, {"acceptSelection", QVariantList(), true}}},
        {"disabled-accept", {{"value", one}, {"enabled", false}, {"acceptSelection", two, true}}},
        {"disabled-open", {{"enabled", false}, {"open", {}, true}}},
        {"disabled-preserve-error",
         {{"acceptSelection", missing, true}, {"enabled", false}, {"acceptSelection", one, true}}},
        {"clear-file", {{"value", one}, {"clear", {}, true}}},
        {"clear-multiple", {{"multiple", true}, {"value", both}, {"clear", {}, true}}},
        {"clear-save-multiple", {{"mode", "save"}, {"multiple", true}, {"value", one}, {"clear", {}, true}}},
        {"clear-error", {{"acceptSelection", missing, true}, {"clear", {}, true}}},
        {"clear-repeated-list", {{"multiple", true}, {"clear", {}, true}, {"clear", {}, true}}},
        {"recover-error", {{"acceptSelection", missing, true}, {"acceptSelection", two, true}}},
        {"title-custom", {{"dialogTitle", "Choose custom"}}},
        {"title-empty", {{"dialogTitle", ""}}},
        {"title-custom-mode", {{"dialogTitle", "Choose custom"}, {"mode", "save"}}},
        {"title-empty-mode", {{"dialogTitle", ""}, {"mode", "folder"}}},
        {"filters-folder", {{"nameFilters", QStringList{"Text (*.txt)", "All (*)"}}, {"folder", QUrl(folder)}}},
        {"close-without-dialog", {{"close", {}, true}, {"resetDialog", {}, true}}},
        {"title-repeat", {{"dialogTitle", "Custom"}, {"dialogTitle", "Custom"}}},
        {"filters-repeat", {{"nameFilters", QStringList{"Text (*.txt)"}}, {"nameFilters", QStringList{"Text (*.txt)"}}}},
        {"folder-repeat", {{"folder", QUrl(folder)}, {"folder", QUrl(folder)}}},
        {"mode-repeat", {{"mode", "save"}, {"mode", "save"}}},
        {"multiple-repeat", {{"multiple", true}, {"multiple", true}}},
        {"language", {{"language", "zh"}}},
        {"language-custom-title", {{"dialogTitle", "Custom"}, {"language", "zh"}}},
        {"language-title-mode", {{"language", "zh"}, {"mode", "save"}}},
        {"open-close", {{"open", {}, true}, {"close", {}, true}}},
        {"open-reset", {{"open", {}, true}, {"resetDialog", {}, true}}},
        {"open-mode", {{"open", {}, true}, {"mode", "save"}}},
        {"open-multiple", {{"open", {}, true}, {"multiple", true}}},
        {"open-disable", {{"open", {}, true}, {"enabled", false}}},
        {"open-repeated", {{"open", {}, true}, {"open", {}, true}, {"close", {}, true}}}};
    QJsonArray samples, schema;
    int failures = 0;
    QQmlEngine engine;
    engine.addImportPath(QString::fromLocal8Bit(argv[1]));
    for (const QString type : {"EFilePicker", "EFolderPicker"})
        for (const auto &scenario : cases)
        {
            const auto name = type + "-" + scenario.name;
            if (backend.isEmpty() && scenario.name.startsWith("open-"))
                continue;
            if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                continue;
            QQuickWindow referenceWindow;
            referenceWindow.setFlag(Qt::Tool);
            referenceWindow.setFlag(Qt::WindowDoesNotAcceptFocus);
            referenceWindow.setOpacity(0);
            referenceWindow.resize(400, 120);
            QQmlComponent component(&engine);
            const auto qml = QString::fromUtf8(R"QML(import EUI 1.0
import QtQuick 2.15
Item {
    id: scene
    property var events: []
    property var changes: ({})
    Component.onCompleted: ELocale.language = "en"
    function apply(name, value) { if (name === "language") ELocale.language = value; else picker[name] = value }
    function call(name, value) { return picker[name](value) }
    function resetNotifications() { changes = {}; events = [] }
    function changed(name) { changes[name] = (changes[name] || 0) + 1 }
    function snapshot() {
        return JSON.stringify({value: picker.value, mode: picker.mode, multiple: picker.multiple,
            folder: String(picker.folder), nameFilters: picker.nameFilters, dialogTitle: picker.dialogTitle,
            selectedUrls: picker.selectedUrls.map(function(value) { return String(value) }),
            lastError: picker.lastError, popupVisible: picker.popupVisible, dialog: !!picker.dialog,
            text: picker.text, placeholderText: picker.placeholderText,
            readOnly: picker.readOnly, enabled: picker.enabled})
    }
    function notifications() {
        var counts = {}
        var names = ["value", "mode", "multiple", "folder", "nameFilters", "dialogTitle",
            "dialog", "lastError", "popupVisible", "selectedUrls"]
        names.forEach(function(name) { counts[name] = changes[name] || 0 })
        return JSON.stringify({events: events, counts: counts})
    }
    %1 {
        id: picker
        onValueChanged: scene.events.push(["value", picker.value])
        onPicked: function(value) { scene.events.push(["picked", value]) }
        onSelectionRejected: function(reason) { scene.events.push(["selectionRejected", reason]) }
        onRejected: scene.events.push(["rejected"])
    }
    Connections {
        target: picker
        function onValueChanged() { scene.changed("value") }
        function onModeChanged() { scene.changed("mode") }
        function onMultipleChanged() { scene.changed("multiple") }
        function onFolderChanged() { scene.changed("folder") }
        function onNameFiltersChanged() { scene.changed("nameFilters") }
        function onDialogTitleChanged() { scene.changed("dialogTitle") }
        function onDialogChanged() { scene.changed("dialog") }
        function onLastErrorChanged() { scene.changed("lastError") }
        function onPopupVisibleChanged() { scene.changed("popupVisible") }
        function onSelectedUrlsChanged() { scene.changed("selectedUrls") }
    }
})QML")
                                 .arg(type);
            component.setData(qml.toUtf8(), QUrl());
            QScopedPointer<QObject> original(component.create());
            if (!original)
                qFatal("%s", qPrintable(component.errorString()));
            if (scenario.name.startsWith("open-") && backend != "widgets")
            {
                static_cast<QQuickItem *>(original.data())->setParentItem(referenceWindow.contentItem());
                referenceWindow.show();
                QTest::qWait(20);
            }
            QScopedPointer<EUI::EFilePicker> picker(type == "EFilePicker" ? new EUI::EFilePicker
                                                                          : new EUI::EFolderPicker);
            picker->setLocale(QLocale("en_US"));
            if (!QMetaObject::invokeMethod(original.data(), "resetNotifications"))
                qFatal("Cannot reset picker notifications");
            QMap<QString, QSignalSpy *> counters;
            for (const QString property : {"value", "mode", "multiple", "folder", "nameFilters", "dialogTitle",
                                            "dialog", "lastError", "popupVisible", "selectedUrls"})
            {
                const auto index = picker->metaObject()->indexOfProperty(property.toUtf8());
                if (index < 0 || !picker->metaObject()->property(index).hasNotifySignal())
                    qFatal("Missing picker notification");
                auto *spy = new QSignalSpy(picker.data(), picker->metaObject()->property(index).notifySignal());
                counters.insert(property, spy);
            }
            QJsonArray events, expectedReturns, actualReturns;
            QObject::connect(picker.data(),
                             &EUI::EFilePicker::valueChanged,
                             [&] {
                                 events.append(QJsonArray{"value", QJsonValue::fromVariant(picker->value())});
                             });
            QObject::connect(picker.data(),
                             &EUI::EFilePicker::picked,
                             [&](const QVariant &value) {
                                 events.append(QJsonArray{"picked", QJsonValue::fromVariant(value)});
                             });
            QObject::connect(picker.data(),
                             &EUI::EFilePicker::selectionRejected,
                             [&](const QString &reason) {
                                 events.append(QJsonArray{"selectionRejected", reason});
                             });
            QObject::connect(
                picker.data(), &EUI::EFilePicker::rejected, [&] { events.append(QJsonArray{"rejected"}); });
            for (const auto &step : scenario.steps)
            {
                QVariant expected;
                if (backend != "widgets" && !QMetaObject::invokeMethod(original.data(),
                                               step.method ? "call" : "apply",
                                               Q_RETURN_ARG(QVariant, expected),
                                               Q_ARG(QVariant, QVariant(step.name)),
                                               Q_ARG(QVariant, step.value)))
                    qFatal("Cannot apply picker step");
                const auto actual = backend == "reference" ? QVariant() : apply(*picker, step);
                expectedReturns.append(QJsonValue::fromVariant(expected));
                actualReturns.append(QJsonValue::fromVariant(actual));
                if (scenario.name.startsWith("open-"))
                    QTest::qWait(40);
            }
            const auto expected       = expression(original.data(), "snapshot");
            const auto actual         = snapshot(*picker, engine);
            const auto expectedEvents = expression(original.data(), "notifications").value("events").toArray();
            const auto expectedCounts = expression(original.data(), "notifications").value("counts").toObject();
            QJsonObject actualCounts;
            for (auto it = counters.cbegin(); it != counters.cend(); ++it)
                actualCounts.insert(it.key(), it.value()->count());
            const bool stateMatched   = expected == actual;
            const bool eventsMatched  = expectedEvents == events;
            const bool countsMatched  = expectedCounts == actualCounts;
            const bool matched        = stateMatched && eventsMatched && countsMatched && expectedReturns == actualReturns;
            failures += backend.isEmpty() && !matched;
            samples.append(QJsonObject{{"case", name},
                                       {"matched", matched},
                                       {"stateMatched", stateMatched},
                                       {"eventsMatched", eventsMatched},
                                       {"countsMatched", countsMatched},
                                       {"reference", expected},
                                       {"widgets", actual},
                                       {"referenceEvents", expectedEvents},
                                       {"widgetsEvents", events},
                                       {"referenceCounts", expectedCounts},
                                       {"widgetsCounts", actualCounts},
                                       {"referenceReturns", expectedReturns},
                                       {"widgetsReturns", actualReturns}});
            qDeleteAll(counters);
        }
    EUI::EFilePicker picker;
    for (const QString name : backend.isEmpty() ? QStringList{"value",
                               "folder",
                               "mode",
                               "multiple",
                               "nameFilters",
                               "dialogTitle",
                               "dialog",
                               "lastError",
                               "popupVisible",
                               "selectedUrls"} : QStringList())
    {
        const auto index    = picker.metaObject()->indexOfProperty(name.toUtf8());
        const bool writable = !QStringList{"dialog", "lastError", "popupVisible", "selectedUrls"}.contains(name);
        const bool matched  = index >= 0 && picker.metaObject()->property(index).isReadable() &&
                             picker.metaObject()->property(index).isWritable() == writable &&
                             picker.metaObject()->property(index).hasNotifySignal();
        failures += !matched;
        schema.append(QJsonObject{{"property", name}, {"matched", matched}, {"available", index >= 0}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write picker report");
    report.write(QJsonDocument(QJsonObject{{"total", samples.size() + schema.size()},
                                           {"failures", failures},
                                           {"samples", samples},
                                           {"schema", schema},
                                           {"captureOnly", !backend.isEmpty()},
                                           {"backend", backend},
                                           {"qtVersion", qVersion()}})
                     .toJson());
    return failures ? 1 : 0;
}
