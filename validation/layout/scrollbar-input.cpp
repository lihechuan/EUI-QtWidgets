#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QScrollBar>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EScrollbar.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("scrollbar_input imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool tiny : {false, true})
        for (bool vertical : {false, true})
            for (bool track : {false, true})
            {
                const auto name =
                    QString("%1-%2-%3")
                        .arg(tiny ? "tiny" : "normal", vertical ? "vertical" : "horizontal", track ? "track" : "drag");
                if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
                    continue;
                const QSize size = tiny ? QSize(32, 28) : QSize(180, 120);
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:280;"
                                          "EScrollbar{objectName:'tested';x:20;y:20;width:%1;height:%2;"
                                          "Rectangle{width:%3;height:%4;implicitWidth:width;implicitHeight:height;}}}")
                                      .arg(size.width())
                                      .arg(size.height())
                                      .arg(tiny && vertical ? 16 : 320)
                                      .arg(tiny && !vertical ? 16 : 300)
                                      .toUtf8(),
                                  QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                view.setContent(QUrl(), &component, root);
                view.resize(400, 280);
                view.show();
                auto *reference = root->findChild<QQuickItem *>("tested");
                QWidget owner;
                owner.resize(400, 280);
                EUI::EScrollbar scroll(&owner);
                scroll.setGeometry(QRect(QPoint(20, 20), size));
                auto *body = new QWidget;
                body->setFixedSize(tiny && vertical ? 16 : 320, tiny && !vertical ? 16 : 300);
                scroll.setWidget(body);
                owner.show();
                scroll.show();
                QTest::qWait(30);
                QQuickItem *bar = nullptr;
                QList<QQuickItem *> items{reference};
                for (int index = 0; index < items.size(); ++index)
                {
                    auto *item = items[index];
                    items.append(item->childItems());
                    if (item->property("minimumSize").isValid() &&
                        item->property("orientation").toInt() == (vertical ? Qt::Vertical : Qt::Horizontal))
                        bar = item;
                }
                QScrollBar *actualBar = nullptr;
                for (auto *item : scroll.findChildren<QScrollBar *>())
                    if (item->parentWidget() == &scroll &&
                        item->orientation() == (vertical ? Qt::Vertical : Qt::Horizontal))
                        actualBar = item;
                if (!bar || !actualBar)
                    qFatal("Cannot locate paired scroll handles");
                const qreal available = (vertical ? bar->height() : bar->width()) - 8;
                const qreal length =
                    available * qMax(bar->property("size").toDouble(), bar->property("minimumSize").toDouble());
                const auto origin  = bar->mapToScene(QPointF());
                const QPoint press = QPoint(
                    qRound(origin.x() + (vertical ? 8
                                         : track  ? bar->width() - 5
                                                  : 4 + length / 2)),
                    qRound(origin.y() + (vertical ? track ? bar->height() - (tiny ? 5 : 20) : 4 + length / 2 : 8)));
                const QPoint actual =
                    scroll.pos() + actualBar->pos() +
                    QPoint(vertical ? 8
                           : track  ? actualBar->width() - 5
                                    : qRound(4 + length / 2),
                           vertical ? track ? actualBar->height() - (tiny ? 5 : 20) : qRound(4 + length / 2) : 8);
                const QPoint shift = track ? QPoint() : vertical ? QPoint(0, tiny ? 3 : 20) : QPoint(tiny ? 3 : 20, 0);
                QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, press);
                if (!track)
                    QTest::mouseMove(&view, press + shift);
                QTest::qWait(20);
                const qreal referenceDuring = reference->property(vertical ? "scrollTop" : "scrollLeft").toDouble();
                const bool referencePressed = bar->property("pressed").toBool();
                QTest::mouseRelease(&view, Qt::LeftButton, Qt::NoModifier, press + shift);
                QTest::qWait(20);
                const qreal referenceAfter = reference->property(vertical ? "scrollTop" : "scrollLeft").toDouble();
                QTest::mousePress(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, actual);
                if (!track)
                    QTest::mouseMove(owner.windowHandle(), actual + shift);
                QTest::qWait(20);
                const int nativeDuring   = vertical ? scroll.scrollTop() : scroll.scrollLeft();
                const bool nativePressed = actualBar->isSliderDown();
                QTest::mouseRelease(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, actual + shift);
                QTest::qWait(20);
                const int nativeAfter = vertical ? scroll.scrollTop() : scroll.scrollLeft();
                const bool matched    = qAbs(referenceDuring - nativeDuring) <= .5 &&
                                     qAbs(referenceAfter - nativeAfter) <= .5 && referencePressed == nativePressed;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"referenceDuring", referenceDuring},
                                           {"nativeDuring", nativeDuring},
                                           {"referenceAfter", referenceAfter},
                                           {"nativeAfter", nativeAfter},
                                           {"referencePressed", referencePressed},
                                           {"nativePressed", nativePressed}});
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write scrollbar input report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
