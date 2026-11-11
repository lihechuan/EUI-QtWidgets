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
#include <QQmlProperty>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QVariantAnimation>
#include <QQuickRenderControl>
#include <QQuickItemGrabResult>

#include "ERipple.h"
#include "style/ETheme.h"

QQuickItem *waveItem(QQuickItem *target)
{
    for (auto *surface : target->childItems())
        if (surface->clip() && surface->z() == 100)
            for (auto *wave : surface->childItems())
                if (wave->property("radius").isValid())
                    return wave;
    qFatal("Ripple wave missing");
    return nullptr;
}

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("ripple_parity imports output [variant]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (const QString variant : {"default",      "corner",       "outside",  "fraction",        "odd",
                                      "tiny",         "tall",         "wide",     "color",           "alpha",
                                      "transparent",  "duration",     "disabled", "target-disabled", "resize",
                                      "color-change", "theme-change", "restart",  "disabled-during", "reattach"})
        {
            if (argc == 4 && variant != QString::fromLocal8Bit(argv[3]))
                continue;
            EUI::ETheme::instance()->setDark(dark);
            const QString name  = (dark ? "dark-" : "light-") + variant;
            const int width     = variant == "tiny" ? 1 : variant == "odd" ? 121 : variant == "tall" ? 40 : 160;
            const int height    = variant == "tiny" ? 1 : variant == "odd" ? 61 : variant == "wide" ? 20 : 80;
            const QPointF point = variant == "corner"     ? QPointF(0, 0)
                                  : variant == "outside"  ? QPointF(-10, 25)
                                  : variant == "fraction" ? QPointF(42.25, 20.5)
                                                          : QPointF(width / 2., height / 2.);
            const QString color = variant == "color"         ? "#d04562"
                                  : variant == "alpha"       ? "#8045a062"
                                  : variant == "transparent" ? "transparent"
                                                             : QString();
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import EUI 1.0\nimport QtQuick 2.15\n"
                        "Rectangle{width:240;height:160;color:ETheme.dark?'#141414':'white';"
                        "Component.onCompleted:ETheme.setDark(%1)\n"
                        "Rectangle{id:target;objectName:'target';x:20;y:20;width:%2;height:%3;"
                        "color:ETheme.dark?'#292929':'#edf1f5'}"
                        "Rectangle{id:second;objectName:'second';x:180;y:20;width:40;height:80;color:'#8595a5'}"
                        "ERipple{objectName:'tested';target:target;%4}}")
                    .arg(dark ? "true" : "false")
                    .arg(width)
                    .arg(height)
                    .arg(color.isEmpty() ? "" : "color:'" + color + "';")
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(240, 160);
            view.show();
            auto *tested = root->findChild<QQuickItem *>("tested");
            auto *target = root->findChild<QQuickItem *>("target");
            auto *second = root->findChild<QQuickItem *>("second");
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            owner.resize(240, 160);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "white"));
            owner.setPalette(palette);
            QWidget nativeTarget(&owner), nativeSecond(&owner);
            nativeTarget.setAutoFillBackground(true);
            nativeSecond.setAutoFillBackground(true);
            palette.setColor(QPalette::Window, QColor(dark ? "#292929" : "#edf1f5"));
            nativeTarget.setPalette(palette);
            palette.setColor(QPalette::Window, QColor("#8595a5"));
            nativeSecond.setPalette(palette);
            nativeTarget.setGeometry(20, 20, width, height);
            nativeSecond.setGeometry(180, 20, 40, 80);
            EUI::ERipple ripple(&owner);
            ripple.attach(&nativeTarget);
            if (!color.isEmpty())
                ripple.setColor(QColor(color));
            const int duration = variant == "duration" ? 900 : 450;
            tested->setProperty("duration", duration);
            ripple.setDuration(duration);
            tested->setEnabled(variant != "disabled");
            ripple.setEnabled(variant != "disabled");
            target->setEnabled(variant != "target-disabled");
            nativeTarget.setEnabled(variant != "target-disabled");
            owner.show();
            QTest::qWait(20);
            int referenceSignals = 0, nativeSignals = 0;
            QSignalSpy referenceTriggered(tested, SIGNAL(triggered(double, double)));
            QObject::connect(&ripple, &EUI::ERipple::triggered, &owner, [&](qreal, qreal) { ++nativeSignals; });
            QVariant returned;
            if (!QMetaObject::invokeMethod(tested,
                                           "pulse",
                                           Q_RETURN_ARG(QVariant, returned),
                                           Q_ARG(QVariant, point.x()),
                                           Q_ARG(QVariant, point.y())))
                qFatal("Ripple pulse unavailable");
            const bool accepted = ripple.pulse(point.x(), point.y());
            if (variant == "restart")
            {
                QMetaObject::invokeMethod(
                    tested, "pulse", Q_RETURN_ARG(QVariant, returned), Q_ARG(QVariant, 20.), Q_ARG(QVariant, 15.));
                ripple.pulse(20, 15);
            }
            auto *wave        = waveItem(target);
            QObject *parallel = nullptr;
            for (auto *animation : tested->findChildren<QObject *>())
                if (QByteArray(animation->metaObject()->className()).contains("ParallelAnimation"))
                {
                    parallel = animation;
                    if (animation->property("running").toBool())
                        QMetaObject::invokeMethod(animation, "stop");
                }
            QQmlComponent controllerComponent(view.engine());
            controllerComponent.setData("import QtQuick 2.15\nAnimationController {}", QUrl());
            auto *controller = controllerComponent.create();
            controller->setParent(root);
            if (!parallel || !QQmlProperty::write(controller, "animation", QVariant::fromValue(parallel)))
                qFatal("Ripple animation controller assignment failed");
            auto *surface   = nativeTarget.findChild<QWidget *>("euiRippleSurface");
            auto *animation = surface->findChild<QVariantAnimation *>();
            if (!animation)
                qFatal("Native ripple animation missing");
            if (animation->state() == QAbstractAnimation::Running)
                animation->pause();
            if (variant == "resize")
            {
                target->setWidth(120);
                target->setHeight(100);
                nativeTarget.resize(120, 100);
            }
            if (variant == "disabled-during")
            {
                tested->setEnabled(false);
                ripple.setEnabled(false);
            }
            if (variant == "color-change")
            {
                tested->setProperty("color", QColor("#d04562"));
                ripple.setColor(QColor("#d04562"));
            }
            if (variant == "theme-change")
            {
                EUI::ETheme::instance()->setDark(!dark);
                QQmlComponent change(view.engine());
                change.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nItem{Component.onCompleted:ETheme.setDark(%1)}")
                        .arg(dark ? "false" : "true")
                        .toUtf8(),
                    QUrl());
                delete change.create();
                palette = owner.palette();
                palette.setColor(QPalette::Window, QColor(!dark ? "#141414" : "white"));
                owner.setPalette(palette);
                palette.setColor(QPalette::Window, QColor(!dark ? "#292929" : "#edf1f5"));
                nativeTarget.setPalette(palette);
            }
            if (variant == "reattach")
            {
                tested->setProperty("target", QVariant::fromValue(second));
                ripple.attach(&nativeSecond);
            }
            for (int elapsed : {0, 90, 225, 360, 450})
            {
                const qreal progress = elapsed / 450.;
                if (returned.toBool())
                {
                    controller->setProperty("progress", progress);
                    if (qAbs(wave->scale() - progress) > .00001 ||
                        qAbs(wave->opacity() - .25 * (1 - progress)) > .00001)
                        qFatal("Ripple animation progress mismatch");
                }
                animation = (variant == "reattach" ? nativeSecond : nativeTarget).findChild<QVariantAnimation *>();
                if (animation)
                    animation->setCurrentTime(qRound(duration * progress));
                QTest::qWait(10);
                QImage reference;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                {
                    QQuickRenderControl rendering;
                    QQuickWindow capture(&rendering);
                    capture.resize(240, 160);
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
                    qFatal("Ripple capture failed");
                reference = grab->image();
#endif
                reference         = reference.convertToFormat(QImage::Format_ARGB32);
                const auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                if (reference.size() != actual.size())
                    qFatal("Ripple capture size mismatch");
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
                referenceSignals          = referenceTriggered.size();
                const int expectedSignals = variant == "disabled" ? 0 : variant == "restart" ? 2 : 1;
                const bool matched        = !difference && returned.toBool() == accepted &&
                                     referenceSignals == expectedSignals && nativeSignals == expectedSignals;
                const QString key = name + "-" + QString::number(elapsed);
                samples.append(QJsonObject{{"case", key},
                                           {"difference", difference},
                                           {"largestDelta", largest},
                                           {"referenceAccepted", returned.toBool()},
                                           {"widgetsAccepted", accepted},
                                           {"referenceSignals", referenceSignals},
                                           {"widgetsSignals", nativeSignals},
                                           {"matched", matched}});
                failures += !matched;
                actual.save(output.filePath(key + "-widgets.png"));
                reference.save(output.filePath(key + "-reference.png"));
            }
            QQmlProperty::write(controller, "animation", QVariant::fromValue(static_cast<QObject *>(nullptr)));
        }
    if (samples.isEmpty())
        qFatal("No ripple cases");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write ripple report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
