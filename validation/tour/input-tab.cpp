#include <QFile>
#include <QTest>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EInput.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("tour_input_tab imports report");
    EUI::ETheme::instance()->apply();
    QQuickView view;
    view.setOpacity(0);
    view.setFlag(Qt::Tool);
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
    QQmlComponent component(view.engine());
    component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:240;focus:true;"
                      "EInput{objectName:'input';x:40;y:40;width:320;text:'Edit'}}",
                      QUrl());
    auto *root = component.create();
    if (!root)
        qFatal("%s", qPrintable(component.errorString()));
    view.setContent(QUrl(), &component, root);
    view.resize(400, 240);
    view.show();
    QWidget owner;
    owner.setAttribute(Qt::WA_ShowWithoutActivating);
    owner.setWindowOpacity(0);
    owner.setWindowFlag(Qt::Tool);
    owner.setFocusPolicy(Qt::StrongFocus);
    owner.resize(400, 240);
    EUI::EInput input(&owner);
    input.setGeometry(40, 40, 320, 32);
    input.setText("Edit");
    owner.show();
    QTest::qWait(40);
    view.requestActivate();
    QTest::qWait(3);
    qobject_cast<QQuickItem *>(root)->forceActiveFocus(Qt::OtherFocusReason);
    QTest::keyClick(&view, Qt::Key_Tab);
    auto *reference = root->findChild<QQuickItem *>("input");
    const bool referenceTabFocus = reference->hasActiveFocus();
    const auto selected = reference->property("selectedText").toString();
    QTest::keyClick(&view, Qt::Key_X);
    const bool referenceTextFocus = reference->hasActiveFocus();
    const auto expected = reference->property("text").toString();
    QApplication::setActiveWindow(&owner);
    owner.setFocus(Qt::OtherFocusReason);
    QTest::keyClick(owner.windowHandle(), Qt::Key_Tab);
    const bool nativeTabFocus = input.hasFocus();
    const auto nativeSelected = input.selectedText();
    QTest::keyClick(owner.windowHandle(), Qt::Key_X);
    const bool nativeTextFocus = input.hasFocus();
    const auto actual = input.text();
    const bool focusValid = referenceTabFocus && nativeTabFocus && referenceTextFocus && nativeTextFocus;
    const bool editValid = expected == "Editx" && actual == "Editx";
    const bool matched = focusValid && editValid && selected == nativeSelected;
    QFile report(QString::fromLocal8Bit(argv[2]));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                          {"referenceSelectedAfterTab", selected},
                                          {"nativeSelectedAfterTab", nativeSelected},
                                          {"referenceTextAfterX", expected},
                                          {"nativeTextAfterX", actual},
                                          {"referenceFocusAfterTab", referenceTabFocus},
                                          {"nativeFocusAfterTab", nativeTabFocus},
                                          {"referenceFocusAfterX", referenceTextFocus},
                                          {"nativeFocusAfterX", nativeTextFocus},
                                          {"focusValid", focusValid},
                                          {"editValid", editValid},
                                          {"matched", matched}})
                     .toJson());
    return matched ? 0 : 1;
}
