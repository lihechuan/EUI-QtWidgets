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

#include "ECarousel.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: carousel_dynamic original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    QQuickView view;
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QJsonArray samples;
    int failures = 0;
    for (const QString &type : {QString("default"), QString("card")})
        for (const QString &direction : {QString("horizontal"), QString("vertical")})
            for (const QString &action : {QString("enter"),
                                          QString("leave"),
                                          QString("arrow"),
                                          QString("next"),
                                          QString("reverse"),
                                          QString("skip")})
            {
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15\nimport EUI 1.0\n"
                            "ECarousel {width:480;height:260;autoplay:false;type:'%1';direction:'%2';model:[1,2,3];"
                            "delegate:Rectangle {color:'#3176b5'}}")
                        .arg(type, direction)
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
                carousel.setType(type);
                carousel.setDirection(direction);
                carousel.resize(480, 260);
                carousel.show();
                QTest::qWait(300);
                auto *slides  = root->findChild<QObject *>("carouselSlides");
                auto *content = slides ? slides->property("contentItem").value<QObject *>() : nullptr;
                if (!content)
                    qFatal("Reference content missing");
                const auto invoke = [root](const char *method)
                {
                    QVariant result;
                    if (!QMetaObject::invokeMethod(root, method, Q_RETURN_ARG(QVariant, result)) || !result.toBool())
                        qFatal("Reference navigation failed");
                };
                invoke("next");
                carousel.next();
                QTest::qWait(60);
                if (action == "enter" || action == "leave")
                {
                    QEvent hover(action == "enter" ? QEvent::Enter : QEvent::Leave);
                    QApplication::sendEvent(&carousel, &hover);
                }
                else if (action == "arrow")
                {
                    root->setProperty("arrow", "never");
                    carousel.setArrow("never");
                }
                else if (action == "reverse")
                {
                    invoke("previous");
                    carousel.previous();
                }
                else
                {
                    invoke("next");
                    carousel.next();
                    if (action == "skip")
                    {
                        invoke("next");
                        carousel.next();
                    }
                }
                int previousTime = 0;
                for (int elapsed : {0, 40, 100, 200, 320})
                {
                    QTest::qWait(elapsed - previousTime);
                    previousTime        = elapsed;
                    const bool vertical = direction == "vertical";
                    const double extent = vertical ? 260 : type == "card" ? 336 : 480;
                    const double origin = vertical ? 0 : (480 - extent) / 2;
                    const double offset = content->property(vertical ? "contentY" : "contentX").toDouble();
                    QJsonArray positions;
                    bool matched = root->property("currentIndex").toInt() == carousel.index();
                    for (int index = 0; index < 3; ++index)
                    {
                        auto *slide           = carousel.findChild<QWidget *>(QStringLiteral("slide%1").arg(index));
                        const double expected = origin + index * extent - offset;
                        const int actual      = vertical ? slide->y() : slide->x();
                        const bool inView     = expected < (vertical ? 260 : 480) && expected + extent > 0;
                        const bool required   = inView && qAbs(index - carousel.index()) <= 1;
                        matched = matched && (!required || (!slide->isHidden() && qAbs(actual - expected) <= 1));
                        positions.append(QJsonObject{{"index", index},
                                                     {"expected", expected},
                                                     {"actual", actual},
                                                     {"hidden", slide->isHidden()}});
                    }
                    samples.append(QJsonObject{{"type", type},
                                               {"direction", direction},
                                               {"action", action},
                                               {"elapsed", elapsed},
                                               {"matched", matched},
                                               {"positions", positions}});
                    failures += !matched;
                }
            }
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "carousel dynamic failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
