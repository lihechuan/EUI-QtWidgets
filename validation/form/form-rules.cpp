#include <QDir>
#include <QFile>
#include <QTest>
#include <QVariant>
#include <QJsonArray>
#include <QQmlEngine>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>
#include "EForm.h"
#include "EFormItem.h"

class FormValue : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QVariant modelValue READ modelValue WRITE setModelValue NOTIFY valueChanged)

public:
    explicit FormValue(QWidget *parent);

    QVariant modelValue() const;
    void setModelValue(const QVariant &value);

signals:
    void valueChanged();

private:
    QVariant m_value;
};
FormValue::FormValue(QWidget *parent) : QWidget(parent)
{
}
QVariant FormValue::modelValue() const
{
    return m_value;
}
void FormValue::setModelValue(const QVariant &value)
{
    if (m_value == value)
        return;
    m_value = value;
    emit valueChanged();
}

QString json(const QVariant &value)
{
    const auto array = QJsonDocument(QJsonArray{QJsonValue::fromVariant(value)}).toJson(QJsonDocument::Compact);
    return QString::fromUtf8(array.mid(1, array.size() - 2));
}
QVariant evaluate(QObject *root, const QString &script)
{
    QQmlExpression expression(qmlContext(root), root, script);
    const auto value = expression.evaluate();
    if (expression.hasError())
        qFatal("%s", qPrintable(expression.error().toString()));
    return value;
}
QJsonObject snapshot(QObject *root, bool valid)
{
    const auto bytes =
        evaluate(root, "JSON.stringify({state:validationState,message:validationMessage})").toString().toUtf8();
    auto result = QJsonDocument::fromJson(bytes).object();
    result.insert("valid", valid);
    return result;
}
QJsonObject snapshot(const EUI::EFormItem &item, bool valid)
{
    return {{"valid", valid}, {"state", item.validationState()}, {"message", item.message()}};
}

