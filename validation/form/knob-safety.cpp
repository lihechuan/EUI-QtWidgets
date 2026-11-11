#include <QDir>
#include <QFile>
#include <QKeyEvent>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "EKnob.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("knob_safety output case");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    const auto mode = QString::fromLocal8Bit(argv[2]);
    auto *knob      = new EUI::EKnob;
    knob->setAttribute(Qt::WA_DontShowOnScreen);
    QPointer<EUI::EKnob> safe(knob);
    int moved = 0;
    QObject::connect(knob, &EUI::EKnob::numberMoved, knob, [&](double) { ++moved; });
    bool matched = false;
    if (mode == "number-delete" || mode == "native-delete")
    {
        if (mode == "number-delete")
            QObject::connect(knob, &EUI::EKnob::numberValueChanged, knob, [&] { delete knob; });
        else
        {
            knob->setNumberRange(0, 1);
            QObject::connect(knob, &QDial::valueChanged, knob, [&] { delete knob; });
        }
        knob->setNumberValue(mode == "number-delete" ? 10 : .5);
        matched = !safe;
    }
    if (mode == "range-delete")
    {
        QObject::connect(knob, &QDial::rangeChanged, knob, [&] { delete knob; });
        knob->setNumberRange(0, 1);
        matched = !safe;
    }
    if (mode == "step-delete")
    {
        QObject::connect(knob, &QDial::rangeChanged, knob, [&] { delete knob; });
        knob->setNumberStep(.1);
        matched = !safe;
    }
    if (mode == "key-delete" || mode == "moved-delete" || mode == "number-moved-delete")
    {
        if (mode == "key-delete")
            QObject::connect(knob, &EUI::EKnob::numberValueChanged, knob, [&] { delete knob; });
        if (mode == "moved-delete")
            QObject::connect(knob, &EUI::EKnob::moved, knob, [&] { delete knob; });
        if (mode == "number-moved-delete")
            QObject::connect(knob, &EUI::EKnob::numberMoved, knob, [&] { delete knob; });
        QKeyEvent key(QEvent::KeyPress, Qt::Key_Right, Qt::NoModifier);
        QApplication::sendEvent(knob, &key);
        matched = !safe;
    }
    if (mode == "native-reentry")
    {
        knob->setNumberRange(0, 1);
        bool once = true;
        QObject::connect(knob,
                         &QDial::valueChanged,
                         knob,
                         [&]
                         {
                             if (once)
                             {
                                 once = false;
                                 knob->setNumberValue(.75);
                             }
                         });
        QList<double> values;
        QObject::connect(knob, &EUI::EKnob::numberValueChanged, knob, [&](double value) { values.append(value); });
        knob->setNumberValue(.25);
        matched = knob->numberValue() == .75 && values == QList<double>{.75};
    }
    if (mode == "range-deferred")
    {
        QObject::connect(knob, &QDial::rangeChanged, knob, &QObject::deleteLater);
        knob->setNumberRange(0, 1);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = !safe;
    }
    if (mode == "range-reentry")
    {
        QObject::connect(knob, &QDial::rangeChanged, knob, [&] { knob->setNumberValue(.75); });
        knob->setNumberRange(0, 1);
        matched = knob->numberValue() == .75;
    }
    if (mode == "normal")
    {
        knob->setNumberRange(-1, 1);
        knob->setNumberStep(.25);
        knob->setNumberValue(.25);
        QKeyEvent key(QEvent::KeyPress, Qt::Key_Right, Qt::NoModifier);
        QApplication::sendEvent(knob, &key);
        matched = knob->numberValue() == .5 && moved == 1;
    }
    delete safe.data();
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write knob safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"total", 1}, {"failures", matched ? 0 : 1}}).toJson());
    return matched ? 0 : 1;
}
