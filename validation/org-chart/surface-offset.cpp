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
#include <QQuickItemGrabResult>

#include "ERectangle.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    QApplication app(argc, argv);
    if (argc < 2)
        qFatal("org_chart_surface_offset output");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString position : {"764", "763.9999999999999"})
        {
            EUI::ETheme::instance()->setDark(dark);
            const QColor rootColor(dark ? "#141414" : "white");
            const QColor fill(dark ? "#1d1d1d" : "white");
            const QColor border(dark ? "#4c4d4f" : "#dcdfe6");
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            QQmlComponent component(view.engine());
            component.setData(
                QString("import QtQuick 2.15\nRectangle{width:800;height:448;color:'%1';"
                        "Flickable{x:24;y:24;width:600;height:320;clip:true;contentWidth:1364;contentHeight:184;"
                        "contentX:%2;Rectangle{x:692;y:116;width:150;height:56;radius:6;color:'%3';"
                        "border.color:'%4';border.width:1}}}")
                    .arg(rootColor.name(), position, fill.name(), border.name())
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(800, 448);
            view.show();
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(800, 448);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, rootColor);
            owner.setPalette(palette);
            QWidget clip(&owner);
            clip.setGeometry(24, 24, 600, 320);
            EUI::ERectangle rectangle(&clip);
            rectangle.setGeometry(-72, 116, 150, 56);
            rectangle.setRadius(6);
            rectangle.setColor(fill);
            rectangle.setBorderColor(border);
            rectangle.setBorderWidth(1);
            owner.show();
            QTest::qWait(100);
            auto capture = view.contentItem()->grabToImage();
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Capture timeout");
            const auto reference = capture->image().convertToFormat(QImage::Format_ARGB32);
            const auto native    = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (reference.size() != native.size())
                qFatal("Capture dimensions differ");
            int different = 0;
            int maximum   = 0;
            QJsonArray examples;
            for (int y = 0; y < reference.height(); ++y)
                for (int x = 0; x < reference.width(); ++x)
                {
                    const auto a = reference.pixelColor(x, y);
                    const auto b = native.pixelColor(x, y);
                    if (a == b)
                        continue;
                    ++different;
                    maximum = qMax(maximum,
                                   qMax(qAbs(a.alpha() - b.alpha()),
                                        qMax(qAbs(a.red() - b.red()),
                                             qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())))));
                    if (examples.size() < 12)
                        examples.append(QJsonObject{{"x", x},
                                                    {"y", y},
                                                    {"reference", a.name(QColor::HexArgb)},
                                                    {"native", b.name(QColor::HexArgb)}});
                }
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light", position);
            reference.save(output.filePath(name + "-reference.png"));
            native.save(output.filePath(name + "-widgets.png"));
            samples.append(QJsonObject{
                {"case", name}, {"differentPixels", different}, {"maxDelta", maximum}, {"examples", examples}});
            failures += different != 0;
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples}})
                     .toJson());
    return failures ? 1 : 0;
}
