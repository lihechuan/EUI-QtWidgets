#include <QDir>
#include <QFile>
#include <QTest>
#include <QCheckBox>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QQmlProperty>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QShortcutEvent>

#include "EInput.h"
#include "ELabel.h"
#include "EIftaLabel.h"
#include "EFloatLabel.h"
#include "style/ETheme.h"

static QVariant evaluate(QObject *object, const QString &expression)
{
    QQmlExpression call(qmlContext(object), object, expression);
    const auto value = call.evaluate();
    if (call.hasError())
        qFatal("%s", qPrintable(call.error().toString()));
    return value;
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication app(argc, argv);
    QApplication::setCursorFlashTime(0);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen" || !QFontMetrics(app.font()).inFont(QChar('A')))
        qFatal("labels_behavior imports output; offscreen and working font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData(
        "import EUI 1.0\nimport QtQuick 2.15\nimport QtQuick.Controls 2.15 as Controls\n"
        "Rectangle{width:420;height:260;focus:true;"
        "ELabel{id:label;objectName:'label';x:20;y:20;text:'Account';target:field}"
        "EInput{id:field;objectName:'field';x:20;y:80;width:180;accessibleName:'Original'}"
        "Controls.CheckBox{id:check;objectName:'check';x:230;y:80;text:'Check'}"
        "EFloatLabel{id:floating;objectName:'floating';x:20;y:160;text:'Floating';"
        "Item{objectName:'generic';implicitWidth:180;implicitHeight:32;property var text;property var value}}}",
        QUrl());
    auto *scene = component.create();
    if (!scene)
        qFatal("%s", qPrintable(component.errorString()));
    view.setContent(QUrl(), &component, scene);
    view.resize(420, 260);
    view.show();
    auto *label    = scene->findChild<QQuickItem *>("label");
    auto *field    = scene->findChild<QQuickItem *>("field");
    auto *check    = scene->findChild<QQuickItem *>("check");
    auto *floating = scene->findChild<QQuickItem *>("floating");
    auto *generic  = scene->findChild<QQuickItem *>("generic");
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.setAttribute(Qt::WA_ShowWithoutActivating);
    owner.resize(420, 260);
    auto *nativeLabel = new EUI::ELabel(&owner);
    nativeLabel->setText("Account");
    nativeLabel->setGeometry(20, 20, nativeLabel->sizeHint().width(), nativeLabel->sizeHint().height());
    EUI::EInput nativeField(&owner);
    nativeField.setAccessibleName("Original");
    nativeField.setGeometry(20, 80, 180, 32);
    nativeLabel->setTarget(&nativeField);
    QCheckBox nativeCheck("Check", &owner);
    nativeCheck.setGeometry(230, 80, 100, 32);
    EUI::EFloatLabel nativeFloating(&owner);
    nativeFloating.setLabel("Floating");
    nativeFloating.setGeometry(20, 160, 180, 52);
    auto *nativeGeneric = new QWidget;
    nativeFloating.setControl(nativeGeneric);
    owner.show();
    QTest::qWait(30);
    view.resize(420, 260);
    QApplication::setActiveWindow(&owner);
    QJsonArray checks;
    int failures      = 0;
    const auto record = [&](const QString &name, bool passed, QJsonObject details = {})
    {
        details.insert("case", name);
        details.insert("passed", passed);
        checks.append(details);
        failures += !passed;
    };
    const auto name = [&] { return evaluate(field, "Accessible.name").toString(); };
    record("accessible-name-binding",
           name() == nativeField.accessibleName(),
           {{"reference", name()}, {"widgets", nativeField.accessibleName()}});
    label->setProperty("text", "Updated");
    nativeLabel->setText("Updated");
    record("accessible-name-text-change",
           name() == nativeField.accessibleName(),
           {{"reference", name()}, {"widgets", nativeField.accessibleName()}});
    field->setVisible(false);
    nativeField.hide();
    bool expected = evaluate(label, "activate()").toBool();
    bool actual   = nativeLabel->activate();
    record("hidden-target-refused", expected == actual, {{"reference", expected}, {"widgets", actual}});
    field->setVisible(true);
    nativeField.show();
    field->setEnabled(false);
    nativeField.setEnabled(false);
    expected = evaluate(label, "activate()").toBool();
    actual   = nativeLabel->activate();
    record("disabled-target-refused", expected == actual);
    field->setEnabled(true);
    nativeField.setEnabled(true);
    label->setEnabled(false);
    nativeLabel->setEnabled(false);
    expected = evaluate(label, "activate()").toBool();
    actual   = nativeLabel->activate();
    record("disabled-label-refused", expected == actual);
    label->setEnabled(true);
    nativeLabel->setEnabled(true);
    evaluate(label, "target=check");
    nativeLabel->setTarget(&nativeCheck);
    record("accessible-old-target-restored",
           name() == nativeField.accessibleName(),
           {{"reference", name()}, {"widgets", nativeField.accessibleName()}});
    expected = evaluate(label, "activate()").toBool();
    actual   = nativeLabel->activate();
    record("checkable-target-toggle",
           expected == actual && check->property("checked").toBool() == nativeCheck.isChecked(),
           {{"referenceChecked", check->property("checked").toBool()}, {"widgetsChecked", nativeCheck.isChecked()}});
    QSignalSpy nativeActivated(nativeLabel, &EUI::ELabel::activated);
    QShortcutEvent shortcut(QKeySequence("Alt+A"), 1);
    QApplication::sendEvent(nativeLabel, &shortcut);
    record("native-shortcut-activation", nativeActivated.size() == 1);
    evaluate(label, "target=field");
    nativeLabel->setTarget(&nativeField);
    nativeField.clearFocus();
    evaluate(scene, "forceActiveFocus()");
    expected = evaluate(label, "activate()").toBool();
    actual   = nativeLabel->activate();
    record("direct-activation-focus", expected == actual && field->hasActiveFocus() == nativeField.hasFocus());
    label->setProperty("target", QVariant::fromValue<QQuickItem *>(nullptr));
    nativeLabel->setTarget(nullptr);
    expected = evaluate(label, "activate()").toBool();
    actual   = nativeLabel->activate();
    record("null-target-refused", expected == actual);
    evaluate(label, "target=field");
    nativeLabel->setTarget(&nativeField);
    delete label;
    delete nativeLabel;
    record("label-destruction-restores-name",
           name() == nativeField.accessibleName(),
           {{"reference", name()}, {"widgets", nativeField.accessibleName()}});
    const auto filled = [&](const QString &caseName)
    {
        const bool expectedFilled = floating->property("filled").toBool();
        record(caseName,
               expectedFilled == nativeFloating.filled(),
               {{"referenceFilled", expectedFilled},
                {"widgetsFilled", nativeFloating.filled()},
                {"referenceRaised", floating->property("raised").toBool()},
                {"widgetsRaised", nativeFloating.raised()}});
    };
    generic->setProperty("text", "");
    generic->setProperty("value", "fallback");
    nativeGeneric->setProperty("text", "");
    nativeGeneric->setProperty("value", "fallback");
    filled("filled-text-has-priority");
    generic->setProperty("text", QVariant());
    nativeGeneric->setProperty("text", QVariant());
    filled("filled-value-fallback");
    for (const QString &expression : {QString("''"),
                                      QString("null"),
                                      QString("false"),
                                      QString("0"),
                                      QString("[]"),
                                      QString("['']"),
                                      QString("[null]"),
                                      QString("[null,null]"),
                                      QString("({})")})
    {
        evaluate(generic, "value=" + expression);
        QVariant value = expression == "''"            ? QVariant("")
                         : expression == "null"        ? QVariant::fromValue<QObject *>(nullptr)
                         : expression == "false"       ? QVariant(false)
                         : expression == "0"           ? QVariant(0)
                         : expression == "[]"          ? QVariant(QVariantList{})
                         : expression == "['']"        ? QVariant(QVariantList{QString()})
                         : expression == "[null]"      ? QVariant(QVariantList{QVariant::fromValue<QObject *>(nullptr)})
                         : expression == "[null,null]" ? QVariant(QVariantList{QVariant(), QVariant()})
                                                       : QVariant(QVariantMap{});
        nativeGeneric->setProperty("value", value);
        filled("filled-js-value-" + expression);
    }
    evaluate(generic, "text='';value=''");
    nativeGeneric->setProperty("text", "");
    nativeGeneric->setProperty("value", "");
    floating->setProperty("filled", true);
    nativeFloating.setProperty("filled", true);
    filled("filled-explicit-override");
    record("public-text-property", floating->property("text").toString() == nativeFloating.property("text").toString());
    record("public-target-property",
           floating->property("target").isValid() == nativeFloating.property("target").isValid());
    EUI::EIftaLabel nativeIfta;
    record("ifta-fixed-property", nativeIfta.property("fixed").isValid() && nativeIfta.property("fixed").toBool());
    auto *temporary       = new QQuickItem(qobject_cast<QQuickItem *>(scene));
    auto *nativeTemporary = new QWidget(&owner);
    QQmlComponent labelComponent(view.engine());
    labelComponent.setData("import EUI 1.0\nELabel { text: 'Temporary' }", QUrl());
    auto *sourceTemporaryLabel = labelComponent.create();
    if (!sourceTemporaryLabel)
        qFatal("%s", qPrintable(labelComponent.errorString()));
    sourceTemporaryLabel->setProperty("target", QVariant::fromValue<QQuickItem *>(temporary));
    EUI::ELabel nativeTemporaryLabel;
    nativeTemporaryLabel.setTarget(nativeTemporary);
    QSignalSpy sourceTargetChanged(sourceTemporaryLabel, SIGNAL(targetChanged()));
    QSignalSpy nativeTargetChanged(&nativeTemporaryLabel, &EUI::ELabel::targetChanged);
    if (!sourceTargetChanged.isValid())
        qFatal("Source target notification unavailable");
    delete temporary;
    delete nativeTemporary;
    record("target-destroyed-notification",
           sourceTargetChanged.size() == nativeTargetChanged.size() &&
               !sourceTemporaryLabel->property("target").value<QObject *>() && !nativeTemporaryLabel.target(),
           {{"referenceCount", sourceTargetChanged.size()}, {"widgetsCount", nativeTargetChanged.size()}});
    auto *oldTarget        = new QQuickItem(qobject_cast<QQuickItem *>(scene));
    auto *nextTarget       = new QQuickItem(qobject_cast<QQuickItem *>(scene));
    auto *nativeOldTarget  = new QWidget(&owner);
    auto *nativeNextTarget = new QWidget(&owner);
    sourceTemporaryLabel->setProperty("target", QVariant::fromValue<QQuickItem *>(oldTarget));
    nativeTemporaryLabel.setTarget(nativeOldTarget);
    sourceTemporaryLabel->setProperty("target", QVariant::fromValue<QQuickItem *>(nextTarget));
    nativeTemporaryLabel.setTarget(nativeNextTarget);
    sourceTargetChanged.clear();
    nativeTargetChanged.clear();
    delete oldTarget;
    delete nativeOldTarget;
    record("old-target-destroyed-after-retarget",
           sourceTargetChanged.size() == nativeTargetChanged.size() &&
               nativeTemporaryLabel.target() == nativeNextTarget,
           {{"referenceCount", sourceTargetChanged.size()}, {"widgetsCount", nativeTargetChanged.size()}});
    sourceTemporaryLabel->setProperty("target", QVariant::fromValue<QQuickItem *>(nullptr));
    nativeTemporaryLabel.setTarget(nullptr);
    sourceTargetChanged.clear();
    nativeTargetChanged.clear();
    delete nextTarget;
    delete nativeNextTarget;
    record("old-target-destroyed-after-clear",
           sourceTargetChanged.size() == nativeTargetChanged.size(),
           {{"referenceCount", sourceTargetChanged.size()}, {"widgetsCount", nativeTargetChanged.size()}});
    delete sourceTemporaryLabel;
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"dpr", app.devicePixelRatio()},
                                           {"checks", checks},
                                           {"total", checks.size()},
                                           {"failures", failures}})
                     .toJson());
    return failures ? 1 : 0;
}
