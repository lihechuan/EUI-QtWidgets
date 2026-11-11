#include <QFile>
#include <QTest>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "ETour.h"
#include "EButton.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc < 4)
        qFatal("tour_focus_restore imports backend report");
    EUI::ETheme::instance()->apply();
    const auto backend = QString::fromLocal8Bit(argv[2]);
    bool initial = false;
    bool opened = false;
    bool restored = false;
    bool visible = false;
    QString after;
    if (backend == "reference")
    {
        QQuickView view;
        view.setOpacity(0);
        view.setFlag(Qt::Tool);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:800;height:600;"
                          "EButton{id:target;objectName:'target';x:320;y:200;width:120;height:32;text:'Action'}"
                          "ETour{objectName:'tour';steps:[{target:target,title:'First',description:'Description'}]}}",
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(800, 600);
        view.show();
        view.requestActivate();
        QTest::qWait(40);
        auto *target = root->findChild<QQuickItem *>("target");
        auto *tour = root->findChild<QObject *>("tour");
        target->forceActiveFocus(Qt::OtherFocusReason);
        initial = target->hasActiveFocus();
        QQmlExpression start(qmlContext(tour), tour, "start()");
        start.evaluate();
        QTest::qWait(220);
        opened = tour->property("visible").toBool() && view.activeFocusItem();
        QTest::keyClick(&view, Qt::Key_Escape);
        QTest::qWait(120);
        restored = target->hasActiveFocus();
        visible = tour->property("visible").toBool();
        after = view.activeFocusItem() ? view.activeFocusItem()->objectName() : QString();
    }
    else if (backend == "widgets")
    {
        QWidget owner;
        owner.setAttribute(Qt::WA_ShowWithoutActivating);
        owner.setWindowFlag(Qt::Tool);
        owner.setWindowFlag(Qt::WindowDoesNotAcceptFocus);
        owner.setWindowOpacity(0);
        owner.resize(800, 600);
        EUI::EButton target("Action", &owner);
        target.setObjectName("target");
        target.setGeometry(320, 200, 120, 32);
        EUI::ETour tour(&owner);
        tour.setSteps({QVariantMap{{"target", QVariant::fromValue<QObject *>(&target)},
                                  {"title", "First"}, {"description", "Description"}}});
        owner.show();
        QApplication::setActiveWindow(&owner);
        QTest::qWait(40);
        target.setFocus(Qt::OtherFocusReason);
        initial = target.hasFocus();
        tour.start();
        QTest::qWait(220);
        opened = tour.isVisible() && tour.hasFocus();
        QTest::keyClick(owner.windowHandle(), Qt::Key_Escape);
        QTest::qWait(120);
        restored = target.hasFocus();
        visible = tour.isVisible();
        after = owner.focusWidget() ? owner.focusWidget()->objectName() : QString();
    }
    else
        qFatal("Unknown backend");
    QFile report(QString::fromLocal8Bit(argv[3]));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write focus report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()}, {"backend", backend},
                                          {"initial", initial}, {"opened", opened}, {"restored", restored},
                                          {"visible", visible}, {"after", after}}).toJson());
    return initial && opened && !visible ? 0 : 1;
}
