#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "ERipple.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("ripple_input imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const QString mode :
         {"click",       "right",    "middle",        "disabled", "target-disabled", "outside",      "drag",
          "drag-return", "diagonal", "short-move",    "child",    "double",          "moved-press",  "reattach",
          "boundary",    "over",     "diagonal-over", "fraction", "fraction-child",  "zero-duration"})
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import EUI 1.0\nimport QtQuick 2.15\n"
                          "Item{width:240;height:160;"
                          "Rectangle{id:box;objectName:'target';x:20;y:20;width:160;height:80;"
                          "Rectangle{objectName:'child';x:10;y:10;width:60;height:40;color:'red'}}"
                          "Rectangle{id:second;objectName:'second';x:180;y:20;width:40;height:80}"
                          "ERipple{objectName:'tested';target:box}}",
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(240, 160);
        view.show();
        auto *tested = root->findChild<QQuickItem *>("tested");
        auto *target = root->findChild<QQuickItem *>("target");
        QSignalSpy reference(tested, SIGNAL(triggered(double, double)));
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(240, 160);
        QWidget nativeTarget(&owner), child(&nativeTarget), second(&owner);
        nativeTarget.setGeometry(20, 20, 160, 80);
        child.setGeometry(10, 10, 60, 40);
        second.setGeometry(180, 20, 40, 80);
        EUI::ERipple ripple(&owner);
        ripple.attach(&nativeTarget);
        QSignalSpy native(&ripple, &EUI::ERipple::triggered);
        owner.show();
        QTest::qWait(20);
        if (mode == "disabled")
        {
            tested->setEnabled(false);
            ripple.setEnabled(false);
        }
        if (mode == "target-disabled")
        {
            target->setEnabled(false);
            nativeTarget.setEnabled(false);
        }
        if (mode == "reattach")
        {
            tested->setProperty("target", QVariant::fromValue(root->findChild<QQuickItem *>("second")));
            ripple.attach(&second);
        }
        const auto button   = mode == "right" ? Qt::RightButton : mode == "middle" ? Qt::MiddleButton : Qt::LeftButton;
        const QPoint start  = mode == "reattach" ? QPoint(190, 40) : QPoint(60, 45);
        QPoint end          = mode == "outside" ? QPoint(220, 140) : start;
        const int threshold = QApplication::startDragDistance();
        if (mode == "drag")
            end += QPoint(threshold * 2, 0);
        if (mode == "short-move")
            end += QPoint(qMax(1, threshold / 2), 0);
        if (mode == "diagonal")
            end += QPoint(threshold * 3 / 4, threshold * 3 / 4);
        if (mode == "boundary")
            end += QPoint(threshold, 0);
        if (mode == "over")
            end += QPoint(threshold + 1, 0);
        if (mode == "diagonal-over")
            end += QPoint(threshold + 1, threshold + 1);
        auto *receiver         = mode == "child" || mode == "fraction-child" ? &child
                                 : mode == "reattach"                        ? &second
                                                                             : &nativeTarget;
        const auto nativePoint = [&](const QPoint &scene) { return receiver->mapFrom(&owner, scene); };
        const auto move        = [&](const QPoint &scene)
        {
            QMouseEvent quickEvent(
                QEvent::MouseMove, scene, scene, view.mapToGlobal(scene), Qt::NoButton, Qt::LeftButton, Qt::NoModifier);
            QApplication::sendEvent(&view, &quickEvent);
            QMouseEvent nativeEvent(QEvent::MouseMove,
                                    nativePoint(scene),
                                    scene,
                                    owner.mapToGlobal(scene),
                                    Qt::NoButton,
                                    Qt::LeftButton,
                                    Qt::NoModifier);
            QApplication::sendEvent(receiver, &nativeEvent);
        };
        if (mode == "zero-duration")
        {
            tested->setProperty("duration", 0);
            ripple.setDuration(0);
            QVariant result;
            QMetaObject::invokeMethod(
                tested, "pulse", Q_RETURN_ARG(QVariant, result), Q_ARG(QVariant, 20.), Q_ARG(QVariant, 20.));
            ripple.pulse(20, 20);
        }
        else if (mode.startsWith("fraction"))
        {
            const QPointF scene = QPointF(start) + QPointF(.25, .5);
            for (auto type : {QEvent::MouseButtonPress, QEvent::MouseButtonRelease})
            {
                const auto buttons = type == QEvent::MouseButtonPress ? Qt::LeftButton : Qt::NoButton;
                QMouseEvent quickEvent(type,
                                       scene,
                                       scene,
                                       QPointF(view.mapToGlobal(QPoint())) + scene,
                                       Qt::LeftButton,
                                       buttons,
                                       Qt::NoModifier);
                QApplication::sendEvent(&view, &quickEvent);
                const QPointF local = scene - QPointF(receiver->mapTo(&owner, QPoint()));
                QMouseEvent nativeEvent(type,
                                        local,
                                        scene,
                                        QPointF(owner.mapToGlobal(QPoint())) + scene,
                                        Qt::LeftButton,
                                        buttons,
                                        Qt::NoModifier);
                QApplication::sendEvent(receiver, &nativeEvent);
            }
        }
        else
        {
            QTest::mousePress(&view, button, Qt::NoModifier, start);
            QTest::mousePress(receiver, button, Qt::NoModifier, nativePoint(start));
            if (mode == "drag-return")
            {
                move(start + QPoint(threshold * 2, 0));
            }
            if (mode == "moved-press")
            {
                move(QPoint(220, 140));
            }
            if (end != start || mode == "drag-return" || mode == "moved-press")
            {
                move(end);
            }
            QTest::mouseRelease(&view, button, Qt::NoModifier, end);
            QTest::mouseRelease(receiver, button, Qt::NoModifier, nativePoint(end));
            if (mode == "double")
            {
                QTest::mouseClick(&view, button, Qt::NoModifier, start);
                QTest::mouseClick(receiver, button, Qt::NoModifier, nativePoint(start));
            }
        }
        const bool positions = reference.isEmpty() || native.isEmpty() ||
                               (qAbs(reference.last()[0].toDouble() - native.last()[0].toDouble()) < .001 &&
                                qAbs(reference.last()[1].toDouble() - native.last()[1].toDouble()) < .001);
        const bool matched =
            reference.size() == native.size() && positions && tested->property("duration").toInt() == ripple.duration();
        failures += !matched;
        samples.append(QJsonObject{
            {"case", mode},
            {"referenceCount", reference.size()},
            {"widgetsCount", native.size()},
            {"referencePoint", reference.isEmpty() ? QJsonArray() : QJsonArray::fromVariantList(reference.last())},
            {"widgetsPoint", native.isEmpty() ? QJsonArray() : QJsonArray::fromVariantList(native.last())},
            {"referenceDuration", tested->property("duration").toInt()},
            {"widgetsDuration", ripple.duration()},
            {"positions", positions},
            {"matched", matched}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write ripple input report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
