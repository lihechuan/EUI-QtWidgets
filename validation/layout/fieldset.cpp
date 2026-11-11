#include <QDir>
#include <QFile>
#include <QTest>
#include <QJSValue>
#include <QPointer>
#include <QJsonArray>
#include <QQmlEngine>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QScopedPointer>

#include "EFieldset.h"
#include "ETextButton.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("fieldset_parity imports output-directory");
    QQmlEngine engine;
    engine.addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(&engine);
    component.setData("import EUI 1.0\nEFieldset { title: 'Details'; collapsible: true; "
                      "property var calls: []; onToggled: function(collapsed) { calls = calls.concat([collapsed]) } }",
                      QUrl());
    QScopedPointer<QObject> reference(component.create());
    if (!reference)
        qFatal("%s", qPrintable(component.errorString()));
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());

    EUI::EFieldset fieldset;
    fieldset.setTitle(QStringLiteral("Details"));
    fieldset.setToggleable(true);
    auto *button = fieldset.findChild<EUI::ETextButton *>(QStringLiteral("fieldsetToggle"));
    if (!button)
        qFatal("fieldset toggle button missing");
    QSignalSpy toggled(&fieldset, &QGroupBox::toggled);
    QJsonArray samples;
    int failures     = 0;
    const auto check = [&](const QString &name)
    {
        QJsonArray calls;
        for (const auto &arguments : toggled)
            calls.append(arguments.constFirst().toBool());
        const auto expectedCalls =
            QJsonArray::fromVariantList(reference->property("calls").value<QJSValue>().toVariant().toList());
        const bool expectedState = reference->property("collapsed").toBool();
        const bool matched       = expectedState == fieldset.collapsed() && calls == expectedCalls;
        failures += !matched;
        samples.append(QJsonObject{{"case", name},
                                   {"matched", matched},
                                   {"referenceCollapsed", expectedState},
                                   {"widgetsCollapsed", fieldset.collapsed()},
                                   {"referenceCalls", expectedCalls},
                                   {"widgetsCalls", calls}});
    };
    const auto click = [&]
    {
        QMetaObject::invokeMethod(reference.data(), "toggle");
        button->click();
    };
    check(QStringLiteral("default"));
    reference->setProperty("collapsed", true);
    fieldset.setCollapsed(true);
    check(QStringLiteral("set-collapse"));
    reference->setProperty("collapsed", false);
    fieldset.setCollapsed(false);
    check(QStringLiteral("set-expand"));
    reference->setProperty("collapsed", false);
    fieldset.setCollapsed(false);
    check(QStringLiteral("repeat-state"));
    click();
    check(QStringLiteral("click-collapse"));
    click();
    check(QStringLiteral("click-expand"));
    reference->setProperty("collapsible", false);
    fieldset.setToggleable(false);
    click();
    check(QStringLiteral("noncollapsible"));
    reference->setProperty("collapsible", true);
    fieldset.setToggleable(true);
    reference->setProperty("enabled", false);
    fieldset.setEnabled(false);
    click();
    check(QStringLiteral("disabled"));
    reference->setProperty("enabled", true);
    fieldset.setEnabled(true);
    click();
    check(QStringLiteral("reenable"));

    const auto direct = [&](const QString &name)
    {
        QVariant result;
        if (!QMetaObject::invokeMethod(reference.data(), "toggle", Q_RETURN_ARG(QVariant, result)))
            qFatal("cannot invoke reference toggle");
        const bool actual = fieldset.toggle();
        check(name);
        const bool matched = actual == result.toBool();
        failures += !matched;
        samples.append(QJsonObject{
            {"case", name + "-return"}, {"matched", matched}, {"reference", result.toBool()}, {"widgets", actual}});
    };
    reference->setProperty("enabled", false);
    fieldset.setEnabled(false);
    direct(QStringLiteral("direct-disabled"));
    reference->setProperty("enabled", true);
    fieldset.setEnabled(true);
    reference->setProperty("collapsible", false);
    fieldset.setToggleable(false);
    direct(QStringLiteral("direct-noncollapsible"));
    reference->setProperty("collapsible", true);
    fieldset.setToggleable(true);
    direct(QStringLiteral("direct-enabled"));

    {
        QPointer<EUI::EFieldset> temporary = new EUI::EFieldset;
        temporary->setToggleable(true);
        QObject::connect(temporary, &QGroupBox::toggled, [&] { delete temporary; });
        temporary->toggle();
        const bool matched = !temporary;
        failures += !matched;
        samples.append(QJsonObject{{"case", "delete-on-toggle"}, {"matched", matched}});
    }
    QFile report(output.filePath(QStringLiteral("report.json")));
    if (!report.open(QIODevice::WriteOnly | QIODevice::Truncate))
        qFatal("cannot write report");
    report.write(QJsonDocument(samples).toJson(QJsonDocument::Indented));
    qInfo("%d/%d matched", int(samples.size()) - failures, int(samples.size()));
    return failures == 0 ? 0 : 1;
}
