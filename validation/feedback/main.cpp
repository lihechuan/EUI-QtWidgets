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
#include <QQuickItemGrabResult>

#include "EDrawer.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: feedback_parity original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    const bool header = qEnvironmentVariableIntValue("EUI_FEEDBACK_HEADER") != 0;
    const bool dark   = qEnvironmentVariableIntValue("EUI_FEEDBACK_DARK") != 0;
    EUI::ETheme::instance()->setDark(dark);
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const auto edge : {Qt::LeftEdge, Qt::TopEdge, Qt::RightEdge, Qt::BottomEdge})
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData(QString("import QtQuick 2.15\nimport EUI 1.0\n"
                                  "Item {width:800;height:600;Component.onCompleted:ETheme.setDark(%3);"
                                  "EDrawer {objectName:'reference';title:'Drawer title';"
                                  "autofocus:false;drawerSize:320;edge:%1;showHeader:%2}}")
                              .arg(edge == Qt::LeftEdge    ? "Qt.LeftEdge"
                                   : edge == Qt::TopEdge   ? "Qt.TopEdge"
                                   : edge == Qt::RightEdge ? "Qt.RightEdge"
                                                           : "Qt.BottomEdge")
                              .arg(header ? "true" : "false", dark ? "true" : "false")
                              .toUtf8(),
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(800, 600);
        view.show();
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(800, 600);
        owner.show();
        EUI::EDrawer drawer(&owner);
        drawer.setAttribute(Qt::WA_DontShowOnScreen);
        drawer.setAutofocus(false);
        drawer.setShowHeader(header);
        drawer.setTitle("Drawer title");
        drawer.setEdge(edge);
        QTest::qWait(50);
        auto *reference = root->findChild<QObject *>("reference");
        if (!reference)
            qFatal("Reference drawer missing");
        QSignalSpy originalOpened(reference, SIGNAL(opened()));
        QSignalSpy widgetsOpened(&drawer, &EUI::EDialog::opened);
        const auto invoke = [reference](const char *method)
        {
            QVariant result;
            if (!QMetaObject::invokeMethod(reference, method, Q_RETURN_ARG(QVariant, result)) || !result.toBool())
                qFatal("Reference operation failed");
        };
        const auto sample = [&](const QString &phase, int elapsed)
        {
            const auto origin = owner.mapToGlobal(QPoint());
            const qreal actual =
                edge == Qt::LeftEdge    ? qreal(drawer.x() - origin.x() + drawer.width()) / drawer.width()
                : edge == Qt::RightEdge ? qreal(origin.x() + owner.width() - drawer.x()) / drawer.width()
                : edge == Qt::TopEdge   ? qreal(drawer.y() - origin.y() + drawer.height()) / drawer.height()
                                        : qreal(origin.y() + owner.height() - drawer.y()) / drawer.height();
            const qreal expected = reference->property("position").toReal();
            const bool matched   = qAbs(expected - actual) <= .005 && originalOpened.count() == widgetsOpened.count();
            failures += !matched;
            samples.append(QJsonObject{{"edge", int(edge)},
                                       {"phase", phase},
                                       {"elapsed", elapsed},
                                       {"reference", expected},
                                       {"widgets", actual},
                                       {"originalOpened", originalOpened.count()},
                                       {"widgetsOpened", widgetsOpened.count()},
                                       {"matched", matched}});
        };
        invoke("open");
        drawer.open();
        int previous = 0;
        for (int elapsed : {0, 40, 100, 160, 220, 300})
        {
            QTest::qWait(elapsed - previous);
            previous = elapsed;
            sample("open", elapsed);
        }
        auto capture = view.contentItem()->grabToImage();
        QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
        if (capture->image().isNull() && !ready.wait(1000))
            qFatal("Reference capture timed out");
        QImage referenceImage(capture->image().size(), QImage::Format_ARGB32);
        referenceImage.fill(EUI::ETheme::instance()->background());
        {
            QPainter painter(&referenceImage);
            painter.drawImage(0, 0, capture->image());
        }
        auto actualImage = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
        {
            QPainter painter(&actualImage);
            painter.setOpacity(drawer.windowOpacity());
            painter.drawPixmap(drawer.pos() - owner.mapToGlobal(QPoint()), drawer.grab());
        }
        if (referenceImage.size() != actualImage.size())
            qFatal("Image sizes differ: reference %dx%d, widgets %dx%d",
                   referenceImage.width(),
                   referenceImage.height(),
                   actualImage.width(),
                   actualImage.height());
        int different = 0;
        for (int y = 0; y < referenceImage.height(); ++y)
            for (int x = 0; x < referenceImage.width(); ++x)
                different += referenceImage.pixel(x, y) != actualImage.pixel(x, y);
        referenceImage.save(output.filePath(QString("drawer-%1-reference.png").arg(int(edge))));
        actualImage.save(output.filePath(QString("drawer-%1-widgets.png").arg(int(edge))));
        samples.append(QJsonObject{
            {"edge", int(edge)}, {"phase", "static"}, {"differentPixels", different}, {"matched", different == 0}});
        failures += different != 0;
        invoke("close");
        drawer.close();
        previous = 0;
        for (int elapsed : {0, 40, 100, 160, 220, 300})
        {
            QTest::qWait(elapsed - previous);
            previous = elapsed;
            sample("close", elapsed);
        }
        invoke("open");
        drawer.open();
        QTest::qWait(60);
        sample("interrupt-enter", 60);
        invoke("close");
        drawer.close();
        QTest::qWait(40);
        sample("interrupt-exit", 40);
        invoke("open");
        drawer.open();
        previous = 0;
        for (int elapsed : {0, 30, 70, 140, 230, 300})
        {
            QTest::qWait(elapsed - previous);
            previous = elapsed;
            sample("reopen", elapsed);
        }
        drawer.setEnterDuration(0);
        drawer.setExitDuration(0);
        drawer.hide();
        app.processEvents();
        drawer.open();
        app.processEvents();
        const auto verify = [&](bool condition, const char *label)
        {
            failures += !condition;
            samples.append(QJsonObject{{"edge", int(edge)}, {"phase", label}, {"matched", condition}});
        };
        drawer.setBeforeClose([] { return false; });
        verify(!drawer.close() && drawer.isVisible(), "close-guard-reject");
        drawer.setBeforeClose({});
        drawer.setCloseDelay(30);
        verify(drawer.close() && drawer.closePending() && drawer.isVisible(), "close-delay-start");
        QTest::qWait(60);
        verify(!drawer.isVisible(), "close-delay-finish");
        drawer.setCloseDelay(0);
        int created = 0;
        drawer.setDestroyOnClose(true);
        drawer.setContentFactory(
            [&created](QWidget *parent)
            {
                ++created;
                return new QWidget(parent);
            });
        drawer.open();
        verify(created == 1 && drawer.loadedContent(), "content-created");
        drawer.close();
        app.processEvents();
        verify(!drawer.loadedContent(), "content-destroyed");
        drawer.open();
        verify(created == 2 && drawer.loadedContent(), "content-recreated");
        drawer.hide();
        drawer.setDrawerSize("50%");
        drawer.open();
        const bool horizontal = edge == Qt::LeftEdge || edge == Qt::RightEdge;
        verify(qRound(drawer.resolvedSize()) == (horizontal ? 400 : 300), "percentage-size");
        owner.resize(1000, 700);
        app.processEvents();
        verify((horizontal ? drawer.width() : drawer.height()) == (horizontal ? 500 : 350), "owner-resize");
        drawer.hide();
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "feedback failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
