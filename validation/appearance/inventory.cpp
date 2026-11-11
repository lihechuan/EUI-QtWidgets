#include <QDir>
#include <EUI.h>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QPainter>
#include <QFileInfo>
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

#include "../../example/src/ExampleCatalog.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#endif
    qputenv("QV4_FORCE_INTERPRETER", "1");
#ifdef Q_OS_WIN
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
#endif
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: eui_appearance_inventory original-euiplugin.dll output-directory");
    const QFileInfo plugin(QString::fromLocal8Bit(argv[1]));
    if (!plugin.isFile())
        qFatal("Original plugin not found");
    const QString output = QString::fromLocal8Bit(argv[2]);
    QDir().mkpath(output);
    QQuickView view;
    view.setFlags(Qt::Window | Qt::FramelessWindowHint);
    view.engine()->addImportPath(plugin.absolutePath());
    view.engine()->addImportPath(plugin.absolutePath() + "/..");
    app.setStyle("Fusion");
    EUI::ETheme::instance()->apply();
    QJsonArray results;
    for (bool dark : {false, true})
    {
        EUI::ETheme::instance()->setDark(dark);
        for (const auto &entry : exampleCatalog())
        {
            qInfo("[inventory] %s %s", qPrintable(entry.name), dark ? "dark" : "light");
            const QString prefix = entry.name + (dark ? "-dark" : "-light");
            QJsonObject result{{"component", entry.name}, {"dark", dark}, {"verifiedEquivalent", false}};
            const auto qml = QString("import QtQuick 2.15\nimport EUI 1.0\nRectangle { width:640;height:480;"
                                     "color:'%1';Component.onCompleted:ETheme.setDark(%2);"
                                     "%3 { objectName:'reference'; } }")
                                 .arg(dark ? "#141414" : "#ffffff", dark ? "true" : "false", entry.name);
            QQmlComponent component(view.engine());
            component.setData(qml.toUtf8(), QUrl());
            QObject *root = component.create();
            if (!root)
            {
                result.insert("referenceError", component.errorString());
                result.insert("status", "fixture-required");
                results.append(result);
                continue;
            }
            view.setContent(QUrl(), &component, root);
            view.resize(640, 480);
            auto *object    = root->findChild<QObject *>("reference");
            auto *reference = qobject_cast<QQuickItem *>(object);
            if (!reference)
            {
                result.insert("status", "nonvisual-fixture-required");
                results.append(result);
                continue;
            }
            result.insert("referenceWidth", reference->implicitWidth());
            result.insert("referenceHeight", reference->implicitHeight());
            const QSize natural(qCeil(reference->implicitWidth()), qCeil(reference->implicitHeight()));
            const QSize size(qBound(1, natural.width() > 0 ? natural.width() : 240, 600),
                             qBound(1, natural.height() > 0 ? natural.height() : 120, 440));
            reference->setX(20);
            reference->setY(20);
            reference->setWidth(size.width());
            reference->setHeight(size.height());
            view.show();
            QTest::mouseMove(&view, QPoint(630, 470));
            QTest::qWait(50);
            auto capture = view.rootObject()->grabToImage();
            if (!capture)
                qFatal("Reference capture failed");
            QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
            if (capture->image().isNull() && !ready.wait(1000))
                qFatal("Reference capture timed out");
            const QImage original =
                capture->image().copy(QRect(QPoint(20, 20), size)).convertToFormat(QImage::Format_ARGB32);
            QWidget host;
            host.setAttribute(Qt::WA_DontShowOnScreen);
            host.resize(640, 480);
            QWidget *widget = entry.create(&host);
            widget->setAttribute(Qt::WA_DontShowOnScreen);
            widget->setGeometry(QRect(QPoint(20, 20), size));
            host.show();
            widget->show();
            widget->clearFocus();
            widget->setAttribute(Qt::WA_UnderMouse, false);
            QApplication::processEvents();
            QImage rendered(host.size(), QImage::Format_ARGB32_Premultiplied);
            rendered.fill(QColor(dark ? "#141414" : "#ffffff"));
            host.render(&rendered, QPoint(), QRegion(), QWidget::DrawChildren);
            QImage actual                  = rendered.copy(widget->geometry()).convertToFormat(QImage::Format_ARGB32);
            const bool renderedSizeMatches = actual.size() == original.size();
            const bool implicitSizeMatches = widget->sizeHint() == natural;
            result.insert("renderedSizeMatches", renderedSizeMatches);
            result.insert("implicitSizeMatches", implicitSizeMatches);
            original.save(output + "/" + prefix + "-original.png");
            actual.save(output + "/" + prefix + "-widgets.png");
            int different = renderedSizeMatches ? 0 : -1;
            if (renderedSizeMatches)
                for (int y = 0; y < original.height(); ++y)
                    for (int x = 0; x < original.width(); ++x)
                        different += original.pixel(x, y) != actual.pixel(x, y);
            result.insert("differentPixels", different);
            result.insert("widgetsWidth", widget->sizeHint().width());
            result.insert("widgetsHeight", widget->sizeHint().height());
            result.insert("status",
                          different == 0 && implicitSizeMatches ? "default-pixels-match-review-required" : "different");
            results.append(result);
        }
    }
    QFile report(output + "/inventory.json");
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write inventory report");
    report.write(QJsonDocument(results).toJson());
    qInfo("Inventory captured %d component/theme entries", results.size());
    return results.size() == 304 ? 0 : 1;
}
