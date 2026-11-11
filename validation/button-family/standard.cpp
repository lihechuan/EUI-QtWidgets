#include <QDir>
#include <QFile>
#include <QTest>
#include <QJSValue>
#include <QSignalSpy>
#include <QMetaProperty>
#include <memory>
#include <QJsonArray>
#include <QQmlEngine>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EButton.h"
#include "ETextButton.h"
#include "EFloatButton.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    QJsonArray samples;
    int failures = 0;
    for (const QString kind : {"EButton", "ETextButton", "EFloatButton"})
        for (const QString sequence : {"checked", "checkable-checked", "checked-uncheckable", "checked-uncheckable-true",
                                       "checked-uncheckable-false", "checked-toggle", "checked-uncheckable-toggle"})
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
            QSignalSpy expectedChecked(reference.data(), SIGNAL(checkedChanged()));
            QSignalSpy expectedCheckable(reference.data(), SIGNAL(checkableChanged()));
            QSignalSpy actualChecked(widget.data(), &QAbstractButton::toggled);
            std::unique_ptr<QSignalSpy> actualCheckable;
            const auto index = widget->metaObject()->indexOfProperty("checkable");
            const auto meta = widget->metaObject()->property(index);
            if (meta.hasNotifySignal())
                actualCheckable.reset(new QSignalSpy(widget.data(), meta.notifySignal()));
            auto set = [&](const char *name, bool value)
            {
                reference->setProperty(name, value);
                widget->setProperty(name, value);
            };
            if (sequence != "checked")
                set("checkable", true);
            set("checked", true);
            if (sequence.contains("uncheckable"))
                set("checkable", false);
            if (sequence.endsWith("-true"))
                set("checked", true);
            if (sequence.endsWith("-false"))
                set("checked", false);
            if (sequence.endsWith("-toggle"))
            {
                QMetaObject::invokeMethod(reference.data(), "toggle");
                widget->toggle();
            }
            QJsonObject expected{{"checked", reference->property("checked").toBool()},
                                 {"checkable", reference->property("checkable").toBool()},
                                 {"checkedNotifications", expectedChecked.size()}, {"checkableNotifications", expectedCheckable.size()}};
            QJsonObject actual{{"checked", widget->isChecked()}, {"checkable", widget->isCheckable()},
                               {"checkedNotifications", actualChecked.size()}, {"checkableNotifications", actualCheckable ? actualCheckable->size() : 0}};
            const bool matched = expected == actual;
            failures += !matched;
            samples.append(QJsonObject{{"case", kind + '/' + sequence}, {"matched", matched}, {"reference", expected}, {"widgets", actual}});
        }
    QDir out(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(out.absolutePath());
    QFile file(out.filePath("report.json"));
    if (!file.open(QIODevice::WriteOnly))
        qFatal("Cannot write standard property report");
    file.write(QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return int(failures != 0);
}
