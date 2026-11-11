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

#include "EFlex.h"
#include "EInput.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen")
        qFatal("flex_focus imports output; offscreen required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray checks;
    int failures = 0;
    for (const auto &size : {QSize(0, 0), QSize(0, 32), QSize(30, 0)})
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData(
            QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:420;height:252;focus:true;"
                    "EFlex{x:20;y:40;width:%1;height:%2;align:'start';EInput{objectName:'field';text:'abc'}}}")
                .arg(size.width())
                .arg(size.height())
                .toUtf8(),
            QUrl());
        auto *scene = component.create();
        if (!scene)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, scene);
        auto *sourceField = scene->findChild<QQuickItem *>("field");
        view.resize(420, 252);
        view.show();
        view.requestActivate();
        QTest::qWait(40);
        QTest::mouseClick(
            &view,
            Qt::LeftButton,
            Qt::NoModifier,
            sourceField->mapToScene(QPointF(sourceField->width() / 2, sourceField->height() / 2)).toPoint());
        const bool expectedFocus = sourceField->hasActiveFocus();
        QTest::keyClick(&view, Qt::Key_X);
        QCoreApplication::processEvents();
        const auto expectedText = sourceField->property("text").toString();
        QWidget owner;
        owner.setWindowFlag(Qt::Tool);
        owner.setWindowOpacity(0);
        owner.resize(420, 252);
        EUI::EFlex flex(&owner);
        flex.setAlign("start");
        flex.setGeometry(QRect(QPoint(20, 40), size));
        auto *field = new EUI::EInput;
        field->setText("abc");
        field->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        flex.addWidget(field);
        owner.show();
        flex.show();
        QTest::qWait(40);
        owner.windowHandle()->requestActivate();
        QTest::qWait(10);
        QApplication::setActiveWindow(&owner);
        field->clearFocus();
        QTest::mouseClick(owner.windowHandle(),
                          Qt::LeftButton,
                          Qt::NoModifier,
                          field->mapTo(&owner, QPoint(qRound(field->width() / 2.), qRound(field->height() / 2.))));
        const bool actualFocus = field->hasFocus();
        QTest::keyClick(owner.windowHandle(), Qt::Key_X);
        QCoreApplication::processEvents();
        const bool passed =
            expectedFocus && expectedFocus == actualFocus && expectedText == field->text() && expectedText != "abc";
        failures += !passed;
        checks.append(QJsonObject{{"width", size.width()},
                                  {"height", size.height()},
                                  {"passed", passed},
                                  {"referenceFocused", expectedFocus},
                                  {"widgetsFocused", actualFocus},
                                  {"referenceText", expectedText},
                                  {"widgetsText", field->text()}});
    }
    QFile report(output.filePath("report.json"));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"dpr", app.devicePixelRatio()},
                                           {"checks", checks},
                                           {"total", checks.size()},
                                           {"failures", failures}})
                     .toJson());
    return failures ? 1 : 0;
}
