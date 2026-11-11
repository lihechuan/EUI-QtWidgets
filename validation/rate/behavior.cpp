#include <QDir>
#include <QFile>
#include <QTest>
#include <cmath>
#include <limits>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "ERate.h"
#include "style/ETheme.h"

struct Step
{
    QString name;
    QVariant value;
    QString method;
};
struct Scenario
{
    QString name;
    QList<Step> steps;
};

QString colorName(const QColor &color)
{
    return color.name(color.alpha() == 255 ? QColor::HexRgb : QColor::HexArgb);
}

QJsonValue number(qreal value)
{
    return std::isfinite(value) ? QJsonValue(value)
                                : QJsonValue(std::isnan(value) ? "NaN"
                                             : value > 0       ? "Infinity"
                                                               : "-Infinity");
}

QJsonObject snapshot(const EUI::ERate &rate)
{
    return {{"value", rate.value()},
            {"maximum", rate.maximum()},
            {"currentScore", number(rate.currentScore())},
            {"hoverValue", number(rate.hoverValue())},
            {"spacing", rate.spacing()},
            {"size", int(rate.controlSize())},
            {"validateEvent", rate.validateEvent()},
            {"currentColor", colorName(rate.currentColor())},
            {"currentIcon", rate.currentIcon()},
            {"readOnly", rate.readOnly()},
            {"allowHalf", rate.allowHalf()},
            {"clearable", rate.clearable()},
            {"showText", rate.showText()},
            {"showScore", rate.showScore()},
            {"enabled", rate.isEnabled()},
            {"implicitWidth", rate.sizeHint().width()},
            {"implicitHeight", rate.sizeHint().height()}};
}

void apply(EUI::ERate &rate, const Step &step, qreal &low, qreal &high)
{
    const auto &name  = step.name;
    const auto &value = step.value;
    if (name == "value")
        rate.setValue(value.toDouble());
    else if (name == "hoverValue")
        rate.setHoverValue(value.toDouble());
    else if (name == "validateEvent")
        rate.setValidateEvent(value.toBool());
    else if (name == "max")
        rate.setMaximum(value.toInt());
    else if (name == "size")
        rate.setSize(EUI::ESize(value.toInt()));
    else if (name == "spacing")
        rate.setSpacing(value.toDouble());
    else if (name == "readOnly")
        rate.setReadOnly(value.toBool());
    else if (name == "allowHalf")
        rate.setAllowHalf(value.toBool());
    else if (name == "clearable")
        rate.setClearable(value.toBool());
    else if (name == "showText")
        rate.setShowText(value.toBool());
    else if (name == "showScore")
        rate.setShowScore(value.toBool());
    else if (name == "enabled")
        rate.setEnabled(value.toBool());
    else if (name == "texts")
        rate.setTexts(value.toStringList());
    else if (name == "colors")
        rate.setColorSettings(value);
    else if (name == "icons")
        rate.setIconSettings(value);
    else if (name == "scoreTemplate")
        rate.setScoreTemplate(value.toString());
    else if (name == "activeColor")
        rate.setActiveColor(value.value<QColor>());
    else if (name == "lowThreshold" || name == "highThreshold")
    {
        (name == "lowThreshold" ? low : high) = value.toDouble();
        rate.setThresholds(low, high);
    }
    else
        qFatal("Unmapped rate property %s", qPrintable(name));
}

