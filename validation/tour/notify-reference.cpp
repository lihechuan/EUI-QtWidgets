#include <QDir>
#include <QFile>
#include <QTest>
#include <QJSValue>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QJsonObject>
#include <QMetaProperty>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include <QGuiApplication>

#include <memory>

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
    QGuiApplication app(argc, argv);
    if (argc < 3)
        qFatal("tour_notify_reference imports report");
    const QStringList properties{"steps", "mask", "currentStep", "showArrow", "showClose", "type", "scrollIntoView",
        "placement", "closeOnPressEscape", "targetAreaClickable", "gap", "maskColor", "scrollIntoViewOptions", "target",
        "finalStep", "stepCount", "effectiveType", "effectiveMask", "effectivePlacement", "nextButtonProps", "gapOffset",
        "gapRadius", "previousButtonProps", "step", "effectiveScrollOptions", "targetPosition", "highlight", "cardPosition"};
    QJsonArray samples;
    QJsonArray metadata;
    const QStringList modes{"same-current", "next", "same-step-list", "equal-step-list", "same-gap", "equal-gap",
        "change-gap", "same-options", "equal-options", "change-mask", "same-mask", "change-type", "same-type",
        "change-placement", "same-placement", "target-move", "target-resize", "close"};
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
        QList<std::shared_ptr<QSignalSpy>> spies;
        QJsonObject before;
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
        QJsonObject immediateCounts, immediate;
        for (int index=0;index<properties.size();++index)
        {
            immediateCounts.insert(properties[index], spies[index]->count());
            immediate.insert(properties[index], jsonValue(tour->property(qPrintable(properties[index]))));
        }
        QTest::qWait(120);
        QJsonObject settledCounts, after;
        for (int index=0;index<properties.size();++index)
        {
            settledCounts.insert(properties[index], spies[index]->count());
            after.insert(properties[index], jsonValue(tour->property(qPrintable(properties[index]))));
        }
        samples.append(QJsonObject{{"case", mode}, {"before", before}, {"immediate", immediate}, {"after", after},
            {"immediateNotify", immediateCounts}, {"settledNotify", settledCounts}, {"result", jsonValue(result)}});
    }
    QFile report(QString::fromLocal8Bit(argv[2]));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write notify report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()}, {"total", samples.size()}, {"metadata", metadata},
                                          {"samples", samples}}).toJson());
    return 0;
}
