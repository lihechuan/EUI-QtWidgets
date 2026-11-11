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
#include <QPropertyAnimation>
#include <QQuickItemGrabResult>

#include "EDialog.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: dialog_parity original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    const bool contentVisible = qEnvironmentVariableIntValue("EUI_DIALOG_CONTENT") != 0;
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
    {
        EUI::ETheme::instance()->setDark(dark);
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData(QString("import QtQuick 2.15\nimport EUI 1.0\n"
                                  "Item {width:800;height:600;Component.onCompleted:ETheme.setDark(%1);"
                                  "EDialog {objectName:'reference';autofocus:false;showHeader:%2;showFooter:%2;"
                                  "title:'Dialog title';text:%3;cancelText:'Cancel';confirmText:'Confirm';implicitHeight:220}}")
                              .arg(dark ? "true" : "false", contentVisible ? "true" : "false", contentVisible ? "'Dialog body text'" : "''")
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
        EUI::EDialog dialog(&owner);
        dialog.setAttribute(Qt::WA_DontShowOnScreen);
        dialog.setAutofocus(false);
        dialog.setShowHeader(contentVisible);
        dialog.setShowFooter(contentVisible);
        dialog.setTitle("Dialog title");
        dialog.setText(contentVisible ? "Dialog body text" : "");
        dialog.setCancelText("Cancel");
        dialog.setConfirmText("Confirm");
        dialog.resize(420, 220);
        QTest::qWait(50);
        auto *reference = root->findChild<QObject *>("reference");
        if (!reference)
            qFatal("Reference dialog missing");
        auto *content = reference->property("contentItem").value<QObject *>();
        auto *surface = qobject_cast<QQuickItem *>(content);
        surface       = surface ? surface->parentItem() : nullptr;
        if (!surface)
            qFatal("Reference popup item missing");
        QSignalSpy originalOpened(reference, SIGNAL(opened()));
        QSignalSpy widgetsOpened(&dialog, &EUI::EDialog::opened);
        const auto invoke = [reference](const char *method)
        {
            QVariant result;
            if (!QMetaObject::invokeMethod(reference, method, Q_RETURN_ARG(QVariant, result)) || !result.toBool())
                qFatal("Reference operation failed");
        };
        const auto sample = [&](const QString &phase, int elapsed)
        {
            const qreal opacity = dialog.property("euiDialogOpacity").toReal();
            const qreal scale   = dialog.property("euiDialogScale").toReal();
            const bool visible  = reference->property("visible").toBool();
            const bool matched =
                visible == dialog.isVisible() &&
                (!visible || (qAbs(surface->opacity() - opacity) < .001 && qAbs(surface->scale() - scale) < .001)) &&
                originalOpened.count() == widgetsOpened.count();
            failures += !matched;
            samples.append(QJsonObject{{"dark", dark},
                                       {"phase", phase},
                                       {"elapsed", elapsed},
                                       {"referenceOpacity", surface->opacity()},
                                       {"widgetsOpacity", opacity},
                                       {"referenceScale", surface->scale()},
                                       {"widgetsScale", scale},
                                       {"referenceOpened", originalOpened.count()},
                                       {"widgetsOpened", widgetsOpened.count()},
                                       {"matched", matched}});
        };
        const auto image = [&](const QString &name)
        {
            auto capture = view.contentItem()->grabToImage();
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Reference capture timed out");
            QImage original(capture->image().size(), QImage::Format_ARGB32);
            original.fill(EUI::ETheme::instance()->background());
            {
                QPainter painter(&original);
                painter.drawImage(0, 0, capture->image());
            }
            auto actual = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
            if (dialog.isVisible() && dialog.windowOpacity() > 0)
            {
                QPainter painter(&actual);
                painter.setOpacity(dialog.windowOpacity());
                painter.drawPixmap(dialog.pos() - owner.mapToGlobal(QPoint()), dialog.grab());
            }
            int different = 0;
            int largest   = 0;
            for (int y = 0; y < original.height(); ++y)
                for (int x = 0; x < original.width(); ++x)
                {
                    const auto a    = original.pixelColor(x, y);
                    const auto b    = actual.pixelColor(x, y);
                    const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                           qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                    largest         = qMax(largest, delta);
                    different += delta > (name == "static" ? 0 : 1);
                }
            const auto prefix = QString("%1-%2").arg(dark ? "dark" : "light", name);
            original.save(output.filePath(prefix + "-reference.png"));
            actual.save(output.filePath(prefix + "-widgets.png"));
            failures += different != 0;
            samples.append(QJsonObject{{"dark", dark},
                                       {"phase", name},
                                       {"differentPixels", different},
                                       {"largestDelta", largest},
                                       {"matched", different == 0}});
        };
        invoke("open");
        dialog.open();
        int previous = 0;
        for (int elapsed : {0, 40, 100, 160, 220, 300})
        {
            QTest::qWait(elapsed - previous);
            previous = elapsed;
            sample("open", elapsed);
        }
        image("static");
        QPropertyAnimation *animation = nullptr;
        for (auto *candidate : dialog.findChildren<QPropertyAnimation *>(QString(), Qt::FindDirectChildrenOnly))
            if (candidate->targetObject() == &dialog && candidate->propertyName() == "windowOpacity")
                animation = candidate;
        if (!animation)
            qFatal("Dialog animation missing");
        dialog.hide();
        dialog.open();
        animation->pause();
        auto fades = dialog.overlayWidget()->findChildren<QVariantAnimation *>();
        for (auto *fade : fades)
            fade->pause();
        QList<QQuickItem *> items{view.contentItem()};
        QQuickItem *dimmer = nullptr;
        for (int index = 0; index < items.size(); ++index)
        {
            auto *item = items[index];
            items.append(item->childItems());
            if (item->width() == 800 && item->height() == 600 && item->property("color").value<QColor>().alpha() == 128)
                dimmer = item;
        }
        if (!dimmer)
            qFatal("Reference dimmer missing");
        for (int elapsed : {0, 40, 100, 160, 220})
        {
            animation->setCurrentTime(elapsed);
            animation->pause();
            for (auto *fade : fades)
            {
                fade->setCurrentTime(elapsed);
                fade->pause();
            }
            const qreal progress = elapsed / 220.;
            surface->setOpacity(QEasingCurve(QEasingCurve::OutCubic).valueForProgress(progress));
            surface->setScale(.94 + .06 * QEasingCurve(QEasingCurve::OutBack).valueForProgress(progress));
            dimmer->setOpacity(QEasingCurve(QEasingCurve::OutCubic).valueForProgress(progress));
            image(QString("enter-frame-%1").arg(elapsed));
        }
        animation->setCurrentTime(animation->duration());
        app.processEvents();
        originalOpened.clear();
        widgetsOpened.clear();
        invoke("close");
        dialog.close();
        previous = 0;
        for (int elapsed : {0, 40, 100, 160, 220, 300})
        {
            QTest::qWait(elapsed - previous);
            previous = elapsed;
            sample("close", elapsed);
        }
        reference->setProperty("enterDuration", 0);
        invoke("open");
        QTest::qWait(10);
        dialog.setEnterDuration(0);
        dialog.open();
        QTest::qWait(10);
        items  = {view.contentItem()};
        dimmer = nullptr;
        for (int index = 0; index < items.size(); ++index)
        {
            auto *item = items[index];
            items.append(item->childItems());
            if (item->width() == 800 && item->height() == 600 && item->property("color").value<QColor>().alpha() == 128)
                dimmer = item;
        }
        if (!dimmer)
            qFatal("Reopened reference dimmer missing");
        dialog.close();
        animation->pause();
        for (auto *fade : fades)
            if (fade->state() == QAbstractAnimation::Running)
                fade->pause();
        for (int elapsed : {0, 40, 100, 160})
        {
            animation->setCurrentTime(elapsed);
            animation->pause();
            surface->setOpacity(1 - QEasingCurve(QEasingCurve::InCubic).valueForProgress(elapsed / 180.));
            surface->setScale(1 - .04 * QEasingCurve(QEasingCurve::InCubic).valueForProgress(elapsed / 180.));
            dimmer->setOpacity(0);
            image(QString("exit-frame-%1").arg(elapsed));
        }
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "dialog failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
