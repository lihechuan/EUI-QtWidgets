#include <QDir>
#include <QFile>
#include <QTest>
#include <cmath>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EAnimateOnScroll.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("animate_scroll_state imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:280;"
                      "Item{id:group;objectName:'group';x:250;Item{objectName:'sibling';width:140;height:160}}"
                      "Item{id:clipViewport;objectName:'viewport';x:20;y:20;width:320;height:180;clip:true;"
                      "EAnimateOnScroll{id:tested;objectName:'tested';x:10;y:220;width:160;height:80;"
                      "viewport:clipViewport;enterEffect:'';leaveEffect:''}}}",
                      QUrl());
    auto *root = component.create();
    if (!root)
        qFatal("%s", qPrintable(component.errorString()));
    auto *tested            = root->findChild<QQuickItem *>("tested");
    auto *referenceViewport = root->findChild<QQuickItem *>("viewport");
    QSignalSpy referenceEntered(tested, SIGNAL(entered()));
    QSignalSpy referenceExited(tested, SIGNAL(exited()));
    view.setContent(QUrl(), &component, root);
    view.resize(400, 280);
    view.show();
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(400, 280);
    QWidget viewport(&owner);
    viewport.setGeometry(20, 20, 320, 180);
    QWidget target(&viewport);
    target.setGeometry(10, 220, 160, 80);
    EUI::EAnimateOnScroll animation(&owner);
    QSignalSpy actualEntered(&animation, &EUI::EAnimateOnScroll::entered);
    QSignalSpy actualExited(&animation, &EUI::EAnimateOnScroll::exited);
    animation.setEnterEffect("");
    animation.setLeaveEffect("");
    animation.setViewport(&viewport);
    animation.setTarget(&target);
    owner.show();
    QTest::qWait(60);
    QJsonArray samples;
    int failures      = 0;
    const auto record = [&](const QString &name, bool matched, const QJsonObject &details = {})
    {
        auto entry       = details;
        entry["case"]    = name;
        entry["matched"] = matched;
        samples.append(entry);
        failures += !matched;
    };
    const auto state = [&](const QString &name)
    {
        QTest::qWait(30);
        record(name + "-inside",
               animation.inViewport() == tested->property("inViewport").toBool(),
               {{"reference", tested->property("inViewport").toBool()}, {"widgets", animation.inViewport()}});
        record(name + "-entered",
               referenceEntered.count() == actualEntered.count(),
               {{"reference", referenceEntered.count()}, {"widgets", actualEntered.count()}});
        record(name + "-exited",
               referenceExited.count() == actualExited.count(),
               {{"reference", referenceExited.count()}, {"widgets", actualExited.count()}});
        referenceEntered.clear();
        referenceExited.clear();
        actualEntered.clear();
        actualExited.clear();
    };
    const auto move = [&](const QString &name, QPoint position)
    {
        tested->setPosition(position);
        target.move(position);
        state(name);
    };
    state("initial-outside");
    move("enter", {10, 40});
    move("inside-move", {12, 42});
    move("edge", {10, 180});
    move("partial", {10, 179});
    tested->setEnabled(false);
    animation.setEnabled(false);
    move("disabled-exit", {10, 220});
    move("disabled-enter", {10, 40});
    tested->setEnabled(true);
    animation.setEnabled(true);
    state("enable-inside");
    tested->setVisible(false);
    target.hide();
    state("hide");
    tested->setVisible(true);
    target.show();
    state("show");
    tested->setSize(QSizeF(0, 80));
    target.resize(0, 80);
    state("zero-width");
    tested->setSize(QSizeF(160, 80));
    target.resize(160, 80);
    state("restore-size");
    referenceViewport->setVisible(false);
    viewport.hide();
    state("viewport-hidden");
    referenceViewport->setVisible(true);
    viewport.show();
    state("viewport-shown");
    move("before-once", {10, 220});
    tested->setProperty("once", true);
    animation.setOnce(true);
    move("once-enter-after-played", {10, 40});
    move("once-exit", {10, 220});
    tested->setProperty("once", false);
    animation.setOnce(false);
    move("repeat-enter", {10, 40});
    move("repeat-exit", {10, 220});
    QWidget group(&owner);
    QWidget sibling(&group);
    group.setGeometry(250, 0, 140, 160);
    sibling.setGeometry(group.rect());
    group.show();
    auto *referenceGroup = root->findChild<QQuickItem *>("group");
    tested->setProperty("viewport", QVariant::fromValue(root->findChild<QQuickItem *>("sibling")));
    animation.setViewport(&sibling);
    move("sibling-outside", {10, 40});
    referenceGroup->setX(0);
    group.move(0, 0);
    state("viewport-ancestor-enter");
    referenceGroup->setX(250);
    group.move(250, 0);
    state("viewport-ancestor-exit");
    const auto animate = [&](const QString &name, bool inside)
    {
        QVariant result;
        if (!QMetaObject::invokeMethod(tested, "animate", Q_RETURN_ARG(QVariant, result), Q_ARG(QVariant, inside)))
            qFatal("Cannot invoke animate");
        record(name + "-return", animation.animate(inside) == result.toBool());
        state(name);
    };
    animate("empty-enter", true);
    animate("empty-exit", false);
    tested->setProperty("enterEffect", "missing");
    animation.setEnterEffect("missing");
    animate("invalid-effect", true);
    tested->setProperty("once", true);
    animation.setOnce(true);
    animate("once-manual", true);
    tested->setProperty("once", false);
    animation.setOnce(false);
    tested->setProperty("enterEffect", "fadeIn");
    animation.setEnterEffect("fadeIn");
    const auto options = [&](const QString &name, int duration, qreal distance)
    {
        tested->setProperty("duration", duration);
        tested->setProperty("distance", distance);
        animation.setDuration(duration);
        animation.setDistance(distance);
        record(name + "-duration", animation.duration() == tested->property("duration").toInt());
        const qreal expected = tested->property("distance").toReal();
        record(name + "-distance",
               animation.distance() == expected || (std::isnan(animation.distance()) && std::isnan(expected)));
        animate(name, true);
    };
    options("zero-duration", 0, 24);
    options("negative-duration", -1, 24);
    options("negative-distance", 100, -1);
    options("excessive-distance", 100, 1000001);
    options("nan-distance", 100, qQNaN());
    options("infinite-distance", 100, qInf());
    options("valid-options", 0, 24);
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write animate scroll state report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
