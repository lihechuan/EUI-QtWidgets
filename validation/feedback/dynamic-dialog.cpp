#include <QDir>
#include <QFile>
#include <QTest>
#include <QPainter>
#include <QJsonArray>
#include <QQmlEngine>
#include <QJSValue>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQuickItemGrabResult>

#include "EDynamicDialog.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: dynamic_dialog_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (bool serviceMode : {false, true})
            for (int bodyHeight : {80, 140})
            {
                const bool fixedHeight = qEnvironmentVariableIsSet("EUI_DYNAMIC_FIXED");
                if (fixedHeight && serviceMode)
                    continue;
                const QString name = QString("%1-%2-%3")
                                         .arg(dark ? "dark" : "light")
                                         .arg(serviceMode ? "service" : "dynamic")
                                         .arg(bodyHeight);
                if (argc == 4 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                EUI::ETheme::instance()->setDark(dark);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import QtQuick 2.15;import EUI "
                            "1.0;Rectangle{width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';"
                            "Component.onCompleted:ETheme.setDark(%1);property var current:null;"
                            "Component{id:body;Rectangle{property var dialogRef:null;property string label:'';property "
                            "int contentHeight:80;implicitHeight:contentHeight;height:implicitHeight;color:'#20b080'}}"
                            "EDynamicDialog{id:direct;objectName:'direct';title:'Dynamic';width:480;%3autofocus:false;"
                            "enterDuration:0;exitDuration:%2;destroyOnClose:false}"
                            "EDialogService{id:service;objectName:'service'}"
                            "function "
                            "start(useService,height){current=useService?service.open(body,{label:'First',"
                            "contentHeight:height},{title:'Dynamic',width:480}):direct;"
                            "if(!useService)current.openComponent(body,{label:'First',contentHeight:height});return "
                            "current}}")
                        .arg(dark ? "true" : "false")
                        .arg(qEnvironmentVariableIsSet("EUI_DYNAMIC_ZERO_EXIT") ? 0 : 180)
                        .arg(fixedHeight ? "height:300;" : "")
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
                EUI::EDialogService service;
                EUI::EDynamicDialog direct(&owner);
                direct.setAttribute(Qt::WA_DontShowOnScreen);
                direct.setTitle("Dynamic");
                direct.resize(480, fixedHeight ? 300 : 0);
                direct.setEnterDuration(0);
                direct.setExitDuration(qEnvironmentVariableIsSet("EUI_DYNAMIC_ZERO_EXIT") ? 0 : 180);
                direct.setAutofocus(false);
                direct.setDestroyOnClose(false);
                const auto factory = [](QWidget *parent, const QVariantMap &parameters)
                {
                    auto *content = new QWidget(parent);
                    content->setProperty("label", parameters.value("label"));
                    content->setFixedHeight(parameters.value("contentHeight").toInt());
                    content->setAutoFillBackground(true);
                    auto palette = content->palette();
                    palette.setColor(QPalette::Window, QColor("#20b080"));
                    content->setPalette(palette);
                    return content;
                };
                EUI::EDynamicDialog *dialog = &direct;
                if (serviceMode)
                {
                    dialog = service.open(&owner,
                                          factory,
                                          {{"label", "First"}, {"contentHeight", bodyHeight}},
                                          {{"title", "Dynamic"}, {"width", 480}});
                    if (dialog)
                        dialog->setAttribute(Qt::WA_DontShowOnScreen);
                }
                else
                    direct.openComponent(factory, {{"label", "First"}, {"contentHeight", bodyHeight}});
                if (!dialog)
                    qFatal("Native dynamic open failed");
                QVariant result;
                if (!QMetaObject::invokeMethod(root,
                                               "start",
                                               Q_RETURN_ARG(QVariant, result),
                                               Q_ARG(QVariant, serviceMode),
                                               Q_ARG(QVariant, bodyHeight)))
                    qFatal("Reference start failed");
                auto *reference = result.value<QObject *>();
                if (!reference)
                    reference = result.value<QJSValue>().toQObject();
                if (!reference)
                    qFatal("Reference dynamic open failed");
                QTest::qWait(serviceMode ? 300 : 40);
                const auto check = [&](const QString &phase, bool matched)
                {
                    failures += !matched;
                    samples.append(QJsonObject{{"case", name + "-" + phase}, {"matched", matched}});
                };
                auto *referenceContent = reference->property("instance").value<QObject *>();
                check("parameters",
                      referenceContent && dialog->instance() &&
                          referenceContent->property("label") == dialog->instance()->property("label"));
                check("dialog-ref",
                      dialog->instance() && dialog->instance()->property("dialogRef").value<QObject *>() == dialog);
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Reference capture timed out");
                auto original = capture->image().convertToFormat(QImage::Format_ARGB32);
                auto actual   = owner.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                {
                    QPainter painter(&actual);
                    painter.drawPixmap(dialog->pos() - owner.mapToGlobal(QPoint()), dialog->grab());
                }
                int different = 0, largest = 0;
                for (int y = 0; y < original.height(); ++y)
                    for (int x = 0; x < original.width(); ++x)
                    {
                        const auto a = original.pixelColor(x, y), b = actual.pixelColor(x, y);
                        const int delta =
                            qMax(qAbs(a.red() - b.red()), qMax(qAbs(a.green() - b.green()), qAbs(a.blue() - b.blue())));
                        different += delta > 0;
                        largest = qMax(largest, delta);
                    }
                const bool matched = different == 0 && reference->property("width").toInt() == dialog->width() &&
                                     reference->property("height").toInt() == dialog->height();
                failures += !matched;
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                samples.append(QJsonObject{{"case", name},
                                           {"differentPixels", different},
                                           {"largestDelta", largest},
                                           {"referenceHeight", reference->property("height").toReal()},
                                           {"widgetsHeight", dialog->height()},
                                           {"matched", matched}});
                QPointer<QWidget> previousContent(dialog->instance());
                const QVariantMap nextParameters{{"label", "Updated"}, {"contentHeight", bodyHeight + 20}};
                reference->setProperty("parameters", nextParameters);
                dialog->setParameters(nextParameters);
                QTest::qWait(30);
                referenceContent = reference->property("instance").value<QObject *>();
                check("replace-parameters",
                      !previousContent && referenceContent && dialog->instance() &&
                          referenceContent->property("label") == dialog->instance()->property("label") &&
                          dialog->instance()->property("label").toString() == "Updated");
                check("replacement-height", reference->property("height").toInt() == dialog->height());
                const QVariantMap smallerParameters{{"label", "Smaller"}, {"contentHeight", bodyHeight - 30}};
                reference->setProperty("parameters", smallerParameters);
                dialog->setParameters(smallerParameters);
                QTest::qWait(30);
                check("shrink-height", reference->property("height").toInt() == dialog->height());
                QSignalSpy referenceFinished(reference, SIGNAL(finished(QVariant, bool)));
                QSignalSpy widgetsFinished(dialog, &EUI::EDynamicDialog::finished);
                QMetaObject::invokeMethod(reference, "resolve", Q_ARG(QVariant, "Done"));
                dialog->resolve("Done");
                QTest::qWait(250);
                const bool resolved = referenceFinished.size() == 1 && widgetsFinished.size() == 1 &&
                                      referenceFinished[0][0] == widgetsFinished[0][0] &&
                                      referenceFinished[0][1] == widgetsFinished[0][1];
                failures += !resolved;
                samples.append(QJsonObject{
                    {"case", name + "-resolve"},
                    {"referenceCount", referenceFinished.size()},
                    {"widgetsCount", widgetsFinished.size()},
                    {"referenceResult",
                     referenceFinished.isEmpty() ? QJsonValue() : QJsonValue::fromVariant(referenceFinished[0][0])},
                    {"widgetsResult",
                     widgetsFinished.isEmpty() ? QJsonValue() : QJsonValue::fromVariant(widgetsFinished[0][0])},
                    {"referenceAccepted",
                     referenceFinished.isEmpty() ? QJsonValue() : QJsonValue::fromVariant(referenceFinished[0][1])},
                    {"widgetsAccepted",
                     widgetsFinished.isEmpty() ? QJsonValue() : QJsonValue::fromVariant(widgetsFinished[0][1])},
                    {"matched", resolved}});
                if (serviceMode)
                    check("service-cleanup", service.dialogs().isEmpty());
                if (!serviceMode)
                {
                    QVariant reopened;
                    QMetaObject::invokeMethod(root,
                                              "start",
                                              Q_RETURN_ARG(QVariant, reopened),
                                              Q_ARG(QVariant, false),
                                              Q_ARG(QVariant, bodyHeight));
                    direct.openComponent(factory, {{"label", "First"}, {"contentHeight", bodyHeight}});
                    QTest::qWait(30);
                    check("reopen-result",
                          !direct.resultData().isValid() && !reference->property("resultData").isValid());
                    QMetaObject::invokeMethod(reference, "reject");
                    direct.reject();
                    QTest::qWait(250);
                    check("reject",
                          referenceFinished.size() == 2 && widgetsFinished.size() == 2 &&
                              !referenceFinished[1][1].toBool() && !widgetsFinished[1][1].toBool());
                    QMetaObject::invokeMethod(reference, "finish", Q_ARG(QVariant, false));
                    direct.finish(false);
                    check("finish-once", referenceFinished.size() == 2 && widgetsFinished.size() == 2);
                }
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "dynamic dialog failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
