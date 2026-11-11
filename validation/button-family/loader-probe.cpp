#include <QDir>
#include <QFile>
#include <QTest>
#include <QJSValue>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

int main(int argc,char **argv)
{
    qputenv("QT_QPA_PLATFORM","offscreen");
    qputenv("QT_QUICK_BACKEND","software");
    qputenv("QT_QUICK_CONTROLS_STYLE","Basic");
    qputenv("QT_QPA_FONTDIR","C:/Windows/Fonts");
    qputenv("QT_FONT_DPI","96");
    QApplication app(argc,argv);
    QJsonArray samples;
    for(const QString mode:{"initial","sync","deferred0","deferred40","onCompleted0","onCompleted40"})
    {
        QQuickView view;
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        QByteArray code="import EUI 1.0\nimport QtQuick 2.15\nRectangle{id:scene;width:360;height:180;property alias control:control;";
        if(mode.startsWith("onCompleted"))
            code+="Component.onCompleted:timer.start();Timer{id:timer;interval:"+QByteArray(mode.endsWith("40")?"40":"0")+";onTriggered:{control.iconSource=EIcons.CHECK;control.leftIcon=true}}";
        code+="EButton{id:control;objectName:'control';x:50;y:50;text:'Action'";
        if(mode=="initial")code+=";iconSource:EIcons.CHECK;leftIcon:true";
        code+="}}";
        component.setData(code,QUrl());
        auto *root=component.create();
        if(!root)qFatal("%s",qPrintable(component.errorString()));
        view.setContent(QUrl(),&component,root);
        auto evaluate=[&](const QString &code)
        {
            QQmlExpression e(qmlContext(root),root,code);const auto result=e.evaluate();
            if(e.hasError())qFatal("%s",qPrintable(e.error().toString()));
            return result.userType()==qMetaTypeId<QJSValue>()?result.value<QJSValue>().toVariant():result;
        };
        auto snapshot=[&](const QString &stage)
        {
            samples.append(QJsonObject{{"case",mode+"/"+stage},{"state",QJsonValue::fromVariant(evaluate("({implicitWidth:control.implicitWidth,contentWidth:control.contentItem.implicitWidth,left:control.leftIcon,source:control.iconSource})"))}});
        };
        if(mode=="sync")evaluate("control.iconSource=EIcons.CHECK;control.leftIcon=true");
        snapshot("created");
        view.show();QApplication::processEvents();
        if(mode=="deferred0")evaluate("control.iconSource=EIcons.CHECK;control.leftIcon=true");
        snapshot("shown0");
        QTest::qWait(40);
        if(mode=="deferred40")evaluate("control.iconSource=EIcons.CHECK;control.leftIcon=true");
        snapshot("shown40");
        QTest::qWait(40);snapshot("shown80");
    }
    QDir out(QString::fromLocal8Bit(argv[2]));QDir().mkpath(out.absolutePath());QFile f(out.filePath("report.json"));
    if(!f.open(QIODevice::WriteOnly))qFatal("Cannot write report");
    f.write(QJsonDocument(QJsonObject{{"total",samples.size()},{"samples",samples}}).toJson());
}
