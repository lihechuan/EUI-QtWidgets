#include <QDir>
#include <QFile>
#include <QEvent>
#include <QLineEdit>
#include <QJsonArray>
#include <QFocusEvent>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include "EFormItem.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 2)
        qFatal("form_field_events output");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures     = 0;
    const auto drain = []
    {
        QCoreApplication::processEvents();
        QCoreApplication::processEvents();
    };
    for (const QString mode : {"missing",
                               "true",
                               "false",
                               "zero",
                               "string-false",
                               "queued-disable",
                               "queued-enable",
                               "item-disabled",
                               "item-queued-disable",
                               "reenable"})
        for (const QString trigger : {"change", "blur", "submit"})
        {
            EUI::EFormItem item;
            QLineEdit control(&item);
            control.setText("12");
            int calls   = 0;
            int changes = 0;
            item.setValidator(
                [&](const QVariant &)
                {
                    ++calls;
                    return QString();
                });
            item.setField("amount", "Amount", &control);
            drain();
            if (mode == "false" || mode == "queued-enable" || mode == "reenable")
                control.setProperty("validateEvent", false);
            else if (mode == "zero")
                control.setProperty("validateEvent", 0);
            else if (mode == "string-false")
                control.setProperty("validateEvent", "false");
            else if (mode != "missing")
                control.setProperty("validateEvent", true);
            if (mode == "item-disabled")
                item.setValidateEvent(false);
            if (mode == "reenable")
            {
                control.setText("13");
                drain();
                control.setProperty("validateEvent", true);
            }
            calls = 0;
            QObject::connect(&control, &QLineEdit::textChanged, &item, [&] { ++changes; });
            if (trigger == "change")
                control.setText("14");
            else if (trigger == "blur")
            {
                QFocusEvent blur(QEvent::FocusOut);
                QApplication::sendEvent(&control, &blur);
            }
            else
                item.validate();
            if (mode == "queued-disable")
                control.setProperty("validateEvent", false);
            else if (mode == "queued-enable")
                control.setProperty("validateEvent", true);
            else if (mode == "item-queued-disable")
                item.setValidateEvent(false);
            drain();
            const bool disabled = mode == "false" || mode == "queued-enable" || mode == "queued-disable" ||
                                  mode == "item-disabled" || mode == "item-queued-disable";
            const int expected = trigger == "submit" || !disabled ? 1 : 0;
            const bool matched = calls == expected && changes == (trigger == "change" ? 1 : 0);
            failures += !matched;
            samples.append(QJsonObject{{"case", mode + "-" + trigger},
                                       {"matched", matched},
                                       {"expectedValidations", expected},
                                       {"validations", calls},
                                       {"valueChanges", changes}});
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write form field event report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
