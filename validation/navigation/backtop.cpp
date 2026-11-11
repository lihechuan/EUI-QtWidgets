#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QJsonObject>
#include <QScrollArea>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

#include "EBacktop.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: backtop_parity original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures     = 0;
    const auto check = [&](const QString &name, bool matched, qreal expected, qreal actual)
    {
        failures += !matched;
        samples.append(QJsonObject{{"case", name}, {"reference", expected}, {"widgets", actual}, {"matched", matched}});
    };
    for (bool dark : {false, true})
        for (int origin : {0, 25, -40})
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light").arg(origin);
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import QtQuick 2.15;import EUI 1.0;Rectangle{width:400;height:300;"
                        "color:ETheme.dark?'#141414':'#ffffff';Component.onCompleted:ETheme.setDark(%1);"
                        "Item{id:scroll;objectName:'scroll';property real originY:%2;property real contentY:%2}"
                        "EBacktop{objectName:'reference';x:100;y:100;target:scroll}}")
                    .arg(dark ? "true" : "false")
                    .arg(origin)
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(400, 300);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");
            auto *scroll    = root->findChild<QQuickItem *>("scroll");
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(400, 300);
            owner.show();
            QScrollArea area(&owner);
            area.hide();
            auto *bar = area.verticalScrollBar();
            bar->setRange(origin, 1000);
            EUI::EBacktop menu(&owner);
            menu.setTarget(&area);
            menu.move(100, 100);
            QTest::qWait(50);
            const auto invoke = [&]
            {
                QVariant result;
                return QMetaObject::invokeMethod(reference, "scrollToTop", Q_RETURN_ARG(QVariant, result)) &&
                       result.toBool();
            };
            for (qreal threshold : {qreal(-12), qreal(0), qreal(200), qreal(200.5)})
            {
                reference->setProperty("visibilityHeight", threshold);
                menu.setVisibilityHeight(threshold);
                for (int offset : {0, 1, 199, 200, 201})
                {
                    scroll->setProperty("contentY", origin + offset);
                    bar->setValue(origin + offset);
                    app.processEvents();
                    check(name + QString("-visible-%1-%2").arg(threshold).arg(offset),
                          reference->isVisible() == menu.isVisible(),
                          reference->isVisible(),
                          menu.isVisible());
                }
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Reference capture timed out");
                auto original = capture->image().copy(100, 100, 40, 40).convertToFormat(QImage::Format_ARGB32);
                auto actual   = owner.grab(QRect(100, 100, 40, 40)).toImage().convertToFormat(QImage::Format_ARGB32);
                const bool matched      = original == actual;
                const QString imageName = name + QString("-render-%1").arg(threshold);
                check(imageName, matched, 0, matched ? 0 : 1);
                original.save(output.filePath(imageName + "-reference.png"));
                actual.save(output.filePath(imageName + "-widgets.png"));
            }
            for (int duration : {-1, 0, 80, 250})
            {
                reference->setProperty("duration", duration);
                menu.setDuration(duration);
                scroll->setProperty("contentY", origin + 350);
                bar->setValue(origin + 350);
                check(name + QString("-animate-%1-start").arg(duration), invoke() && menu.scrollToTop(), 1, 1);
                for (int wait : {0, 20, 50, 300})
                {
                    QTest::qWait(wait);
                    const qreal expected = scroll->property("contentY").toDouble();
                    check(name + QString("-animate-%1-%2").arg(duration).arg(wait),
                          qAbs(expected - bar->value()) <= 1,
                          expected,
                          bar->value());
                }
            }
            reference->setProperty("duration", 250);
            menu.setDuration(250);
            scroll->setProperty("contentY", origin + 350);
            bar->setValue(origin + 350);
            invoke();
            menu.scrollToTop();
            QTest::qWait(50);
            check(name + "-restart-start", invoke() && menu.scrollToTop(), 1, 1);
            for (int wait : {0, 30, 70, 300})
            {
                QTest::qWait(wait);
                const qreal expected = scroll->property("contentY").toDouble();
                check(name + QString("-restart-%1").arg(wait),
                      qAbs(expected - bar->value()) <= 1,
                      expected,
                      bar->value());
            }
            QSignalSpy originalClicked(reference, SIGNAL(clicked()));
            QSignalSpy actualClicked(&menu, &QPushButton::clicked);
            reference->setProperty("duration", 0);
            menu.setDuration(0);
            reference->setProperty("visibilityHeight", 200);
            menu.setVisibilityHeight(200);
            scroll->setProperty("contentY", origin + 350);
            bar->setValue(origin + 350);
            QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(120, 120));
            QTest::mouseClick(&menu, Qt::LeftButton, Qt::NoModifier, QPoint(20, 20));
            check(name + "-click",
                  originalClicked.size() == 1 && actualClicked.size() == 1 &&
                      scroll->property("contentY").toDouble() == origin && bar->value() == origin,
                  originalClicked.size(),
                  actualClicked.size());
            reference->setEnabled(false);
            menu.setEnabled(false);
            check(name + "-disabled", !invoke() && !menu.scrollToTop(), 0, 0);
            reference->setEnabled(true);
            menu.setEnabled(true);
            scroll->setProperty("contentY", origin + 210);
            bar->setValue(origin + 210);
            reference->setProperty("visibilityHeight", 200);
            menu.setVisibilityHeight(200);
            scroll->setProperty("originY", origin + 30);
            bar->setMinimum(origin + 30);
            app.processEvents();
            check(name + "-origin-change",
                  reference->isVisible() == menu.isVisible(),
                  reference->isVisible(),
                  menu.isVisible());
            const bool unset = reference->setProperty("target", QVariant::fromValue<QQuickItem *>(nullptr));
            menu.setTarget(nullptr);
            app.processEvents();
            const bool referenceResult = invoke();
            const bool widgetsResult   = menu.scrollToTop();
            check(name + "-null-target",
                  unset && !reference->property("target").value<QObject *>() && !referenceResult && !widgetsResult &&
                      !reference->isVisible() && !menu.isVisible(),
                  0,
                  0);
            auto *destroyedArea = new QScrollArea(&owner);
            destroyedArea->hide();
            destroyedArea->verticalScrollBar()->setRange(0, 1000);
            destroyedArea->verticalScrollBar()->setValue(300);
            scroll->setProperty("originY", 0);
            scroll->setProperty("contentY", 300);
            reference->setProperty("target", QVariant::fromValue<QQuickItem *>(scroll));
            menu.setTarget(destroyedArea);
            reference->setProperty("duration", 250);
            menu.setDuration(250);
            check(name + "-destroy-start", invoke() && menu.scrollToTop(), 1, 1);
            QTest::qWait(20);
            delete scroll;
            delete destroyedArea;
            QTest::qWait(20);
            check(name + "-destroy-target",
                  !invoke() && !menu.scrollToTop() && !reference->isVisible() && !menu.isVisible(),
                  reference->isVisible(),
                  menu.isVisible());
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "backtop failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
