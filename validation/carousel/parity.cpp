#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QPropertyAnimation>
#include <QQuickItemGrabResult>

#include "ECarousel.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: carousel_parity original-import-directory output-directory [case-filter]");
    app.setStyle("Fusion");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setPosition(-10000, -10000);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QJsonArray results;
    QJsonArray transitions;
    int failures           = 0;
    int transitionFailures = 0;
    for (bool dark : {false, true})
        for (bool labels : {false, true})
            for (const QString &position : {QString("inside"), QString("outside"), QString("none")})
                for (const QString &direction : {QString("horizontal"), QString("vertical")})
                    for (const QString &type : {QString("default"), QString("card")})
                        for (int initial : {0, 1, 2})
                        {
                            const auto name =
                                QString("%1-%2-%3-%4-%5-%6")
                                    .arg(dark ? "dark" : "light", labels ? "labels" : "dots", position, direction, type)
                                    .arg(initial);
                            if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                                continue;
                            EUI::ETheme::instance()->setDark(dark);
                            const auto model = labels ? "[{label:'One'},{label:'Two'},{label:'Three'}]" : "[1,2,3]";
                            const auto qml =
                                QString(
                                    "import QtQuick 2.15\nimport EUI 1.0\n"
                                    "Rectangle "
                                    "{width:480;height:260;color:'%1';Component.onCompleted:ETheme.setDark(%2);"
                                    "ECarousel {objectName:'reference';anchors.fill:parent;autoplay:false;model:%3;"
                                    "indicatorPosition:'%4';direction:'%5';type:'%6';initialIndex:%7;"
                                    "delegate:Rectangle {color:['#3176b5','#cc6655','#66aa77'][parent.slideIndex]}}}")
                                    .arg(dark ? "#141414" : "#ffffff",
                                         dark ? "true" : "false",
                                         model,
                                         position,
                                         direction,
                                         type)
                                    .arg(initial);
                            QQmlComponent component(view.engine());
                            component.setData(qml.toUtf8(), QUrl());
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
                                    slide->setAutoFillBackground(true);
                                    auto palette = slide->palette();
                                    palette.setColor(QPalette::Window,
                                                     QColor(QStringList{"#3176b5", "#cc6655", "#66aa77"}.at(index)));
                                    slide->setPalette(palette);
                                    return slide;
                                });
                            carousel.setModel(labels ? QVariantList{QVariantMap{{"label", "One"}},
                                                                    QVariantMap{{"label", "Two"}},
                                                                    QVariantMap{{"label", "Three"}}}
                                                     : QVariantList{1, 2, 3});
                            carousel.setIndicatorPosition(position);
                            carousel.setDirection(direction);
                            carousel.setType(type);
                            carousel.setInitialIndex(initial);
                            carousel.resize(480, 260);
                            carousel.show();
                            QTest::qWait(300);
                            auto capture = view.rootObject()->grabToImage();
                            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                            if (capture->image().isNull() && !ready.wait(1000))
                                qFatal("Reference capture timed out");
                            const auto reference = capture->image().convertToFormat(QImage::Format_ARGB32);
                            const auto actual    = carousel.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                            if (actual.size() != reference.size())
                                qFatal("Reference and Widgets capture sizes differ");
                            int different = 0;
                            for (int y = 0; y < reference.height(); ++y)
                                for (int x = 0; x < reference.width(); ++x)
                                    different += reference.pixel(x, y) != actual.pixel(x, y);
                            reference.save(output.filePath(name + "-reference.png"));
                            actual.save(output.filePath(name + "-widgets.png"));
                            results.append(QJsonObject{{"case", name}, {"differentPixels", different}});
                            failures += different > 0;
                            if (!dark && !labels && position == "inside" && direction == "horizontal" && initial == 0 &&
                                type == "default")
                            {
                                auto *referenceControl = root->findChild<QObject *>("reference");
                                auto *slides           = root->findChild<QObject *>("carouselSlides");
                                if (!referenceControl || !slides)
                                    qFatal("Reference carousel structure missing");
                                auto *content = slides->property("contentItem").value<QObject *>();
                                if (!content)
                                    qFatal("Reference SwipeView content missing");
                                QVariant returned;
                                if (!QMetaObject::invokeMethod(
                                        referenceControl, "next", Q_RETURN_ARG(QVariant, returned)) ||
                                    !returned.toBool())
                                    qFatal("Reference next operation failed");
                                carousel.next();
                                int previousTime = 0;
                                for (int elapsed : {0, 20, 60, 140, 260, 320})
                                {
                                    if (elapsed)
                                        QTest::qWait(elapsed - previousTime);
                                    previousTime = elapsed;
                                    QJsonArray frames;
                                    const double referenceOffset = content->property("contentX").toDouble();
                                    for (auto *animation : carousel.findChildren<QPropertyAnimation *>())
                                        if (animation->propertyName() == "geometry")
                                        {
                                            frames.append(
                                                QJsonObject{{"time", animation->currentTime()},
                                                            {"x", animation->targetObject()->property("x").toInt()}});
                                            const int index = animation->startValue().toRect().x() / 480;
                                            transitionFailures +=
                                                qAbs(animation->targetObject()->property("x").toInt() -
                                                     (index * 480 - referenceOffset)) > 1;
                                            transitionFailures += animation->duration() != 250;
                                        }
                                    transitions.append(QJsonObject{{"elapsed", elapsed},
                                                                   {"referenceOffset", referenceOffset},
                                                                   {"widgetsFrames", frames}});
                                }
                            }
                        }
    QFile report(output.filePath("report.json"));
    if (results.isEmpty())
        qFatal("No cases matched");
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"cases", results},
                                           {"failures", failures},
                                           {"transitionFailures", transitionFailures},
                                           {"transitions", transitions}})
                     .toJson());
    qInfo() << "carousel static parity failures:" << failures << "/" << results.size();
    qInfo() << "carousel transition failures:" << transitionFailures;
    return failures || transitionFailures ? 1 : 0;
}
