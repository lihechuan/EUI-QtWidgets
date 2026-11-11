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
#include <QGraphicsBlurEffect>
#include <QQuickItemGrabResult>

#include "ECarousel.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: carousel_blur original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QJsonArray samples;
    int failures = 0;
    for (bool vertical : {false, true})
        for (bool card : {false, true})
        {
            QQmlComponent component(view.engine());
            component.setData(
                QString("import QtQuick 2.15\nimport EUI 1.0\n"
                        "Rectangle {width:480;height:260;color:'white';"
                        "ECarousel {anchors.fill:parent;autoplay:false;arrow:'never';indicatorPosition:'none';"
                        "motionBlur:true;direction:'%1';type:'%2';model:[1];"
                        "delegate:Rectangle {clip:true;color:'white';Repeater {model:24;"
                        "Rectangle {x:%3;y:%4;width:%5;height:%6;color:(index&1)?'#3176b5':'#cc6655'}}}}}")
                    .arg(vertical ? "vertical" : "horizontal",
                         card ? "card" : "default",
                         vertical ? "0" : "index*20",
                         vertical ? "index*20" : "0",
                         vertical ? "parent.width" : "20",
                         vertical ? "20" : "parent.height")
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
            carousel.setArrow("never");
            carousel.setIndicatorPosition("none");
            carousel.setType(card ? "card" : "default");
            carousel.setDirection(vertical ? "vertical" : "horizontal");
            carousel.setSlideFactory(
                [vertical](const QVariant &, int, QWidget *parent)
                {
                    auto *slide = new QWidget(parent);
                    for (int index = 0; index < 24; ++index)
                    {
                        auto *stripe = new QWidget(slide);
                        stripe->setAutoFillBackground(true);
                        auto palette = stripe->palette();
                        palette.setColor(QPalette::Window, QColor(index % 2 ? "#3176b5" : "#cc6655"));
                        stripe->setPalette(palette);
                        stripe->setGeometry(vertical ? QRect(0, index * 20, 480, 20) : QRect(index * 20, 0, 20, 260));
                    }
                    return slide;
                });
            carousel.setModel({1});
            carousel.setMotionBlur(true);
            carousel.resize(480, 260);
            carousel.show();
            QTest::qWait(350);
            QObject *internal = nullptr;
            for (auto *child : root->findChildren<QObject *>())
            {
                if (child->inherits("QQuickAbstractAnimation"))
                    child->setProperty("running", false);
                if (child->metaObject()->indexOfProperty("blurAmount") >= 0)
                    internal = child;
            }
            auto *effect = carousel.findChild<QGraphicsBlurEffect *>();
            if (!internal || !effect)
                qFatal("Blur property missing");
            for (double amount : {0., .25, .5, 1.})
            {
                internal->setProperty("blurAmount", amount);
                effect->setBlurRadius(amount);
                QTest::qWait(50);
                auto capture = view.rootObject()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Reference capture timed out");
                const auto reference = capture->image().convertToFormat(QImage::Format_ARGB32);
                const auto actual    = carousel.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                int different        = 0;
                int largest          = 0;
                for (int y = 0; y < reference.height(); ++y)
                    for (int x = 0; x < reference.width(); ++x)
                    {
                        const auto a    = reference.pixelColor(x, y);
                        const auto b    = actual.pixelColor(x, y);
                        const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                               qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                        different += delta > 1;
                        largest = qMax(largest, delta);
                    }
                const auto name = QString("%1-%2-%3")
                                      .arg(vertical ? "vertical" : "horizontal", card ? "card" : "default")
                                      .arg(amount);
                reference.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                samples.append(QJsonObject{{"case", name}, {"differentPixels", different}, {"largestDelta", largest}});
                failures += different != 0;
            }
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"cases", samples}, {"failures", failures}}).toJson());
    qInfo() << "carousel blur failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
