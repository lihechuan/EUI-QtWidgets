#include <QDir>
#include <QFile>
#include <QTest>
#include <QColor>
#include <QFrame>
#include <QLabel>
#include <QTimer>
#include <QPointer>
#include <QTextEdit>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QJsonObject>
#include <QPushButton>
#include <QApplication>
#include <QQmlProperty>
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlListReference>
#include <QVariantAnimation>
#include <private/qquickanimation_p.h>

#define private public
#include "controls/basic/EBasic.h"
#undef private
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc != 3)
        qFatal("rotating_icon_parity imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQmlEngine engine;
    engine.addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(&engine);
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nERotatingIcon{width:80;height:40}", QUrl());
    QScopedPointer<QObject> reference(component.create());
    if (!reference)
        qFatal("%s", qPrintable(component.errorString()));
    QQmlListReference transforms(reference.data(), "transform");
    auto *rotation = transforms.at(0);
    auto *clock    = reference->findChild<QQuickAbstractAnimation *>();
    if (!clock)
        qFatal("Missing actual QML rotation animation");
    EUI::ERotatingIcon native;
    native.resize(80, 40);
    QJsonArray samples;
    int failures = 0;
    auto record  = [&](const QString &name, const QVariant &expected, const QVariant &actual)
    {
        const bool matched = expected == actual;
        samples.append(QJsonObject{{"case", name},
                                   {"matched", matched},
                                   {"reference", QJsonValue::fromVariant(expected)},
                                   {"widgets", QJsonValue::fromVariant(actual)}});
        failures += !matched;
    };
    auto angle = [&](const QString &name)
    { record(name, qRound64(rotation->property("angle").toDouble() * 1000000), qRound64(native.m_angle * 1000000)); };
    auto running = [&](const QString &name, bool value)
    {
        reference->setProperty("running", value);
        native.setRunning(value);
        if (value)
        {
            clock->pause();
            if (auto *animation = native.findChild<QVariantAnimation *>())
                animation->pause();
        }
        record(name + "-running", reference->property("running"), native.running());
        angle(name + "-angle");
    };
    auto seek = [&](const QString &name, int time)
    {
        clock->setCurrentTime(time);
        if (auto *animation = native.findChild<QVariantAnimation *>())
            animation->setCurrentTime(time);
        angle(name);
    };
    auto duration = [&](const QString &name, int value)
    {
        reference->setProperty("duration", value);
        native.setDuration(value);
        record(name, reference->property("duration"), native.duration());
    };
    record("default-duration", reference->property("duration"), native.duration());
    record("default-running", reference->property("running"), native.running());
    record("default-origin-x", reference->property("originX"), native.origin().x());
    record("default-origin-y", reference->property("originY"), native.origin().y());
    record("default-alignment", true, native.alignment() == Qt::AlignCenter);
    duration("duration-1000", 1000);
    running("start", true);
    seek("quarter", 250);
    running("repeat-start", true);
    seek("half", 500);
    duration("change-active-duration", 2000);
    seek("active-duration-unchanged", 750);
    running("stop", false);
    running("repeat-stop", false);
    running("restart", true);
    seek("restart-duration", 250);
    seek("loop-boundary", 2000);
    seek("second-loop-quarter", 2500);
    running("stop-second-loop", false);
    auto *item = static_cast<QQuickItem *>(reference.data());
    item->setSize(QSizeF(81, 43));
    native.resize(81, 43);
    record("resize-origin-x", reference->property("originX"), native.origin().x());
    record("resize-origin-y", reference->property("originY"), native.origin().y());
    QQmlProperty::write(reference.data(), "originX", -12.5);
    QQmlProperty::write(reference.data(), "originY", 65.25);
    native.setOrigin(QPointF(-12.5, 65.25));
    record("custom-origin-x", reference->property("originX"), native.origin().x());
    record("custom-origin-y", reference->property("originY"), native.origin().y());
    item->setSize(QSizeF(30, 20));
    native.resize(30, 20);
    record("custom-origin-resize-x", reference->property("originX"), native.origin().x());
    record("custom-origin-resize-y", reference->property("originY"), native.origin().y());
    for (int value : {0, -1, -100, 1, 17, 2147483647})
    {
        duration(QString("raw-duration-%1").arg(value), value);
        running(QString("start-duration-%1").arg(value), true);
        seek(QString("effective-duration-%1").arg(value), value <= 1 ? 2 : 1);
        running(QString("stop-duration-%1").arg(value), false);
    }
    reference->setProperty("duration", 500);
    native.setDuration(500);
    reference->setProperty("running", true);
    native.setRunning(true);
    QTest::qWait(80);
    record("real-time-progress", true, native.m_angle > 0 && rotation->property("angle").toDouble() > 0);
    reference->setProperty("running", false);
    native.setRunning(false);
    running("real-time-restart", true);
    running("real-time-stop", false);
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rotating icon report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
