#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QVBoxLayout>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EFocusTrap.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("focus_trap imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const QString &mode : {QString("forward"),
                                QString("reverse"),
                                QString("wrap-forward"),
                                QString("wrap-reverse"),
                                QString("outside-forward"),
                                QString("outside-reverse"),
                                QString("hidden-parent"),
                                QString("disabled-parent"),
                                QString("focusable-parent"),
                                QString("focusable-parent-reverse"),
                                QString("inactive"),
                                QString("disabled"),
                                QString("empty"),
                                QString("hidden-all"),
                                QString("hidden-root"),
                                QString("key-forward"),
                                QString("key-reverse"),
                                QString("key-wrap-forward"),
                                QString("key-wrap-reverse"),
                                QString("key-parent"),
                                QString("key-empty"),
                                QString("key-hidden-all"),
                                QString("proxy"),
                                QString("proxy-reverse"),
                                QString("stacking")})
    {
        const bool parentFocus =
            mode.startsWith("focusable-parent") || mode == "key-parent" || mode.startsWith("proxy");
        const bool reverse  = mode.contains("reverse");
        const bool hidden   = mode == "hidden-parent" || mode.contains("hidden-all");
        const bool disabled = mode == "disabled-parent";
        const bool empty    = mode.contains("empty");
        QString current     = (mode.startsWith("outside") || mode == "stacking") || empty || mode == "hidden-all" ||
                                  mode == "disabled" || mode == "hidden-root"
                                  ? "outside"
                              : mode == "focusable-parent" || mode == "key-parent" || mode == "proxy" ? "group"
                              : mode == "wrap-forward" || mode == "key-wrap-forward" || mode == "reverse" ||
                                  mode == "key-reverse" ||
                                  (mode == "focusable-parent-reverse" || mode == "proxy-reverse")
                                  ? "last"
                                  : "first";
        if (mode == "key-empty" || mode == "key-hidden-all")
            current = "tested";
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        QString children;
        if (!empty)
            children =
                QString("Item{objectName:'first';width:40;height:20;activeFocusOnTab:true;visible:%1}"
                        "Item{objectName:'group';x:50;width:40;height:20;visible:%2;enabled:%3;activeFocusOnTab:%4;"
                        "Item{objectName:'inside';width:20;height:10;activeFocusOnTab:true}}"
                        "Item{objectName:'last';x:100;width:40;height:20;activeFocusOnTab:true;visible:%1}")
                    .arg(mode.contains("hidden-all") ? "false" : "true",
                         hidden ? "false" : "true",
                         disabled ? "false" : "true",
                         parentFocus ? "true" : "false");
        if (mode.startsWith("proxy"))
            children.replace("Item{objectName:'group'", "FocusScope{objectName:'group'")
                .replace("objectName:'inside';", "objectName:'inside';focus:true;");
        component.setData(
            QString("import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:280;"
                    "Item{objectName:'outside';x:240;width:40;height:20;activeFocusOnTab:true}"
                    "EFocusTrap{objectName:'tested';width:200;height:120;active:%1;enabled:%2;%3}}")
                .arg(mode == "inactive" ? "false" : "true", mode == "disabled" ? "false" : "true", children)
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
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(400, 280);
        EUI::EFocusTrap trap(&owner);
        trap.setObjectName("tested");
        trap.resize(200, 120);
        QWidget outside(&owner);
        outside.setObjectName("outside");
        outside.setGeometry(240, 0, 40, 20);
        outside.setFocusPolicy(Qt::TabFocus);
        if (!empty)
        {
            for (const auto &name : {QString("first"), QString("group"), QString("last")})
            {
                auto *item = new QWidget(&trap);
                item->setObjectName(name);
                item->setGeometry(name == "first" ? 0 : name == "group" ? 50 : 100, 0, 40, 20);
                item->setFocusPolicy(name != "group" || parentFocus ? Qt::TabFocus : Qt::NoFocus);
                if (name == "group")
                {
                    auto *inside = new QWidget(item);
                    inside->setObjectName("inside");
                    inside->resize(20, 10);
                    inside->setFocusPolicy(Qt::TabFocus);
                    if (mode.startsWith("proxy"))
                        item->setFocusProxy(inside);
                    item->setVisible(!hidden);
                    item->setEnabled(!disabled);
                }
                else
                    item->setVisible(!mode.contains("hidden-all"));
            }
        }
        trap.setActive(mode != "inactive");
        trap.setEnabled(mode != "disabled");
        owner.show();
        trap.show();
        outside.show();
        if (mode == "hidden-root")
        {
            reference->setVisible(false);
            trap.hide();
        }
        if (mode == "stacking")
        {
            root->findChild<QQuickItem *>("first")->setZ(1);
            trap.findChild<QWidget *>("first")->raise();
        }
        QTest::qWait(20);
        view.requestActivate();
        QTest::qWait(1);
        root->findChild<QQuickItem *>(current)->forceActiveFocus();
        QVariant expectedResult;
        if (mode.startsWith("key"))
        {
            QTest::keyClick(
                &view, reverse ? Qt::Key_Backtab : Qt::Key_Tab, reverse ? Qt::ShiftModifier : Qt::NoModifier);
            QTest::qWait(1);
            expectedResult = true;
        }
        else if (!QMetaObject::invokeMethod(
                     reference, "focusNext", Q_RETURN_ARG(QVariant, expectedResult), Q_ARG(QVariant, reverse)))
            qFatal("cannot call reference focusNext");
        const QString expected = view.activeFocusItem() ? view.activeFocusItem()->objectName() : QString();
        reference->setProperty("active", false);
        QApplication::setActiveWindow(&owner);
        owner.findChild<QWidget *>(current)->setFocus();
        bool actualResult = true;
        if (mode.startsWith("key"))
            QTest::keyClick(QApplication::focusWidget(),
                            reverse ? Qt::Key_Backtab : Qt::Key_Tab,
                            reverse ? Qt::ShiftModifier : Qt::NoModifier);
        else
            actualResult = trap.focusNext(reverse);
        const QString actual = QApplication::focusWidget() ? QApplication::focusWidget()->objectName() : QString();
        const bool matched   = actualResult == expectedResult.toBool() && expected == actual;
        failures += !matched;
        samples.append(QJsonObject{{"case", mode},
                                   {"matched", matched},
                                   {"reference", expected},
                                   {"widgets", actual},
                                   {"referenceResult", expectedResult.toBool()},
                                   {"widgetsResult", actualResult}});
        const QSize natural(qRound(reference->implicitWidth()), qRound(reference->implicitHeight()));
        const bool sizeMatches = natural == trap.sizeHint();
        failures += !sizeMatches;
        samples.append(QJsonObject{{"case", mode + "-natural"},
                                   {"matched", sizeMatches},
                                   {"referenceWidth", natural.width()},
                                   {"referenceHeight", natural.height()},
                                   {"widgetsWidth", trap.sizeHint().width()},
                                   {"widgetsHeight", trap.sizeHint().height()}});
    }
    const auto nativeCheck = [&](const QString &name, bool matched)
    {
        failures += !matched;
        samples.append(QJsonObject{{"case", name}, {"matched", matched}});
    };
    {
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        auto *layout = new QVBoxLayout(&owner);
        layout->setContentsMargins(0, 0, 0, 0);
        auto *trap = new EUI::EFocusTrap(&owner);
        layout->addWidget(trap);
        auto *child = new QWidget(trap);
        child->resize(40, 20);
        owner.show();
        QTest::qWait(1);
        nativeCheck("parent-natural-initial", owner.sizeHint() == QSize(40, 20));
        child->resize(60, 35);
        QTest::qWait(1);
        nativeCheck("parent-natural-resize", owner.sizeHint() == QSize(60, 35));
    }
    {
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        EUI::EFocusTrap trap(&owner);
        QWidget first(&trap), middle(&trap), last(&trap);
        for (auto *item : {&first, &middle, &last})
            item->setFocusPolicy(Qt::TabFocus);
        QWidget::setTabOrder(&first, &last);
        QWidget::setTabOrder(&last, &middle);
        owner.show();
        QApplication::setActiveWindow(&owner);
        first.setFocus();
        trap.focusNext();
        nativeCheck("explicit-native-tab-order", last.hasFocus());
    }
    {
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        QPointer<EUI::EFocusTrap> trap = new EUI::EFocusTrap(&owner);
        auto *child                    = new QWidget(trap);
        child->setFocusPolicy(Qt::TabFocus);
        QWidget outside(&owner);
        outside.setFocusPolicy(Qt::TabFocus);
        owner.show();
        QApplication::setActiveWindow(&owner);
        outside.setFocus();
        QObject::connect(&app,
                         &QApplication::focusChanged,
                         &owner,
                         [&](QWidget *, QWidget *current)
                         {
                             if (current == child)
                                 delete trap;
                         });
        trap->focusNext();
        nativeCheck("delete-on-focus", !trap);
    }
    QFile file(output.filePath("report.json"));
    if (!file.open(QIODevice::WriteOnly))
        qFatal("cannot write focus trap report");
    file.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
