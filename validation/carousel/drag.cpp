#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QMouseEvent>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "ECarousel.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: carousel_drag original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    const int totalDistance =
        qEnvironmentVariableIntValue("EUI_DRAG_DISTANCE") > 0 ? qEnvironmentVariableIntValue("EUI_DRAG_DISTANCE") : 300;
    const bool card = qEnvironmentVariableIntValue("EUI_DRAG_CARD") != 0;
    QQuickView view;
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QJsonArray samples;
    int failures = 0;
    for (bool vertical : {false, true})
        for (bool interactive : {true, false})
            for (int initial : {0, 1, 2})
                for (int sign : {-1, 1})
                {
                    QQmlComponent component(view.engine());
                    component.setData(QString("import QtQuick 2.15\nimport EUI 1.0\n"
                                              "ECarousel "
                                              "{width:480;height:260;autoplay:false;initialIndex:%3;direction:'%1';"
                                              "interactive:%2;type:'%4';model:[1,2,3];"
                                              "delegate:Rectangle {color:'#3176b5'}}")
                                          .arg(vertical ? "vertical" : "horizontal", interactive ? "true" : "false")
                                          .arg(initial)
                                          .arg(card ? "card" : "default")
                                          .toUtf8(),
                                      QUrl());
                    auto *root = component.create();
                    if (!root)
                        qFatal("%s", qPrintable(component.errorString()));
                    view.setContent(QUrl(), &component, root);
                    view.resize(480, 260);
                    view.show();
                    EUI::ECarousel carousel;
                    carousel.setAttribute(Qt::WA_DontShowOnScreen);
                    carousel.setAutoplay(false);
                    carousel.setSlideFactory(
                        [](const QVariant &, int index, QWidget *parent)
                        {
                            auto *slide = new QWidget(parent);
                            slide->setObjectName(QStringLiteral("slide%1").arg(index));
                            return slide;
                        });
                    carousel.setModel({1, 2, 3});
                    carousel.setDirection(vertical ? "vertical" : "horizontal");
                    carousel.setType(card ? "card" : "default");
                    carousel.setInteractive(interactive);
                    carousel.setIndex(initial);
                    carousel.resize(480, 260);
                    carousel.show();
                    QTest::qWait(300);
                    auto *slides  = root->findChild<QObject *>("carouselSlides");
                    auto *content = slides ? slides->property("contentItem").value<QObject *>() : nullptr;
                    if (!content)
                        qFatal("Reference content missing");
                    const QPoint press(240, 130);
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, press, 0);
                    auto *slide = carousel.findChild<QWidget *>(QStringLiteral("slide%1").arg(initial));
                    QMouseEvent down(QEvent::MouseButtonPress,
                                     press,
                                     slide->mapToGlobal(press),
                                     Qt::LeftButton,
                                     Qt::LeftButton,
                                     Qt::NoModifier);
                    QApplication::sendEvent(slide, &down);
                    for (int fraction : {20, 60, 100, 140, 180, 220, 260, 300})
                    {
                        if (qEnvironmentVariableIntValue("EUI_DRAG_SINGLE_MOVE") && fraction != 300)
                            continue;
                        const int distance = qRound(fraction * totalDistance / 300.);
                        const QPoint point = press + sign * (vertical ? QPoint(0, distance) : QPoint(distance, 0));
                        QTest::mouseMove(&view, point, 50);
                        const QPoint local = slide->mapFrom(&carousel, point);
                        QMouseEvent move(QEvent::MouseMove,
                                         local,
                                         slide->mapToGlobal(local),
                                         Qt::NoButton,
                                         Qt::LeftButton,
                                         Qt::NoModifier);
                        QApplication::sendEvent(slide, &move);
                        app.processEvents();
                        const double referenceOffset = content->property(vertical ? "contentY" : "contentX").toDouble();
                        const int extent             = vertical ? 260 : card ? 336 : 480;
                        const double actualOffset    = initial * extent + (vertical ? 0 : (480 - extent) / 2) -
                                                    (vertical ? slide->y() : slide->x());
                        const bool matched = qAbs(referenceOffset - actualOffset) <= 1 &&
                                             root->property("currentIndex").toInt() == carousel.index();
                        failures += !matched;
                        samples.append(QJsonObject{{"referenceIndex", root->property("currentIndex").toInt()},
                                                   {"widgetsIndex", carousel.index()},
                                                   {"vertical", vertical},
                                                   {"interactive", interactive},
                                                   {"initial", initial},
                                                   {"sign", sign},
                                                   {"distance", distance},
                                                   {"reference", referenceOffset},
                                                   {"widgets", actualOffset},
                                                   {"matched", matched}});
                    }
                    const QPoint end = press + sign * (vertical ? QPoint(0, totalDistance) : QPoint(totalDistance, 0));
                    QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, end, 100);
                    const QPoint local = slide->mapFrom(&carousel, end);
                    QMouseEvent up(QEvent::MouseButtonRelease,
                                   local,
                                   slide->mapToGlobal(local),
                                   Qt::LeftButton,
                                   Qt::NoButton,
                                   Qt::NoModifier);
                    QApplication::sendEvent(slide, &up);
                    QTest::qWait(450);
                    const int referenceIndex = root->property("currentIndex").toInt();
                    const bool matched       = referenceIndex == carousel.index();
                    failures += !matched;
                    samples.append(QJsonObject{{"vertical", vertical},
                                               {"interactive", interactive},
                                               {"initial", initial},
                                               {"sign", sign},
                                               {"released", true},
                                               {"referenceIndex", referenceIndex},
                                               {"widgetsIndex", carousel.index()},
                                               {"matched", matched}});
                }
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "carousel drag failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
