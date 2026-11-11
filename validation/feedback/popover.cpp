#include <QDir>
#include <memory>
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

#include "EPopover.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("Usage: popover_parity original-import-directory output-directory");
    EUI::ETheme::instance()->apply();
    const QString kind   = qEnvironmentVariable("EUI_POPOVER_KIND", "EPopover");
    const bool tooltip   = kind == "EToolTip";
    const QString effect = qEnvironmentVariable("EUI_POPOVER_EFFECT", tooltip ? "dark" : "light");
    const QString text =
        qEnvironmentVariableIntValue("EUI_POPOVER_LONG")
            ? QString("Long popover content that wraps across multiple lines with English words and Chinese 中文内容。")
            : QString("Popover text");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    const QStringList placements{
        "top-left", "top", "top-right", "left", "right", "bottom-left", "bottom", "bottom-right"};
    const QList<int> values{0, 1, 2, 3, 5, 6, 7, 8};
    for (bool dark : {false, true})
    {
        EUI::ETheme::instance()->setDark(dark);
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        for (bool arrow : {false, true})
            for (int placement = 0; placement < placements.size(); ++placement)
                for (const QPoint origin : {QPoint(360, 280), QPoint(8, 8), QPoint(712, 552)})
                    for (const QString &alignment :
                         (placement == 3 || placement == 4 ? QStringList{"center", "start", "end"}
                                                           : QStringList{"center"}))
                    {
                        QQmlComponent component(view.engine());
                        component.setData(
                            QString("import QtQuick 2.15\nimport EUI 1.0\n"
                                    "Item {width:800;height:600;Component.onCompleted:ETheme.setDark(%1);"
                                    "Item {id:anchor;x:%5;y:%6;width:80;height:40}"
                                    "%7 {objectName:'reference';reference:anchor;trigger:'manual';"
                                    "%8 text:'%10';showArrow:%2;placement:%3;alignment:'%4';effect:'%9';"
                                    "fallbackPlacements:[EPlacement.Bottom,EPlacement.Left,EPlacement.Right]}}")
                                .arg(dark ? "true" : "false", arrow ? "true" : "false")
                                .arg(values[placement])
                                .arg(alignment)
                                .arg(origin.x())
                                .arg(origin.y())
                                .arg(kind, tooltip ? "" : "title:'Title';")
                                .arg(effect)
                                .arg(text)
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
                        QWidget anchor(&owner);
                        anchor.setGeometry(QRect(origin, QSize(80, 40)));
                        owner.show();
                        anchor.show();
                        std::unique_ptr<EUI::EPopover> control(tooltip                 ? new EUI::EToolTip(&anchor)
                                                               : kind == "EPopconfirm" ? new EUI::EPopconfirm(&anchor)
                                                                                       : new EUI::EPopover(&anchor));
                        auto &popup = *control;
                        popup.setAttribute(Qt::WA_DontShowOnScreen);
                        popup.setTrigger("manual");
                        popup.setEffect(effect);
                        if (!tooltip)
                            popup.setTitle("Title");
                        popup.setText(text);
                        if (auto *confirm = qobject_cast<EUI::EPopconfirm *>(&popup))
                        {
                            confirm->setCancelText("Cancel");
                            confirm->setConfirmText("Confirm");
                        }
                        popup.setShowArrow(arrow);
                        popup.setPlacement(placements[placement]);
                        popup.setAlignment(alignment);
                        popup.setFallbackPlacements({"bottom", "left", "right"});
                        auto *reference = root->findChild<QObject *>("reference");
                        QVariant result;
                        if (!reference ||
                            !QMetaObject::invokeMethod(
                                reference, tooltip ? "showForReference" : "show", Q_RETURN_ARG(QVariant, result)) ||
                            !result.toBool())
                            qFatal("Reference popover show failed");
                        if (!popup.show())
                            qFatal("Widgets popover show failed");
                        QTest::qWait(80);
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
                        {
                            QPainter painter(&actual);
                            painter.drawPixmap(popup.pos() - owner.mapToGlobal(QPoint()), popup.grab());
                        }
                        int different = 0;
                        for (int y = 0; y < original.height(); ++y)
                            for (int x = 0; x < original.width(); ++x)
                                different += original.pixel(x, y) != actual.pixel(x, y);
                        const auto name = QString("%1-%2-%3-%4-%5-%6")
                                              .arg(dark ? "dark" : "light",
                                                   arrow ? "arrow" : "plain",
                                                   placements[placement],
                                                   alignment)
                                              .arg(origin.x())
                                              .arg(origin.y());
                        original.save(output.filePath(name + "-reference.png"));
                        actual.save(output.filePath(name + "-widgets.png"));
                        failures += different != 0;
                        samples.append(QJsonObject{{"case", name},
                                                   {"differentPixels", different},
                                                   {"referenceWidth", reference->property("width").toDouble()},
                                                   {"referenceHeight", reference->property("height").toDouble()},
                                                   {"widgetsWidth", popup.width()},
                                                   {"widgetsHeight", popup.height()},
                                                   {"matched", different == 0}});
                        QMetaObject::invokeMethod(reference, "hide");
                        app.processEvents();
                    }
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "popover failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
