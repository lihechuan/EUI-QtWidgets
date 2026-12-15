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

#include "EImage.h"
#include "ELoading.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: loading_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    const bool odd        = qEnvironmentVariableIntValue("EUI_LOADING_ODD") != 0;
    const bool runtime    = qEnvironmentVariableIntValue("EUI_LOADING_RUNTIME") != 0;
    const bool cycles     = qEnvironmentVariableIntValue("EUI_LOADING_CYCLES") != 0;
    const QSize ownerSize = odd ? QSize(301, 181) : QSize(300, 180);
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    const bool svg        = qEnvironmentVariableIsSet("EUI_LOADING_SVG");
    const QString svgPath = output.absoluteFilePath("spinner.svg");
    if (svg)
    {
        QFile file(svgPath);
        if (!file.open(QIODevice::WriteOnly))
            qFatal("Cannot create SVG");
        file.write("<svg xmlns='http://www.w3.org/2000/svg' width='20' height='20'><rect width='20' height='20' "
                   "fill='#6090c0'/><rect width='8' height='12' fill='#f0a050'/></svg>");
    }
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (bool overlay : {false, true})
            for (bool material : {false, true})
                for (bool clockwise : {false, true})
                    for (bool background : {false, true})
                    {
                        if (runtime && (dark || overlay || background))
                            continue;
                        const auto name = QString("%1-%2-%3-%4-%5")
                                              .arg(dark ? "dark" : "light")
                                              .arg(overlay)
                                              .arg(material)
                                              .arg(clockwise)
                                              .arg(background);
                        if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                            continue;
                        EUI::ETheme::instance()->setDark(dark);
                        QQuickView view;
                        view.setFlag(Qt::Tool);
                        view.setFlag(Qt::WindowDoesNotAcceptFocus);
                        view.setOpacity(0);
                        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                        QQmlComponent component(view.engine());
                        component.setData(QString("import QtQuick 2.15\nimport EUI 1.0\n"
                                                  "Rectangle {id:host;width:%7;height:%8;"
                                                  "color:ETheme.dark?'#141414':'#ffffff';"
                                                  "Component.onCompleted:ETheme.setDark(%1);"
                                                  "ELoading {objectName:'reference';x:100;y:60;width:64;height:40;"
                                                  "target:%2;text:%3;material:%4;clockwise:%5;showBackground:%6}}")
                                              .arg(dark ? "true" : "false",
                                                   overlay ? "host" : "null",
                                                   overlay ? "'Loading text'" : "''",
                                                   material ? "true" : "false",
                                                   clockwise ? "true" : "false",
                                                   background ? "true" : "false")
                                              .arg(ownerSize.width())
                                              .arg(ownerSize.height())
                                              .toUtf8(),
                                          QUrl());
                        auto *root = component.create();
                        if (!root)
                            qFatal("%s", qPrintable(component.errorString()));
                        view.setContent(QUrl(), &component, root);
                        view.resize(ownerSize);
                        view.show();
                        QWidget owner;
                        owner.setAttribute(Qt::WA_DontShowOnScreen);
                        owner.resize(ownerSize);
                        owner.show();
                        EUI::ELoading loading(&owner);
                        loading.setGeometry(100, 60, 64, 40);
                        loading.setMaterial(material);
                        loading.setClockwise(clockwise);
                        loading.setShowBackground(background);
                        if (overlay)
                        {
                            loading.setTarget(&owner);
                            loading.setText("Loading text");
                        }
                        loading.show();
                        auto *reference = root->findChild<QObject *>("reference");
                        const auto width  = qRound(reference->property("implicitWidth").toReal());
                        const auto height = qRound(reference->property("implicitHeight").toReal());
                        if (loading.sizeHint() != QSize(width, height))
                            qFatal("Loading natural size differs from the reference");
                        if (svg)
                        {
                            const QUrl source = QUrl::fromLocalFile(svgPath);
                            reference->setProperty("svg", source);
                            loading.setSvg(source);
                            auto *loader = loading.findChild<EUI::EImage *>();
                            if (!loader)
                                qFatal("SVG loader missing");
                            for (int wait = 0; wait < 100 && loader->status() == EUI::EImage::Loading; ++wait)
                                QTest::qWait(10);
                            if (loader->status() != EUI::EImage::Ready)
                                qFatal("SVG load failed");
                        }
                        QObject *state = nullptr;
                        for (auto *child : reference->findChildren<QObject *>())
                        {
                            if (child->metaObject()->indexOfProperty("cycleOffsetDeg") >= 0)
                                state = child;
                            if (!runtime && child->inherits("QQuickNumberAnimation"))
                                child->setProperty("running", false);
                        }
                        if (!state)
                            qFatal("Loading animation state missing");
                        auto *rotation = loading.findChild<QVariantAnimation *>("loadingRotation");
                        auto *sweep    = loading.findChild<QVariantAnimation *>("loadingSweep");
                        if (runtime)
                        {
                            int previous = 0;
                            for (int elapsed : {0, 40, 100, 250, 375, 750, 1000, 1125, 1375})
                            {
                                QTest::qWait(elapsed - previous);
                                previous                  = elapsed;
                                const int originalAngle   = reference->property("angle").toInt();
                                const int delta           = qAbs(originalAngle - loading.angle());
                                const qreal originalPhase = reference->property("animPhase").toReal();
                                const qreal actualPhase   = sweep->currentValue().toReal();
                                const bool matched        = qMin(delta, 360 - delta) <= 1 &&
                                                     (!material || qAbs(originalPhase - actualPhase) <= .002);
                                failures += !matched;
                                samples.append(QJsonObject{{"case", name},
                                                           {"elapsed", elapsed},
                                                           {"referenceAngle", originalAngle},
                                                           {"widgetsAngle", loading.angle()},
                                                           {"referencePhase", originalPhase},
                                                           {"widgetsPhase", actualPhase},
                                                           {"matched", matched}});
                            }
                            continue;
                        }
                        rotation->pause();
                        if (material)
                            sweep->pause();
                        const QList<int> times = cycles ? QList<int>{0, 125, 375, 750, 1125, 1375, 1750, 2125}
                                                        : QList<int>{0, 125, 375, 750};
                        for (int elapsed : times)
                        {
                            rotation->setCurrentTime(elapsed);
                            sweep->setCurrentTime(elapsed);
                            state->setProperty("angle", loading.angle());
                            state->setProperty(
                                "animPhase",
                                QEasingCurve(QEasingCurve::OutQuad).valueForProgress((elapsed % 1000) / 1000.));
                            state->setProperty("cycleOffsetDeg", (elapsed / 1000 * 255 * (clockwise ? 1 : -1)) % 360);
                            QTest::qWait(30);
                            auto capture = view.contentItem()->grabToImage();
                            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                            if (capture->image().isNull() && !ready.wait(1000))
                                qFatal("Reference capture timed out");
                            const auto original = capture->image().convertToFormat(QImage::Format_ARGB32);
                            const auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                            int different       = 0;
                            int largest         = 0;
                            for (int y = 0; y < original.height(); ++y)
                                for (int x = 0; x < original.width(); ++x)
                                {
                                    const auto a = original.pixelColor(x, y);
                                    const auto b = actual.pixelColor(x, y);
                                    const int delta =
                                        qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                             qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                                    largest = qMax(largest, delta);
                                    different += delta > 1;
                                }
                            const auto prefix = name + "-" + QString::number(elapsed);
                            original.save(output.filePath(prefix + "-reference.png"));
                            actual.save(output.filePath(prefix + "-widgets.png"));
                            failures += different != 0;
                            samples.append(QJsonObject{{"case", name},
                                                       {"elapsed", elapsed},
                                                       {"differentPixels", different},
                                                       {"largestDelta", largest},
                                                       {"matched", different == 0}});
                        }
                    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "loading failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
