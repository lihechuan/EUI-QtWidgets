#include <QDir>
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
        qFatal("splitter_collapse imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (bool vertical : {false, true})
        for (int side : {0, 1})
            for (bool outside : {false, true})
            {
                const auto name = QString("%1-%2-%3")
                                      .arg(vertical ? "vertical" : "horizontal")
                                      .arg(side)
                                      .arg(outside ? "outside" : "inside");
                QQuickView view;
                view.setFlag(Qt::Tool);
                view.setFlag(Qt::WindowDoesNotAcceptFocus);
                view.setOpacity(0);
                view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
                QQmlComponent component(view.engine());
                component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:280;"
                                          "ESplitter{objectName:'tested';x:20;y:20;width:300;height:180;layout:'%1';"
                                          "ESplitterPanel{objectName:'one';size:80;collapsible:true;}"
                                          "ESplitterPanel{objectName:'two';size:50;collapsible:true;}ESplitterPanel{"
                                          "objectName:'three';}}}")
                                      .arg(vertical ? "vertical" : "horizontal")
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
                splitter.setGeometry(20, 20, 300, 180);
                for (int i = 0; i < 3; ++i)
                {
                    auto *panel = new EUI::ESplitterPanel(&splitter);
                    if (i < 2)
                    {
                        panel->setPanelSize(i ? 50 : 80);
                        panel->setCollapsible(true);
                    }
                    splitter.addWidget(panel);
                }
                owner.show();
                splitter.show();
                QTest::qWait(30);
                auto *reference = root->findChild<QObject *>("tested");
                QSignalSpy refCollapsed(reference, SIGNAL(collapsed(int, QString, QVariant)));
                QSignalSpy nativeCollapsed(&splitter, &EUI::ESplitter::collapsed);
                const auto *first = root->findChild<QQuickItem *>("one");
                const QPoint expected =
                    QPoint(20, 20) +
                    (vertical ? QPoint(150 + (side ? 11 : -11), qRound(first->height()) + 3 + (outside ? 7 : 0))
                              : QPoint(qRound(first->width()) + 3 + (outside ? 7 : 0), 90 + (side ? 14 : -14)));
                const auto divider = splitter.handle(1)->geometry();
                const QPoint actual =
                    splitter.pos() + divider.center() +
                    (vertical ? QPoint(side ? 12 : -10, outside ? 7 : 0) : QPoint(outside ? 7 : 0, side ? 15 : -13));
                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, expected);
                QTest::qWait(40);
                QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, actual);
                QTest::qWait(40);
                const auto names = QStringList{"one", "two", "three"};
                QJsonArray children;
                bool matched = true;
                for (int i = 0; i < 3; ++i)
                {
                    const auto *item  = root->findChild<QQuickItem *>(names[i]);
                    const auto *panel = qobject_cast<EUI::ESplitterPanel *>(splitter.widget(i));
                    const bool same =
                        item->property("collapsed").toBool() == panel->collapsed() &&
                        panel->geometry() ==
                            QRect(qRound(item->x()), qRound(item->y()), qRound(item->width()), qRound(item->height()));
                    matched = matched && same;
                    children.append(QJsonObject{{"matched", same},
                                                {"referenceCollapsed", item->property("collapsed").toBool()},
                                                {"nativeCollapsed", panel->collapsed()}});
                }
                matched = matched && refCollapsed.count() == 1 && nativeCollapsed.count() == 1;
                if (refCollapsed.count() == 1 && nativeCollapsed.count() == 1)
                    matched = matched && refCollapsed[0][0].toInt() == nativeCollapsed[0][0].toInt() &&
                              refCollapsed[0][1].toString() == nativeCollapsed[0][1].toString();
                const auto *updated = root->findChild<QQuickItem *>("one");
                const auto rect     = splitter.handle(1)->geometry();
                const QPoint expectedRestore =
                    QPoint(20, 20) + (vertical ? QPoint(150 + (side ? 11 : -11), qRound(updated->height()) + 3)
                                               : QPoint(qRound(updated->width()) + 3, 90 + (side ? 14 : -14)));
                const QPoint actualRestore = splitter.pos() + rect.center() +
                                             (vertical ? QPoint(side ? 12 : -10, 0) : QPoint(0, side ? 15 : -13));
                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, expectedRestore);
                QTest::qWait(40);
                QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, actualRestore);
                QTest::qWait(40);
                bool restored = refCollapsed.count() == 2 && nativeCollapsed.count() == 2;
                for (int i = 0; i < 3; ++i)
                {
                    const auto *item  = root->findChild<QQuickItem *>(names[i]);
                    const auto *panel = qobject_cast<EUI::ESplitterPanel *>(splitter.widget(i));
                    restored =
                        restored && item->property("collapsed").toBool() == panel->collapsed() &&
                        panel->geometry() ==
                            QRect(qRound(item->x()), qRound(item->y()), qRound(item->width()), qRound(item->height()));
                }
                matched = matched && restored;
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"restored", restored},
                                           {"referenceSignals", refCollapsed.count()},
                                           {"nativeSignals", nativeCollapsed.count()},
                                           {"children", children}});
            }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write collapse report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
