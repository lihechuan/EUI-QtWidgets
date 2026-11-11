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

#include "EButton.h"
#include "ETextButton.h"
#include "EFloatButton.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", "C:/Windows/Fonts");
    qputenv("QT_FONT_DPI", "96");
    QApplication app(argc, argv);
    QApplication::setDoubleClickInterval(1);
    EUI::ETheme::instance()->apply();
    const bool referenceBackend = QString::fromLocal8Bit(argv[3]) == "reference";
    QJsonArray samples;
    for (const QString kind : {"EButton", "ETextButton", "EFloatButton"})
        for (const QString name : {"click", "click-twice", "edge", "outside", "right", "double", "space", "return", "enter",
                                   "checkable-click", "checkable-twice", "disabled", "loading", "loading-space", "loading-return",
                                   "press-outside", "press-move-outside-in", "press-loading-release", "press-disable-release",
                                   "loading-press-unload-release", "key-loading-release", "loading-key-unload-release", "autofocus"})
        {
            const bool initiallyLoading = name == "loading" || name.startsWith("loading-");
            const bool autofocus = name == "autofocus";
            const bool checkable = name.startsWith("checkable-");
            const bool disabled = name == "disabled";
            QJsonArray events;
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{id:scene;width:320;height:150;focus:true;"
                              "property var events:[];property alias control:control;"+kind.toUtf8()+
                              "{id:control;objectName:'reference';x:20;y:20;width:160;height:48;text:'Action';"
                              "loading:"+QByteArray(initiallyLoading ? "true":"false")+";enabled:"+
                              QByteArray(disabled ? "false":"true")+";checkable:"+QByteArray(checkable ? "true":"false")+
                              ";autofocus:"+QByteArray(autofocus ? "true":"false")+
                              ";onPressed:scene.events.push(['pressed']);onReleased:scene.events.push(['released']);"
                              "onCanceled:scene.events.push(['canceled']);onClicked:scene.events.push(['clicked',checked]);"
                              "onCheckedChanged:scene.events.push(['checked',checked])}}",QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s",qPrintable(component.errorString()));
            view.setContent(QUrl(),&component,root);
            view.resize(320,150);
            const auto evaluate = [&](const QString &code)
            {
                QQmlExpression expression(qmlContext(root),root,code);
                const auto value = expression.evaluate();
                if (expression.hasError())
                    qFatal("%s",qPrintable(expression.error().toString()));
                return value.userType()==qMetaTypeId<QJSValue>() ? value.value<QJSValue>().toVariant() : value;
            };
            QWidget owner;
            owner.setFocusPolicy(Qt::StrongFocus);
            owner.resize(320,150);
            auto *button = kind=="EButton" ? new EUI::EButton("Action",&owner)
                           : kind=="ETextButton" ? static_cast<EUI::EButton *>(new EUI::ETextButton("Action",&owner))
                                                    : new EUI::EFloatButton(&owner);
            button->setText("Action");
            button->setGeometry(20,20,160,48);
            button->setEnabled(!disabled);
            button->setCheckable(checkable);
            button->setLoading(initiallyLoading);
            button->setProperty("autofocus",autofocus);
            QObject::connect(button,&QAbstractButton::pressed,&owner,[&]{events.append(QJsonArray{"pressed"});});
            QObject::connect(button,&QAbstractButton::released,&owner,[&]{events.append(QJsonArray{"released"});});
            QObject::connect(button,&QAbstractButton::clicked,&owner,[&](bool checked){events.append(QJsonArray{"clicked",checked});});
            QObject::connect(button,&QAbstractButton::toggled,&owner,[&](bool checked){events.append(QJsonArray{"checked",checked});});
            QObject::connect(button,&EUI::EButton::canceled,&owner,[&]{events.append(QJsonArray{"canceled"});});
            if (referenceBackend)
            {
                view.show();
                view.requestActivate();
            }
            else
            {
                owner.show();
                owner.activateWindow();
                owner.setFocus();
            }
            QApplication::processEvents();
            QTest::qWait(5);
            QWindow *window = referenceBackend ? static_cast<QWindow *>(&view) : owner.windowHandle();
            QTest::mouseMove(window,QPoint(300,130));
            const auto setLoading = [&](bool value)
            {
                if (referenceBackend)
                    evaluate(QString("control.loading=")+(value?"true":"false"));
                else
                    button->setLoading(value);
                QApplication::processEvents();
            };
            const QPoint point = name=="edge" ? QPoint(179,43) : name=="outside" ? QPoint(190,43) : QPoint(75,43);
            const bool key = name=="space" || name=="return" || name=="enter" || name=="loading-space" ||
                              name=="loading-return" || name=="key-loading-release" || name=="loading-key-unload-release";
            if (autofocus)
                QTest::qWait(5);
            else if (key)
            {
                if (referenceBackend)
                    evaluate("control.forceActiveFocus()");
                else
                    button->setFocus();
                QApplication::processEvents();
                const auto code = name.contains("return") ? Qt::Key_Return : name=="enter" ? Qt::Key_Enter : Qt::Key_Space;
                QTest::keyPress(window,code);
                if (name=="key-loading-release")
                    setLoading(true);
                if (name=="loading-key-unload-release")
                    setLoading(false);
                QTest::keyRelease(window,code);
            }
            else if (name=="double")
                QTest::mouseDClick(window,Qt::LeftButton,Qt::NoModifier,point);
            else if (name.startsWith("press-") || name=="loading-press-unload-release")
            {
                QTest::mousePress(window,Qt::LeftButton,Qt::NoModifier,point);
                if (name=="press-loading-release")
                    setLoading(true);
                if (name=="loading-press-unload-release")
                    setLoading(false);
                if (name=="press-disable-release")
                {
                    if (referenceBackend)
                        evaluate("control.enabled=false");
                    else
                        button->setEnabled(false);
                }
                if (name=="press-outside" || name=="press-move-outside-in")
                    QTest::mouseMove(window,QPoint(300,130));
                if (name=="press-move-outside-in")
                    QTest::mouseMove(window,point);
                QTest::mouseRelease(window,Qt::LeftButton,Qt::NoModifier,name=="press-outside"?QPoint(300,130):point);
            }
            else
                for (int count=0;count<(name.endsWith("twice")?2:1);++count)
                    QTest::mouseClick(window,name=="right"?Qt::RightButton:Qt::LeftButton,Qt::NoModifier,point);
            QApplication::processEvents();
            QJsonObject state;
            if (referenceBackend)
                state=QJsonValue::fromVariant(evaluate("({events:scene.events,checked:control.checked,down:control.down,loading:control.loading,enabled:control.enabled,focus:control.activeFocus})")).toObject();
            else
                state={{"events",events},{"checked",button->isChecked()},{"down",button->isDown()},{"loading",button->loading()},
                       {"enabled",button->isEnabled()},{"focus",button->hasFocus()}};
            if (!key && !autofocus)
                state.remove("focus");
            samples.append(QJsonObject{{"case",kind+'/'+name},{"state",state}});
        }
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write input report");
    report.write(QJsonDocument(QJsonObject{{"total",samples.size()},{"samples",samples}}).toJson());
}
