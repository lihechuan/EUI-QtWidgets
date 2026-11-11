#include <QDir>
#include <QFile>
#include <QTest>
#include <QAction>
#include <QLocale>
#include <stdexcept>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QAccessible>
#include <QJsonObject>
#include <QQmlContext>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "EToolBar.h"
#include "EConfigProvider.h"
#include "EDropdown.h"
#include "controls/basic/EBasic.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("toolbar_parity imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const QString &mode : QStringList{
             "normal",           "checked",         "disabled",          "disabled-entry",    "separator",
             "hidden-entry",     "empty-entry",     "handler",           "failure",           "replace-model",
             "action",           "action-disabled", "action-checked",    "action-empty-text", "action-destroyed",
             "negative-index",   "large-index",     "overflow-model",    "action-replace",    "action-empty-overflow",
             "accessibility",    "shortcut",        "shortcut-disabled", "shortcut-overflow", "action-live",
             "locale",           "provider-small",  "provider-large",    "provider-explicit", "provider-dynamic",
             "provider-disabled"})
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        if (!mode.startsWith("shortcut"))
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        QString model = "[{text:'One',command:'one'},{separator:true},{text:'Two',command:'two'}]";
        QVariantList data{QVariantMap{{"text", "One"}, {"command", "one"}},
                          QVariantMap{{"separator", true}},
                          QVariantMap{{"text", "Two"}, {"command", "two"}}};
        if (mode == "checked")
        {
            model = "[{text:'One',command:'one',checkable:true}]";
            data  = {QVariantMap{{"text", "One"}, {"command", "one"}, {"checkable", true}}};
        }
        if (mode == "disabled-entry")
        {
            model = "[{text:'One',command:'one',enabled:false}]";
            data  = {QVariantMap{{"text", "One"}, {"command", "one"}, {"enabled", false}}};
        }
        if (mode == "hidden-entry")
        {
            model = "[{text:'Hidden',visible:false},{text:'One',command:'one'}]";
            data  = {QVariantMap{{"text", "Hidden"}, {"visible", false}},
                    QVariantMap{{"text", "One"}, {"command", "one"}}};
        }
        if (mode == "empty-entry")
        {
            model = "[{}, {text:'One',command:'one'}]";
            data  = {QVariantMap{}, QVariantMap{{"text", "One"}, {"command", "one"}}};
        }
        if (mode == "handler" || mode == "failure" || mode == "replace-model")
            model = "[{text:'One',command:'one',handler:function(item){++root.calls;" +
                    QString(mode == "failure"         ? "throw new Error('failure')"
                            : mode == "replace-model" ? "bar.model=[{text:'Changed'}]"
                                                      : "") +
                    "}}]";
        if (mode.startsWith("action"))
            model = "[{action:act" + QString(mode.startsWith("action-empty") ? ",text:''" : "") + "}]";
        if (mode.startsWith("shortcut"))
        {
            model = "[{text:'One',shortcut:'Ctrl+K'}]";
            data  = {QVariantMap{{"text", "One"}, {"shortcut", "Ctrl+K"}}};
        }
        const QString qml =
            QString("import EUI 1.0\nimport QtQuick 2.15\nimport QtQuick.Controls "
                    "2.15\nItem{id:root;width:400;height:120;property int calls:0;property int commands:0;property int "
                    "failures:0;property var lastValue;property bool "
                    "lastChecked:false;Action{id:act;objectName:'act';text:'Action';enabled:%1;checkable:%2;"
                    "onTriggered:{++root.calls;%6}}EToolBar{id:bar;objectName:'bar';width:%3;enabled:%4;model:%5;"
                    "onCommand:{"
                    "++root.commands;root.lastValue=value;root.lastChecked=!!item.checked}onFailed:++root.failures}}")
                .arg(mode == "action-disabled" ? "false" : "true", mode == "action-checked" ? "true" : "false")
                .arg(mode == "overflow-model" || mode == "action-empty-overflow" || mode == "shortcut-overflow" ? 30
                                                                                                                : 340)
                .arg(mode == "disabled" || mode == "shortcut-disabled" ? "false" : "true")
                .arg(model)
                .arg(mode == "action-replace" ? "bar.model=[]" : "");
        auto source = qml;
        if (mode.startsWith("provider"))
        {
            source.replace("EToolBar{id:bar",
                           QString("EConfigProvider{id:provider;objectName:'provider';size:%1;EToolBar{id:bar")
                               .arg(mode == "provider-small" ? 0 : 2));
            source += "}";
        }
        component.setData(source.toUtf8(), QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(400, 120);
        view.show();
        auto *reference = root->findChild<QQuickItem *>("bar");
        EUI::EConfigProvider provider;
        provider.setAttribute(Qt::WA_DontShowOnScreen);
        EUI::EToolBar toolbar;
        if (mode.startsWith("provider"))
            toolbar.setParent(&provider);
        toolbar.setAttribute(Qt::WA_DontShowOnScreen);
        QAction action("Action", &toolbar);
        int calls = 0, commands = 0, failed = 0;
        QVariant last;
        bool lastChecked = false;
        if (mode.startsWith("action"))
        {
            data = {QVariantMap{{"action", QVariant::fromValue<QObject *>(&action)}}};
            if (mode.startsWith("action-empty"))
            {
                auto v    = data[0].toMap();
                v["text"] = QString();
                data[0]   = v;
            }
        }
        if (mode == "action-disabled")
            action.setEnabled(false);
        if (mode == "action-checked")
            action.setCheckable(true);
        QObject::connect(&action,
                         &QAction::triggered,
                         [&]
                         {
                             ++calls;
                             if (mode == "action-replace")
                                 toolbar.setModel({});
                         });
        QObject::connect(&toolbar,
                         &EUI::EToolBar::command,
                         [&](const QVariant &v, const QVariant &item)
                         {
                             ++commands;
                             last        = v;
                             lastChecked = item.toMap().value("checked").toBool();
                         });
        QObject::connect(&toolbar, &EUI::EToolBar::failed, [&] { ++failed; });
        toolbar.setEnabled(mode != "disabled" && mode != "shortcut-disabled");
        toolbar.setModel(data);
        toolbar.resize(
            mode == "overflow-model" || mode == "action-empty-overflow" || mode == "shortcut-overflow" ? 30 : 340, 48);
        toolbar.show();
        if (mode == "handler" || mode == "failure" || mode == "replace-model")
            toolbar.setCommandHandler(
                [&](const QVariant &)
                {
                    ++calls;
                    if (mode == "failure")
                        throw std::runtime_error("failure");
                    if (mode == "replace-model")
                        toolbar.setModel({QVariantMap{{"text", "Changed"}}});
                });
        if (mode.startsWith("provider"))
        {
            if (mode == "provider-explicit")
            {
                reference->setProperty("size", 1);
                toolbar.setSize(EUI::ESize::Medium);
            }
            provider.setControlSize(mode == "provider-small" ? EUI::ESize::Small : EUI::ESize::Large);
            provider.show();
        }
        QTest::qWait(20);
        if (mode == "provider-dynamic")
        {
            root->findChild<QObject *>("provider")->setProperty("size", 0);
            provider.setControlSize(EUI::ESize::Small);
            QTest::qWait(10);
        }
        if (mode == "provider-disabled")
        {
            root->findChild<QObject *>("provider")->setProperty("disabled", true);
            provider.setDisabled(true);
            QTest::qWait(10);
        }
        if (mode == "action-destroyed")
        {
            // Declared QML Action is owned by the fixture and deleted through QObject, as its binding would be in a
            // host app.
            delete root->findChild<QObject *>("act");
            auto *temporary = new QAction("Action");
            toolbar.setModel({QVariantMap{{"action", QVariant::fromValue<QObject *>(temporary)}}});
            delete temporary;
            QTest::qWait(10);
        }
        if (mode == "locale")
        {
            QQmlExpression(qmlContext(reference), reference, "ELocale.language='zh'").evaluate();
            toolbar.setLocale(QLocale("zh_CN"));
            QTest::qWait(10);
        }
        if (mode == "action-live")
        {
            auto *act = root->findChild<QObject *>("act");
            act->setProperty("text", "Changed action caption");
            act->setProperty("checkable", true);
            act->setProperty("checked", true);
            action.setText("Changed action caption");
            action.setCheckable(true);
            action.setChecked(true);
            QTest::qWait(10);
        }
        const int index = mode == "separator" ? 1 : mode == "negative-index" ? -1 : mode == "large-index" ? 99 : 0;
        QVariant expected;
        bool actual;
        if (mode.startsWith("shortcut"))
        {
            view.requestActivate();
            QTest::qWait(1);
            QTest::keyClick(&view, Qt::Key_K, Qt::ControlModifier);
            QTest::qWait(10);
            reference->setEnabled(false);
            toolbar.setFocusPolicy(Qt::StrongFocus);
            QApplication::setActiveWindow(&toolbar);
            toolbar.setFocus();
            QTest::qWait(10);
            QTest::keyClick(&toolbar, Qt::Key_K, Qt::ControlModifier);
            expected = true;
            actual   = true;
        }
        else
        {
            if (!QMetaObject::invokeMethod(
                    reference, "trigger", Q_RETURN_ARG(QVariant, expected), Q_ARG(QVariant, index)))
                qFatal("toolbar trigger missing");
            actual = toolbar.trigger(index);
        }
        QTest::qWait(10);
        bool matched = expected.toBool() == actual && root->property("calls").toInt() == calls &&
                       root->property("commands").toInt() == commands && root->property("failures").toInt() == failed;
        if (mode.startsWith("provider"))
            matched = matched && reference->property("size").toInt() == int(toolbar.controlSize());
        if (mode.startsWith("shortcut"))
            matched = matched && commands == (mode == "shortcut-disabled" ? 0 : 1);
        if (commands)
            matched = matched && root->property("lastValue").toString() == last.toString() &&
                      root->property("lastChecked").toBool() == lastChecked;
        if (mode == "overflow-model" || mode == "action-empty-overflow")
        {
            auto *overflow          = toolbar.findChild<EUI::EDropdown *>("toolbarOverflow");
            auto expression         = QQmlExpression(qmlContext(reference), reference, "JSON.stringify(overflowItems)");
            const auto expectedMenu = QJsonDocument::fromJson(expression.evaluate().toString().toUtf8()).array();
            const auto actualMenu   = QJsonArray::fromVariantList(overflow->model());
            matched                 = matched && expectedMenu == actualMenu;
        }
        if (mode == "accessibility" || mode == "locale")
        {
            auto *accessible   = QAccessible::queryAccessibleInterface(&toolbar);
            auto *originalMore = root->findChild<QQuickItem *>("toolbarOverflow");
            auto *actualMore   = toolbar.findChild<EUI::EDropdown *>("toolbarOverflow");
            matched            = matched && accessible && accessible->role() == QAccessible::ToolBar &&
                      originalMore->property("accessibleName").toString() == actualMore->accessibleName();
        }
        failures += !matched;
        samples.append(QJsonObject{{"case", mode},
                                   {"matched", matched},
                                   {"referenceReturn", expected.toBool()},
                                   {"widgetsReturn", actual},
                                   {"referenceCalls", root->property("calls").toInt()},
                                   {"widgetsCalls", calls},
                                   {"referenceCommands", root->property("commands").toInt()},
                                   {"widgetsCommands", commands},
                                   {"referenceFailed", root->property("failures").toInt()},
                                   {"widgetsFailed", failed},
                                   {"referenceValue", root->property("lastValue").toString()},
                                   {"widgetsValue", last.toString()}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("cannot write toolbar report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
