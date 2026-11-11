#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QMetaProperty>

#include "ERate.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 2)
        qFatal("rate_enum_properties output");
    EUI::EText text;
    EUI::ERate rate;
    EUI::EInput input;
    EUI::ETextArea area;
    QJsonArray samples;
    int failures = 0;
    for (auto *widget : QList<QWidget *>{&text, &rate, &input, &area})
        for (const char *name : {"size", "styleType"})
        {
            const int index = widget->metaObject()->indexOfProperty(name);
            if (index < 0)
                continue;
            const auto property = widget->metaObject()->property(index);
            const QByteArray type(property.typeName());
            if (type != "ESize" && type != "EStyle" && type != "EUI::ESize" && type != "EUI::EStyle")
                continue;
            const auto initial = property.read(widget);
            bool matched       = initial.isValid() && initial.canConvert<int>();
            for (int value : {0, 2})
                matched = property.write(widget, value) && property.read(widget).toInt() == value && matched;
            const auto previous = property.read(widget);
            matched = !property.write(widget, QString("invalid-enum")) && property.read(widget) == previous && matched;
            matched = property.write(widget, initial) && property.read(widget) == initial && matched;
            failures += !matched;
            samples.append(QJsonObject{{"class", widget->metaObject()->className()},
                                       {"property", name},
                                       {"matched", matched},
                                       {"initialValid", initial.isValid()}});
        }
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write enum property report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
