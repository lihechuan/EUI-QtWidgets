#include <QDir>
#include <QFile>
#include <QTest>
#include <QJSValue>
#include <QSignalSpy>
#include <QJsonArray>
#include <QQmlEngine>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QMetaProperty>
#include <QQmlComponent>
#include <memory>
#include <vector>

#include "EButton.h"
#include "ETextButton.h"
#include "EFloatButton.h"
#include "style/ETheme.h"

QJsonValue encoded(QVariant value)
{
    if (value.userType() == qMetaTypeId<QJSValue>())
        value = value.value<QJSValue>().toVariant();
    if (QMetaType::typeFlags(value.userType()).testFlag(QMetaType::IsEnumeration))
        return value.toInt();
    if (value.userType() == QMetaType::QColor)
        return value.value<QColor>().name(QColor::HexArgb);
    return QJsonValue::fromVariant(value);
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QPA_FONTDIR", "C:/Windows/Fonts");
    qputenv("QT_FONT_DPI", "96");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    QJsonArray samples;
    int failures = 0;
    const QStringList watched{"bg", "link", "text", "plain", "round", "color", "circle", "dashed", "size", "displayText",
                              "loading", "duration", "leftIcon", "progress", "minHeight", "autofocus", "iconSize", "styleType",
                              "iconSource", "textButton", "nativeType", "strokeWidth", "paddingSpacing", "accessibleName",
                              "autoInsertSpace", "loadingIconSource"};
    QMap<QString, QVariantList> sequences;
    for (const QString name : {"bg", "link", "plain", "round", "circle", "dashed", "loading", "leftIcon", "autofocus", "textButton", "autoInsertSpace"})
        sequences[name] = {true, true, false, false};
    for (const QString name : {"duration", "minHeight", "iconSize", "strokeWidth", "paddingSpacing"})
        sequences[name] = {-3, -3, 0, 17};
    for (const QString name : {"iconSource", "loadingIconSource"})
        sequences[name] = {1, 1, 0, 3};
    sequences["size"] = {0, 0, 2, 1};
    sequences["styleType"] = {1, 1, 5, 0};
    sequences["text"] = {QStringLiteral("保存"), QStringLiteral("保存"), "A", ""};
    sequences["color"] = {QColor("#b14385"), QColor("#b14385"), QColor(Qt::transparent), QColor("#516172")};
    sequences["progress"] = {0., 0., .5, -1.};
    sequences["nativeType"] = {"submit", "submit", "reset", "button"};
    sequences["accessibleName"] = {"Explicit", "Explicit", "", "Other"};
    for (const QString kind : {"EButton", "ETextButton", "EFloatButton"})
        for (auto sequence = sequences.constBegin(); sequence != sequences.constEnd(); ++sequence)
        {
            QQmlEngine engine;
            engine.addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(&engine);
            component.setData("import EUI 1.0\nimport QtQuick 2.15\n" + kind.toUtf8() + "{text:'Action'}", QUrl());
            QScopedPointer<QObject> reference(component.create());
            if (!reference)
                qFatal("%s", qPrintable(component.errorString()));
            QScopedPointer<EUI::EButton> widget(kind == "EButton" ? new EUI::EButton("Action")
                                               : kind == "ETextButton" ? static_cast<EUI::EButton *>(new EUI::ETextButton("Action"))
                                                                        : new EUI::EFloatButton);
            widget->setText("Action");
            std::vector<std::unique_ptr<QSignalSpy>> expectedSpies, actualSpies;
            for (const auto &name : watched)
            {
                const auto expectedProperty = reference->metaObject()->property(reference->metaObject()->indexOfProperty(name.toUtf8()));
                const auto actualProperty = widget->metaObject()->property(widget->metaObject()->indexOfProperty(name.toUtf8()));
                if (!expectedProperty.hasNotifySignal() || !actualProperty.hasNotifySignal())
                    qFatal("Property has no notifier: %s", qPrintable(name));
                expectedSpies.emplace_back(new QSignalSpy(reference.data(), expectedProperty.notifySignal()));
                actualSpies.emplace_back(new QSignalSpy(widget.data(), actualProperty.notifySignal()));
            }
            int step = 0;
            for (const auto &value : sequence.value())
            {
                if (!reference->setProperty(sequence.key().toUtf8(), value) || !widget->setProperty(sequence.key().toUtf8(), value))
                    qFatal("Property rejected input: %s", qPrintable(sequence.key()));
                QJsonObject expected, actual;
                for (int index = 0; index < watched.size(); ++index)
                {
                    const auto name = watched[index];
                    expected[name] = QJsonObject{{"value", encoded(reference->property(name.toUtf8()))}, {"notifications", expectedSpies[index]->size()}};
                    actual[name] = QJsonObject{{"value", encoded(widget->property(name.toUtf8()))}, {"notifications", actualSpies[index]->size()}};
                }
                const bool matched = expected == actual;
                failures += !matched;
                samples.append(QJsonObject{{"case", kind + '/' + sequence.key() + '/' + QString::number(step++)},
                                           {"matched", matched}, {"reference", expected}, {"widgets", actual}});
            }
        }
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write notification report");
    report.write(QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return int(failures != 0);
}
