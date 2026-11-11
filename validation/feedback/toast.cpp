#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QVariantAnimation>
#include <QQuickItemGrabResult>
#include <QGraphicsOpacityEffect>

#include "EMessage.h"
#include "ENotification.h"
#include "EProgress.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: toast_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool notification : {false, true})
        for (bool dark : {false, true})
            for (int style : {1, 2, 5})
                for (const QString &placement : {QString("top"), QString("top-right"), QString("bottom-left")})
                    for (bool icon : {false, true})
                        for (bool close : {false, true})
                        {
                            const int progressMode = qEnvironmentVariableIntValue("EUI_TOAST_PROGRESS");
                            const bool countdown   = qEnvironmentVariableIntValue("EUI_TOAST_COUNTDOWN");
                            if (countdown && (!notification || style != 1 || icon || close))
                                continue;
                            if (progressMode && !notification)
                                continue;
                            if ((qEnvironmentVariableIntValue("EUI_TOAST_DYNAMIC") ||
                                 qEnvironmentVariableIntValue("EUI_TOAST_STACK")) &&
                                (dark || style != 1 || icon || close))
                                continue;
                            const auto name =
                                QString("%1-%2-%3-%4-%5-%6")
                                    .arg(notification ? "notification" : "message", dark ? "dark" : "light")
                                    .arg(style)
                                    .arg(placement)
                                    .arg(icon)
                                    .arg(close);
                            if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                                continue;
                            EUI::ETheme::instance()->setDark(dark);
                            QQuickView view;
                            view.setFlag(Qt::Tool);
                            view.setFlag(Qt::WindowDoesNotAcceptFocus);
                            view.setOpacity(0);
                            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                            QQmlComponent component(view.engine());
                            component.setData(
                                QString("import QtQuick 2.15\nimport EUI 1.0\n"
                                        "Item {width:800;height:600;Component.onCompleted:ETheme.setDark(%1);"
                                        "%2 {objectName:'reference'}}")
                                    .arg(dark ? "true" : "false", notification ? "ENotification" : "EMessage")
                                    .toUtf8(),
                                QUrl());
                            auto *root = component.create();
                            if (!root)
                                qFatal("%s", qPrintable(component.errorString()));
                            view.setContent(QUrl(), &component, root);
                            view.resize(800, 600);
                            view.show();
                            QWidget owner;
                            owner.setAttribute(Qt::WA_DontShowOnScreen);
                            owner.resize(800, 600);
                            owner.show();
                            EUI::EMessage message(&owner);
                            EUI::ENotification notices(&owner);
                            QTest::qWait(50);
                            QVariantMap options{{"message", "Saved successfully"},
                                                {"title", "Notice"},
                                                {"duration", 0},
                                                {"styleType", style},
                                                {"placement", placement},
                                                {"showIcon", icon},
                                                {"showClose", close}};
                            if (qEnvironmentVariableIntValue("EUI_TOAST_LONG"))
                                options["message"] = QString("Long toast content that wraps across multiple lines. "
                                                             "中文内容与 English words mixed for layout verification.");
                            options["plain"]     = qEnvironmentVariableIntValue("EUI_TOAST_PLAIN") != 0;
                            options["repeatNum"] = qMax(1, qEnvironmentVariableIntValue("EUI_TOAST_REPEAT"));
                            if (progressMode)
                            {
                                options["duration"] = 2147483647;
                                options["progress"] = QVariantMap{{"showText", progressMode == 2 || progressMode == 4},
                                                                  {"textInside", progressMode == 4},
                                                                  {"striped", progressMode == 3},
                                                                  {"strokeWidth", progressMode >= 3 ? 8 : 2}};
                            }
                            if (countdown)
                            {
                                options["duration"]          = 1000;
                                options["animationDuration"] = 100;
                                options["pauseOnHover"]      = true;
                                options["progress"]          = true;
                            }
                            QVariantMap originalOptions  = options;
                            originalOptions["placement"] = placement == "top" ? 1 : placement == "top-right" ? 2 : 6;
                            auto *manager                = root->findChild<QObject *>("reference");
                            if (countdown)
                                manager->setProperty("animationDuration", 100);
                            QVariant returned;
                            const bool opened = notification
                                                    ? QMetaObject::invokeMethod(manager,
                                                                                "open",
                                                                                Q_RETURN_ARG(QVariant, returned),
                                                                                Q_ARG(QVariant, originalOptions))
                                                    : QMetaObject::invokeMethod(manager,
                                                                                "open",
                                                                                Q_RETURN_ARG(QVariant, returned),
                                                                                Q_ARG(QVariant, originalOptions),
                                                                                Q_ARG(QVariant, "one"),
                                                                                Q_ARG(QVariant, 0));
                            if (!opened || returned.toString().isEmpty())
                                qFatal("Reference toast open failed");
                            const auto key = notification ? notices.open(options) : message.open(options);
                            auto *card     = notification ? notices.widgetFor(key) : message.widgetFor(key);
                            if (!card)
                                qFatal("Widgets toast missing");
                            if (countdown)
                            {
                                QTest::qWait(30);
                                QQuickItem *reference = nullptr;
                                QList<QQuickItem *> pending{view.contentItem()};
                                for (int index = 0; index < pending.size(); ++index)
                                {
                                    pending.append(pending[index]->childItems());
                                    if (pending[index]->metaObject()->indexOfProperty("remaining") >= 0)
                                        reference = pending[index];
                                }
                                auto *progress  = card->findChild<EUI::EProgress *>();
                                auto *animation = card->findChild<QVariantAnimation *>("notificationCountdown");
                                if (!reference || !progress || !animation)
                                    qFatal("Notification countdown missing");
                                const auto sample = [&](const QString &phase)
                                {
                                    const qreal expected = reference->property("remaining").toReal();
                                    const bool matched   = qAbs(expected - progress->progress()) <= .025;
                                    failures += !matched;
                                    samples.append(QJsonObject{{"case", name},
                                                               {"phase", phase},
                                                               {"referenceRemaining", expected},
                                                               {"widgetsRemaining", progress->progress()},
                                                               {"matched", matched}});
                                };
                                sample("enter");
                                QTest::qWait(150);
                                sample("started");
                                QTest::qWait(200);
                                sample("running");
                                reference->setProperty("hovered", true);
                                QTest::mouseMove(&view, reference->mapToScene(QPointF(30, 30)).toPoint());
                                QEvent enter(QEvent::Enter);
                                QApplication::sendEvent(card, &enter);
                                QTest::qWait(30);
                                sample("hover");
                                QTest::qWait(180);
                                sample("paused");
                                QTest::mouseMove(&view, QPoint(790, 590));
                                QEvent leave(QEvent::Leave);
                                QApplication::sendEvent(card, &leave);
                                QTest::qWait(30);
                                sample("restarted");
                                QTest::qWait(160);
                                sample("resumed");
                                continue;
                            }
                            if (qEnvironmentVariableIntValue("EUI_TOAST_DYNAMIC"))
                            {
                                QTest::qWait(10);
                                QQuickItem *moving = nullptr;
                                QList<QQuickItem *> pending{view.contentItem()};
                                for (int index = 0; index < pending.size(); ++index)
                                {
                                    pending.append(pending[index]->childItems());
                                    if (pending[index]->metaObject()->indexOfProperty("messagePlacement") >= 0)
                                        moving = pending[index];
                                }
                                auto *opacity = card->findChild<QGraphicsOpacityEffect *>();
                                if (!moving || !opacity)
                                    qFatal("Moving toast missing");
                                const auto dynamicSample = [&](const QString &phase, int elapsed)
                                {
                                    const bool matched = qAbs(moving->x() - card->x()) <= 1 &&
                                                         qAbs(moving->y() - card->y()) <= 1 &&
                                                         qAbs(moving->opacity() - opacity->opacity()) <= .001;
                                    failures += !matched;
                                    samples.append(QJsonObject{{"case", name},
                                                               {"phase", phase},
                                                               {"elapsed", elapsed},
                                                               {"referenceX", moving->x()},
                                                               {"referenceY", moving->y()},
                                                               {"widgetsX", card->x()},
                                                               {"widgetsY", card->y()},
                                                               {"referenceOpacity", moving->opacity()},
                                                               {"widgetsOpacity", opacity->opacity()},
                                                               {"matched", matched}});
                                };
                                int previous = 0;
                                for (int elapsed : {0, 40, 100, 180, 300})
                                {
                                    QTest::qWait(elapsed - previous);
                                    previous = elapsed;
                                    dynamicSample("enter", elapsed);
                                }
                                QVariant closed;
                                QMetaObject::invokeMethod(
                                    manager, "close", Q_RETURN_ARG(QVariant, closed), Q_ARG(QVariant, returned));
                                if (notification)
                                    notices.close(key);
                                else
                                    message.close(key);
                                previous = 0;
                                for (int elapsed : {0, 40, 100, 180, 260})
                                {
                                    QTest::qWait(elapsed - previous);
                                    previous = elapsed;
                                    dynamicSample("exit", elapsed);
                                }
                                continue;
                            }
                            QTest::qWait(340);
                            QQuickItem *reference = nullptr;
                            QList<QQuickItem *> items{view.contentItem()};
                            for (int index = 0; index < items.size(); ++index)
                            {
                                auto *item = items[index];
                                items.append(item->childItems());
                                if (item->metaObject()->indexOfProperty("messagePlacement") >= 0)
                                    reference = item;
                            }
                            if (!reference)
                                qFatal("Reference toast card missing");
                            if (qEnvironmentVariableIntValue("EUI_TOAST_STACK"))
                            {
                                QVariant secondKey;
                                if (notification)
                                    QMetaObject::invokeMethod(manager,
                                                              "open",
                                                              Q_RETURN_ARG(QVariant, secondKey),
                                                              Q_ARG(QVariant, originalOptions));
                                else
                                    QMetaObject::invokeMethod(manager,
                                                              "open",
                                                              Q_RETURN_ARG(QVariant, secondKey),
                                                              Q_ARG(QVariant, originalOptions),
                                                              Q_ARG(QVariant, "two"),
                                                              Q_ARG(QVariant, 0));
                                const auto second = notification ? notices.open(options) : message.open(options);
                                auto *target = notification ? notices.widgetFor(second) : message.widgetFor(second);
                                QTest::qWait(340);
                                QQuickItem *next = nullptr;
                                items            = {view.contentItem()};
                                for (int index = 0; index < items.size(); ++index)
                                {
                                    items.append(items[index]->childItems());
                                    if (items[index] != reference &&
                                        items[index]->metaObject()->indexOfProperty("messagePlacement") >= 0)
                                        next = items[index];
                                }
                                if (!next || !target)
                                    qFatal("Second toast missing");
                                QVariant result;
                                QMetaObject::invokeMethod(
                                    manager, "close", Q_RETURN_ARG(QVariant, result), Q_ARG(QVariant, returned));
                                if (notification)
                                    notices.close(key);
                                else
                                    message.close(key);
                                QTest::qWait(350);
                                int previous = 0;
                                for (int elapsed : {0, 40, 100, 200, 320, 420})
                                {
                                    QTest::qWait(elapsed - previous);
                                    previous           = elapsed;
                                    const bool matched = qAbs(next->y() - target->y()) <= 1;
                                    failures += !matched;
                                    samples.append(QJsonObject{{"case", name},
                                                               {"phase", "stack"},
                                                               {"elapsed", elapsed},
                                                               {"referenceY", next->y()},
                                                               {"widgetsY", target->y()},
                                                               {"matched", matched}});
                                }
                                continue;
                            }
                            auto capture = view.contentItem()->grabToImage();
                            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                            if (capture->image().isNull() && !ready.wait(1000))
                                qFatal("Reference capture timed out");
                            QImage original(capture->image().size(), QImage::Format_ARGB32);
                            original.fill(EUI::ETheme::instance()->background());
                            {
                                QPainter painter(&original);
                                painter.drawImage(0, 0, capture->image());
                            }
                            const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                            int different     = 0;
                            for (int y = 0; y < original.height(); ++y)
                                for (int x = 0; x < original.width(); ++x)
                                    different += original.pixel(x, y) != actual.pixel(x, y);
                            original.save(output.filePath(name + "-reference.png"));
                            actual.save(output.filePath(name + "-widgets.png"));
                            failures += different != 0;
                            samples.append(QJsonObject{{"case", name},
                                                       {"differentPixels", different},
                                                       {"referenceWidth", reference->width()},
                                                       {"referenceHeight", reference->height()},
                                                       {"widgetsWidth", card->width()},
                                                       {"widgetsHeight", card->height()},
                                                       {"referenceX", reference->x()},
                                                       {"referenceY", reference->y()},
                                                       {"widgetsX", card->x()},
                                                       {"widgetsY", card->y()},
                                                       {"matched", different == 0}});
                        }
    if (samples.isEmpty())
        qFatal("No matching toast cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "toast failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
