#include <QDir>
#include <QFile>
#include <QTest>
#include <QJSValue>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "ETour.h"
#include "EInput.h"
#include "style/ETheme.h"

namespace
{
QVariant evaluate(QObject *object, const QString &expression)
{
    QQmlExpression action(qmlContext(object), object, expression);
    const auto result = action.evaluate();
    if (action.hasError())
        qFatal("%s", qPrintable(action.error().toString()));
    return result;
}
QQuickItem *findVisual(QQuickItem *item)
{
    if (!item)
        return nullptr;
    if (item->objectName() == "tourInput")
        return item;
    for (auto *child : item->childItems())
        if (auto *found = findVisual(child))
            return found;
    return nullptr;
}
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("tour_slot_reuse imports output");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const QString mode : {"type", "show-close", "theme", "same-current", "same-steps"})
    {
        EUI::ETheme::instance()->setDark(false);
        QQuickView view;
        view.setOpacity(0);
        view.setFlag(Qt::Tool);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:800;height:600;"
                          "ETour{objectName:'tour';steps:[{title:'First',description:'Description'}];"
                          "descriptionDelegate:EInput{objectName:'tourInput';text:'Edit'}}}", QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        auto *reference = root->findChild<QObject *>("tour");
        view.setContent(QUrl(), &component, root);
        view.resize(800, 600);
        view.show();
        QWidget owner;
        owner.setAttribute(Qt::WA_ShowWithoutActivating);
        owner.setWindowFlag(Qt::Tool);
        owner.setWindowFlag(Qt::WindowDoesNotAcceptFocus);
        owner.setWindowOpacity(0);
        owner.resize(800, 600);
        EUI::ETour tour(&owner);
        const QVariantList steps{QVariantMap{{"title", "First"}, {"description", "Description"}}};
        tour.setSteps(steps);
        int created = 0;
        tour.setDescriptionFactory([&](const QVariantMap &, QWidget *parent) {
            ++created;
            auto *input = new EUI::EInput(parent);
            input->setObjectName("tourInput");
            input->setText("Edit");
            return input;
        });
        owner.show();
        evaluate(reference, "start()");
        tour.start();
        QTest::qWait(40);
        auto *content = qobject_cast<QQuickItem *>(qvariant_cast<QObject *>(reference->property("contentItem")));
        QPointer<QQuickItem> originalInput = findVisual(content);
        QPointer<EUI::EInput> nativeInput = tour.findChild<EUI::EInput *>("tourInput");
        if (!originalInput || !nativeInput)
            qFatal("Missing actual input slot");
        originalInput->setProperty("text", "Edited");
        nativeInput->setText("Edited");
        const int before = created;
        if (mode == "type")
        {
            reference->setProperty("type", "primary");
            tour.setType("primary");
        }
        if (mode == "show-close")
        {
            reference->setProperty("showClose", false);
            tour.setShowClose(false);
        }
        if (mode == "theme")
        {
            evaluate(reference, "ETheme.setDark(true)");
            EUI::ETheme::instance()->setDark(true);
        }
        if (mode == "same-current")
        {
            reference->setProperty("currentStep", 0);
            tour.setCurrentStep(0);
        }
        if (mode == "same-steps")
        {
            evaluate(reference, "steps=[{title:'First',description:'Description'}]");
            tour.setSteps(steps);
        }
        QTest::qWait(40);
        auto *newReference = findVisual(content);
        auto *newNative = tour.findChild<EUI::EInput *>("tourInput");
        const bool referenceReused = originalInput && originalInput == newReference;
        const bool nativeReused = nativeInput && nativeInput == newNative;
        const auto referenceText = newReference ? newReference->property("text").toString() : QString();
        const auto nativeText = newNative ? newNative->text() : QString();
        const bool matched = referenceReused && nativeReused && referenceText == "Edited" && nativeText == "Edited" &&
                             created == before;
        samples.append(QJsonObject{{"case", mode}, {"matched", matched}, {"referenceReused", referenceReused},
            {"nativeReused", nativeReused}, {"referenceText", referenceText}, {"nativeText", nativeText},
            {"factoryCallsBefore", before}, {"factoryCallsAfter", created}});
        failures += !matched;
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write slot report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()}, {"total", samples.size()},
                                          {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
