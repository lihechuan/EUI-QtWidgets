#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EScrollbar.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("scrollbar_parity imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    const QStringList variants{"normal",        "small",           "equal",          "vertical",       "horizontal",
                               "scroll",        "negative",        "overrange",      "distance",       "repeat",
                               "leave-reenter", "resize-viewport", "resize-content", "shrink-content", "hide-show",
                               "empty",         "replace-content", "reenter-top",    "reenter-left",   "end-reenter"};
    QJsonArray samples;
    int failures = 0;
    for (const auto &variant : variants)
    {
        if (argc > 3 && !variant.contains(QString::fromLocal8Bit(argv[3])))
            continue;
        const QSize content = variant == "small"        ? QSize(40, 30)
                              : variant == "equal"      ? QSize(180, 120)
                              : variant == "vertical"   ? QSize(140, 300)
                              : variant == "horizontal" ? QSize(320, 80)
                              : variant == "empty"      ? QSize(0, 0)
                                                        : QSize(320, 300);
        QString commands    = "tested.setScrollTop(70);tested.setScrollLeft(60)";
        if (variant == "normal" || variant == "small" || variant == "equal" || variant == "vertical" ||
            variant == "horizontal" || variant == "empty")
            commands = "";
        if (variant == "negative")
            commands = "tested.setScrollTop(-100);tested.setScrollLeft(-100)";
        if (variant == "overrange")
            commands = "tested.setScrollTop(9999);tested.setScrollLeft(9999)";
        if (variant == "distance")
            commands = "tested.setScrollTop(173);tested.setScrollLeft(133)";
        if (variant == "repeat")
            commands =
                "tested.setScrollTop(180);tested.setScrollTop(180);tested.setScrollLeft(140);tested.setScrollLeft(140)";
        if (variant == "leave-reenter")
            commands = "tested.setScrollTop(180);tested.setScrollTop(0);tested.setScrollTop(180)";
        if (variant == "resize-viewport")
            commands = "tested.width=220;tested.height=160";
        if (variant == "resize-content")
            commands = "body.width=480;body.height=420";
        if (variant == "shrink-content")
            commands = "tested.setScrollTop(150);tested.setScrollLeft(100);body.width=40;body.height=30";
        if (variant == "hide-show")
            commands = "tested.visible=false;tested.visible=true";
        if (variant == "replace-content")
            commands = "body.width=260;body.height=240";
        if (variant == "reenter-top" || variant == "reenter-left")
            commands = "tested.armed=true;tested.setScrollTop(70)";
        if (variant == "end-reenter")
            commands = "tested.armed=true;tested.setScrollTop(180)";
        QString callback;
        if (variant == "reenter-top")
            callback = "onScrolled: {if (armed && !fired) {fired=true;setScrollTop(180)}}";
        if (variant == "reenter-left")
            callback = "onScrolled: {if (armed && !fired) {fired=true;setScrollLeft(140)}}";
        if (variant == "end-reenter")
            callback = "onEndReached: function(direction) {if (armed && !fired && direction==='bottom') "
                       "{fired=true;setScrollTop(0)}}";
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData(
            QString(
                "import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:280;function mutate(){%1}\n"
                "EScrollbar{id:tested;objectName:'tested';width:180;height:120;distance:%2;property bool "
                "armed:false;property bool fired:false;%5\n"
                "Rectangle{id:body;objectName:'body';width:%3;height:%4;implicitWidth:width;implicitHeight:height;}}}")
                .arg(commands)
                .arg(variant == "distance" ? 10 : 0)
                .arg(content.width())
                .arg(content.height())
                .arg(callback)
                .toUtf8(),
            QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(400, 280);
        view.show();
        auto *reference = root->findChild<QQuickItem *>("tested");
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(400, 280);
        EUI::EScrollbar scroll(&owner);
        scroll.setGeometry(0, 0, 180, 120);
        scroll.setDistance(variant == "distance" ? 10 : 0);
        auto *body = new QWidget;
        body->setFixedSize(content);
        scroll.setWidget(body);
        owner.show();
        scroll.show();
        QTest::qWait(30);
        bool fired = false;
        if (variant == "reenter-top" || variant == "reenter-left")
            QObject::connect(&scroll,
                             &EUI::EScrollbar::scrolled,
                             &scroll,
                             [&]
                             {
                                 if (fired)
                                     return;
                                 fired = true;
                                 if (variant == "reenter-top")
                                     scroll.setScrollTop(180);
                                 else
                                     scroll.setScrollLeft(140);
                             });
        if (variant == "end-reenter")
            QObject::connect(&scroll,
                             &EUI::EScrollbar::endReached,
                             &scroll,
                             [&](const QString &direction)
                             {
                                 if (!fired && direction == "bottom")
                                 {
                                     fired = true;
                                     scroll.setScrollTop(0);
                                 }
                             });
        QSignalSpy refScroll(reference, SIGNAL(scrolled(double, double)));
        QSignalSpy refEnd(reference, SIGNAL(endReached(QString)));
        QSignalSpy nativeScroll(&scroll, &EUI::EScrollbar::scrolled);
        QSignalSpy nativeEnd(&scroll, &EUI::EScrollbar::endReached);
        if (!commands.isEmpty())
        {
            QMetaObject::invokeMethod(root, "mutate");
            if (variant == "reenter-top" || variant == "reenter-left")
                scroll.setScrollTop(70);
            if (variant == "end-reenter")
                scroll.setScrollTop(180);
            if (variant == "scroll")
            {
                scroll.setScrollTop(70);
                scroll.setScrollLeft(60);
            }
            if (variant == "negative")
            {
                scroll.setScrollTop(-100);
                scroll.setScrollLeft(-100);
            }
            if (variant == "overrange")
            {
                scroll.setScrollTop(9999);
                scroll.setScrollLeft(9999);
            }
            if (variant == "distance")
            {
                scroll.setScrollTop(173);
                scroll.setScrollLeft(133);
            }
            if (variant == "repeat")
            {
                scroll.setScrollTop(180);
                scroll.setScrollTop(180);
                scroll.setScrollLeft(140);
                scroll.setScrollLeft(140);
            }
            if (variant == "leave-reenter")
            {
                scroll.setScrollTop(180);
                scroll.setScrollTop(0);
                scroll.setScrollTop(180);
            }
            if (variant == "resize-viewport")
                scroll.resize(220, 160);
            if (variant == "resize-content")
                body->setFixedSize(480, 420);
            if (variant == "shrink-content")
            {
                scroll.setScrollTop(150);
                scroll.setScrollLeft(100);
                body->setFixedSize(40, 30);
            }
            if (variant == "hide-show")
            {
                scroll.hide();
                scroll.show();
            }
            if (variant == "replace-content")
            {
                auto *next = new QWidget;
                next->setFixedSize(260, 240);
                scroll.setWidget(next);
            }
            QTest::qWait(30);
        }
        const QVariant targetVariant = reference->property("scrollTarget");
        auto *target                 = qvariant_cast<QObject *>(targetVariant);
        if (!target)
            qFatal("Reference scroll target missing");
        const auto top  = reference->property("scrollTop").toDouble();
        const auto left = reference->property("scrollLeft").toDouble();
        const int maxY =
            qMax(0, qRound(target->property("contentHeight").toDouble() - target->property("height").toDouble()));
        const int maxX =
            qMax(0, qRound(target->property("contentWidth").toDouble() - target->property("width").toDouble()));
        bool matched = qAbs(top - scroll.scrollTop()) < 1e-6 && qAbs(left - scroll.scrollLeft()) < 1e-6 &&
                       maxY == scroll.verticalScrollBar()->maximum() && maxX == scroll.horizontalScrollBar()->maximum();
        QJsonArray referenceEnds, nativeEnds;
        for (const auto &values : refEnd)
            referenceEnds.append(values[0].toString());
        for (const auto &values : nativeEnd)
            nativeEnds.append(values[0].toString());
        const bool notifications = referenceEnds == nativeEnds && refScroll.count() == nativeScroll.count();
        matched                  = matched && notifications;
        QJsonArray referenceScrolls, nativeScrolls;
        for (const auto &values : refScroll)
            referenceScrolls.append(QJsonArray{values[0].toDouble(), values[1].toDouble()});
        for (const auto &values : nativeScroll)
            nativeScrolls.append(QJsonArray{values[0].toDouble(), values[1].toDouble()});
        const bool payloads = referenceScrolls == nativeScrolls;
        matched             = matched && payloads;
        failures += !matched;
        samples.append(QJsonObject{{"case", variant},
                                   {"matched", matched},
                                   {"signalsMatched", notifications},
                                   {"payloadsMatched", payloads},
                                   {"referenceScrolls", referenceScrolls},
                                   {"nativeScrolls", nativeScrolls},
                                   {"referenceTop", top},
                                   {"nativeTop", scroll.scrollTop()},
                                   {"referenceLeft", left},
                                   {"nativeLeft", scroll.scrollLeft()},
                                   {"referenceMaxY", maxY},
                                   {"nativeMaxY", scroll.verticalScrollBar()->maximum()},
                                   {"referenceMaxX", maxX},
                                   {"nativeMaxX", scroll.horizontalScrollBar()->maximum()},
                                   {"referenceScrollEvents", refScroll.count()},
                                   {"nativeScrollEvents", nativeScroll.count()},
                                   {"referenceEnds", referenceEnds},
                                   {"nativeEnds", nativeEnds}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write scrollbar report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
