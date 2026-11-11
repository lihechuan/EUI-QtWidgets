#include <QDir>
#include <stdexcept>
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

#include "EIcons.h"
#include "ESwitch.h"
#include "style/ETheme.h"

class Switch : public EUI::ESwitch
{
public:
    using EUI::ESwitch::ESwitch;
    qreal position() const { return visualPosition(); }
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: switch_parity original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures     = 0;
    const auto check = [&](const QString &name, bool pass, const QJsonObject &details)
    {
        auto row = details;
        row.insert("case", name);
        row.insert("matched", pass);
        samples.append(row);
        failures += !pass;
    };
    for (bool dark : {false, true})
        for (int size : {0, 1, 2})
        {
            const QString name = QString("%1-%2").arg(dark ? "dark" : "light").arg(size);
            EUI::ETheme::instance()->setDark(dark);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(
                QString("import QtQuick 2.15;import EUI 1.0;Rectangle{id:scene;width:160;height:80;"
                        "property int guardMode:0;property var pendingResolve;"
                        "function finishGuard(allowed){pendingResolve(allowed)}"
                        "color:ETheme.dark?'#141414':'#ffffff';"
                        "Component.onCompleted:ETheme.setDark(%1);"
                        "function toggleTheme(){ETheme.setDark(!ETheme.dark)}"
                        "ESwitch{id:control;objectName:'reference';x:40;y:30;size:%2;"
                        "beforeChange:function(){if(scene.guardMode===1)return false;"
                        "if(scene.guardMode===3)throw new Error('Denied');"
                        "if(scene.guardMode===2)return {then:function(resolve,reject){scene.pendingResolve=resolve}};"
                        "return true};"
                        "activeIcon:EIcons.CHECK;inactiveIcon:EIcons.CHECK;duration:300}}")
                    .arg(dark ? "true" : "false")
                    .arg(size)
                    .toUtf8(),
                QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(160, 80);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");
            auto *track     = root->findChild<QQuickItem *>("switchTrack");
            auto *thumb     = root->findChild<QQuickItem *>("switchThumb");
            QWidget owner;
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.setAutoFillBackground(true);
            auto palette = owner.palette();
            palette.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(palette);
            owner.resize(160, 80);
            Switch widget(&owner);
            widget.setSize(EUI::ESize(size));
            widget.setActiveIcon(int(EUI::EIcons::IconType::CHECK));
            widget.setInactiveIcon(int(EUI::EIcons::IconType::CHECK));
            widget.resize(widget.sizeHint());
            widget.move(40, 30);
            owner.show();
            QTest::qWait(350);
            const auto sample = [&](const QString &step)
            {
                if (qEnvironmentVariableIntValue("EUI_SWITCH_FRAMES") || step.endsWith("-220") ||
                    step.endsWith("-280") || step.startsWith("duration-"))
                {
                    auto capture = view.contentItem()->grabToImage();
                    QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                    if (capture->image().isNull() && !ready.wait(1000))
                        qFatal("Reference capture timed out");
                    const QImage original = capture->image().convertToFormat(QImage::Format_ARGB32);
                    const QImage actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    int different         = 0;
                    int maximum           = 0;
                    for (int y = 0; y < original.height(); ++y)
                        for (int x = 0; x < original.width(); ++x)
                        {
                            const QColor first  = original.pixelColor(x, y);
                            const QColor second = actual.pixelColor(x, y);
                            const int delta =
                                qMax(qAbs(first.red() - second.red()),
                                     qMax(qAbs(first.green() - second.green()), qAbs(first.blue() - second.blue())));
                            different += delta > 1;
                            maximum = qMax(maximum, delta);
                        }
                    original.save(output.filePath(name + '-' + step + "-reference.png"));
                    actual.save(output.filePath(name + '-' + step + "-widgets.png"));
                    check(name + '-' + step + "-frame",
                          different == 0,
                          {{"differentPixels", different}, {"maxDelta", maximum}});
                }
                const qreal expectedPosition = (thumb->x() - 2) / (track->width() - thumb->width() - 4);
                check(name + '-' + step + "-position",
                      qAbs(expectedPosition - widget.position()) < .02,
                      {{"reference", expectedPosition}, {"widgets", widget.position()}});
                const QColor expected = track->property("color").value<QColor>();
                const QColor actual   = widget.grab().toImage().pixelColor(widget.width() / 2, 1);
                const int delta =
                    qMax(qAbs(expected.red() - actual.red()),
                         qMax(qAbs(expected.green() - actual.green()), qAbs(expected.blue() - actual.blue())));
                check(name + '-' + step + "-track",
                      delta <= 2,
                      {{"reference", expected.name()}, {"widgets", actual.name()}, {"maxDelta", delta}});
            };
            const auto setChecked = [&](bool checked)
            {
                reference->setProperty("checked", checked);
                widget.setChecked(checked);
            };
            setChecked(true);
            for (int wait : {0, 40, 60, 220})
            {
                QTest::qWait(wait);
                sample(QString("enter-%1").arg(wait));
            }
            setChecked(false);
            QTest::qWait(80);
            sample("reverse-before");
            setChecked(true);
            for (int wait : {0, 40, 280})
            {
                QTest::qWait(wait);
                sample(QString("reverse-%1").arg(wait));
            }
            reference->setProperty("activeColor", QColor("#ff8020"));
            widget.setActiveColor(QColor("#ff8020"));
            for (int wait : {0, 40, 60, 220})
            {
                QTest::qWait(wait);
                sample(QString("color-%1").arg(wait));
            }
            reference->setProperty("enabled", false);
            widget.setEnabled(false);
            for (int wait : {0, 40, 60, 220})
            {
                QTest::qWait(wait);
                sample(QString("disabled-%1").arg(wait));
            }
            reference->setProperty("enabled", true);
            widget.setEnabled(true);
            setChecked(false);
            QTest::qWait(350);
            QMetaObject::invokeMethod(root, "toggleTheme");
            EUI::ETheme::instance()->setDark(!dark);
            palette.setColor(QPalette::Window, QColor(dark ? "#ffffff" : "#141414"));
            owner.setPalette(palette);
            for (int wait : {0, 40, 60, 220})
            {
                QTest::qWait(wait);
                sample(QString("theme-%1").arg(wait));
            }
            for (int duration : {0, -1, 80})
            {
                reference->setProperty("duration", duration);
                widget.setDuration(duration);
                setChecked(false);
                QTest::qWait(200);
                sample(QString("duration-%1-off").arg(duration));
                setChecked(true);
                QTest::qWait(200);
                sample(QString("duration-%1-on").arg(duration));
            }
            std::function<void(bool)> pending;
            QSignalSpy rejected(&widget, &EUI::ESwitch::changeRejected);
            QSignalSpy originalRejected(reference, SIGNAL(changeRejected(QString)));
            for (int mode : {1, 0, 2, 2, 3, 2})
            {
                setChecked(false);
                reference->setProperty("duration", 0);
                widget.setDuration(0);
                root->setProperty("guardMode", mode);
                if (mode == 2)
                    widget.setAsyncBeforeChange([&](std::function<void(bool)> resolve) { pending = resolve; });
                else if (mode == 3)
                    widget.setBeforeChange([]() -> bool { throw std::runtime_error("Denied"); });
                else
                    widget.setBeforeChange([mode] { return mode == 0; });
                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(45, 35));
                widget.click();
                QTest::qWait(20);
                const auto guardState = [&](const QString &phase)
                {
                    check(name + QString("-guard-%1-%2").arg(mode).arg(phase),
                          reference->property("checked").toBool() == widget.isChecked() &&
                              reference->property("loading").toBool() == widget.loading() &&
                              originalRejected.count() == rejected.count(),
                          {{"referenceChecked", reference->property("checked").toBool()},
                           {"widgetsChecked", widget.isChecked()},
                           {"referenceLoading", reference->property("loading").toBool()},
                           {"widgetsLoading", widget.loading()}});
                };
                guardState("requested");
                if (mode == 2)
                {
                    static int request = 0;
                    const bool allowed = ++request % 2;
                    if (request % 3 == 0)
                    {
                        reference->setProperty("enabled", false);
                        widget.setEnabled(false);
                    }
                    QMetaObject::invokeMethod(root, "finishGuard", Q_ARG(QVariant, QVariant(allowed)));
                    pending(allowed);
                    QTest::qWait(20);
                    guardState("resolved");
                    reference->setProperty("enabled", true);
                    widget.setEnabled(true);
                }
            }
            view.hide();
        }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(samples).toJson());
    qInfo("Switch: %d/%d checks passed", samples.size() - failures, samples.size());
    return failures ? 1 : 0;
}
