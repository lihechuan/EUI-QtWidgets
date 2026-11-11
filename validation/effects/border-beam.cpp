#include <QDir>
#include <QFile>
#include <QTest>
#include <memory>
#include <algorithm>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlListReference>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "EClip.h"
#include "ERectangle.h"
#include "EBorderBeam.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("border_beam_parity imports output [variant]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString mode : {"default",
                                   "size-zero",
                                   "size-one",
                                   "size-fraction",
                                   "size-large",
                                   "count-zero",
                                   "count-three",
                                   "count-max",
                                   "count-over",
                                   "radius-zero",
                                   "radius-fraction",
                                   "radius-over",
                                   "stroke-zero",
                                   "stroke-one",
                                   "stroke-fraction",
                                   "stroke-over",
                                   "outset",
                                   "outset-fraction",
                                   "odd",
                                   "tiny",
                                   "zero-width",
                                   "zero-height",
                                   "color",
                                   "alpha",
                                   "transparent",
                                   "gradient",
                                   "gradient-unsorted",
                                   "gradient-duplicate",
                                   "gradient-empty",
                                   "gradient-invalid",
                                   "disabled",
                                   "hidden",
                                   "reduced",
                                   "content",
                                   "resize",
                                   "move",
                                   "radius-change",
                                   "color-change",
                                   "theme",
                                   "outset-quarter",
                                   "color-whitespace",
                                   "gradient-whitespace",
                                   "gradient-percent-empty",
                                   "gradient-percent-null",
                                   "stacked",
                                   "clipped"})
            for (qreal phase : {0., .125, .5, .875})
            {
                if (argc == 4 && mode != QString::fromLocal8Bit(argv[3]))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light", mode).arg(phase);
                const int width    = mode == "odd" ? 121 : mode == "tiny" ? 1 : mode == "zero-width" ? 0 : 160;
                const int height   = mode == "odd" ? 61 : mode == "tiny" ? 1 : mode == "zero-height" ? 0 : 80;
                const int count    = mode == "count-zero"    ? 0
                                     : mode == "count-three" ? 3
                                     : mode == "count-max"   ? 64
                                     : mode == "count-over"  ? 128
                                                             : 1;
                const qreal size   = mode == "size-zero"       ? 0
                                     : mode == "size-one"      ? 1
                                     : mode == "size-fraction" ? 33.5
                                     : mode == "size-large"    ? 1000
                                                               : 100;
                const qreal radius = mode == "radius-zero"       ? 0
                                     : mode == "radius-fraction" ? 12.75
                                     : mode == "radius-over"     ? 100
                                                                 : 8;
                const qreal stroke = mode == "stroke-zero"       ? 0
                                     : mode == "stroke-one"      ? 1
                                     : mode == "stroke-fraction" ? 3.5
                                     : mode == "stroke-over"     ? 200
                                                                 : 2;
                const qreal outset = mode == "outset" || mode == "clipped" ? 12
                                     : mode == "outset-fraction"           ? 1.5
                                     : mode == "outset-quarter"            ? 1.25
                                                                           : 0;
                QVariant color;
                QString colorExpression;
                if (mode == "color" || mode == "alpha" || mode == "transparent" || mode == "color-whitespace")
                {
                    const QString tint = mode == "color-whitespace" ? " #d04562 "
                                         : mode == "color"          ? "#d04562"
                                         : mode == "alpha"          ? "#8045a062"
                                                                    : "transparent";
                    color              = tint;
                    colorExpression    = "color:'" + tint + "';";
                }
                if (mode.startsWith("gradient"))
                {
                    QVariantList stops;
                    if (mode == "gradient-invalid")
                        stops = {QVariantMap{{"color", "invalid"}, {"percent", 50}}};
                    else if (mode != "gradient-empty")
                    {
                        stops = {QVariantMap{{"color", "#ee4070"}, {"percent", 0}},
                                 QVariantMap{{"color", "#40c080"}, {"percent", mode == "gradient-duplicate" ? 0 : 50}},
                                 QVariantMap{{"color", "#4080ee"}, {"percent", 100}}};
                        if (mode == "gradient-whitespace")
                        {
                            auto first     = stops[0].toMap();
                            first["color"] = " #ee4070 ";
                            stops[0]       = first;
                        }
                        if (mode == "gradient-percent-empty" || mode == "gradient-percent-null")
                        {
                            auto first       = stops[0].toMap();
                            first["percent"] = mode == "gradient-percent-empty" ? QVariant(QString()) : QVariant();
                            stops[0]         = first;
                        }
                        if (mode == "gradient-unsorted")
                            std::reverse(stops.begin(), stops.end());
                    }
                    color = stops;
                    colorExpression =
                        "color:" + QString::fromUtf8(QJsonDocument::fromVariant(stops).toJson(QJsonDocument::Compact)) +
                        ';';
                }
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\n"
                            "Rectangle{width:400;height:240;color:ETheme.dark?'#141414':'white';"
                            "Component.onCompleted:ETheme.setDark(%1)\n"
                            "EBorderBeam{objectName:'tested';x:40;y:40;width:%2;height:%3;running:false;"
                            "count:%4;size:%5;radius:%6;lineWidth:%7;outset:%8;%9%10}%11}")
                        .arg(dark ? "true" : "false")
                        .arg(width)
                        .arg(height)
                        .arg(count)
                        .arg(size)
                        .arg(radius)
                        .arg(stroke)
                        .arg(outset)
                        .arg(colorExpression)
                        .arg(mode == "content" ? "Rectangle{width:120;height:40;radius:8;color:'#173958'}" : "")
                        .arg(mode == "stacked" ? "Rectangle{x:40;y:40;width:80;height:80;color:'#6080c0'}" : "")
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(400, 240);
                view.show();
                auto *tested = root->findChild<QQuickItem *>("tested");
                auto *canvas = root->findChild<QQuickItem *>("borderBeamCanvas");
                if (!tested || !canvas)
                    qFatal("Missing border beam reference");
                QWidget owner;
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.setAutoFillBackground(true);
                owner.resize(400, 240);
                auto palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
                owner.setPalette(palette);
                EUI::EBorderBeam beam(&owner);
                beam.setRunning(false);
                beam.setGeometry(40, 40, width, height);
                beam.setCount(count);
                beam.setSize(size);
                beam.setRadius(radius);
                beam.setLineWidth(stroke);
                beam.setOutset(outset);
                if (color.isValid())
                    beam.setColor(color);
                if (mode == "content")
                {
                    auto *content = new EUI::ERectangle(&beam);
                    content->setGeometry(0, 0, 120, 40);
                    content->setRadius(8);
                    content->setColor(QColor("#173958"));
                    content->setBorderWidth(0);
                }
                if (mode == "stacked")
                {
                    auto *cover = new EUI::ERectangle(&owner);
                    cover->setGeometry(40, 40, 80, 80);
                    cover->setColor(QColor("#6080c0"));
                    cover->setBorderWidth(0);
                }
                owner.show();
                QTest::qWait(40);
                std::unique_ptr<QSignalSpy> clipReady;
                if (mode == "clipped")
                {
                    QQmlComponent clipping(view.engine());
                    clipping.setData("import EUI 1.0\nimport QtQuick 2.15\nEClip{radius:16}", QUrl());
                    auto *clipper = qobject_cast<QQuickItem *>(clipping.create());
                    if (!clipper)
                        qFatal("Cannot create beam clip reference");
                    clipper->setParent(root);
                    clipper->setParentItem(static_cast<QQuickItem *>(root));
                    clipper->setPosition(QPointF(30, 30));
                    clipper->setSize(QSizeF(160, 80));
                    QQmlListReference content(clipper, "content");
                    if (!content.append(tested))
                        qFatal("Cannot append beam clip content");
                    tested->setPosition(QPointF(10, 10));
                    for (auto *object : clipper->findChildren<QObject *>())
                        if (object->metaObject()->indexOfProperty("blurRadius") >= 0 &&
                            object->metaObject()->indexOfProperty("ready") >= 0)
                            clipReady.reset(new QSignalSpy(object, SIGNAL(readyChanged())));
                    if (!clipReady)
                        qFatal("Missing beam clip sampler");
                    auto *panel = new EUI::EClip(&owner);
                    panel->setGeometry(30, 30, 160, 80);
                    panel->setRadius(16);
                    beam.setParent(panel);
                    beam.move(10, 10);
                    panel->show();
                    beam.show();
                }
                if (mode == "resize")
                {
                    tested->setSize(QSizeF(123, 73));
                    beam.resize(123, 73);
                }
                if (mode == "move")
                {
                    tested->setPosition(QPointF(43, 41));
                    beam.move(43, 41);
                }
                if (mode == "radius-change")
                {
                    tested->setProperty("radius", 20);
                    beam.setRadius(20);
                }
                if (mode == "color-change")
                {
                    tested->setProperty("color", "#2080a0");
                    beam.setColor("#2080a0");
                }
                if (mode == "theme")
                {
                    EUI::ETheme::instance()->setDark(!dark);
                    palette.setColor(QPalette::Window, QColor(dark ? "white" : "#141414"));
                    owner.setPalette(palette);
                }
                if (mode == "theme")
                {
                    QQmlComponent toggle(view.engine());
                    toggle.setData(
                        QString("import EUI 1.0\nimport QtQml 2.15\nQtObject{Component.onCompleted:ETheme.setDark(%1)}")
                            .arg(dark ? "false" : "true")
                            .toUtf8(),
                        QUrl());
                    delete toggle.create();
                }
                if (mode == "disabled")
                {
                    tested->setEnabled(false);
                    beam.setEnabled(false);
                }
                if (mode == "hidden")
                {
                    tested->setVisible(false);
                    beam.hide();
                }
                if (mode == "reduced")
                {
                    tested->setProperty("reducedMotion", true);
                    beam.setReducedMotion(true);
                }
                canvas->setProperty("phase", phase);
                beam.setPhase(phase);
                QTest::qWait(30);
                if (canvas->isVisible() && width > 0 && height > 0)
                {
                    QElapsedTimer timer;
                    timer.start();
                    while (!canvas->property("available").toBool() && timer.elapsed() < 1000)
                        QTest::qWait(5);
                    if (!canvas->property("available").toBool())
                        qFatal("Border beam canvas unavailable");
                    QSignalSpy painted(canvas, SIGNAL(painted()));
                    QMetaObject::invokeMethod(canvas, "requestPaint");
                    if (painted.isEmpty() && !painted.wait(1000))
                        qFatal("Border beam canvas did not paint");
                }
                if (clipReady)
                {
                    clipReady->clear();
                    QElapsedTimer timer;
                    timer.start();
                    while (clipReady->count() < 3 && timer.elapsed() < 2000)
                        QTest::qWait(5);
                    if (clipReady->count() < 3)
                        qFatal("Beam clip did not finish fresh captures");
                }
                QImage reference;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                {
                    QQuickRenderControl rendering;
                    QQuickWindow capture(&rendering);
                    capture.resize(400, 240);
                    auto *item = static_cast<QQuickItem *>(root);
                    item->setParentItem(capture.contentItem());
                    rendering.initialize(nullptr);
                    reference = rendering.grab();
                    item->setParentItem(view.contentItem());
                    rendering.invalidate();
                }
