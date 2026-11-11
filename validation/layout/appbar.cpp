#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QQmlContext>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "EAppBar.h"
#include "ETextButton.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale("en_US"));
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("appbar_parity imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QQuickView view;
    view.setFlag(Qt::Tool);
    view.setFlag(Qt::WindowDoesNotAcceptFocus);
    view.setOpacity(0);
    view.setTitle("Window title");
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData(
        "import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:180;EAppBar{objectName:'tested';width:400}}",
        QUrl());
    auto *root = component.create();
    if (!root)
        qFatal("%s", qPrintable(component.errorString()));
    view.setContent(QUrl(), &component, root);
    view.resize(400, 180);
    view.show();
    auto *reference = root->findChild<QQuickItem *>("tested");
    QWidget owner;
    owner.setAttribute(Qt::WA_DontShowOnScreen);
    owner.resize(400, 180);
    owner.setWindowTitle("Window title");
    EUI::EAppBar bar(&owner);
    bar.resize(400, 40);
    owner.show();
    bar.show();
    QTest::qWait(10);
    QJsonArray samples;
    int failures     = 0;
    const auto check = [&](const QString &name, bool matched)
    {
        failures += !matched;
        samples.append(QJsonObject{{"case", name}, {"matched", matched}});
    };
    const auto title = [&](const QString &name)
    {
        const bool matched = reference->property("title").toString() == bar.title();
        failures += !matched;
        samples.append(QJsonObject{{"case", name},
                                   {"matched", matched},
                                   {"reference", reference->property("title").toString()},
                                   {"widgets", bar.title()}});
    };
    title("default-window-title");
    view.setTitle("Changed window");
    owner.setWindowTitle("Changed window");
    title("window-title-change");
    QQmlExpression(qmlContext(reference), reference, "title='Custom title'").evaluate();
    bar.setTitle("Custom title");
    view.setTitle("Another window");
    owner.setWindowTitle("Another window");
    title("explicit-title-stays");
    QQmlExpression(qmlContext(reference), reference, "title=''").evaluate();
    bar.setTitle(QString());
    title("explicit-empty-title");
    for (bool dark : {false, true})
    {
        EUI::ETheme::instance()->setDark(dark);
        QQmlComponent setTheme(view.engine());
        setTheme.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nItem{Component.onCompleted:ETheme.setDark(%1)}")
                             .arg(dark ? "true" : "false")
                             .toUtf8(),
                         QUrl());
        delete setTheme.create();
        for (const char *key : {"textColor", "backgroundColor", "buttonHoverColor", "buttonPressedColor"})
        {
            const auto expected = reference->property(key).value<QColor>();
            const auto actual   = bar.property(key).value<QColor>();
            const QColor native = QString(key) == "buttonHoverColor"     ? bar.buttonHoverColor()
                                  : QString(key) == "buttonPressedColor" ? bar.buttonPressedColor()
                                                                         : actual;
            check(QString("%1-%2").arg(dark ? "dark" : "light", key), expected.rgba() == native.rgba());
        }
    }
    for (Qt::WindowState state : {Qt::WindowNoState, Qt::WindowMaximized, Qt::WindowFullScreen})
    {
        view.setWindowState(state);
        owner.setWindowState(state);
        QTest::qWait(10);
        auto *ref    = root->findChild<QObject *>("eAppBarMaximizeButton");
        auto *actual = bar.findChild<EUI::ETextButton *>("eAppBarMaximizeButton");
        check(QString("window-state-icon-%1").arg(int(state)),
              ref->property("iconSource").toInt() == actual->iconSource());
        const auto expectedName = ref->property("accessibleName").toString();
        const auto actualName   = actual->accessibleName();
        const bool sameName     = expectedName == actualName;
        failures += !sameName;
        samples.append(QJsonObject{{"case", QString("window-state-name-%1").arg(int(state))},
                                   {"matched", sameName},
                                   {"reference", expectedName},
                                   {"widgets", actualName}});
    }
    QFile file(output.filePath("report.json"));
    if (!file.open(QIODevice::WriteOnly))
        qFatal("cannot write appbar report");
    file.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
