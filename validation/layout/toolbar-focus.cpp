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

#include "EButton.h"
#include "EToolBar.h"

QQuickItem *visualChild(QQuickItem *root, const QString &name)
{
    if (root->objectName() == name)
        return root;
    for (auto *child : root->childItems())
        if (auto *found = visualChild(child, name))
            return found;
    return nullptr;
}
int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("toolbar_focus imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures            = 0;
    const QStringList modes = {"forward",
                               "reverse",
                               "wrap-forward",
                               "wrap-reverse",
                               "skip-disabled",
                               "skip-separator",
                               "overflow-forward",
                               "overflow-reverse",
                               "disabled",
                               "empty",
                               "key-right",
                               "key-left",
                               "click",
                               "disabled-click"};
    for (const auto &mode : modes)
    {
        const bool empty = mode == "empty", narrow = mode.startsWith("overflow");
        const bool separator = mode == "skip-separator", disabled = mode == "disabled" || mode == "disabled-click";
        const QVariantList data =
            empty ? QVariantList{}
                  : QVariantList{
                        QVariantMap{{"text", "One"}},
                        QVariantMap{{"text", "Two"}, {"enabled", mode != "skip-disabled"}, {"separator", separator}},
                        QVariantMap{{"text", "Three"}}};
        const QString model =
            QString::fromUtf8(QJsonDocument(QJsonArray::fromVariantList(data)).toJson(QJsonDocument::Compact));
        QQuickView view;
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData(QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:120;property int "
                                  "commands:0;EToolBar{objectName:'bar';x:20;y:20;width:%1;enabled:%2;model:%3;"
                                  "onCommand:++parent.commands}}")
                              .arg(narrow ? 140 : 340)
                              .arg(disabled ? "false" : "true")
                              .arg(model)
                              .toUtf8(),
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(400, 120);
        view.show();
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(400, 120);
        EUI::EToolBar toolbar(&owner);
        toolbar.setEnabled(!disabled);
        toolbar.setModel(data);
        toolbar.setGeometry(20, 20, narrow ? 140 : 340, 48);
        int commands = 0;
        QObject::connect(&toolbar, &EUI::EToolBar::command, [&] { ++commands; });
        owner.show();
        toolbar.show();
        QTest::qWait(20);
        auto *reference = visualChild(static_cast<QQuickItem *>(root), "bar");
        const int count = reference->property("visibleCount").toInt();
        int index       = mode == "wrap-forward"       ? 2
                          : mode == "wrap-reverse"     ? 0
                          : mode == "reverse"          ? 2
                          : mode == "overflow-reverse" ? count
                                                       : 0;
        const int direction =
            mode == "reverse" || mode == "wrap-reverse" || mode == "overflow-reverse" || mode == "key-left" ? -1 : 1;
        const QString current  = mode == "overflow-reverse" ? "toolbarOverflow" : QString("toolbarAction%1").arg(index);
        auto *referenceCurrent = visualChild(static_cast<QQuickItem *>(root), current);
        auto *actualCurrent    = toolbar.findChild<EUI::EButton *>(current);
        QVariant expectedResult = true;
        bool actualResult       = true;
        view.requestActivate();
        QTest::qWait(1);
        if (referenceCurrent)
            referenceCurrent->forceActiveFocus();
        if (mode.contains("click"))
        {
            QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, QPoint(45, 40));
        }
        else if (mode.startsWith("key"))
        {
            QTest::keyClick(&view, direction < 0 ? Qt::Key_Left : Qt::Key_Right);
        }
        else if (!QMetaObject::invokeMethod(reference,
                                            "moveFocus",
                                            Q_RETURN_ARG(QVariant, expectedResult),
                                            Q_ARG(QVariant, index),
                                            Q_ARG(QVariant, direction)))
            qFatal("missing toolbar moveFocus");
        const QString expected = view.activeFocusItem() ? view.activeFocusItem()->objectName() : QString();
        reference->setEnabled(false);
        QApplication::setActiveWindow(&owner);
        if (actualCurrent)
            actualCurrent->setFocus();
        if (mode.contains("click"))
            QTest::mouseClick(actualCurrent, Qt::LeftButton);
        else if (mode.startsWith("key"))
            QTest::keyClick(actualCurrent, direction < 0 ? Qt::Key_Left : Qt::Key_Right);
        else
            actualResult = toolbar.moveFocus(index, direction);
        const QString actual = QApplication::focusWidget() ? QApplication::focusWidget()->objectName() : QString();
        const bool matched   = mode.contains("click") ? commands == root->property("commands").toInt()
                                                      : expectedResult.toBool() == actualResult &&
                                                          (mode == "disabled" || mode == "empty" || expected == actual);
        failures += !matched;
        samples.append(QJsonObject{{"case", mode},
                                   {"matched", matched},
                                   {"reference", expected},
                                   {"widgets", actual},
                                   {"referenceReturn", expectedResult.toBool()},
                                   {"widgetsReturn", actualResult},
                                   {"referenceCommands", root->property("commands").toInt()},
                                   {"widgetsCommands", commands}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("cannot write toolbar focus report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
