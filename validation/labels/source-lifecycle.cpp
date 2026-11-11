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
    QApplication app(argc, argv);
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
    QJsonArray samples;
    const auto snapshot = [&](const QString &name)
    {
        samples.append(QJsonObject{{"case", name},
                                   {"height", external->height()},
                                   {"topPadding", external->property("topPadding").toReal()},
                                   {"implicitHeight", external->implicitHeight()},
                                   {"accessibleName", evaluate(external, "Accessible.name").toString()},
                                   {"parentClass", external->parentItem()->metaObject()->className()}});
    };
    snapshot("external-before");
    evaluate(scene, "createFloat()");
    QTest::qWait(20);
    snapshot("float-fixed-external");
    evaluate(scene, "wrapper.fixed=false");
    snapshot("float-unfixed");
    evaluate(scene, "wrapper.destroy();wrapper=null");
    QTest::qWait(20);
    snapshot("float-destroyed");
    evaluate(scene, "createIfta()");
    QTest::qWait(20);
    snapshot("ifta-fixed-external");
    evaluate(scene, "externalHeight=63;externalPadding=9");
    snapshot("ifta-underlying-binding-changed");
    evaluate(scene, "wrapper.fixed=false");
    snapshot("ifta-unfixed-restores-bindings");
    evaluate(scene, "wrapper.fixed=true");
    snapshot("ifta-refixed");
    evaluate(scene, "wrapper.target=replacement");
    snapshot("ifta-retarget-restores-old");
    evaluate(scene, "wrapper.target=external");
    snapshot("ifta-target-again");
    evaluate(scene, "wrapper.destroy();wrapper=null");
    QTest::qWait(20);
    snapshot("ifta-destroyed-restores-external");
    evaluate(scene, "createLabel()");
    snapshot("label-created");
    evaluate(scene, "standalone.destroy();standalone=null");
    QTest::qWait(20);
    snapshot("label-destroyed-name");
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()}, {"samples", samples}}).toJson());
}
