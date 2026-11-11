#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QAccessible>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <qpa/qplatformintegration.h>
#include <private/qguiapplication_p.h>
#include <qpa/qplatformaccessibility.h>

#include "ERate.h"
#include "EConfigProvider.h"
#include "style/ETheme.h"

QJsonObject snapshot(QObject *object)
{
    auto *accessible = QAccessible::queryAccessibleInterface(object);
    if (!accessible)
        return {{"available", false}};
    QJsonArray actions;
    if (auto *action = accessible->actionInterface())
        for (const auto &name : action->actionNames())
            actions.append(name);
    QJsonObject values;
    if (auto *value = accessible->valueInterface())
        values = {{"current", QJsonValue::fromVariant(value->currentValue())},
                  {"minimum", QJsonValue::fromVariant(value->minimumValue())},
                  {"maximum", QJsonValue::fromVariant(value->maximumValue())},
                  {"step", QJsonValue::fromVariant(value->minimumStepSize())}};
    const auto state = accessible->state();
    return {{"available", true},
            {"role", int(accessible->role())},
            {"name", accessible->text(QAccessible::Name)},
            {"disabled", bool(state.disabled)},
            {"focusable", bool(state.focusable)},
            {"readOnly", bool(state.readOnly)},
            {"children", accessible->childCount()},
            {"actions", actions},
            {"values", values}};
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QV4_FORCE_INTERPRETER", "1");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("rate_accessibility imports output");
    EUI::ETheme::instance()->apply();
    auto *platform = QGuiApplicationPrivate::platformIntegration()->accessibility();
    if (!platform)
        qFatal("Missing rate accessibility platform");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool active : {false, true})
        for (const QString language : {"en", "zh"})
            for (bool enabled : {true, false})
                for (bool readOnly : {false, true})
                    for (const QString action : {"none", "increase", "decrease", "set-value"})
                    {
                        platform->setActive(active);
                        QQuickView view;
                        view.setOpacity(0);
                        view.setFlag(Qt::Tool);
                        view.setFlag(Qt::WindowDoesNotAcceptFocus);
                        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                        QQmlComponent component(view.engine());
                        component.setData(
                            "import EUI 1.0\nimport QtQuick 2.15\nEConfigProvider{width:320;height:96;locale:'" +
                                language.toUtf8() + "';ERate{objectName:'rate';value:2.5}}",
                            QUrl());
                        auto *root = component.create();
                        if (!root)
                            qFatal("%s", qPrintable(component.errorString()));
                        auto *reference = root->findChild<QQuickItem *>("rate");
                        reference->setEnabled(enabled);
                        reference->setProperty("readOnly", readOnly);
                        view.setContent(QUrl(), &component, root);
                        view.resize(320, 96);
                        view.show();
                        QTest::qWait(1);
                        EUI::EConfigProvider owner;
                        owner.setLocale(language);
                        EUI::ERate rate(&owner);
                        rate.setValue(2.5);
                        rate.setEnabled(enabled);
                        rate.setReadOnly(readOnly);
                        for (auto *object : {static_cast<QObject *>(reference), static_cast<QObject *>(&rate)})
                        {
                            auto *accessible = QAccessible::queryAccessibleInterface(object);
                            if (action == "increase" || action == "decrease")
                            {
                                if (auto *actions = accessible->actionInterface())
                                    actions->doAction(action == "increase"
                                                          ? QAccessibleActionInterface::increaseAction()
                                                          : QAccessibleActionInterface::decreaseAction());
                            }
                            else if (action == "set-value")
                                if (auto *value = accessible->valueInterface())
                                    value->setCurrentValue(4);
                        }
                        const auto expected = snapshot(reference), actual = snapshot(&rate);
                        const bool matched = expected == actual;
                        failures += !matched;
                        samples.append(QJsonObject{{"active", active},
                                                   {"locale", language},
                                                   {"enabled", enabled},
                                                   {"readOnly", readOnly},
                                                   {"action", action},
                                                   {"matched", matched},
                                                   {"reference", expected},
                                                   {"widgets", actual}});
                    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rate accessibility report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
