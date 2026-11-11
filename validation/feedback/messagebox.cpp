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

#include "EMessageBox.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: messagebox_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int style : {0, 2, 4, 5})
            for (const QString &input : {QString("none"), QString("text"), QString("password"), QString("textarea")})
                for (bool error : {false, true})
                {
                    if (input == "none" && error)
                        continue;
                    const auto name = QString("%1-%2-%3-%4").arg(dark ? "dark" : "light").arg(style).arg(input).arg(error);
                    if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                        continue;
                    EUI::ETheme::instance()->setDark(dark);
                    QQuickView view;
                    view.setColor(Qt::transparent);
                    view.setFlag(Qt::Tool);
                    view.setFlag(Qt::WindowDoesNotAcceptFocus);
                    view.setOpacity(0);
                    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                    QQmlComponent component(view.engine());
                    component.setData(QString("import QtQuick 2.15\nimport EUI 1.0\n"
                                              "Rectangle {width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';"
                                              "Component.onCompleted:ETheme.setDark(%1);"
                                              "EMessageBox {objectName:'reference';autofocus:false;enterDuration:0;exitDuration:0;"
                                              "title:'Message title';text:'Message body text';cancelText:'Cancel';confirmText:'Confirm';"
                                              "styleType:%2;showInput:%3;inputType:'%4';inputValue:'Value';inputErrorMessage:%5}}")
                                          .arg(dark ? "true" : "false")
                                          .arg(style)
                                          .arg(input == "none" ? "false" : "true", input == "none" ? "text" : input,
                                               error ? "'Invalid value'" : "''")
                                          .toUtf8(), QUrl());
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
                    EUI::EMessageBox dialog(&owner);
                    dialog.setAttribute(Qt::WA_DontShowOnScreen);
                    dialog.setAutofocus(false);
                    dialog.setEnterDuration(0);
                    dialog.setExitDuration(0);
                    dialog.setTitle("Message title");
                    dialog.setText("Message body text");
                    dialog.setCancelText("Cancel");
                    dialog.setConfirmText("Confirm");
                    dialog.setStyleType(EUI::EStyle(style));
                    dialog.setShowInput(input != "none");
                    dialog.setInputType(input == "none" ? "text" : input);
                    dialog.setInputValue("Value");
                    dialog.setInputErrorMessage(error ? "Invalid value" : "");
                    QTest::qWait(30);
                    auto *reference = root->findChild<QObject *>("reference");
                    reference->setProperty("inputValue", "Value");
                    QVariant result;
                    if (!QMetaObject::invokeMethod(reference, "open", Q_RETURN_ARG(QVariant, result)) || !result.toBool())
                        qFatal("Reference open failed");
                    dialog.open();
                    QTest::qWait(30);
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
                        painter.drawPixmap(dialog.pos() - owner.mapToGlobal(QPoint()), dialog.grab());
                    }
                    int different = 0;
                    int largest = 0;
                    for (int y = 0; y < original.height(); ++y)
                        for (int x = 0; x < original.width(); ++x)
                        {
                            const auto a = original.pixelColor(x, y);
                            const auto b = actual.pixelColor(x, y);
                            const int delta = qMax(qMax(qAbs(a.red() - b.red()), qAbs(a.green() - b.green())),
                                                   qMax(qAbs(a.blue() - b.blue()), qAbs(a.alpha() - b.alpha())));
                            largest = qMax(largest, delta);
                            different += delta != 0;
                        }
                    original.save(output.filePath(name + "-reference.png"));
                    actual.save(output.filePath(name + "-widgets.png"));
                    failures += different != 0;
                    samples.append(QJsonObject{{"case", name}, {"differentPixels", different}, {"largestDelta", largest},
                                               {"referenceWidth", reference->property("width").toInt()},
                                               {"referenceHeight", reference->property("height").toInt()},
                                               {"widgetsWidth", dialog.width()}, {"widgetsHeight", dialog.height()},
                                               {"referenceY", reference->property("y").toReal()},
                                               {"widgetsY", dialog.y()}, {"ownerY", owner.y()}, {"ownerHeight", owner.height()},
                                               {"matched", different == 0}});
                }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "messagebox failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
