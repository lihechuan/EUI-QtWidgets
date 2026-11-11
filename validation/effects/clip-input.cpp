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

#include "EClip.h"
#include "EButton.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("clip_input imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const QString mode :
         {"center", "corner", "edge", "outside", "disabled", "hidden", "resize", "radius-zero", "natural"})
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{width:240;height:160;"
                          "EClip{objectName:'tested';x:20;y:20;width:160;height:100;radius:30;"
                          "EButton{objectName:'button';width:160;height:100;text:'Go'}}}",
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(240, 160);
        view.show();
        auto *tested          = root->findChild<QQuickItem *>("tested");
        auto *referenceButton = root->findChild<QQuickItem *>("button");
        QSignalSpy reference(referenceButton, SIGNAL(clicked()));
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(240, 160);
        EUI::EClip clip(&owner);
        clip.setGeometry(20, 20, 160, 100);
        clip.setRadius(30);
        EUI::EButton button("Go", &clip);
        button.setGeometry(0, 0, 160, 100);
        QSignalSpy native(&button, &QPushButton::clicked);
        owner.show();
        QTest::qWait(30);
        if (mode == "disabled")
        {
            tested->setEnabled(false);
            clip.setEnabled(false);
        }
        if (mode == "hidden")
        {
            tested->setVisible(false);
            clip.hide();
        }
        if (mode == "resize")
        {
            tested->setWidth(100);
            tested->setHeight(70);
            clip.resize(100, 70);
        }
        if (mode == "radius-zero")
        {
            tested->setProperty("radius", 0);
            clip.setRadius(0);
        }
        const QPoint position = mode == "corner" || mode == "radius-zero" ? QPoint(21, 21)
                                : mode == "edge"                          ? QPoint(20, 70)
                                : mode == "outside"                       ? QPoint(19, 70)
                                                                          : QPoint(80, 60);
        if (mode != "natural")
        {
            QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier, position);
            QWidget *receiver = owner.childAt(position);
            if (!receiver)
                receiver = &owner;
            QTest::mouseClick(receiver, Qt::LeftButton, Qt::NoModifier, receiver->mapFrom(&owner, position));
        }
        const bool natural = mode != "natural" || clip.sizeHint() == QSize(qRound(tested->implicitWidth()),
                                                                           qRound(tested->implicitHeight()));
        const bool matched = natural && reference.size() == native.size();
        failures += !matched;
        samples.append(QJsonObject{{"case", mode},
                                   {"referenceCount", reference.size()},
                                   {"widgetsCount", native.size()},
                                   {"natural", natural},
                                   {"matched", matched}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write clip input report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
