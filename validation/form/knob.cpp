#include <QDir>
#include <QFile>
#include <QTest>
#include <QKeyEvent>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "EKnob.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("knob_parity imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    const QStringList cases{"default",        "fraction",
                            "fraction-step",  "reverse-range",
                            "equal-range",    "negative-range",
                            "clamp-low",      "clamp-high",
                            "right",          "up",
                            "left",           "down",
                            "home",           "end",
                            "repeat-end",     "step-snap",
                            "half-round",     "disabled",
                            "readonly",       "wheel-up",
                            "wheel-down",     "mouse-left",
                            "mouse-top",      "mouse-right",
                            "mouse-low-left", "mouse-low-right",
                            "drag",           "small-step",
                            "legacy-step"};
    for (const auto &name : cases)
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData(
            "import EUI 1.0\nimport QtQuick 2.15\nItem{width:200;height:160;property alias knob:k;"
            "property var "
            "trace:[];EKnob{id:k;x:20;y:20;onMoved:function(value){parent.trace=parent.trace.concat([value])}}}",
            QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.show();
        const auto evaluate = [&](const QString &script)
        {
            QQmlExpression expression(qmlContext(root), root, script);
            const auto result = expression.evaluate();
            if (expression.hasError())
                qFatal("%s", qPrintable(expression.error().toString()));
            return result;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        EUI::EKnob knob(&owner);
        knob.resize(120, 120);
        owner.resize(200, 160);
        owner.show();
        knob.show();
        QJsonArray trace;
        QObject::connect(&knob, &EUI::EKnob::numberMoved, &owner, [&](double value) { trace.append(value); });
        const auto number   = [](double value) { return QString::number(value, 'g', 17); };
        const auto setValue = [&](double value)
        {
            evaluate("knob.value=" + number(value));
            knob.setNumberValue(value);
        };
        const auto setRange = [&](double from, double to)
        {
            evaluate("knob.from=" + number(from) + ";knob.to=" + number(to));
            knob.setNumberRange(from, to);
        };
        const auto setStep = [&](double step)
        {
            evaluate("knob.stepSize=" + number(step));
            knob.setNumberStep(step);
        };
        const auto key = [&](Qt::Key code)
        {
            QKeyEvent event(QEvent::KeyPress, code, Qt::NoModifier);
            QApplication::sendEvent(&knob, &event);
            auto *quick = qvariant_cast<QQuickItem *>(evaluate("knob"));
            QKeyEvent quickEvent(QEvent::KeyPress, code, Qt::NoModifier);
            QApplication::sendEvent(quick, &quickEvent);
        };
        if (name != "default" && name != "fraction")
            setValue(40);
        if (name == "fraction")
            setValue(.25);
        if (name == "fraction-step")
        {
            setStep(.25);
            setValue(.25);
            key(Qt::Key_Right);
        }
        if (name == "reverse-range")
        {
            setRange(10, -10);
            key(Qt::Key_End);
        }
        if (name == "equal-range")
        {
            setRange(7, 7);
            key(Qt::Key_Right);
        }
        if (name == "negative-range")
        {
            setRange(-5, -1);
            key(Qt::Key_Left);
        }
        if (name == "clamp-low")
            setValue(-50);
        if (name == "clamp-high")
            setValue(150);
        if (name == "right")
            key(Qt::Key_Right);
        if (name == "up")
            key(Qt::Key_Up);
        if (name == "left")
            key(Qt::Key_Left);
        if (name == "down")
            key(Qt::Key_Down);
        if (name == "home")
            key(Qt::Key_Home);
        if (name == "end" || name == "repeat-end")
        {
            key(Qt::Key_End);
            if (name == "repeat-end")
                key(Qt::Key_End);
        }
        if (name == "step-snap")
        {
            setRange(-2, 3);
            setStep(.3);
            setValue(.2);
            key(Qt::Key_Right);
        }
        if (name == "half-round")
        {
            setStep(2);
            setValue(1);
            key(Qt::Key_Right);
        }
        if (name == "disabled")
        {
            knob.setEnabled(false);
            evaluate("knob.enabled=false");
            key(Qt::Key_Right);
        }
        if (name == "readonly")
        {
            knob.setReadOnly(true);
            evaluate("knob.readOnly=true");
            key(Qt::Key_Right);
        }
        if (name.startsWith("wheel"))
        {
            const QPoint delta(0, name == "wheel-up" ? 120 : -120);
            QWheelEvent event(QPointF(60, 60),
                              QPointF(60, 60),
                              QPoint(),
                              delta,
                              Qt::NoButton,
                              Qt::NoModifier,
                              Qt::NoScrollPhase,
                              false);
            QApplication::sendEvent(&knob, &event);
            QWheelEvent quickEvent(QPointF(80, 80),
                                   QPointF(80, 80),
                                   QPoint(),
                                   delta,
                                   Qt::NoButton,
                                   Qt::NoModifier,
                                   Qt::NoScrollPhase,
                                   false);
            QApplication::sendEvent(&view, &quickEvent);
        }
        if (name.startsWith("mouse") || name == "drag")
        {
            QPoint position = name == "mouse-left"        ? QPoint(5, 60)
                              : name == "mouse-top"       ? QPoint(60, 5)
                              : name == "mouse-low-left"  ? QPoint(50, 110)
                              : name == "mouse-low-right" ? QPoint(70, 110)
                                                          : QPoint(115, 60);
            QMouseEvent press(
                QEvent::MouseButtonPress, QPointF(position), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
            QApplication::sendEvent(&knob, &press);
            QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, position + QPoint(20, 20));
            if (name == "drag")
            {
                position = QPoint(60, 5);
                QMouseEvent move(QEvent::MouseMove, QPointF(position), Qt::NoButton, Qt::LeftButton, Qt::NoModifier);
                QApplication::sendEvent(&knob, &move);
                QTest::mouseMove(&view, position + QPoint(20, 20), 5);
            }
            QMouseEvent release(
                QEvent::MouseButtonRelease, QPointF(position), Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
            QApplication::sendEvent(&knob, &release);
            QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, position + QPoint(20, 20));
        }
        if (name == "legacy-step")
        {
            knob.setSingleStep(3);
            evaluate("knob.stepSize=3");
            setValue(.25);
            key(Qt::Key_Right);
        }
        if (name == "small-step")
        {
            setRange(-.01, .01);
            setStep(.0001);
            setValue(.0002);
            key(Qt::Key_Right);
        }
        QTest::qWait(10);
        const double referenceValue = evaluate("knob.effectiveValue").toDouble();
        const auto referenceTrace =
            QJsonDocument::fromJson(evaluate("JSON.stringify(trace)").toString().toUtf8()).array();
        bool traceMatched = trace.size() == referenceTrace.size();
        for (int index = 0; index < qMin(trace.size(), referenceTrace.size()); ++index)
            traceMatched = traceMatched && qAbs(trace[index].toDouble() - referenceTrace[index].toDouble()) < 1e-9;
        const bool matched = qAbs(knob.numberValue() - referenceValue) < 1e-9 && traceMatched;
        failures += !matched;
        samples.append(QJsonObject{{"case", name},
                                   {"matched", matched},
                                   {"widgetsValue", knob.numberValue()},
                                   {"referenceValue", referenceValue},
                                   {"widgetsTrace", trace},
                                   {"referenceTrace", referenceTrace}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write knob report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
