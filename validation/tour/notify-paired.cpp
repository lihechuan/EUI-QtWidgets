#include <QDir>
#include <QFile>
#include <QTest>
#include <memory>
#include <QJSValue>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QMetaProperty>
#include <QQmlComponent>
#include <QQmlExpression>

#include "ETour.h"
#include "EButton.h"
#ifdef EUI_TOUR_NOTIFY_CANDIDATE
#include "TourNotify.h"
#endif
#include "style/ETheme.h"

#ifdef EUI_TOUR_NOTIFY_CANDIDATE
using Tour = EUI::ETourNotify;
#else
using Tour = EUI::ETour;
#endif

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
QJsonValue jsonValue(const QVariant &input)
{
    const auto value = input.userType() == qMetaTypeId<QJSValue>() ? input.value<QJSValue>().toVariant() : input;
    if (value.canConvert<QObject *>())
    {
        const auto *object = value.value<QObject *>();
        return object ? QJsonValue(object->objectName()) : QJsonValue(QJsonValue::Null);
    }
    if (value.userType() == QMetaType::QPointF)
    {
        const auto point = value.toPointF();
        return QJsonArray{point.x(), point.y()};
    }
    if (value.userType() == QMetaType::QRectF)
    {
        const auto rect = value.toRectF();
        return QJsonArray{rect.x(), rect.y(), rect.width(), rect.height()};
    }
    if (value.userType() == QMetaType::QVariantMap)
    {
        QJsonObject result;
        const auto map = value.toMap();
        for (auto it = map.cbegin(); it != map.cend(); ++it)
            result.insert(it.key(), jsonValue(it.value()));
        return result;
    }
    if (value.userType() == QMetaType::QVariantList)
    {
        QJsonArray result;
        for (const auto &entry : value.toList())
            result.append(jsonValue(entry));
        return result;
    }
    return QJsonValue::fromVariant(value);
}
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("tour_notify_paired imports report");
    const QStringList properties{"steps", "mask", "currentStep", "showArrow", "showClose", "type", "scrollIntoView",
        "placement", "closeOnPressEscape", "targetAreaClickable", "gap", "maskColor", "scrollIntoViewOptions", "target",
        "finalStep", "stepCount", "effectiveType", "effectiveMask", "effectivePlacement", "nextButtonProps", "gapOffset",
        "gapRadius", "previousButtonProps", "step", "effectiveScrollOptions", "targetPosition", "highlight", "cardPosition"};
    QJsonArray samples;
    int failures = 0;
    QJsonArray metadata;
    const QStringList modes{"same-current", "next", "same-step-list", "equal-step-list", "same-gap", "equal-gap",
        "change-gap", "same-options", "equal-options", "change-mask", "same-mask", "change-type", "same-type",
        "change-placement", "same-placement", "target-move", "target-resize", "close",
        "change-arrow", "same-arrow", "change-close", "same-close", "change-scroll", "same-scroll",
        "change-escape", "same-escape", "change-clickable", "same-clickable", "change-color", "same-color",
        "empty-steps", "three-steps", "negative-current", "outside-current", "set-current", "same-current-setter",
        "owner-resize", "owner-move"};
    for (const auto &mode : modes)
    {
        QQuickView view;
        view.setOpacity(0);
        view.setFlag(Qt::Tool);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:800;height:600;"
                          "EButton{id:target;objectName:'target';x:320;y:200;width:120;height:32;text:'Action'}"
                          "ETour{objectName:'tour';steps:[{target:target,title:'First',description:'Description'},"
                          "{title:'Second',description:'Description'}]}}", QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        auto *tour = root->findChild<QObject *>("tour");
        view.setContent(QUrl(), &component, root);
        view.resize(800, 600);
        view.show();
        evaluate(tour, "start()");
        QTest::qWait(220);
        QWidget owner;
        owner.setAttribute(Qt::WA_ShowWithoutActivating);
        owner.setWindowFlag(Qt::Tool);
        owner.setWindowFlag(Qt::WindowDoesNotAcceptFocus);
        owner.setWindowOpacity(0);
        owner.resize(800, 600);
        EUI::EButton target(&owner);
        target.setObjectName("target");
        target.setText("Action");
        target.setGeometry(320, 200, 120, 32);
        Tour native(&owner);
        const QVariantList steps{QVariantMap{{"target", QVariant::fromValue(static_cast<QObject *>(&target))},
            {"title", "First"}, {"description", "Description"}},
            QVariantMap{{"title", "Second"}, {"description", "Description"}}};
        native.setSteps(steps);
        owner.show();
        if (!native.start())
            qFatal("Native start failed");
        QTest::qWait(220);
        QList<std::shared_ptr<QSignalSpy>> spies, nativeSpies;
        QJsonObject before, nativeBefore;
        for (const auto &name : properties)
        {
            const auto index = tour->metaObject()->indexOfProperty(qPrintable(name));
            const auto property = tour->metaObject()->property(index);
            if (index < 0 || !property.hasNotifySignal())
                qFatal("Missing reference property notifier: %s", qPrintable(name));
            spies.append(std::make_shared<QSignalSpy>(tour, property.notifySignal()));
            if (!spies.last()->isValid())
                qFatal("Invalid property notifier: %s", qPrintable(name));
            before.insert(name, jsonValue(tour->property(qPrintable(name))));
            const int nativeIndex = native.metaObject()->indexOfProperty(qPrintable(name));
            const auto nativeProperty = native.metaObject()->property(nativeIndex);
            if (nativeIndex < 0 || !nativeProperty.hasNotifySignal() ||
                nativeProperty.notifySignal().name() != name.toLatin1() + "Changed")
                qFatal("Missing native property notifier: %s", qPrintable(name));
            nativeSpies.append(std::make_shared<QSignalSpy>(&native, nativeProperty.notifySignal()));
            if (!nativeSpies.last()->isValid())
                qFatal("Invalid native notifier: %s", qPrintable(name));
            nativeBefore.insert(name, jsonValue(native.property(qPrintable(name))));
            if (mode == modes.first())
                metadata.append(QJsonObject{{"property", name}, {"type", property.typeName()},
                    {"writable", property.isWritable()}, {"hasNotify", property.hasNotifySignal()},
                    {"signal", QString::fromLatin1(property.notifySignal().methodSignature())}});
        }
        QVariant result;
        if (mode == "same-current") result = evaluate(tour, "goTo(0)");
        if (mode == "next") result = evaluate(tour, "next()");
        if (mode == "same-step-list") evaluate(tour, "steps=steps");
        if (mode == "equal-step-list") evaluate(tour, "steps=[Object.assign({},steps[0]),Object.assign({},steps[1])]");
        if (mode == "same-gap") evaluate(tour, "gap=gap");
        if (mode == "equal-gap") evaluate(tour, "gap=({offset:6,radius:4})");
        if (mode == "change-gap") evaluate(tour, "gap=({offset:9,radius:7})");
        if (mode == "same-options") evaluate(tour, "scrollIntoViewOptions=scrollIntoViewOptions");
        if (mode == "equal-options") evaluate(tour, "scrollIntoViewOptions=({block:'center',inline:'nearest'})");
        if (mode == "change-mask") tour->setProperty("mask", false);
        if (mode == "same-mask") tour->setProperty("mask", true);
        if (mode == "change-type") tour->setProperty("type", "primary");
        if (mode == "same-type") tour->setProperty("type", "default");
        if (mode == "change-placement") tour->setProperty("placement", "top-start");
        if (mode == "same-placement") tour->setProperty("placement", "bottom");
        if (mode == "target-move") root->findChild<QQuickItem *>("target")->setPosition(QPointF(350,230));
        if (mode == "target-resize") root->findChild<QQuickItem *>("target")->setSize(QSizeF(181,45));
        if (mode == "close") evaluate(tour, "close()");
        if (mode == "same-current") native.goTo(0);
        if (mode == "next") native.next();
        if (mode == "same-step-list" || mode == "equal-step-list") native.setSteps(steps);
        if (mode == "same-gap") native.setGap(native.gap());
        if (mode == "equal-gap") native.setGap({{"offset", 6}, {"radius", 4}});
        if (mode == "change-gap") native.setGap({{"offset", 9}, {"radius", 7}});
        if (mode == "same-options") native.setScrollIntoViewOptions(native.scrollIntoViewOptions());
        if (mode == "equal-options") native.setScrollIntoViewOptions({{"block", "center"}, {"inline", "nearest"}});
        if (mode == "change-mask") native.setMask(false);
        if (mode == "same-mask") native.setMask(true);
        if (mode == "change-type") native.setType("primary");
        if (mode == "same-type") native.setType("default");
        if (mode == "change-placement") native.setPlacement("top-start");
        if (mode == "same-placement") native.setPlacement("bottom");
        if (mode == "target-move") target.move(350, 230);
        if (mode == "target-resize") target.resize(181, 45);
        if (mode == "close") native.close();
        if (mode == "change-arrow") { tour->setProperty("showArrow", false); native.setShowArrow(false); }
        if (mode == "same-arrow") { tour->setProperty("showArrow", true); native.setShowArrow(true); }
        if (mode == "change-close") { tour->setProperty("showClose", false); native.setShowClose(false); }
        if (mode == "same-close") { tour->setProperty("showClose", true); native.setShowClose(true); }
        if (mode == "change-scroll") { tour->setProperty("scrollIntoView", false); native.setScrollIntoView(false); }
        if (mode == "same-scroll") { tour->setProperty("scrollIntoView", true); native.setScrollIntoView(true); }
        if (mode == "change-escape") { tour->setProperty("closeOnPressEscape", false); native.setCloseOnPressEscape(false); }
        if (mode == "same-escape") { tour->setProperty("closeOnPressEscape", true); native.setCloseOnPressEscape(true); }
        if (mode == "change-clickable") { tour->setProperty("targetAreaClickable", true); native.setTargetAreaClickable(true); }
        if (mode == "same-clickable") { tour->setProperty("targetAreaClickable", false); native.setTargetAreaClickable(false); }
        if (mode == "change-color") { const QColor color(12,34,56,78); tour->setProperty("maskColor", color); native.setMaskColor(color); }
        if (mode == "same-color") { const QColor color(0,0,0,128); tour->setProperty("maskColor", color); native.setMaskColor(color); }
        if (mode == "empty-steps") { evaluate(tour, "steps=[]"); native.setSteps({}); }
        if (mode == "three-steps") { evaluate(tour, "steps=steps.concat([{title:'Third'}])"); auto list=steps; list.append(QVariantMap{{"title","Third"}}); native.setSteps(list); }
        if (mode == "negative-current") { tour->setProperty("currentStep", -1); native.setCurrentStep(-1); }
        if (mode == "outside-current") { tour->setProperty("currentStep", 3); native.setCurrentStep(3); }
        if (mode == "set-current") { tour->setProperty("currentStep", 1); native.setCurrentStep(1); }
        if (mode == "same-current-setter") { tour->setProperty("currentStep", 0); native.setCurrentStep(0); }
        if (mode == "owner-resize") { root->setProperty("width", 690); root->setProperty("height",470); owner.resize(690,470); }
        if (mode == "owner-move") { view.setPosition(32,64); owner.move(32,64); }
        QJsonObject immediateCounts, immediate, nativeImmediateCounts, nativeImmediate;
        for (int index=0;index<properties.size();++index)
        {
            immediateCounts.insert(properties[index], spies[index]->count());
            immediate.insert(properties[index], jsonValue(tour->property(qPrintable(properties[index]))));
            nativeImmediateCounts.insert(properties[index], nativeSpies[index]->count());
            nativeImmediate.insert(properties[index], jsonValue(native.property(qPrintable(properties[index]))));
        }
        QTest::qWait(120);
        QJsonObject settledCounts, after, nativeSettledCounts, nativeAfter;
        for (int index=0;index<properties.size();++index)
        {
            settledCounts.insert(properties[index], spies[index]->count());
            after.insert(properties[index], jsonValue(tour->property(qPrintable(properties[index]))));
            nativeSettledCounts.insert(properties[index], nativeSpies[index]->count());
            nativeAfter.insert(properties[index], jsonValue(native.property(qPrintable(properties[index]))));
        }
        const bool countsMatched = immediateCounts == nativeImmediateCounts && settledCounts == nativeSettledCounts;
        const bool valuesMatched = before == nativeBefore && immediate == nativeImmediate && after == nativeAfter;
#ifdef EUI_TOUR_NOTIFY_CANDIDATE
        const bool deliveryMatched = countsMatched;
#else
        auto expectedImmediate = immediateCounts;
        if (mode == "target-move" || mode == "target-resize")
        {
            // A slot may delete the moving widget. Its position is readable immediately and notified after dispatch.
            expectedImmediate["highlight"]      = 0;
            expectedImmediate["cardPosition"]   = 0;
            expectedImmediate["targetPosition"] = 0;
        }
        const bool deliveryMatched = expectedImmediate == nativeImmediateCounts && settledCounts == nativeSettledCounts;
#endif
        const bool matched = deliveryMatched && valuesMatched;
        failures += !matched;
        samples.append(QJsonObject{{"case", mode},
                                   {"matched", matched},
                                   {"countsMatched", countsMatched},
                                   {"valuesMatched", valuesMatched},
                                   {"deliveryMatched", deliveryMatched},
                                   {"before", before},
                                   {"nativeBefore", nativeBefore},
                                   {"immediate", immediate},
                                   {"nativeImmediate", nativeImmediate},
                                   {"after", after},
                                   {"nativeAfter", nativeAfter},
                                   {"immediateNotify", immediateCounts},
                                   {"nativeImmediateNotify", nativeImmediateCounts},
                                   {"settledNotify", settledCounts},
                                   {"nativeSettledNotify", nativeSettledCounts},
                                   {"result", jsonValue(result)}});
    }
    QFile report(QString::fromLocal8Bit(argv[2]));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write notify report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()}, {"total", samples.size()}, {"metadata", metadata},
                                          {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
