#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QKeyEvent>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QDesktopServices>

#include "ELink.h"
#include "style/ETheme.h"

class UrlSink : public QObject
{
    Q_OBJECT

public slots:
    void record(const QUrl &url) { urls.append(url); }

public:
    QList<QUrl> urls;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("link_parity imports output [safety-delete|safety-url|safety-empty]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    UrlSink sink;
    QDesktopServices::setUrlHandler("eui-check", &sink, "record");
    QJsonArray samples;
    int failures = 0;
    if (argc > 3)
    {
        const QString mode        = QString::fromLocal8Bit(argv[3]);
        QPointer<EUI::ELink> link = new EUI::ELink;
        link->setUrl(QUrl("eui-check://original"));
        QObject::connect(link,
                         &EUI::ELink::activated,
                         &sink,
                         [&]
                         {
                             if (mode == "safety-delete")
                                 delete link.data();
                             else if (mode == "safety-url" || mode == "safety-argument")
                                 link->setUrl(QUrl("eui-check://changed"));
                             else if (mode == "safety-empty")
                                 link->setUrl(QUrl());
                             else
                                 qFatal("Unknown link safety case");
                         });
        QUrl observed;
        if (mode == "safety-argument")
            QObject::connect(link, &EUI::ELink::activated, &sink, [&](const QUrl &url) { observed = url; });
        link->click();
        bool matched = mode == "safety-delete"  ? link.isNull() && sink.urls.isEmpty()
                       : mode == "safety-empty" ? sink.urls.isEmpty()
                                                : sink.urls == QList<QUrl>{QUrl("eui-check://changed")};
        if (mode == "safety-argument")
            matched = matched && observed == QUrl("eui-check://original");
        delete link.data();
        failures += !matched;
        samples.append(QJsonObject{{"case", mode}, {"matched", matched}});
    }
    else
        for (const QString &name : {QString("mouse"),
                                    QString("empty"),
                                    QString("relative"),
                                    QString("disabled"),
                                    QString("loading"),
                                    QString("space"),
                                    QString("return"),
                                    QString("enter"),
                                    QString("space-loading"),
                                    QString("space-disabled"),
                                    QString("outside"),
                                    QString("repeat")})
        {
            const QString href = name == "empty"      ? QString()
                                 : name == "relative" ? "eui-check:relative"
                                                      : "eui-check://original";
            const bool enabled = !name.contains("disabled");
            const bool loading = name.contains("loading");
            QQuickView view;
            view.setFlag(Qt::Tool);
            view.setFlag(Qt::WindowDoesNotAcceptFocus);
            view.setOpacity(0);
            view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
            QQmlComponent component(view.engine());
            component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:220;height:128;"
                                      "ELink{objectName:'tested';x:20;y:20;width:120;height:32;text:'Documentation';"
                                      "href:'%1';enabled:%2;loading:%3}}")
                                  .arg(href, enabled ? "true" : "false", loading ? "true" : "false")
                                  .toUtf8(),
                              QUrl());
            auto *root = component.create();
            if (!root)
                qFatal("%s", qPrintable(component.errorString()));
            auto *reference = root->findChild<QQuickItem *>("tested");
            QSignalSpy originalClicks(reference, SIGNAL(clicked()));
            view.setContent(QUrl(), &component, root);
            view.resize(220, 128);
            view.show();
            EUI::ELink link;
            link.setAttribute(Qt::WA_DontShowOnScreen);
            link.setText("Documentation");
            link.setUrl(QUrl(href));
            link.setEnabled(enabled);
            link.setLoading(loading);
            link.resize(120, 32);
            link.show();
            QSignalSpy clicks(&link, &QPushButton::clicked);
            QTest::qWait(10);
            sink.urls.clear();
            if (name.startsWith("space") || name == "return" || name == "enter")
            {
                const auto key = name == "return" ? Qt::Key_Return : name == "enter" ? Qt::Key_Enter : Qt::Key_Space;
                reference->forceActiveFocus();
                QKeyEvent press(QEvent::KeyPress, key, Qt::NoModifier);
                QApplication::sendEvent(reference, &press);
                QKeyEvent release(QEvent::KeyRelease, key, Qt::NoModifier);
                QApplication::sendEvent(reference, &release);
                const auto urls = sink.urls;
                sink.urls.clear();
                QTest::keyClick(&link, key);
                const bool matched = urls == sink.urls && originalClicks.size() == clicks.size();
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"referenceClicks", originalClicks.size()},
                                           {"widgetsClicks", clicks.size()},
                                           {"referenceUrls", urls.size()},
                                           {"widgetsUrls", sink.urls.size()}});
            }
            else
            {
                const int repeats = name == "repeat" ? 2 : 1;
                for (int i = 0; i < repeats; ++i)
                {
                    QTest::mousePress(&view, Qt::LeftButton, Qt::NoModifier, QPoint(60, 35));
                    QTest::mouseRelease(
                        &view, Qt::LeftButton, Qt::NoModifier, name == "outside" ? QPoint(200, 100) : QPoint(60, 35));
                }
                const auto urls = sink.urls;
                sink.urls.clear();
                for (int i = 0; i < repeats; ++i)
                {
                    QTest::mousePress(&link, Qt::LeftButton, Qt::NoModifier, QPoint(40, 15));
                    QTest::mouseRelease(
                        &link, Qt::LeftButton, Qt::NoModifier, name == "outside" ? QPoint(180, 80) : QPoint(40, 15));
                }
                const bool matched = urls == sink.urls && originalClicks.size() == clicks.size();
                failures += !matched;
                samples.append(QJsonObject{{"case", name},
                                           {"matched", matched},
                                           {"referenceClicks", originalClicks.size()},
                                           {"widgetsClicks", clicks.size()},
                                           {"referenceUrls", urls.size()},
                                           {"widgetsUrls", sink.urls.size()}});
            }
        }
    QDesktopServices::unsetUrlHandler("eui-check");
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write link report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}

#include "link.moc"