QJsonValue expression(QObject *root, const char *method)
{
    QVariant result;
    if (!QMetaObject::invokeMethod(root, method, Q_RETURN_ARG(QVariant, result)))
        qFatal("Cannot invoke rate fixture %s", method);
    return QJsonDocument::fromJson(result.toString().toUtf8()).object();
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    qputenv("QV4_FORCE_INTERPRETER", "1");
    qputenv("QT_FORCE_STDERR_LOGGING", "1");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("rate_behavior imports output [filter]");
    EUI::ETheme::instance()->apply();
    EUI::ETheme::instance()->setDark(false);
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    const QVariantList colors{QString("red"), QString("green"), QString("blue")};
    const QVariantList icons{10, 20, 30};
    const QVariantMap thresholds{
        {"2", QVariantMap{{"value", "red"}, {"excluded", true}}}, {"4", "green"}, {"5", "blue"}};
    const QList<Scenario> scenarios{
        {"defaults", {}},
        {"value", {{"value", 2.5, {}}}},
        {"value-repeat", {{"value", 2., {}}, {"value", 2., {}}}},
        {"value-below", {{"value", -1., {}}}},
        {"value-above", {{"value", 8., {}}}},
        {"value-nan", {{"value", 2., {}}, {"value", std::numeric_limits<double>::quiet_NaN(), {}}}},
        {"value-infinity", {{"value", 2., {}}, {"value", std::numeric_limits<double>::infinity(), {}}}},
        {"maximum-zero", {{"value", 3., {}}, {"max", 0, {}}}},
        {"maximum-negative", {{"max", -2, {}}}},
        {"maximum-int-min", {{"max", std::numeric_limits<int>::min(), {}}}},
        {"maximum-shrink", {{"value", 4., {}}, {"max", 2, {}}}},
        {"maximum-expand-hover", {{"", 1.5, "setCurrentValue"}, {"max", 8, {}}}},
        {"maximum-repeat-hover", {{"", 1.5, "setCurrentValue"}, {"max", 5, {}}}},
        {"hover", {{"", 2.5, "setCurrentValue"}}},
        {"hover-raw-below", {{"hoverValue", -2., {}}}},
        {"hover-raw-above", {{"hoverValue", 8., {}}}},
        {"hover-raw-nan", {{"hoverValue", std::numeric_limits<double>::quiet_NaN(), {}}}},
        {"hover-raw-infinity", {{"hoverValue", std::numeric_limits<double>::infinity(), {}}}},
        {"hover-raw-while-disabled", {{"enabled", false, {}}, {"hoverValue", 3., {}}}},
        {"hover-raw-while-readonly", {{"readOnly", true, {}}, {"hoverValue", 3., {}}}},
        {"method-hover-negative-max", {{"max", -2, {}}, {"", 3., "setCurrentValue"}}},
        {"method-rate-negative-max", {{"max", -2, {}}, {"", 3., "setRating"}}},
        {"score-tiny", {{"value", 0.0000001, {}}, {"showScore", true, {}}}},
        {"score-small-fixed", {{"value", 0.000001, {}}, {"showScore", true, {}}}},
        {"score-no-placeholder", {{"scoreTemplate", "Score", {}}, {"showScore", true, {}}}},
        {"validate-event", {{"validateEvent", false, {}}}},

        {"hover-reset", {{"", 2.5, "setCurrentValue"}, {"", {}, "resetCurrentValue"}}},
        {"hover-below", {{"", -1., "setCurrentValue"}}},
        {"hover-above", {{"", 8., "setCurrentValue"}}},
        {"hover-nan", {{"", 2., "setCurrentValue"}, {"", std::numeric_limits<double>::quiet_NaN(), "setCurrentValue"}}},
        {"value-during-hover", {{"", 2., "setCurrentValue"}, {"value", 4., {}}}},
        {"readonly-hover", {{"", 2., "setCurrentValue"}, {"readOnly", true, {}}}},
        {"readonly-repeat-hover", {{"", 2., "setCurrentValue"}, {"readOnly", false, {}}}},
        {"readonly-rate", {{"readOnly", true, {}}, {"", 3., "setRating"}}},
        {"disabled-hover", {{"", 2., "setCurrentValue"}, {"enabled", false, {}}}},
        {"disabled-rate", {{"enabled", false, {}}, {"", 3., "setRating"}}},
        {"rate", {{"", 2.5, "setRating"}}},
        {"rate-repeat", {{"value", 2.5, {}}, {"", 2.5, "setRating"}}},
        {"rate-clear", {{"value", 2.5, {}}, {"clearable", true, {}}, {"", 2.5, "setRating"}}},
        {"rate-below", {{"", -1., "setRating"}}},
        {"rate-above", {{"", 9., "setRating"}}},
        {"rate-nan", {{"", std::numeric_limits<double>::quiet_NaN(), "setRating"}}},
        {"spacing-zero", {{"spacing", 0, {}}}},
        {"spacing-negative", {{"spacing", -2, {}}}},
        {"spacing-fractional", {{"spacing", 2.5, {}}}},
        {"spacing-overlap", {{"spacing", -30., {}}}},
        {"size-small", {{"size", 0, {}}}},
        {"size-large", {{"size", 2, {}}}},
        {"score", {{"value", 2.5, {}}, {"showScore", true, {}}}},
        {"score-precision", {{"value", 2.123456789, {}}, {"showScore", true, {}}}},
        {"score-template", {{"value", 2.5, {}}, {"scoreTemplate", "{value}/{value}", {}}, {"showScore", true, {}}}},
        {"text",
         {{"texts", QStringList{"Bad", "Fair", "Good", "Very good", "Excellent"}, {}},
          {"value", 3., {}},
          {"showText", true, {}}}},
        {"score-priority", {{"texts", QStringList{"Text"}, {}}, {"showText", true, {}}, {"showScore", true, {}}}},
        {"colors-low", {{"colors", colors, {}}, {"value", 2., {}}}},
        {"colors-middle", {{"colors", colors, {}}, {"value", 3., {}}}},
        {"colors-high", {{"colors", colors, {}}, {"value", 4., {}}}},
        {"colors-hover", {{"colors", colors, {}}, {"", 4., "setCurrentValue"}}},
        {"colors-thresholds",
         {{"colors", colors, {}}, {"lowThreshold", 1., {}}, {"highThreshold", 3., {}}, {"value", 3., {}}}},
        {"color-map-below", {{"colors", thresholds, {}}, {"value", 1.5, {}}}},
        {"color-map-excluded", {{"colors", thresholds, {}}, {"value", 2., {}}}},
        {"color-map-fallback", {{"colors", QVariantMap{{"2", "red"}}, {}}, {"value", 5., {}}}},
        {"icons-low", {{"icons", icons, {}}, {"value", 1., {}}}},
        {"icons-high", {{"icons", icons, {}}, {"value", 4., {}}}},
        {"icons-map", {{"icons", QVariantMap{{"2", 12}, {"5", 15}}, {}}, {"value", 3., {}}}},
        {"icons-raw-infinity",
         {{"icons", QVariantList{10, 20}, {}}, {"hoverValue", std::numeric_limits<double>::infinity(), {}}}}};
    QJsonArray samples;
    int failures = 0;
    for (const auto &scenario : scenarios)
    {
        if (argc > 3 && !scenario.name.contains(QString::fromLocal8Bit(argv[3])))
            continue;
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData(R"QML(import EUI 1.0
import QtQuick 2.15
Item {
    id: scene
    property var events: []
    width: 400
    height: 120
    function apply(name, value) { rate[name] = value }
    function call(name, value) { return rate[name](value) }
    function snapshot() {
        return JSON.stringify({value: rate.value, maximum: rate.max,
            currentScore: isFinite(rate.currentScore) ? rate.currentScore : String(rate.currentScore),
            hoverValue: isFinite(rate.hoverValue) ? rate.hoverValue : String(rate.hoverValue),
            spacing: rate.spacing, size: rate.size, validateEvent: rate.validateEvent,
            currentColor: String(rate.currentColor), currentIcon: rate.currentIcon,
            readOnly: rate.readOnly, allowHalf: rate.allowHalf, clearable: rate.clearable,
            showText: rate.showText, showScore: rate.showScore, enabled: rate.enabled,
            implicitWidth: Math.ceil(rate.implicitWidth), implicitHeight: Math.ceil(rate.implicitHeight)})
    }
    function notifications() { return JSON.stringify({events: events}) }
    ERate {
        id: rate
        objectName: "rate"
        onValueChanged: scene.events.push(["value", value])
        onRated: function(nextValue) { scene.events.push(["rated", nextValue]) }
    }
})QML",
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(400, 120);
        EUI::ERate rate;
        QJsonArray events, originalReturns, nativeReturns;
        QObject::connect(&rate, &EUI::ERate::valueChanged, [&] { events.append(QJsonArray{"value", rate.value()}); });
        QObject::connect(&rate, &EUI::ERate::rated, [&] { events.append(QJsonArray{"rated", rate.value()}); });
        qreal low = 2, high = 4;
        for (const auto &step : scenario.steps)
        {
            QVariant expected, actual;
            const auto name = step.method.isEmpty() ? step.name : step.method;
            if (!QMetaObject::invokeMethod(root,
                                           step.method.isEmpty() ? "apply" : "call",
                                           Q_RETURN_ARG(QVariant, expected),
                                           Q_ARG(QVariant, QVariant(name)),
                                           Q_ARG(QVariant, step.value)))
                qFatal("Cannot apply rate step");
            if (step.method.isEmpty())
                apply(rate, step, low, high);
            else if (step.method == "setCurrentValue")
                actual = rate.setCurrentValue(step.value.toDouble());
            else if (step.method == "setRating")
                actual = rate.setRating(step.value.toDouble());
            else
                rate.resetCurrentValue();
            originalReturns.append(QJsonValue::fromVariant(expected));
            nativeReturns.append(QJsonValue::fromVariant(actual));
        }
        const auto *reference = root->findChild<QQuickItem *>("rate");
        auto *content         = reference->property("contentItem").value<QQuickItem *>();
        if (!content || !QMetaObject::invokeMethod(content, "forceLayout"))
            qFatal("Cannot lay out rate reference content");
        const auto original        = expression(root, "snapshot").toObject();
        const auto native          = snapshot(rate);
        const auto referenceEvents = expression(root, "notifications").toObject().value("events").toArray();
        const bool stateMatched    = original == native;
        const bool eventsMatched   = referenceEvents == events;
        const bool matched         = stateMatched && eventsMatched && originalReturns == nativeReturns;
        failures += !matched;
        samples.append(QJsonObject{{"case", scenario.name},
                                   {"matched", matched},
                                   {"stateMatched", stateMatched},
                                   {"eventsMatched", eventsMatched},
                                   {"reference", original},
                                   {"widgets", native},
                                   {"referenceEvents", referenceEvents},
                                   {"widgetsEvents", events},
                                   {"referenceReturns", originalReturns},
                                   {"widgetsReturns", nativeReturns}});
    }
    EUI::ERate rate;
    auto schema = QJsonArray();
    for (const auto name : {"max",
                            "size",
                            "value",
                            "icons",
                            "colors",
                            "texts",
                            "hoverValue",
                            "lowThreshold",
                            "highThreshold",
                            "readOnly",
                            "showText",
                            "allowHalf",
                            "clearable",
                            "showScore",
                            "validateEvent",
                            "voidIcon",
                            "disabledVoidIcon",
                            "halfIcon",
                            "scoreTemplate",
                            "textColor",
                            "voidColor",
                            "activeColor",
                            "disabledVoidColor",
                            "currentScore",
                            "currentColor",
                            "currentIcon",
                            "spacing"})
    {
        const int index    = rate.metaObject()->indexOfProperty(name);
        const bool matched = index >= 0 && (QString(name) != "size" || rate.property(name).canConvert<int>());
        schema.append(QJsonObject{{"property", name}, {"matched", matched}});
        failures += !matched;
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write rate behavior report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"total", samples.size() + schema.size()},
                                           {"failures", failures},
                                           {"samples", samples},
                                           {"schema", schema}})
                     .toJson());
    return failures ? 1 : 0;
}
