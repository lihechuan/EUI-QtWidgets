#include <QDir>
#include <QFile>
#include <QTest>
#include <QJSValue>
#include <QJsonArray>
#include <QQmlEngine>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QMetaProperty>
#include <QQmlComponent>
#include <QQmlExpression>

#include "EButton.h"
#include "ETextButton.h"
#include "EFloatButton.h"
#include "style/ETheme.h"

QJsonValue encoded(QVariant value)
{
    if (value.userType() == qMetaTypeId<QJSValue>())
        value = value.value<QJSValue>().toVariant();
    if (!value.isValid())
        return QJsonObject{{"undefined", true}};
    if (QMetaType::typeFlags(value.userType()).testFlag(QMetaType::IsEnumeration))
        return value.toInt();
    if (value.userType() == QMetaType::QColor)
        return value.value<QColor>().name(QColor::HexArgb);
    if (value.userType() == QMetaType::Double)
    {
        const auto number = value.toDouble();
        if (!qIsFinite(number))
            return qIsNaN(number) ? QJsonValue("NaN") : number < 0 ? QJsonValue("-Infinity") : QJsonValue("Infinity");
    }
    return QJsonValue::fromVariant(value);
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", "C:/Windows/Fonts");
    qputenv("QT_FONT_DPI", "96");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    QJsonArray samples;
    int failures = 0;
    const auto append = [&](const QString &name, const QJsonValue &reference, const QJsonValue &widgets)
    {
        const bool matched = reference == widgets;
        failures += !matched;
        samples.append(QJsonObject{{"case", name}, {"matched", matched}, {"reference", reference}, {"widgets", widgets}});
    };
    for (const QString kind : {"EButton", "ETextButton", "EFloatButton"})
    {
        QQmlEngine engine;
        engine.addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(&engine);
        component.setData("import EUI 1.0\nimport QtQuick 2.15\n" + kind.toUtf8() + "{text:'Action'}", QUrl());
        QScopedPointer<QObject> reference(component.create());
        if (!reference)
            qFatal("%s", qPrintable(component.errorString()));
        QScopedPointer<EUI::EButton> widget(kind == "EButton" ? new EUI::EButton("Action")
                                           : kind == "ETextButton" ? static_cast<EUI::EButton *>(new EUI::ETextButton("Action"))
                                                                    : new EUI::EFloatButton);
        widget->setText("Action");
        const auto evaluate = [&](const QString &source)
        {
            QQmlExpression expression(qmlContext(reference.data()), reference.data(), source);
            const auto result = expression.evaluate();
            if (expression.hasError())
                qFatal("%s", qPrintable(expression.error().toString()));
            return result;
        };
        const QStringList inherited{"text", "bg", "iconSource", "link", "progress", "circle", "duration", "strokeWidth", "loading",
                                    "leftIcon", "autofocus", "loadingIconSource", "paddingSpacing", "accessibleName", "nativeType",
                                    "size", "iconSize", "color", "minHeight", "plain", "round", "dashed", "styleType", "textButton",
                                    "autoInsertSpace", "displayText", "iconComponent", "loadingComponent"};
        for (const auto &name : inherited)
        {
            const int index = widget->metaObject()->indexOfProperty(name.toUtf8());
            const auto property = index < 0 ? QMetaProperty() : widget->metaObject()->property(index);
            QVariant actual = widget->property(name.toUtf8());
            if (name == "size")
                actual = int(widget->controlSize());
            if (name == "color")
                actual = widget->color().isValid() ? widget->color() : QColor(Qt::transparent);
            if (name == "styleType")
                actual = int(widget->styleType());
            if (name == "displayText")
                actual = widget->displayText();
            QJsonObject actualValue{{"public", index >= 0}, {"value", encoded(actual)}};
            const auto expectedType = reference->metaObject()->property(reference->metaObject()->indexOfProperty(name.toUtf8())).userType();
            const auto typeGroup = [](int type)
            {
                if (type == QMetaType::Int || QMetaType::typeFlags(type).testFlag(QMetaType::IsEnumeration))
                    return QString("integer");
                if (QMetaType::typeFlags(type).testFlag(QMetaType::PointerToQObject))
                    return QString("component");
                return QString::fromLatin1(QMetaType::typeName(type) ? QMetaType::typeName(type) : "missing");
            };
            actualValue["type"] = typeGroup(property.userType());
            actualValue["notify"] = property.hasNotifySignal();
            QJsonObject referenceValue{{"public", true}, {"value", encoded(reference->property(name.toUtf8()))},
                                       {"type", typeGroup(expectedType)}, {"notify", true}};
            if (name.endsWith("Component"))
            {
                actualValue["value"] = actual.value<QObject *>() == nullptr;
                referenceValue["value"] = true;
            }
            append(kind + "/schema/" + name, referenceValue, actualValue);
        }
        if (kind == "ETextButton")
            append(kind + "/schema/isOpenBackgroundColor", QJsonObject{{"public", true}, {"value", false}},
                   QJsonObject{{"public", widget->metaObject()->indexOfProperty("isOpenBackgroundColor") >= 0},
                               {"value", widget->property("isOpenBackgroundColor").toBool()}});
        if (kind == "EFloatButton")
            for (const QString name : {"badge", "tooltip", "shape", "content"})
                append(kind + "/schema/" + name, QJsonObject{{"public", true}, {"value", encoded(reference->property(name.toUtf8()))}},
                       QJsonObject{{"public", widget->metaObject()->indexOfProperty(name.toUtf8()) >= 0},
                                   {"value", encoded(widget->property(name.toUtf8()))}});
        const auto checkProperty = [&](const QString &name, const QVariant &value, const QString &source)
        {
            reference->setProperty(name.toUtf8(), value);
            widget->setProperty(name.toUtf8(), value);
            append(kind + '/' + source, encoded(reference->property(name.toUtf8())), encoded(widget->property(name.toUtf8())));
        };
        for (int value : {-20, 0, 13, 48})
        {
            reference->setProperty("duration", value);
            widget->setDuration(value);
            append(kind + "/duration/" + QString::number(value), encoded(reference->property("duration")), widget->duration());
            reference->setProperty("strokeWidth", value);
            widget->setStrokeWidth(value);
            append(kind + "/stroke/" + QString::number(value), encoded(reference->property("strokeWidth")), widget->strokeWidth());
            reference->setProperty("iconSize", value);
            widget->setIconSize(value);
            append(kind + "/iconSize/" + QString::number(value), encoded(reference->property("iconSize")), encoded(widget->property("iconSize")));
            checkProperty("paddingSpacing", value, "padding/" + QString::number(value));
            checkProperty("minHeight", value, "height/" + QString::number(value));
        }
        for (const QString value : {"保存", "中文A", "AB", "<b>保存</b>"})
        {
            reference->setProperty("text", value);
            reference->setProperty("autoInsertSpace", true);
            widget->setText(value);
            widget->setAutoInsertSpace(true);
            append(kind + "/display/" + value, encoded(reference->property("displayText")), widget->displayText());
        }
        for (const auto value : {qreal(-1), qreal(0), qreal(.5), qreal(2), qQNaN(), qInf()})
        {
            reference->setProperty("progress", value);
            widget->setProgress(value);
            append(kind + "/progress/" + QString::number(value), encoded(reference->property("progress")), encoded(widget->progress()));
        }
        for (bool value : {true, false})
        {
            reference->setProperty("link", value);
            widget->setLink(value);
            append(kind + "/link-derived/" + QString::number(value), encoded(reference->property("textButton")), widget->textButton());
        }
        reference->setProperty("link", true);
        widget->setLink(true);
        reference->setProperty("textButton", false);
        widget->setTextButton(false);
        append(kind + "/link-explicit-text-off", encoded(reference->property("textButton")), widget->textButton());
        reference->setProperty("link", false);
        widget->setLink(false);
        reference->setProperty("textButton", true);
        widget->setTextButton(true);
        append(kind + "/text-on-without-link", encoded(reference->property("textButton")), widget->textButton());
        if (auto *floating = qobject_cast<EUI::EFloatButton *>(widget.data()))
            for (const QString shape : {"square", "circle", "invalid", ""})
            {
                reference->setProperty("shape", shape);
                floating->setShape(shape);
                append(kind + "/shape/" + shape, encoded(reference->property("shape")), floating->shape());
            }
    }
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write report");
    report.write(QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return int(failures != 0);
}
