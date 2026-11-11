#include <QDir>
#include <QFile>
#include <QTest>
#include <QLocale>
#include <QJSValue>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QMetaProperty>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "EText.h"
#include "ETour.h"
#include "EButton.h"
#include "style/ETheme.h"

namespace
{
QVariant valueOf(const QVariant &value)
{
    return value.userType() == qMetaTypeId<QJSValue>() ? value.value<QJSValue>().toVariant() : value;
}
QString json(const QVariant &value)
{
    if (!value.isValid())
        return QStringLiteral("undefined");
    if (value.userType() == QMetaType::QVariantMap)
    {
        QStringList parts;
        const auto map = value.toMap();
        for (auto it = map.cbegin(); it != map.cend(); ++it)
            parts.append(json(it.key()) + ':' + json(it.value()));
        return '{' + parts.join(',') + '}';
    }
    if (value.userType() == QMetaType::QVariantList || value.userType() == QMetaType::QStringList)
    {
        QStringList parts;
        for (const auto &entry : value.toList())
            parts.append(json(entry));
        return '[' + parts.join(',') + ']';
    }
    return QString::fromUtf8(
               QJsonDocument(QJsonObject{{"value", QJsonValue::fromVariant(value)}}).toJson(QJsonDocument::Compact))
        .mid(9)
        .chopped(1);
}
QJsonValue jsonValue(const QVariant &input)
{
    const auto value = valueOf(input);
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
    return QJsonValue::fromVariant(value);
}
QVariant evaluate(QObject *object, const QString &expression)
{
    QQmlExpression call(qmlContext(object), object, expression);
    const auto result = call.evaluate();
    if (call.hasError())
        qFatal("%s", qPrintable(call.error().toString()));
    return valueOf(result);
}
QJsonArray arguments(const QSignalSpy &spy)
{
    QJsonArray result;
    for (const auto &arguments : spy)
    {
        QJsonArray row;
        for (const auto &argument : arguments)
            row.append(QJsonValue::fromVariant(valueOf(argument)));
        result.append(row);
    }
    return result;
}
QQuickItem *findCard(QQuickItem *item)
{
    if (!item)
        return nullptr;
    if (item->property("header").isValid() && item->property("shadow").isValid())
        return item;
    for (auto *child : item->childItems())
        if (auto *found = findCard(child))
            return found;
    return nullptr;
}
QQuickItem *findVisual(QQuickItem *item, const QString &name)
{
    if (!item)
        return nullptr;
    if (item->objectName() == name)
        return item;
    for (auto *child : item->childItems())
        if (auto *found = findVisual(child, name))
            return found;
    return nullptr;
}
QJsonObject buttonState(const QQuickItem *button)
{
    if (!button)
        qFatal("Missing reference button");
    return {{"text", button->property("text").toString()},
            {"enabled", button->isEnabled()},
            {"visible", button->isVisible()},
            {"size", button->property("size").toInt()},
            {"style", button->property("styleType").toInt()}};
}
QJsonObject buttonState(const EUI::EButton *button)
{
    if (!button)
        qFatal("Missing native button");
    return {{"text", button->text()},
            {"enabled", button->isEnabled()},
            {"visible", button->isVisible()},
            {"size", int(button->controlSize())},
            {"style", int(button->styleType())}};
}
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QLocale::setDefault(QLocale(QLocale::English));
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("tour_behavior imports output");
    EUI::ETheme::instance()->apply();
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QStringList cases{"defaults",           "start-empty",    "next-empty",       "previous-empty",
                      "go-empty",           "disabled-start", "start-two",        "next-last",
                      "next-finish",        "previous-first", "go-first",         "go-last",
                      "go-negative",        "go-count",       "current-negative", "current-beyond",
                      "negative-next",      "beyond-next",    "far-beyond-next",  "negative-previous",
                      "current-last",       "steps-shrink",   "steps-clear",      "steps-clear-negative",
                      "start-again",        "disabled-next",  "disabled-go",      "type-fallback",
                      "placement-fallback", "step-null",      "step-false",       "step-zero",
                      "step-text",          "step-list",      "step-undefined"};
    const QList<QPair<QString, QVariant>> values{{"empty", QString()},
                                                 {"false", false},
                                                 {"zero", 0},
                                                 {"null", QVariant::fromValue(nullptr)},
                                                 {"undefined", QVariant()},
                                                 {"true", true},
                                                 {"one", 1},
                                                 {"false-string", "false"},
                                                 {"zero-string", "0"},
                                                 {"empty-list", QVariantList()},
                                                 {"list", QVariantList{"A", QVariant(), "B"}},
                                                 {"object", QVariantMap{{"key", "value"}}},
                                                 {"decimal", 1.23456789}};
    for (const auto &value : values)
        for (const QString prefix : {"title-",
                                     "description-",
                                     "next-text-",
                                     "next-visible-",
                                     "next-disabled-",
                                     "previous-visible-",
                                     "previous-disabled-",
                                     "props-next-",
                                     "props-previous-",
                                     "scroll-options-",
                                     "gap-offset-",
                                     "gap-radius-",
                                     "mask-",
                                     "type-",
                                     "placement-"})
            cases.append(prefix + value.first);
    for (int value : {-2, 0, 1, 2, 3, 7})
    {
        cases.append(QString("next-size-%1").arg(value));
        cases.append(QString("next-style-%1").arg(value));
    }
    QJsonArray samples;
    int failures = 0;
    for (const auto &name : cases)
    {
        if (argc > 3 && !name.contains(QString::fromLocal8Bit(argv[3])))
            continue;
        QQuickView view;
        view.setOpacity(0);
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nRectangle{width:800;height:600;"
                          "Component.onCompleted:ELocale.language='en';ETour{objectName:'tour'}}",
                          QUrl());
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
        tour.setLocale(QLocale(QLocale::English));
        owner.show();
        QTest::qWait(40);
        QVariantMap first{{"title", "First"}, {"description", "Description"}};
        bool contentCase = false;
        for (const auto &value : values)
            if (name == "title-" + value.first || name == "description-" + value.first ||
                name == "next-text-" + value.first || name == "next-visible-" + value.first ||
                name == "next-disabled-" + value.first || name == "previous-visible-" + value.first ||
                name == "previous-disabled-" + value.first)
            {
                if (name == "title-" + value.first)
                    first.insert("title", value.second);
                else if (name == "description-" + value.first)
                    first.insert("description", value.second);
                else
                {
                    const bool previous    = name.startsWith("previous-");
                    const QString property = name.startsWith("next-text-") ? "text"
                                             : name.startsWith("next-visible-") || name.startsWith("previous-visible-")
                                                 ? "visible"
                                                 : "disabled";
                    first.insert(previous ? "prevButtonProps" : "nextButtonProps",
                                 QVariantMap{{property, value.second}});
                }
                contentCase = true;
            }
        for (const auto &value : values)
        {
            if (name == "props-next-" + value.first)
                first.insert("nextButtonProps", value.second);
            if (name == "props-previous-" + value.first)
                first.insert("prevButtonProps", value.second);
            if (name == "scroll-options-" + value.first)
                first.insert("scrollIntoViewOptions", value.second);
            if (name == "mask-" + value.first)
                first.insert("mask", value.second);
            if (name == "type-" + value.first)
                first.insert("type", value.second);
            if (name == "placement-" + value.first)
                first.insert("placement", value.second);
            if (name == "gap-offset-" + value.first || name == "gap-radius-" + value.first)
            {
                const QVariantMap gap{{name.startsWith("gap-offset-") ? "offset" : "radius", value.second}};
                evaluate(reference, "gap=" + json(gap));
                tour.setGap(gap);
            }
        }
        if (name.startsWith("next-size-") || name.startsWith("next-style-"))
        {
            const bool size = name.startsWith("next-size-");
            first.insert("nextButtonProps",
                         QVariantMap{{size ? "size" : "styleType", name.mid(size ? 10 : 11).toInt()}});
            contentCase = true;
        }
        if (name == "type-fallback")
        {
            first.insert("type", "");
            reference->setProperty("type", "primary");
            tour.setType("primary");
            contentCase = true;
        }
        if (name == "placement-fallback")
        {
            first.insert("placement", "");
            reference->setProperty("placement", "top-start");
            tour.setPlacement("top-start");
        }
        auto second = first;
        second.insert("title", "Second");
        QVariant rawFirst = first;
        if (name == "step-null")
            rawFirst = QVariant::fromValue(nullptr);
        if (name == "step-undefined")
            rawFirst = QVariant();
        if (name == "step-false")
            rawFirst = false;
        if (name == "step-zero")
            rawFirst = 0;
        if (name == "step-text")
            rawFirst = "A";
        if (name == "step-list")
            rawFirst = QVariantList{"A", 2};
        const QVariantList steps{rawFirst, second};
        const bool empty = name == "defaults" || name == "start-empty" || name == "next-empty" ||
                           name == "previous-empty" || name == "go-empty";
        if (!empty)
        {
            evaluate(reference, "steps=" + json(steps));
            tour.setSteps(steps);
        }
        QSignalSpy referenceChanged(reference, SIGNAL(changed(int)));
        QSignalSpy referenceFinished(reference, SIGNAL(finished()));
        QSignalSpy nativeChanged(&tour, &EUI::ETour::changed);
        QSignalSpy nativeFinished(&tour, &EUI::ETour::finished);
        QVariant referenceResult, nativeResult;
        const auto call = [&](const QString &expression, bool result)
        {
            referenceResult = evaluate(reference, expression);
            nativeResult    = result;
        };
        const auto current = [&](int value)
        {
            reference->setProperty("currentStep", value);
            tour.setCurrentStep(value);
        };
        if (name == "disabled-start")
        {
            reference->setProperty("enabled", false);
            tour.setEnabled(false);
        }
        if (name != "defaults" && name != "next-empty" && name != "previous-empty" && name != "go-empty")
            call("start()", tour.start());
        if (name == "next-empty" || name == "next-last")
            call("next()", tour.next());
        if (name == "previous-empty" || name == "previous-first")
            call("previous()", tour.previous());
        if (name == "go-empty" || name == "go-first")
            call("goTo(0)", tour.goTo(0));
        if (name == "go-last")
            call("goTo(1)", tour.goTo(1));
        if (name == "go-negative")
            call("goTo(-1)", tour.goTo(-1));
        if (name == "go-count")
            call("goTo(2)", tour.goTo(2));
        if (name == "current-negative" || name == "negative-next" || name == "negative-previous" ||
            name == "steps-clear-negative")
            current(-1);
        if (name == "current-beyond" || name == "beyond-next")
            current(2);
        if (name == "far-beyond-next")
            current(8);
        if (name == "current-last" || name == "steps-shrink" || name == "start-again" ||
            name.startsWith("previous-visible-") || name.startsWith("previous-disabled-"))
            current(1);
        if (name == "negative-next" || name == "beyond-next" || name == "far-beyond-next")
            call("next()", tour.next());
        if (name == "negative-previous")
            call("previous()", tour.previous());
        if (name == "next-finish")
        {
            call("next()", tour.next());
            call("next()", tour.next());
        }
        if (name == "steps-shrink")
        {
            evaluate(reference, "steps=" + json(QVariantList{first}));
            tour.setSteps({first});
        }
        if (name == "steps-clear" || name == "steps-clear-negative")
        {
            evaluate(reference, "steps=[]");
            tour.setSteps({});
        }
        if (name == "start-again")
            call("start()", tour.start());
        if (name == "disabled-next" || name == "disabled-go")
        {
            reference->setProperty("enabled", false);
            tour.setEnabled(false);
            if (name == "disabled-next")
                call("next()", tour.next());
            else
                call("goTo(1)", tour.goTo(1));
        }
        QTest::qWait(40);
        QJsonObject original, native;
        for (const QString property : {"mask",
                                       "type",
                                       "gap",
                                       "showArrow",
                                       "showClose",
                                       "currentStep",
                                       "placement",
                                       "stepCount",
                                       "finalStep",
                                       "closeOnPressEscape",
                                       "scrollIntoView",
                                       "targetAreaClickable",
                                       "scrollIntoViewOptions"})
        {
            original.insert(property, QJsonValue::fromVariant(valueOf(reference->property(qPrintable(property)))));
            native.insert(property, QJsonValue::fromVariant(tour.property(qPrintable(property))));
        }
        original.insert("visible", reference->property("visible").toBool());
        native.insert("visible", tour.isVisible());
        original.insert("result", QJsonValue::fromVariant(referenceResult));
        native.insert("result", QJsonValue::fromVariant(nativeResult));
        original.insert("changed", arguments(referenceChanged));
        native.insert("changed", arguments(nativeChanged));
        original.insert("finished", referenceFinished.count());
        native.insert("finished", nativeFinished.count());
        for (const QString property : {"effectiveType",
                                       "effectiveMask",
                                       "effectivePlacement",
                                       "nextButtonProps",
                                       "previousButtonProps",
                                       "gapOffset",
                                       "gapRadius",
                                       "step",
                                       "effectiveScrollOptions",
                                       "targetPosition",
                                       "highlight",
                                       "cardPosition"})
        {
            original.insert(property, jsonValue(reference->property(qPrintable(property))));
            native.insert(property, jsonValue(tour.property(qPrintable(property))));
        }
        if (contentCase)
        {
            auto *content    = qobject_cast<QQuickItem *>(qvariant_cast<QObject *>(reference->property("contentItem")));
            auto *card       = findCard(content);
            auto *nativeCard = tour.findChild<QWidget *>("tourCard");
            if (!card || !nativeCard)
                qFatal("Missing content card");
            original.insert("title", card->property("header").toString());
            const auto labels = nativeCard->findChildren<EUI::EText *>(QString(), Qt::FindDirectChildrenOnly);
            if (labels.isEmpty())
                qFatal("Missing native title");
            native.insert("title", labels.first()->text());
            auto *column      = qobject_cast<QQuickItem *>(qvariant_cast<QObject *>(card->property("contentItem")));
            auto *description = column->childItems().at(3)->childItems().first()->childItems().first();
            original.insert("description", description->property("text").toString());
            EUI::EText *nativeDescription = labels.value(1);
            if (qobject_cast<EUI::ECard *>(nativeCard))
                nativeDescription = nativeCard->findChildren<EUI::EContainer *>(QString(), Qt::FindDirectChildrenOnly)
                                        .first()
                                        ->findChildren<EUI::EText *>(QString(), Qt::FindDirectChildrenOnly)
                                        .first();
            if (!nativeDescription)
                qFatal("Missing native description");
            native.insert("description", nativeDescription->text());
            for (const QString button : {"tourPrevious", "tourNext"})
            {
                original.insert(button, buttonState(findVisual(content, button)));
                native.insert(button, buttonState(tour.findChild<EUI::EButton *>(button)));
            }
        }
        const bool matched = original == native;
        samples.append(QJsonObject{{"case", name}, {"matched", matched}, {"reference", original}, {"widgets", native}});
        failures += !matched;
        if (name == "defaults")
            for (const QString property : {"effectiveType",
                                           "effectiveMask",
                                           "effectivePlacement",
                                           "nextButtonProps",
                                           "previousButtonProps",
                                           "gapOffset",
                                           "gapRadius",
                                           "step",
                                           "effectiveScrollOptions",
                                           "targetPosition",
                                           "highlight",
                                           "cardPosition"})
            {
                const auto referenceIndex    = reference->metaObject()->indexOfProperty(qPrintable(property));
                const auto nativeIndex       = tour.metaObject()->indexOfProperty(qPrintable(property));
                const auto referenceProperty = reference->metaObject()->property(referenceIndex);
                const auto nativeProperty    = tour.metaObject()->property(nativeIndex);
                const QJsonObject expected{{"available", referenceIndex >= 0},
                                           {"readable", referenceProperty.isReadable()},
                                           {"writable", referenceProperty.isWritable()},
                                           {"value", jsonValue(reference->property(qPrintable(property)))}};
                const QJsonObject actual{{"available", nativeIndex >= 0},
                                         {"readable", nativeProperty.isReadable()},
                                         {"writable", nativeProperty.isWritable()},
                                         {"value", jsonValue(tour.property(qPrintable(property)))}};
                const bool schemaMatched = expected == actual;
                samples.append(QJsonObject{{"case", "schema-" + property},
                                           {"matched", schemaMatched},
                                           {"reference", expected},
                                           {"widgets", actual}});
                failures += !schemaMatched;
            }
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write behavior report");
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"total", samples.size()},
                                           {"failures", failures},
                                           {"samples", samples}})
                     .toJson());
    return failures ? 1 : 0;
}
