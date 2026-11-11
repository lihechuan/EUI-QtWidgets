#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EAppBar.h"
#include "ETextButton.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("appbar_input imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const QString &mode : {QString("minimize"),
                                QString("maximize"),
                                QString("restore"),
                                QString("double-click"),
                                QString("double-click-disabled"),
                                QString("close"),
                                QString("narrow-minimize"),
                                QString("disabled")})
    {
        const bool narrow = mode == "narrow-minimize";
        const int width   = narrow ? 100 : 400;
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData(
            QString("import EUI 1.0\nimport QtQuick "
                    "2.15\nItem{width:440;height:180;EAppBar{objectName:'tested';x:40;y:20;width:%1;title:'Window';"
                    "showMaximize:%2;enabled:%3;property int closes:0;onCloseRequested:++closes}}")
                .arg(width)
                .arg(mode == "double-click-disabled" ? "false" : "true", mode == "disabled" ? "false" : "true")
                .toUtf8(),
            QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(440, 180);
        view.show();
        auto *reference = root->findChild<QQuickItem *>("tested");
        QWidget owner;
        owner.resize(440, 180);
        EUI::EAppBar bar(&owner);
        bar.setGeometry(40, 20, width, 40);
        bar.setTitle("Window");
        bar.setShowMaximize(mode != "double-click-disabled");
        bar.setEnabled(mode != "disabled");
        int closes = 0;
        QObject::connect(&bar, &EUI::EAppBar::closeRequested, [&] { ++closes; });
        owner.show();
        bar.show();
        QTest::qWait(20);
        const auto maximize      = [&] { return mode == "maximize" || mode == "restore"; };
        const bool twice         = mode.startsWith("double-click");
        const QString buttonName = mode == "minimize" || narrow ? "eAppBarMinimizeButton"
                                   : maximize()                 ? "eAppBarMaximizeButton"
                                                                : "eAppBarCloseButton";
        auto *button             = root->findChild<QQuickItem *>(buttonName);
        auto *actual             = bar.findChild<EUI::ETextButton *>(buttonName);
        const QPoint refPoint = twice ? QPoint(90, 35) : button->mapToScene(QPointF(button->width() / 2, 20)).toPoint();
        const QPoint point    = twice ? QPoint(90, 35) : actual->mapTo(&owner, actual->rect().center());
        const auto quickClick = [&]
        {
            if (twice)
                QTest::mouseDClick(&view, Qt::LeftButton, Qt::NoModifier, refPoint);
            else
                QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, refPoint);
        };
        quickClick();
        if (mode == "restore")
        {
            QTest::qWait(10);
            quickClick();
        }
        QTest::qWait(10);
        const auto expectedState   = view.windowState();
        const bool expectedVisible = view.isVisible();
        const int expectedCloses   = reference->property("closes").toInt();
        if (twice)
            QTest::mouseDClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, point);
        else
            QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, point);
        if (mode == "restore")
        {
            QTest::qWait(10);
            QTest::mouseClick(owner.windowHandle(), Qt::LeftButton, Qt::NoModifier, point);
        }
        QTest::qWait(10);
        const bool matched =
            expectedState == owner.windowState() && expectedVisible == owner.isVisible() && expectedCloses == closes;
        failures += !matched;
        samples.append(QJsonObject{{"case", mode},
                                   {"matched", matched},
                                   {"referenceState", int(expectedState)},
                                   {"widgetsState", int(owner.windowState())},
                                   {"referenceVisible", expectedVisible},
                                   {"widgetsVisible", owner.isVisible()},
                                   {"referenceCloses", expectedCloses},
                                   {"widgetsCloses", closes}});
    }
    QFile file(output.filePath("report.json"));
    if (!file.open(QIODevice::WriteOnly))
        qFatal("cannot write input report");
    file.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
