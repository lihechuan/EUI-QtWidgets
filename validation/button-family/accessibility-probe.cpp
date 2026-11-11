#include <QDir>
#include <QFile>
#include <QTest>
#include <QAccessible>
#include <QSignalSpy>
#include <QMetaProperty>
#include <qpa/qplatformintegration.h>
#include <private/qguiapplication_p.h>
#include <qpa/qplatformaccessibility.h>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QPushButton>
#include <QQmlComponent>

class MetaButtonProbe : public QPushButton
{
    Q_OBJECT
    Q_PROPERTY(bool checkable READ isCheckable WRITE setCheckable)

public:
    MetaButtonProbe() : QPushButton("Action") { QAbstractButton::setCheckable(true); }
    bool isCheckable() const { return m_checkable; }
    void setCheckable(bool value) { m_checkable=value; }

private:
    bool m_checkable=false;
};

QJsonObject snapshot(QObject *object)
{
    auto *iface=QAccessible::queryAccessibleInterface(object);
    if(!iface)qFatal("Accessible iface not available");
    const auto state=iface->state();
    QJsonArray actions;
    if(auto *action=iface->actionInterface())
        for(const auto &name:action->actionNames())actions.append(name);
    return {{"role",int(iface->role())},{"name",iface->text(QAccessible::Name)},
            {"checked",bool(state.checked)},{"checkable",bool(state.checkable)},{"pressed",bool(state.pressed)},
            {"disabled",bool(state.disabled)},{"focusable",bool(state.focusable)},{"actions",actions}};
}

int main(int argc,char **argv)
{
    qputenv("QT_QPA_PLATFORM","offscreen");qputenv("QT_QUICK_CONTROLS_STYLE","Basic");
    QApplication app(argc,argv);
    QJsonArray samples;
    auto *platform = QGuiApplicationPrivate::platformIntegration()->accessibility();
    for(bool active:{false,true})
     for(bool enabled:{false,true})
      for(bool pressed:{false,true})
      for(const QString action:{"None","Press","Toggle"})
       for(bool checked:{false,true})
        for(bool checkable:{false,true})
        {
            platform->setActive(active);
            QQuickView view;view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));QQmlComponent component(view.engine());
            component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{width:200;height:80;property alias control:control;EButton{id:control;x:10;y:10;width:160;height:32;objectName:'control';text:'Action';checkable:"+QByteArray(checkable?"true":"false")+";checked:"+QByteArray(checked?"true":"false")+"}}",QUrl());
            auto *root=component.create();if(!root)qFatal("%s",qPrintable(component.errorString()));
            view.setContent(QUrl(),&component,root);
            auto *reference=root->findChild<QObject *>("control");
            reference->setProperty("enabled",enabled);
            view.show();QTest::qWait(1);
            if(pressed)QTest::mousePress(&view,Qt::LeftButton,Qt::NoModifier,QPoint(40,25));
            MetaButtonProbe widget;widget.setCheckable(checkable);widget.QAbstractButton::setChecked(checked);
            const auto checkedProperty = reference->metaObject()->property(reference->metaObject()->indexOfProperty("checked"));
            QSignalSpy checkedSpy(reference,checkedProperty.notifySignal());
            QSignalSpy clickedSpy(reference,SIGNAL(clicked()));
            const auto before=snapshot(reference);
            if(action!="None")QAccessible::queryAccessibleInterface(reference)->actionInterface()->doAction(action);
            const auto after=snapshot(reference);
            platform->setActive(false);
            if(pressed)QTest::mouseRelease(&view,Qt::LeftButton,Qt::NoModifier,QPoint(40,25));
            reference->setProperty("checked",!reference->property("checked").toBool());
            reference->setProperty("checkable",!checkable);
            const auto deactivated=snapshot(reference);
            samples.append(QJsonObject{{"enabled",enabled},{"pressed",pressed},{"deactivated",deactivated},{"active",active},{"action",action},{"checkedNotifications",checkedSpy.size()},{"clicked",clickedSpy.size()},
                                       {"afterChecked",reference->property("checked").toBool()},{"afterCheckable",reference->property("checkable").toBool()},{"before",before},
                                       {"checked",checked},{"checkable",checkable},{"sourceProperty",reference->property("checkable").toBool()},
                                       {"widgetProperty",widget.property("checkable").toBool()},{"reference",after},{"widgets",snapshot(&widget)}});
        }
    QDir out(QString::fromLocal8Bit(argv[2]));QDir().mkpath(out.absolutePath());QFile f(out.filePath("report.json"));if(!f.open(QIODevice::WriteOnly))qFatal("Cannot write report");
    f.write(QJsonDocument(QJsonObject{{"active",QAccessible::isActive()},{"total",samples.size()},{"samples",samples}}).toJson());
}

#include "accessibility-probe.moc"
