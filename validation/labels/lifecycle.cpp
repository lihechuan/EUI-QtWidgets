#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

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
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    qputenv("QT_QUICK_BACKEND", "software");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData(
        "import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:500;height:350;"
        "property real externalHeight:45;property real externalPadding:7;"
        "EInput{id:external;objectName:'external';x:280;y:80;width:180;height:parent.externalHeight;topPadding:parent."
        "externalPadding;accessibleName:'Original'}"
        "EInput{id:replacement;objectName:'replacement';x:280;y:180;width:180;height:41;topPadding:3}"
        "Component{id:iftaComponent;EIftaLabel{width:200;height:90;text:'Inside';target:external}}"
        "Component{id:floatComponent;EFloatLabel{width:200;height:90;fixed:true;text:'Inside';target:external}}"
        "Component{id:labelComponent;ELabel{text:'Account';target:external}}"
        "property var wrapper:null;property var standalone:null;"
        "function createIfta(){wrapper=iftaComponent.createObject(this)}"
        "function createFloat(){wrapper=floatComponent.createObject(this)}"
        "function createLabel(){standalone=labelComponent.createObject(this)}"
        "}",
        QUrl());
    auto *scene = component.create();
    if (!scene)
        qFatal("%s", qPrintable(component.errorString()));
    view.setContent(QUrl(), &component, scene);
    view.resize(500, 350);
    view.show();
    auto *external = scene->findChild<QQuickItem *>("external");
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(500, 350);
    EUI::EInput nativeExternal(&owner);
    nativeExternal.setAccessibleName("Original");
    nativeExternal.setProperty("topPadding", 7);
    nativeExternal.setMinimumHeight(0);
    nativeExternal.setMaximumHeight(QWIDGETSIZE_MAX);
    nativeExternal.setGeometry(280, 80, 180, 45);
    EUI::EInput nativeReplacement(&owner);
    nativeReplacement.setProperty("topPadding", 3);
    nativeReplacement.setGeometry(280, 180, 180, 41);
    EUI::EFloatLabel *nativeWrapper = nullptr;
    EUI::ELabel *nativeStandalone   = nullptr;
    owner.show();
    QTest::qWait(30);
    nativeExternal.setMinimumHeight(0);
    nativeExternal.setMaximumHeight(QWIDGETSIZE_MAX);
    nativeExternal.resize(nativeExternal.width(), 45);
    QJsonArray samples;
    int failures        = 0;
    const auto snapshot = [&](const QString &name)
    {
        const bool passed = qRound(external->height()) == nativeExternal.height() &&
                            external->property("topPadding").toInt() == nativeExternal.property("topPadding").toInt() &&
                            evaluate(external, "Accessible.name").toString() == nativeExternal.accessibleName() &&
                            nativeExternal.parentWidget() == &owner;
        failures += !passed;
        samples.append(QJsonObject{{"passed", passed},
                                   {"statePassed", passed},
                                   {"widgetsHeight", nativeExternal.height()},
                                   {"widgetsTopPadding", nativeExternal.property("topPadding").toInt()},
                                   {"widgetsAccessibleName", nativeExternal.accessibleName()},
                                   {"widgetsMinimumHeight", nativeExternal.minimumHeight()},
                                   {"widgetsMaximumHeight", nativeExternal.maximumHeight()},
                                   {"case", name},
                                   {"height", external->height()},
                                   {"topPadding", external->property("topPadding").toReal()},
                                   {"implicitHeight", external->implicitHeight()},
                                   {"accessibleName", evaluate(external, "Accessible.name").toString()},
                                   {"parentClass", external->parentItem()->metaObject()->className()}});
    };
    snapshot("external-before");
    evaluate(scene, "createFloat()");
    nativeWrapper = new EUI::EFloatLabel(&owner);
    nativeWrapper->setLabel("Inside");
    nativeWrapper->resize(200, 90);
    nativeWrapper->setFixed(true);
    nativeWrapper->setProperty("target", QVariant::fromValue<QWidget *>(&nativeExternal));
    nativeWrapper->show();
    QTest::qWait(20);
    snapshot("float-fixed-external");
    evaluate(scene, "wrapper.fixed=false");
    nativeWrapper->setFixed(false);
    snapshot("float-unfixed");
    evaluate(scene, "wrapper.destroy();wrapper=null");
    delete nativeWrapper;
    nativeWrapper = nullptr;
    QTest::qWait(20);
    snapshot("float-destroyed");
    evaluate(scene, "createIfta()");
    nativeWrapper = new EUI::EIftaLabel(&owner);
    nativeWrapper->setLabel("Inside");
    nativeWrapper->resize(200, 90);
    nativeWrapper->setProperty("target", QVariant::fromValue<QWidget *>(&nativeExternal));
    nativeWrapper->show();
    QTest::qWait(20);
    snapshot("ifta-fixed-external");

    evaluate(scene, "wrapper.fixed=false");
    nativeWrapper->setFixed(false);
    snapshot("ifta-unfixed-restores-bindings");
    evaluate(scene, "wrapper.fixed=true");
    nativeWrapper->setFixed(true);
    snapshot("ifta-refixed");
    evaluate(scene, "wrapper.target=replacement");
    nativeWrapper->setProperty("target", QVariant::fromValue<QWidget *>(&nativeReplacement));
    snapshot("ifta-retarget-restores-old");
    evaluate(scene, "wrapper.target=external");
    nativeWrapper->setProperty("target", QVariant::fromValue<QWidget *>(&nativeExternal));
    snapshot("ifta-target-again");
    evaluate(scene, "wrapper.destroy();wrapper=null");
    delete nativeWrapper;
    nativeWrapper = nullptr;
    QTest::qWait(20);
    snapshot("ifta-destroyed-restores-external");
    evaluate(scene, "createLabel()");
    nativeStandalone = new EUI::ELabel(&owner);
    nativeStandalone->setText("Account");
    nativeStandalone->setTarget(&nativeExternal);
    snapshot("label-created");
    evaluate(scene, "standalone.destroy();standalone=null");
    delete nativeStandalone;
    nativeStandalone = nullptr;
    QTest::qWait(20);
    snapshot("label-destroyed-name");
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                         {"dpr", app.devicePixelRatio()},
                                         {"samples", samples},
                                         {"total", samples.size()},
                                         {"failures", failures}})
                   .toJson());
    return failures ? 1 : 0;
}
