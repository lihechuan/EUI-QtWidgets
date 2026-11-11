#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EBorderBeam.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("border_beam_state imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{width:320;height:200;"
                      "EBorderBeam{objectName:'tested';x:40;y:40;width:160;height:80;running:false;duration:2}}",
                      QUrl());
    auto *root = component.create();
    if (!root)
        qFatal("%s", qPrintable(component.errorString()));
    view.setContent(QUrl(), &component, root);
    view.resize(320, 200);
    view.show();
    auto *tested = root->findChild<QQuickItem *>("tested");
    auto *canvas = root->findChild<QQuickItem *>("borderBeamCanvas");
    if (!tested || !canvas)
        qFatal("Missing border beam reference");
    QObject *animation = nullptr;
    for (auto *child : root->findChildren<QObject *>())
        if (child->inherits("QQuickNumberAnimation"))
            animation = child;
    if (!animation)
        qFatal("Missing border beam animation");
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(320, 200);
    EUI::EBorderBeam beam(&owner);
    beam.setGeometry(40, 40, 160, 80);
    beam.setRunning(false);
    beam.setDuration(2);
    owner.show();
    QTest::qWait(50);
    QJsonArray samples;
    int failures      = 0;
    const auto record = [&](const QString &name, bool matched, const QJsonObject &details = {})
    {
        QJsonObject entry = details;
        entry["case"]     = name;
        entry["matched"]  = matched;
        failures += !matched;
        samples.append(entry);
    };
    const auto phase = [&](const QString &name)
    {
        const qreal expected = canvas->property("phase").toReal();
        const qreal actual   = beam.phase();
        record(name,
               qAbs(expected - actual) <= .025,
               {{"referencePhase", expected},
                {"widgetsPhase", actual},
                {"referenceRunning", animation->property("running").toBool()}});
    };
    const auto setRunning = [&](bool running)
    {
        tested->setProperty("running", running);
        beam.setRunning(running);
    };
    const auto stationary = [&](const QString &name)
    {
        const qreal expected = canvas->property("phase").toReal(), actual = beam.phase();
        QTest::qWait(50);
        record(name, expected == canvas->property("phase").toReal() && actual == beam.phase());
    };
    phase("initial");
    setRunning(true);
    phase("start");
    QTest::qWait(150);
    phase("advance");
    record("advances", canvas->property("phase").toReal() > .02 && beam.phase() > .02);
    setRunning(false);
    phase("stop");
    stationary("stopped");
    setRunning(true);
    phase("restart");
    QTest::qWait(80);
    phase("restart-advance");
    tested->setVisible(false);
    beam.hide();
    stationary("hidden");
    tested->setVisible(true);
    beam.show();
    phase("shown");
    QTest::qWait(80);
    phase("shown-advance");
    tested->setEnabled(false);
    beam.setEnabled(false);
    stationary("disabled");
    tested->setEnabled(true);
    beam.setEnabled(true);
    phase("enabled");
    QTest::qWait(80);
    phase("enabled-advance");
    tested->setProperty("reducedMotion", true);
    beam.setReducedMotion(true);
    stationary("reduced-motion");
    tested->setProperty("reducedMotion", false);
    beam.setReducedMotion(false);
    phase("motion-enabled");
    QTest::qWait(80);
    tested->setWidth(0);
    beam.resize(0, 80);
    stationary("zero-width");
    tested->setWidth(160);
    beam.resize(160, 80);
    phase("positive-width");
    QTest::qWait(80);
    phase("positive-width-advance");
    setRunning(false);
    const auto numeric =
        [&](const QString &name, const char *property, const char *effective, qreal value, qreal actual)
    {
        tested->setProperty(property, value);
        const qreal expected = tested->property(effective).toReal();
        record(name, expected == actual, {{"reference", expected}, {"widgets", actual}});
    };
    for (int value : {-10, 1, 64, 100})
    {
        beam.setCount(value);
        numeric("count-" + QString::number(value), "count", "beamCount", value, beam.count());
    }
    for (qreal value : {-1., 0., 33.5, qQNaN(), qInf()})
    {
        beam.setSize(value);
        numeric("size-" + QString::number(value), "size", "beamSize", value, beam.beamSize());
        beam.setLineWidth(value);
        numeric("stroke-" + QString::number(value), "lineWidth", "strokeWidth", value, beam.lineWidth());
        beam.setOutset(value);
        numeric("outset-" + QString::number(value), "outset", "expansion", value, beam.outset());
    }
    for (qreal value : {-1., 0., .01, 2.1235, qQNaN(), qInf()})
    {
        tested->setProperty("duration", value);
        beam.setDuration(value);
        const int expected = animation->property("duration").toInt();
        const int actual   = int(beam.duration() * 1000);
        record(
            "duration-" + QString::number(value), expected == actual, {{"reference", expected}, {"widgets", actual}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write border beam state report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
