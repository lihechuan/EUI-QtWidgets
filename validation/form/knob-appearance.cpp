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

#include "EKnob.h"
#include "EContainer.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("knob_appearance imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (bool wide : {false, true})
            for (const QString &variant : {QString("fraction"),
                                           QString("six-decimals"),
                                           QString("tiny"),
                                           QString("large"),
                                           QString("negative"),
                                           QString("zero-stroke"),
                                           QString("wide-stroke"),
                                           QString("tie-positive"),
                                           QString("tie-negative"),
                                           QString("negative-zero"),
                                           QString("scientific"),
                                           QString("large-integer")})
            {
                const auto name =
                    QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(wide ? "wide" : "square").arg(variant);
                const QSize size   = wide ? QSize(180, 100) : QSize(120, 120);
                const double value = variant == "fraction"        ? .25
                                     : variant == "six-decimals"  ? 33.33333333
                                     : variant == "tiny"          ? .00000049
                                     : variant == "large"         ? 1234567.1234567
                                     : variant == "negative"      ? -2.1234567
                                     : variant == "tie-positive"  ? 1.2345675
                                     : variant == "tie-negative"  ? -1.2345675
                                     : variant == "negative-zero" ? -.00000049
                                     : variant == "scientific"    ? 1.2345678901234568e21
                                     : variant == "large-integer" ? 100000000000000016384.
                                                                  : 50;
                const double from  = value < 0 ? -3 : 0;
                const double to    = variant == "scientific"      ? 2e21
                                     : variant == "large-integer" ? 2e20
                                     : variant == "large"         ? 10000000
                                                                  : 100;
                const int stroke   = variant == "zero-stroke" ? 0 : variant == "wide-stroke" ? 140 : 10;
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:240;height:180;"
                            "color:ETheme.dark?'#141414':'#ffffff';"
                            "Component.onCompleted:ETheme.setDark(%1)"
                            "\nEKnob{x:20;y:20;width:%2;height:%3;value:%4;from:%5;to:%6;strokeWidth:%7}}")
                        .arg(dark ? "true" : "false")
                        .arg(size.width())
                        .arg(size.height())
                        .arg(QString::number(value, 'g', 17))
                        .arg(from)
                        .arg(to)
                        .arg(stroke)
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(240, 180);
                view.show();
                EUI::EContainer owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAutoFillBackground(true);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
                owner.setPalette(palette);
                owner.resize(240, 180);
                EUI::EKnob knob(&owner);
                knob.setNumberRange(from, to);
                knob.setNumberValue(value);
                knob.setStrokeWidth(stroke);
                knob.setGeometry(QRect(QPoint(20, 20), size));
                owner.show();
                knob.show();
                QTest::qWait(30);
                if (view.size() != QSize(240, 180))
                {
                    view.resize(240, 180);
                    QTest::qWait(30);
                }
                const qreal captureScale = QT_VERSION < QT_VERSION_CHECK(6, 0, 0) ? view.devicePixelRatio() : 1;
                auto grab =
                    view.contentItem()->grabToImage(QSize(qRound(240 * captureScale), qRound(180 * captureScale)));
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull() && !ready.wait(1000))
                    qFatal("Knob capture failed");
                const auto original = grab->image().convertToFormat(QImage::Format_ARGB32);
                const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (actual.size() != original.size())
                    qFatal("Knob capture size mismatch");
                int difference = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = actual.pixelColor(x, y);
                        const auto b = original.pixelColor(x, y);
                        if (qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                 qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha()))) > 1)
                            ++difference;
                    }
                const bool matched = !difference;
                failures += !matched;
                actual.save(output.filePath(name + "-widgets.png"));
                original.save(output.filePath(name + "-reference.png"));
                samples.append(QJsonObject{{"case", name}, {"matched", matched}, {"difference", difference}});
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write knob image report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
