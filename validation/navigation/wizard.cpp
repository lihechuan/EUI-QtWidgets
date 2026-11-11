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

#include "EWizard.h"
#include "EConfigProvider.h"
#include "EIcons.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4)
        qFatal("Usage: wizard_parity original-import-directory output-directory [case-filter]");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool dark : {false, true})
        for (int mode : {0, 1, 2})
            for (int variant : {0, 1, 2, 3})
            {
                const QString name = QString("%1-%2-%3").arg(dark ? "dark" : "light").arg(mode).arg(variant);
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
                    QString("import QtQuick 2.15; import EUI 1.0; "
                            "Rectangle{width:800;height:600;color:ETheme.dark?'#141414':'#ffffff';Component."
                            "onCompleted:ETheme.setDark(%1);Component{id:page;Rectangle{implicitHeight:160;color:'#"
                            "e6a23c'}}EWizard{objectName:'reference';x:100;y:100;width:600;height:360;nextText:'Next';"
                            "finishText:'Finish';previousText:'Previous';showCancel:%2;model:[{title:'Start',"
                            "description:'First step',component:page},{title:'Details',description:'Second "
                            "step',component:page},{title:'Finish',description:'Last step',component:page}]}}")
                        .arg(dark ? "true" : "false", mode == 2 ? "false" : "true")
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(800, 600);
                view.show();
                EUI::EConfigProvider owner;
                owner.setLocale("en");
                owner.setAttribute(Qt::WA_DontShowOnScreen);
                owner.resize(800, 600);
                owner.show();
                EUI::EWizard menu(&owner);
                menu.setAttribute(Qt::WA_DontShowOnScreen);
                menu.setNextText("Next");
                menu.setFinishText("Finish");
                menu.setPreviousText("Previous");
                menu.setShowCancel(mode != 2);
                QVariantList model;
                for (const auto &entry : {qMakePair(QString("Start"), QString("First step")),
                                          qMakePair(QString("Details"), QString("Second step")),
                                          qMakePair(QString("Finish"), QString("Last step"))})
                {
                    auto *page = new QWidget;
                    page->setAutoFillBackground(true);
                    auto palette = page->palette();
                    palette.setColor(QPalette::Window, QColor("#e6a23c"));
                    page->setPalette(palette);
                    model.append(QVariantMap{{"title", entry.first},
                                             {"description", entry.second},
                                             {"content", QVariant::fromValue<QObject *>(page)}});
                }
                menu.setModel(model);
                menu.move(100, 100);
                menu.resize(600, 360);
                menu.show();
                auto *reference = root->findChild<QQuickItem *>("reference");
                QTest::qWait(100);
                const int step = qMin(variant, 2);
                QMetaObject::invokeMethod(reference, "navigate", Q_ARG(QVariant, step));
                menu.navigate(step);
                if (variant == 3)
                {
                    QMetaObject::invokeMethod(reference, "finish");
                    menu.finish();
                }
                if (mode == 1)
                {
                    reference->setEnabled(false);
                    menu.setEnabled(false);
                }
                QTest::qWait(100);
                auto capture = view.contentItem()->grabToImage();
                QSignalSpy ready(capture.data(), &QQuickItemGrabResult::ready);
                if (capture->image().isNull() && !ready.wait(1000))
                    qFatal("Reference menu capture timed out");
                QImage original =
                    capture->image()
                        .copy(QRect(reference->mapToScene(QPointF()).toPoint(), reference->size().toSize()))
                        .convertToFormat(QImage::Format_ARGB32);
                QImage actual = menu.grab().toImage().convertToFormat(QImage::Format_ARGB32);
                const QSize size(qMax(original.width(), actual.width()), qMax(original.height(), actual.height()));
                const auto flatten = [&](const QImage &image)
                {
                    QImage canvas(size, QImage::Format_ARGB32);
                    canvas.fill(EUI::ETheme::instance()->background());
                    QPainter painter(&canvas);
                    painter.drawImage(0, 0, image);
                    return canvas;
                };
                original      = flatten(original);
                actual        = flatten(actual);
                int different = 0;
                int largest   = 0;
                for (int y = 0; y < size.height(); ++y)
                    for (int x = 0; x < size.width(); ++x)
                    {
                        const auto before = original.pixel(x, y);
                        const auto after  = actual.pixel(x, y);
                        const int delta =
                            qMax(qAbs(qRed(before) - qRed(after)),
                                 qMax(qAbs(qGreen(before) - qGreen(after)), qAbs(qBlue(before) - qBlue(after))));
                        different += delta > 0;
                        largest = qMax(largest, delta);
                    }
                const bool matched =
                    different == 0 && reference->width() == menu.width() && reference->height() == menu.height();
                failures += !matched;
                original.save(output.filePath(name + "-reference.png"));
                actual.save(output.filePath(name + "-widgets.png"));
                samples.append(QJsonObject{{"case", name},
                                           {"differentPixels", different},
                                           {"largestDelta", largest},
                                           {"referenceWidth", reference->width()},
                                           {"referenceHeight", reference->height()},
                                           {"widgetsWidth", menu.width()},
                                           {"widgetsHeight", menu.height()},
                                           {"matched", matched}});
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"samples", samples}, {"failures", failures}}).toJson());
    qInfo() << "wizard failures:" << failures << "/" << samples.size();
    return failures ? 1 : 0;
}
