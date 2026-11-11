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
#include <QQmlExpression>

#include "EAcrylic.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("acrylic_state imports output");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const QString mode : {"same-live",
                               "set-live",
                               "same-radius",
                               "set-radius",
                               "invalid-radius",
                               "same-blur",
                               "set-blur",
                               "same-tint",
                               "set-tint",
                               "tint-alias",
                               "same-tint-opacity",
                               "set-tint-opacity",
                               "same-noise",
                               "set-noise",
                               "refresh",
                               "source-set",
                               "source-repeat",
                               "source-clear",
                               "source-self",
                               "source-ancestor",
                               "source-destroy",
                               "natural",
                               "theme-default",
                               "theme-explicit",
                               "theme-same-explicit",
                               "primary"})
    {
        EUI::ETheme::instance()->setDark(false);
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{width:200;height:120;"
                          "Component.onCompleted:ETheme.setDark(false)\n"
                          "Rectangle{objectName:'source';width:100;height:60;color:'green'}"
                          "EAcrylic{objectName:'tested';width:100;height:60}}",
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(200, 120);
        view.show();
        auto *tested          = root->findChild<QQuickItem *>("tested");
        auto *referenceSource = root->findChild<QQuickItem *>("source");
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(200, 120);
        QPointer<QWidget> source = new QWidget(&owner);
        source->setGeometry(0, 0, 100, 60);
        source->setAutoFillBackground(true);
        auto palette = source->palette();
        palette.setColor(QPalette::Window, Qt::green);
        source->setPalette(palette);
        EUI::EAcrylic acrylic(&owner);
        acrylic.setGeometry(0, 0, 100, 60);
        owner.show();
        QTest::qWait(40);
        const bool prepared = mode == "source-repeat" || mode == "source-clear" || mode == "source-destroy";
        if (prepared)
        {
            tested->setProperty("sourceItem", QVariant::fromValue(referenceSource));
            acrylic.setSourceItem(source);
            for (int i = 0; i < 200 && (!tested->property("ready").toBool() || !acrylic.ready()); ++i)
                QTest::qWait(10);
            if (!tested->property("ready").toBool() || !acrylic.ready())
                qFatal("Acrylic initial capture failed");
        }
        if (mode == "theme-explicit" || mode == "theme-same-explicit")
        {
            const QColor tint = mode == "theme-explicit" ? QColor("#709040") : QColor(Qt::white);
            QQmlExpression assignment(QQmlEngine::contextForObject(tested),
                                      tested,
                                      QString("tintColor = '%1'").arg(tint.name(QColor::HexArgb)));
            assignment.evaluate();
            if (assignment.hasError())
                qFatal("Tint assignment failed");
            acrylic.setTintColor(tint);
            QTest::qWait(30);
        }
        QSignalSpy referenceChanged(tested, SIGNAL(changed())), referenceReady(tested, SIGNAL(readyChanged()));
        QSignalSpy nativeChanged(&acrylic, &EUI::EAcrylic::changed),
            nativeReady(&acrylic, &EUI::EAcrylic::readyChanged);
        if (mode == "same-live" || mode == "set-live")
        {
            tested->setProperty("live", mode == "set-live");
            acrylic.setLive(mode == "set-live");
        }
        if (mode == "same-radius" || mode == "set-radius" || mode == "invalid-radius")
        {
            const qreal value = mode == "same-radius" ? 8 : mode == "invalid-radius" ? qQNaN() : 12.5;
            tested->setProperty("radius", value);
            acrylic.setRadius(value);
        }
        if (mode == "same-blur" || mode == "set-blur")
        {
            const int value = mode == "same-blur" ? 32 : 8;
            tested->setProperty("blurRadius", value);
            acrylic.setBlurRadius(value);
        }
        if (mode == "same-tint" || mode == "set-tint" || mode == "tint-alias")
        {
            const QColor value = mode == "same-tint" ? QColor(Qt::white) : QColor("#708090");
            tested->setProperty("tintColor", value);
            if (mode == "tint-alias")
                acrylic.setTint(value);
            else
                acrylic.setTintColor(value);
        }
        if (mode == "same-tint-opacity" || mode == "set-tint-opacity")
        {
            const qreal value = mode == "same-tint-opacity" ? .7 : .2;
            tested->setProperty("tintOpacity", value);
            acrylic.setTintOpacity(value);
        }
        if (mode == "same-noise" || mode == "set-noise")
        {
            const qreal value = mode == "same-noise" ? .025 : .2;
            tested->setProperty("noiseOpacity", value);
            acrylic.setNoiseOpacity(value);
        }
        if (mode == "refresh")
        {
            QMetaObject::invokeMethod(tested, "refresh");
            acrylic.refresh();
        }
        if (mode == "source-set" || mode == "source-repeat")
        {
            tested->setProperty("sourceItem", QVariant::fromValue(referenceSource));
            acrylic.setSourceItem(source);
        }
        if (mode == "source-clear")
        {
            tested->setProperty("sourceItem", QVariant::fromValue(static_cast<QQuickItem *>(nullptr)));
            acrylic.setSourceItem(nullptr);
        }
        if (mode == "source-self" || mode == "source-ancestor")
        {
            tested->setProperty("sourceItem",
                                QVariant::fromValue(mode == "source-self" ? tested : static_cast<QQuickItem *>(root)));
            acrylic.setSourceItem(mode == "source-self" ? &acrylic : &owner);
        }
        if (mode == "source-destroy")
        {
            delete referenceSource;
            delete source.data();
        }
        if (mode.startsWith("theme"))
        {
            QQmlComponent change(view.engine());
            change.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{Component.onCompleted:ETheme.setDark(true)}",
                           QUrl());
            delete change.create();
            EUI::ETheme::instance()->setDark(true);
        }
        if (mode == "primary")
        {
            EUI::ETheme::instance()->setPrimary(QColor("#507030"));
        }
        QTest::qWait(150);
        const bool properties = tested->property("live").toBool() == acrylic.live() &&
                                tested->property("radius").toDouble() == acrylic.radius() &&
                                tested->property("blurRadius").toInt() == acrylic.blurRadius() &&
                                tested->property("tintColor").value<QColor>() == acrylic.tintColor() &&
                                tested->property("tintOpacity").toDouble() == acrylic.tintOpacity() &&
                                tested->property("noiseOpacity").toDouble() == acrylic.noiseOpacity() &&
                                tested->property("ready").toBool() == acrylic.ready();
        const bool natural = mode != "natural" || acrylic.sizeHint() == QSize(qRound(tested->implicitWidth()),
                                                                              qRound(tested->implicitHeight()));
        const bool matched = properties && natural && referenceChanged.size() == nativeChanged.size() &&
                             referenceReady.size() == nativeReady.size();
        failures += !matched;
        samples.append(QJsonObject{{"case", mode},
                                   {"properties", properties},
                                   {"natural", natural},
                                   {"widgetsHintWidth", acrylic.sizeHint().width()},
                                   {"widgetsHintHeight", acrylic.sizeHint().height()},
                                   {"referenceHintWidth", tested->implicitWidth()},
                                   {"referenceHintHeight", tested->implicitHeight()},
                                   {"referenceChanged", referenceChanged.size()},
                                   {"widgetsChanged", nativeChanged.size()},
                                   {"referenceReady", referenceReady.size()},
                                   {"widgetsReady", nativeReady.size()},
                                   {"matched", matched}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write acrylic state report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
