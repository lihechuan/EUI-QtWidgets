#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "ERate.h"
#include "EContainer.h"
#include "style/ETheme.h"

QJsonObject snapshot(QObject *root)
{
    QVariant result;
    if (!QMetaObject::invokeMethod(root, "snapshot", Q_RETURN_ARG(QVariant, result)))
        qFatal("Missing snapshot");
    return QJsonDocument::fromJson(result.toString().toUtf8()).object();
}
int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QV4_FORCE_INTERPRETER", "1");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_FONT_DPI", "96");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("rate_overflow imports output");
    EUI::ETheme::instance()->apply();
    QJsonArray results;
    int failures = 0;
    for (bool enabled : {true, false})
    {
        const auto render = [enabled](QWidget &host)
        {
            host.resize(160, 64);
            EUI::ERate rating(&host);
            rating.setValue(3.5);
            rating.setEnabled(enabled);
            rating.setGeometry(QRect(QPoint(16, 16), rating.sizeHint()));
            host.show();
            return host.grab(rating.geometry()).toImage();
        };
        QWidget plain;
        EUI::EContainer container;
        const bool matched = render(plain) == render(container);
        failures += !matched;
        results.append(QJsonObject{{"case", "container"}, {"enabled", enabled}, {"matched", matched}});
    }
    for (bool tracking : {false, true})
        for (auto scenario :
             {QString("top"), QString("raise"), QString("disable"), QString("hidden"), QString("readonly")})
        {
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setOpacity(0);
            view.engine()->addImportPath(argv[1]);
            QQmlComponent component(view.engine());
            component.setData(R"QML(import EUI 1.0
import QtQuick 2.15
Item {
 id:scene
 width:320
 height:128
 property var events:[]
 function snapshot(){return JSON.stringify({first:a.value,second:b.value,firstHover:a.currentScore,secondHover:b.currentScore,events:events})}
 ERate{id:a;objectName:"first";x:20;y:20;width:0;onRated:scene.events.push("first")}
 ERate{id:b;objectName:"second";x:20;y:20;width:0;onRated:scene.events.push("second")}
})QML",
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            auto *a = root->findChild<QQuickItem *>("first"), *b = root->findChild<QQuickItem *>("second");
            if (scenario == "raise")
                a->setZ(1);
            if (scenario == "disable")
                b->setEnabled(false);
            if (scenario == "hidden")
                b->setVisible(false);
            if (scenario == "readonly")
                b->setProperty("readOnly", true);
            view.setContent(QUrl(), &component, root);
            view.resize(320, 128);
            view.show();
            view.resize(320, 128);
            QTest::qWait(4);
            QTest::mouseMove(&view, QPoint(300, 100));
            QTest::mouseMove(&view, QPoint(24, 36));
            QTest::mouseMove(&view, QPoint(25, 36));
            QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(25, 36));
            const auto expected = snapshot(root);
            view.hide();
            QWidget owner;
            owner.setAttribute(Qt::WA_ShowWithoutActivating);
            owner.setWindowFlag(Qt::Tool);
            owner.setWindowOpacity(0);
            owner.setMouseTracking(tracking);
            owner.resize(320, 128);
            EUI::ERate first(&owner), second(&owner);
            first.setGeometry(20, 20, 0, 32);
            second.setGeometry(20, 20, 0, 32);
            if (scenario == "raise")
                first.raise();
            if (scenario == "disable")
                second.setEnabled(false);
            if (scenario == "hidden")
                second.hide();
            if (scenario == "readonly")
                second.setReadOnly(true);
            owner.show();
            QTest::qWait(4);
            QJsonArray events;
            QObject::connect(&first, &EUI::ERate::rated, [&] { events.append("first"); });
            QObject::connect(&second, &EUI::ERate::rated, [&] { events.append("second"); });
            QTest::mouseMove(owner.windowHandle(), QPoint(300, 100));
            QTest::mouseMove(owner.windowHandle(), QPoint(24, 36));
            QTest::mouseMove(owner.windowHandle(), QPoint(25, 36));
            QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, QPoint(25, 36));
            QJsonObject actual{{"first", first.value()},
                               {"second", second.value()},
                               {"firstHover", first.currentScore()},
                               {"secondHover", second.currentScore()},
                               {"events", events}};
            const bool matched = actual == expected;
            failures += !matched;
            results.append(QJsonObject{{"case", scenario},
                                       {"tracking", tracking},
                                       {"matched", matched},
                                       {"reference", expected},
                                       {"widgets", actual}});
        }
    QDir output(argv[2]);
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(
        QJsonDocument(QJsonObject{{"total", results.size()}, {"failures", failures}, {"samples", results}}).toJson());
    return failures ? 1 : 0;
}