int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("form_rule_parity imports output");
    QQmlEngine engine;
    engine.addImportPath(QString::fromLocal8Bit(argv[1]));
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray cases;
    const auto add = [&](const QString &name, const QVariant &value, const QVariantMap &options)
    {
        auto rule = options;
        rule.insert("message", "rule");
        cases.append(QJsonObject{{"case", name},
                                 {"value", QJsonValue::fromVariant(value)},
                                 {"rules", QJsonArray{QJsonObject::fromVariantMap(rule)}}});
    };
    const QVariantList values{QVariant(),
                              QString(),
                              QString("  "),
                              false,
                              QVariantList(),
                              0,
                              QVariantMap(),
                              "abc",
                              3.5,
                              QVariantList{1, 2, 3},
                              QVariantMap{{"name", "EUI"}}};
    for (int index = 0; index < values.size(); ++index)
    {
        add(QString("required-%1").arg(index), values[index], {{"required", true}});
        add(QString("optional-%1").arg(index), values[index], {{"type", "number"}});
    }
    for (const QString type : {"string", "number", "float", "integer", "boolean", "array", "object", "email", "url"})
        for (int index = 0; index < values.size(); ++index)
            add(QString("type-%1-%2").arg(type).arg(index), values[index], {{"type", type}});
    for (const QString constraint : {"len", "min", "max"})
        for (const QVariant value : {QVariant("ab"),
                                     QVariant("abc"),
                                     QVariant("abcd"),
                                     QVariant(2),
                                     QVariant(3),
                                     QVariant(4),
                                     QVariant(QVariantList{1, 2}),
                                     QVariant(QVariantList{1, 2, 3})})
            add(QString("%1-%2").arg(constraint, json(value)), value, {{constraint, 3}});
    add("whitespace", "   ", {{"whitespace", true}});
    add("email-valid", "name@example.com", {{"type", "email"}});
    add("url-valid", "https://example.com/path", {{"type", "url"}});
    add("pattern-match", "EUI123", {{"pattern", "^[A-Z]+[0-9]+$"}});
    add("pattern-mismatch", "eui", {{"pattern", "^[A-Z]+[0-9]+$"}});
    add("pattern-invalid", "eui", {{"pattern", "["}});
    add("enum-allowed", 2, {{"enum", QVariantList{1, 2, 3}}});
    add("enum-disallowed", 4, {{"enum", QVariantList{1, 2, 3}}});
    add("enum-array", QVariantList{1, 2}, {{"enum", QVariantList{QVariantList{1, 2}, QVariantList{3}}}});
    add("oneOf-allowed", "b", {{"oneOf", QStringList{"a", "b"}}});
    for (const QVariant value : {QVariant(1), QVariant("1"), QVariant(true), QVariant(1.), QVariant("2"), QVariant(2)})
        for (const QVariantList allowed : {QVariantList{1}, QVariantList{true}, QVariantList{QString("1")}})
            add(QString("enum-strict-%1-type%2-%3").arg(json(value)).arg(value.userType()).arg(json(allowed)),
                value,
                {{"enum", allowed}});
    add("enum-object", QVariantMap{{"a", 1}}, {{"enum", QVariantList{QVariantMap{{"a", 1}}}}});
    QJsonArray samples;
    int failures = 0;
    for (const auto &raw : cases)
    {
        const auto test = raw.toObject();
        QQmlComponent component(&engine);
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nEFormItem{"
                          "Item{objectName:'field';property var modelValue:null;property bool validateEvent:false}}",
                          QUrl());
        QScopedPointer<QObject> reference(component.create());
        if (!reference)
            qFatal("%s", qPrintable(component.errorString()));
        QCoreApplication::processEvents();
        evaluate(reference.data(), "field.modelValue=" + json(test["value"].toVariant()));
        evaluate(reference.data(), "rules=" + json(test["rules"].toVariant()));
        EUI::EFormItem item;
        FormValue field(&item);
        field.setProperty("validateEvent", false);
        field.setModelValue(test["value"].toVariant());
        item.setField("amount", "", &field);
        item.setRules(test["rules"].toVariant().toList());
        const auto expected = snapshot(reference.data(), evaluate(reference.data(), "validate('submit')").toBool());
        const auto actual   = snapshot(item, item.validate());
        const bool contentExtension = test["case"] == "enum-array" || test["case"] == "enum-object";
        const bool extensionMatched =
            !contentExtension || actual == QJsonObject{{"valid", true}, {"state", 0}, {"message", ""}};
        const bool matched = expected == actual;
        failures += !matched;
        samples.append(QJsonObject{{"case", test["case"]},
                                   {"matched", matched},
                                   {"reference", expected},
                                   {"widgets", actual},
                                   {"contentExtension", contentExtension},
                                   {"extensionMatched", extensionMatched}});
    }
    for (const QString mode : {"success",
                               "failure",
                               "false",
                               "duplicate",
                               "clear",
                               "reset",
                               "change",
                               "second-run",
                               "success-state",
                               "invalid-state",
                               "submit-after-disabled"})
    {
        QQmlComponent component(&engine);
        component.setData(
            "import EUI 1.0\nimport QtQuick 2.15\nEFormItem{property var replies:[];property var trace:[];"
            "rules:[{message:'rule',validator:function(rule,value,done){replies.push(done)}}];"
            "Item{property var modelValue:'seed';property bool validateEvent:true}}",
            QUrl());
        QScopedPointer<QObject> reference(component.create());
        if (!reference)
            qFatal("%s", qPrintable(component.errorString()));
        QCoreApplication::processEvents();
        EUI::EFormItem item;
        FormValue field(&item);
        field.setModelValue("seed");
        item.setField("amount", "", &field);
        QList<std::function<void(const QVariant &)>> replies;
        QJsonArray trace;
        item.setValidationRules(
            {{{{"message", "rule"}}, {}, [&](const QVariant &, std::function<void(const QVariant &)> done) {
                  replies.append(std::move(done));
              }}});
        const auto start = [&]
        {
            evaluate(reference.data(),
                     "validate('submit',function(valid,message,field,cancelled){trace.push([valid,message,Boolean("
                     "cancelled)])})");
            item.validateAsync(
                [&](bool valid, const QString &message, bool cancelled) {
                    trace.append(QJsonArray{valid, message, cancelled});
                },
                "submit");
        };
        start();
        if (mode == "clear")
        {
            evaluate(reference.data(), "clearValidate()");
            item.clearValidation();
        }
        else if (mode == "reset")
        {
            evaluate(reference.data(), "resetField()");
            item.reset();
        }
        else if (mode == "change")
        {
            evaluate(reference.data(), "field.modelValue='next'");
            field.setModelValue("next");
            QCoreApplication::processEvents();
            QCoreApplication::processEvents();
        }
        else if (mode == "second-run")
            start();
        else if (mode == "submit-after-disabled")
        {
            evaluate(reference.data(), "field.validateEvent=false");
            field.setProperty("validateEvent", false);
        }
        QVariant answer = true;
        if (mode == "failure")
            answer = "bad";
        else if (mode == "false")
            answer = false;
        else if (mode == "success-state" || mode == "invalid-state")
            answer = QVariantMap{{"valid", mode == "success-state"}, {"state", 2}, {"message", "warning"}};
        evaluate(reference.data(), "replies[0](" + json(answer) + ")");
        replies[0](answer);
        if (mode == "duplicate")
        {
            evaluate(reference.data(), "replies[0](false)");
            replies[0](false);
        }
        if (mode == "change" || mode == "second-run")
        {
            evaluate(reference.data(), "replies[1](true)");
            if (replies.size() < 2)
                qFatal("Missing second native validator reply");
            replies[1](true);
        }
        const auto quick =
            QJsonDocument::fromJson(evaluate(reference.data(),
                                             "JSON.stringify({state:validationState,message:validationMessage,"
                                             "validating:validating,trace:trace,replies:replies.length})")
                                        .toString()
                                        .toUtf8())
                .object();
        const QJsonObject widgets{{"state", item.validationState()},
                                  {"message", item.message()},
                                  {"validating", item.validating()},
                                  {"trace", trace},
                                  {"replies", replies.size()}};
        const bool matched = quick == widgets;
        failures += !matched;
        samples.append(
            QJsonObject{{"case", "async-" + mode}, {"matched", matched}, {"reference", quick}, {"widgets", widgets}});
    }
    for (const QString mode :
         {"literal", "nested", "array", "precedence", "model-update", "field-update", "clear", "reset"})
    {
        QQmlComponent component(&engine);
        component.setData(
            "import EUI 1.0\nimport QtQuick 2.15\nEForm{property alias item:fieldItem;property alias input:fieldInput;"
            "validateOnRuleChange:false;EFormItem{id:fieldItem;prop:'user.name';"
            "Item{id:fieldInput;property var modelValue:'seed';property bool validateEvent:false}}}",
            QUrl());
        QScopedPointer<QObject> reference(component.create());
        if (!reference)
            qFatal("%s", qPrintable(component.errorString()));
        QCoreApplication::processEvents();
        QCoreApplication::processEvents();
        EUI::EForm form;
        form.setValidateOnRuleChange(false);
        auto *item  = new EUI::EFormItem(&form);
        auto *field = new FormValue(item);
        field->setModelValue("seed");
        field->setProperty("validateEvent", false);
        const QString key = mode == "literal" ? "name" : mode == "array" ? "users.0.name" : "user.name";
        evaluate(reference.data(), "item.prop=" + json(key));
        item->setField(key, "", field);
        form.addField(item);
        QVariantMap model;
        if (mode == "literal")
            model.insert("name", "Alice");
        else if (mode == "array")
            model.insert("users", QVariantList{QVariantMap{{"name", "Alice"}}});
        else
            model.insert("user", QVariantMap{{"name", "Alice"}});
        if (mode == "precedence")
            model.insert("user.name", "Literal");
        evaluate(reference.data(), "model=" + json(model));
        form.setModel(model);
        QCoreApplication::processEvents();
        QCoreApplication::processEvents();
        if (mode == "model-update")
        {
            evaluate(reference.data(), "setModelValue('user.name','Bob')");
            form.setModelValue("user.name", "Bob");
        }
        else if (mode == "field-update" || mode == "reset")
        {
            evaluate(reference.data(), "input.modelValue='Bob'");
            field->setModelValue("Bob");
            QCoreApplication::processEvents();
            if (mode == "reset")
            {
                evaluate(reference.data(), "resetFields()");
                form.resetFields();
            }
        }
        else if (mode == "clear")
        {
            evaluate(reference.data(), "model={}");
            form.setModel({});
        }
        QCoreApplication::processEvents();
        const auto quick =
            QJsonDocument::fromJson(
                evaluate(reference.data(),
                         "JSON.stringify({model:model,value:input.modelValue,lookup:modelValue(item.prop)})")
                    .toString()
                    .toUtf8())
                .object();
        const QJsonObject widgets{{"model", QJsonObject::fromVariantMap(form.model())},
                                  {"value", QJsonValue::fromVariant(field->modelValue())},
                                  {"lookup", QJsonValue::fromVariant(form.modelValue(key))}};
        const bool matched = quick == widgets;
        failures += !matched;
        const bool modelExtension   = mode == "model-update" || mode == "clear";
        const QString expectedValue = mode == "model-update" ? "Bob" : "Alice";
        const bool extensionMatched =
            !modelExtension || field->modelValue() == expectedValue && form.modelValue(key) == expectedValue;
        samples.append(QJsonObject{{"case", "model-" + mode},
                                   {"matched", matched},
                                   {"reference", quick},
                                   {"widgets", widgets},
                                   {"modelExtension", modelExtension},
                                   {"extensionMatched", extensionMatched}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write form rule report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}

#include "form-rules.moc"
