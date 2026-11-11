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
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "style/ETheme.h"
#include "controls/layout/ELayout.h"
#include "controls/form/EFormControls.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: slider_clip imports output");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (bool nested : {false, true})
            for (int top : {-16, -15, -14, -7, 0, 1, 15})
            {
                EUI::ETheme::instance()->setDark(dark);
                const auto page = QColor(dark ? "#141414" : "#ffffff"), surface = EUI::ETheme::instance()->surface();
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString(
                        "import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:560;height:360;color:'%1';"
                        "Component.onCompleted:ETheme.setDark(%2);Rectangle{x:20;y:%4;width:480;height:48;color:'%3'}"
                        "ESlider{x:84;y:%5;width:296;from:0;to:0;stepSize:1000;enabled:false}"
                        "ESlider{x:448;y:%5;width:64;from:0;to:1;value:1}}")
                        .arg(page.name(), dark ? "true" : "false", surface.name())
                        .arg(top - 13)
                        .arg(top)
                        .toUtf8(),
                    QUrl());
                auto *scene = component.create();
                if (!scene)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, scene);
                view.resize(560, 360);
                view.show();
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAttribute(Qt::WA_ShowWithoutActivating);
                owner.setAutoFillBackground(true);
                owner.resize(560, 360);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, page);
                owner.setPalette(palette);
                QWidget background(&owner);
                background.setGeometry(20, top - 13, 480, 48);
                background.setAutoFillBackground(true);
                palette.setColor(QPalette::Window, surface);
                background.setPalette(palette);
                EUI::EContainer layer(&owner);
                layer.contentLayout()->setEnabled(false);
                layer.setGeometry(20, top - 13, 492, 48);
                EUI::ESlider seek(nested ? &layer : &owner), volume(nested ? &layer : &owner);
                seek.setNumberRange(0, 0);
                seek.setNumberStep(1000);
                seek.setEnabled(false);
                seek.setGeometry(nested ? QRect(64, 13, 296, 22) : QRect(84, top, 296, 22));
                volume.setNumberRange(0, 1);
                volume.setNumberValue(1);
                volume.setGeometry(nested ? QRect(428, 13, 64, 22) : QRect(448, top, 64, 22));
                owner.show();
                QTest::qWait(20);
                QImage expected;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                {
                    QQuickRenderControl rendering;
                    QQuickWindow capture(&rendering);
                    capture.resize(560, 360);
                    auto *item = static_cast<QQuickItem *>(scene);
                    item->setParentItem(capture.contentItem());
                    rendering.initialize(nullptr);
                    expected = rendering.grab();
                    item->setParentItem(view.contentItem());
                    rendering.invalidate();
                }
#else
                auto grab = view.contentItem()->grabToImage();
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull())
                    ready.wait(1500);
                expected = grab->image();
#endif
                const auto actual = owner.grab().toImage();
                if (expected.size() != actual.size())
                    qFatal("Capture size mismatch");
                int difference = 0, maximum = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = expected.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta = qMax(qAbs(a.alpha() - b.alpha()),
                                               qMax(qAbs(a.red() - b.red()),
                                                    qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue()))));
                        difference += delta > 1;
                        maximum = qMax(maximum, delta);
                    }
                const auto name =
                    QString("%1-%2-y%3").arg(dark ? "dark" : "light", nested ? "nested" : "direct").arg(top);
                const bool matched = difference == 0;
                failures += !matched;
                samples.append(QJsonObject{
                    {"case", name}, {"matched", matched}, {"differentPixels", difference}, {"maxDelta", maximum}});
                expected.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write slider clipping report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples}})
                     .toJson());
    return failures ? 1 : 0;
}
