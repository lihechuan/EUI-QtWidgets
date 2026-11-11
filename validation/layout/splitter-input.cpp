#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "ESplitter.h"
#include "ESplitterPanel.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("splitter_input imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool vertical : {false, true})
        for (bool lazy : {false, true})
            for (int delta : {-25, 30})
            {
                const auto name =
                    QString("%1-%2-%3").arg(vertical ? "vertical" : "horizontal", lazy ? "lazy" : "live").arg(delta);
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(
                    QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:280;"
                            "ESplitter{x:20;y:20;objectName:'tested';width:300;height:180;layout:'%1';lazy:%2;"
                            "ESplitterPanel{objectName:'one';size:80;implicitWidth:40;implicitHeight:20;}"
                            "ESplitterPanel{objectName:'two';size:50;implicitWidth:50;implicitHeight:32;}"
                            "ESplitterPanel{objectName:'three';implicitWidth:60;implicitHeight:44;}}}")
                        .arg(vertical ? "vertical" : "horizontal", lazy ? "true" : "false")
                        .toUtf8(),
                    QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(400, 280);
                view.show();
                QWidget owner;
                owner.resize(400, 280);
                EUI::ESplitter splitter(&owner);
                splitter.setOrientation(vertical ? Qt::Vertical : Qt::Horizontal);
                splitter.setOpaqueResize(!lazy);
                splitter.setGeometry(20, 20, 300, 180);
                for (int i = 0; i < 3; ++i)
                {
                    auto *panel = new EUI::ESplitterPanel(&splitter);
                    panel->setPanelSize(i == 0 ? QVariant(80) : i == 1 ? QVariant(50) : QVariant());
                    panel->setMinimumSize(0, 0);
                    splitter.addWidget(panel);
                }
                owner.show();
                splitter.show();
                QTest::qWait(30);
                auto *first            = root->findChild<QQuickItem *>("one");
                const QPoint expected  = QPoint(20, 20) + (vertical ? QPoint(150, qRound(first->height()) + 3)
                                                                    : QPoint(qRound(first->width()) + 3, 90));
                const QPoint actual    = splitter.pos() + splitter.handle(1)->geometry().center();
                const QPoint shift     = vertical ? QPoint(0, delta) : QPoint(delta, 0);
                auto *referenceControl = root->findChild<QObject *>("tested");
                QSignalSpy refStart(referenceControl, SIGNAL(resizeStart(int, QVariant)));
                QSignalSpy refResize(referenceControl, SIGNAL(resize(int, QVariant)));
                QSignalSpy refEnd(referenceControl, SIGNAL(resizeEnd(int, QVariant)));
                QSignalSpy nativeStart(&splitter, &EUI::ESplitter::resizeStart);
                QSignalSpy nativeResize(&splitter, &EUI::ESplitter::resized);
                QSignalSpy nativeEnd(&splitter, &EUI::ESplitter::resizeEnd);
                auto *refFirst = root->findChild<QObject *>("one");
                QSignalSpy refSize(refFirst, SIGNAL(sizeUpdated(double)));
                QSignalSpy nativeSize(qobject_cast<EUI::ESplitterPanel *>(splitter.widget(0)),
                                      &EUI::ESplitterPanel::sizeUpdated);
                const auto referenceSnapshot = [&]
                {
                    QList<QRect> rectangles;
                    for (const auto &name : {QString("one"), QString("two"), QString("three")})
                    {
                        const auto *item = root->findChild<QQuickItem *>(name);
                        rectangles.append(
                            QRect(qRound(item->x()), qRound(item->y()), qRound(item->width()), qRound(item->height())));
                    }
                    return rectangles;
                };
                QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, expected);
                QTest::mouseMove(&view, expected + shift);
                QTest::qWait(25);
                const auto referenceDuring = referenceSnapshot();
                QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, expected + shift);
                QTest::qWait(25);
                const auto referenceAfter = referenceSnapshot();
                const auto snapshot       = [&](const QList<QRect> &reference)
                {
                    QJsonArray array;
                    for (int i = 0; i < 3; ++i)
                    {
                        const auto *widget = splitter.widget(i);
                        array.append(
                            QJsonObject{{"matched", widget->geometry() == reference[i]},
                                        {"referenceSize", vertical ? reference[i].height() : reference[i].width()},
                                        {"widgetsSize", vertical ? widget->height() : widget->width()}});
                    }
                    return array;
                };
                QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, actual);
                QTest::mouseMove(owner.windowHandle(), actual + shift);
                QTest::qWait(25);
                const auto during = snapshot(referenceDuring);
                QTest::mouseRelease(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, actual + shift);
                QTest::qWait(25);
                const auto after = snapshot(referenceAfter);
                bool matched     = refStart.count() == 1 && nativeStart.count() == 1 && refResize.count() == 1 &&
                               nativeResize.count() == 1 && refEnd.count() == 1 && nativeEnd.count() == 1;
                for (const auto &items : {during, after})
                    for (const auto &item : items)
                        matched = matched && item.toObject()["matched"].toBool();
                bool payloads = refSize.count() == nativeSize.count() && refSize.count() == (lazy ? 0 : 1);
                for (int index = 0; index < qMin(refSize.count(), nativeSize.count()); ++index)
                    payloads = payloads && qAbs(refSize[index][0].toDouble() - nativeSize[index][0].toDouble()) < 1e-6;
                for (const auto &pair : {qMakePair(&refStart, &nativeStart),
                                         qMakePair(&refResize, &nativeResize),
                                         qMakePair(&refEnd, &nativeEnd)})
                    if (pair.first->count() == 1 && pair.second->count() == 1)
                    {
                        payloads = payloads && pair.first->at(0)[0].toInt() == pair.second->at(0)[0].toInt();
                        const auto expectedValues = pair.first->at(0)[1].toList();
                        const auto actualValues   = qvariant_cast<QList<int>>(pair.second->at(0)[1]);
                        payloads                  = payloads && expectedValues.size() == actualValues.size();
                        for (int index = 0; index < qMin(expectedValues.size(), actualValues.size()); ++index)
                            payloads = payloads && qRound(expectedValues[index].toDouble()) == actualValues[index];
                    }
                matched = matched && payloads;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"payloadsMatched", payloads},
                                           {"referenceSizeEvents", refSize.count()},
                                           {"nativeSizeEvents", nativeSize.count()},
                                           {"referenceStart", refStart.count()},
                                           {"nativeStart", nativeStart.count()},
                                           {"referenceResize", refResize.count()},
                                           {"nativeResize", nativeResize.count()},
                                           {"referenceEnd", refEnd.count()},
                                           {"nativeEnd", nativeEnd.count()},
                                           {"during", during},
                                           {"after", after}});
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write splitter input report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