#else
                auto grab = view.contentItem()->grabToImage();
                QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
                if (grab->image().isNull() && !ready.wait(1000))
                    qFatal("Border beam capture failed");
                reference = grab->image();
#endif
                reference         = reference.convertToFormat(QImage::Format_ARGB32);
                const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (actual.size() != reference.size())
                    qFatal("Border beam capture size mismatch");
                int difference = 0, largest = 0;
                for (int y = 0; y < actual.height(); ++y)
                    for (int x = 0; x < actual.width(); ++x)
                    {
                        const auto a = actual.pixelColor(x, y), b = reference.pixelColor(x, y);
                        const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                               qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                        difference += delta > 1;
                        largest = qMax(largest, delta);
                    }
                const bool natural =
                    beam.sizeHint() == QSize(qRound(tested->implicitWidth()), qRound(tested->implicitHeight()));
                const bool matched = difference == 0 && natural;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"difference", difference},
                                           {"largestDelta", largest},
                                           {"natural", natural},
                                           {"matched", matched},
                                           {"referenceWidth", tested->implicitWidth()},
                                           {"canvasWidth", canvas->width()},
                                           {"canvasImageWidth", canvas->property("canvasSize").toSizeF().width()},
                                           {"canvasWindowWidth", canvas->property("canvasWindow").toRectF().width()},
                                           {"referenceHeight", tested->implicitHeight()},
                                           {"widgetsWidth", beam.sizeHint().width()},
                                           {"widgetsHeight", beam.sizeHint().height()}});
                actual.save(output.filePath(name + "-widgets.png"));
                reference.save(output.filePath(name + "-reference.png"));
            }
    if (samples.isEmpty())
        qFatal("No border beam cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write border beam report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
