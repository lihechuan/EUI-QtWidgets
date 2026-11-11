#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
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
#include "EContainer.h"
#include "EPagination.h"
#include "style/ETheme.h"
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc != 3)
        qFatal("imports output");
    QDir out(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(out.absolutePath());
    QJsonArray results;
    int failures = 0;
    for (bool dark : {false, true})
        for (int size : {0, 1, 2})
        {
            EUI::ETheme::instance()->setDark(dark);
            QString name = QString("%1-%2").arg(dark ? "dark" : "light").arg(size);
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick "
                                      "2.15\nRectangle{width:560;height:200;color:ETheme.dark?'#141414':'#ffffff';"
                                      "Component.onCompleted:ETheme.setDark(%1);EPagination{objectName:'reference';x:"
                                      "20;y:20;size:%2;total:180;layout:'prev, pager, next'}}")
                                  .arg(dark ? "true" : "false")
                                  .arg(size)
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            view.setContent(QUrl(), &component, root);
            view.resize(560, 200);
            view.show();
            auto *reference = root->findChild<QQuickItem *>("reference");
            EUI::EContainer owner;
            delete owner.contentLayout();
            owner.setAttribute(Qt::WA_DontShowOnScreen);
            owner.resize(560, 200);
            owner.setAutoFillBackground(true);
            auto p = owner.palette();
            p.setColor(QPalette::Window, QColor(dark ? "#141414" : "#ffffff"));
            owner.setPalette(p);
            EUI::EPagination widget(&owner);
            widget.setSize(EUI::ESize(size));
            widget.setPageLayout("prev, pager, next");
            widget.setTotal(180);
            widget.move(20, 20);
            widget.resize(widget.sizeHint());
            owner.show();
            widget.show();
            QTest::qWait(60);
            auto grab = view.contentItem()->grabToImage();
            QSignalSpy ready(grab.data(), &QQuickItemGrabResult::ready);
            if (grab->image().isNull() && !ready.wait(1000))
                qFatal("capture");
            auto a = grab->image(), b = owner.grab().toImage();
            int difference = 0;
            for (int y = 0; y < a.height(); ++y)
                for (int x = 0; x < a.width(); ++x)
                {
                    auto c = a.pixelColor(x, y), d = b.pixelColor(x, y);
                    difference +=
                        qMax(qAbs(c.red() - d.red()), qMax(qAbs(c.green() - d.green()), qAbs(c.blue() - d.blue()))) > 1;
                }
            bool pass = !difference && widget.sizeHint() == QSize(qRound(reference->implicitWidth()),
                                                                  qRound(reference->implicitHeight()));
            failures += !pass;
            results.append(QJsonObject{{"case", name},
                                       {"matched", pass},
                                       {"differentPixels", difference},
                                       {"referenceWidth", reference->implicitWidth()},
                                       {"widgetsWidth", widget.sizeHint().width()}});
            a.save(out.filePath(name + "-reference.png"));
            b.save(out.filePath(name + "-widgets.png"));
        }
    QFile file(out.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(
        QJsonDocument(QJsonObject{{"total", results.size()}, {"failures", failures}, {"samples", results}}).toJson());
    qInfo() << results.size() << "checks" << failures << "failures";
    return failures ? 1 : 0;
}
