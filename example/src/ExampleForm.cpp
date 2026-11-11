#include <QTimer>
#include <QStyledItemDelegate>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"

using namespace EUI;

QList<ExampleCase> formExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "EForm" || name == "EFormItem")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            auto *form    = new EForm(preview);
            form->setModel({{"amount", 1.25}});
            auto *field  = new EFormItem(form);
            auto *amount = new ESpinBox(field);
            amount->setEditable(true);
            amount->setDecimals(2);
            amount->setRange(0, 10);
            amount->setSingleStep(0.25);
            field->setField("amount", chinese ? QStringLiteral("金额") : QString("Amount"), amount);
            field->setRequired(true);
            field->setRules({QVariantMap{{"type", "number"}, {"min", 0.25}, {"max", 10}}});
            auto *label = new EText(chinese ? QStringLiteral("金额（元）") : QString("Amount (USD)"), field);
            auto font   = label->font();
            font.setBold(true);
            label->setFont(font);
            field->setLabelWidget(label);
            field->setMessageWidget(new EText(field));
            form->addField(field);
            preview->addWidget(form);
            auto *submit =
                new EButton(chinese ? QStringLiteral("校验并提交") : QString("Validate and submit"), preview);
            auto *status = new EText(preview);
            QObject::connect(submit, &EButton::clicked, form, &EForm::submit);
            QObject::connect(
                form,
                &EForm::submitted,
                status,
                [status, chinese](bool valid, const QVariantMap &model)
                {
                    status->setText(
                        valid ? (chinese ? QStringLiteral("提交金额：%1") : QString("Submitted amount: %1"))
                                    .arg(model.value("amount").toDouble())
                              : (chinese ? QStringLiteral("请检查金额范围") : QString("Check the amount range")));
                });
            preview->addWidget(submit);
            preview->addWidget(status);
            cases.append(
                {tr("TypedValuesAndCustomContent"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\nauto *form = new "
                     "EForm(preview);\nform->setModel({{\"amount\", 1.25}});\nauto *field = new EFormItem(form);\nauto "
                     "*amount = new "
                     "ESpinBox(field);\namount->setEditable(true);\namount->setDecimals(2);\namount->setRange(0, "
                     "10);\namount->setSingleStep(0.25);\nfield->setField(\"amount\", chinese ? "
                     "QStringLiteral(\"金额\") : QString(\"Amount\"), "
                     "amount);\nfield->setRequired(true);\nfield->setRules({QVariantMap{{\"type\", \"number\"}, "
                     "{\"min\", 0.25}, {\"max\", 10}}});\nauto *label = new EText(chinese ? "
                     "QStringLiteral(\"金额（元）\") : QString(\"Amount (USD)\"), field);\nauto font = "
                     "label->font();\nfont.setBold(true);\nlabel->setFont(font);\nfield->setLabelWidget(label);\nfield-"
                     ">setMessageWidget(new EText(field));\nform->addField(field);\npreview->addWidget(form);\nauto "
                     "*submit = new EButton(chinese ? QStringLiteral(\"校验并提交\") : QString(\"Validate and "
                     "submit\"), preview);\nauto *status = new EText(preview);\nQObject::connect(submit, "
                     "&EButton::clicked, form, &EForm::submit);\nQObject::connect(form, &EForm::submitted, status, "
                     "[status, chinese](bool valid, const QVariantMap &model) {\n    status->setText(valid ? (chinese "
                     "? QStringLiteral(\"提交金额：%1\") : QString(\"Submitted amount: "
                     "%1\")).arg(model.value(\"amount\").toDouble())\n                         : (chinese ? "
                     "QStringLiteral(\"请检查金额范围\") : QString(\"Check the amount "
                     "range\")));\n});\npreview->addWidget(submit);\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *form    = new EForm(preview);
            form->setValidateOnRuleChange(false);
            form->setLabelWidth(100);
            form->setLabelPosition("left");
            form->setLabelSuffix(":");
            form->setValidateOnChange(true);
            form->setModel({{"profile", QVariantMap{{"name", ""}, {"email", ""}}}});
            form->setRules(
                {{"profile",
                  QVariantMap{
                      {"name", QVariantList{QVariantMap{{"required", true}, {"min", 3}, {"max", 20}}}},
                      {"email",
                       QVariantList{QVariantMap{{"required", true}, {"type", "email"}, {"trigger", "blur"}}}}}}});
            auto *nameField = new EFormItem(form);
            nameField->setField(
                "profile.name", chinese ? QStringLiteral("姓名") : QString("Name"), new EInput(nameField));
            form->addField(nameField);
            auto *emailField = new EFormItem(form);
            emailField->setField(
                "profile.email", chinese ? QStringLiteral("邮箱") : QString("Email"), new EInput(emailField));
            EFormRule availability;
            availability.options   = {{"trigger", "blur"}};
            availability.validator = [form, chinese](const QVariant &value, std::function<void(const QVariant &)> done)
            {
                QTimer::singleShot(
                    500,
                    form,
                    [value, done, chinese]
                    {
                        done(value.toString().compare("used@example.com", Qt::CaseInsensitive) == 0
                                 ? (chinese ? QStringLiteral("此邮箱已被占用") : QString("This email is already used"))
                                 : QString());
                    });
            };
            emailField->setValidationRules({availability});
            form->addField(emailField);
            preview->addWidget(form);
            auto *actions = new ESpace(preview);
            auto *submit  = new EButton(chinese ? QStringLiteral("提交") : QString("Submit"), actions);
            auto *clear   = new EButton(chinese ? QStringLiteral("清除校验") : QString("Clear validation"), actions);
            auto *reset   = new EButton(chinese ? QStringLiteral("重置姓名") : QString("Reset name"), actions);
            auto *status  = new EText(preview);
            QObject::connect(submit, &EButton::clicked, form, &EForm::submit);
            QObject::connect(clear, &EButton::clicked, form, [form] { form->clearValidate(); });
            QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields({"profile.name"}); });
            QObject::connect(form,
                             &EForm::validatingChanged,
                             status,
                             [status, chinese](bool busy)
                             {
                                 if (busy)
                                     status->setText(chinese ? QStringLiteral("正在校验…") : QString("Validating…"));
                             });
            QObject::connect(
                form,
                &EForm::submitted,
                status,
                [status, chinese](bool valid, const QVariantMap &)
                {
                    status->setText(
                        valid ? (chinese ? QStringLiteral("所有字段通过校验") : QString("All fields passed"))
                              : (chinese ? QStringLiteral("请检查表单提示") : QString("Check the form messages")));
                });
            actions->addWidget(submit);
            actions->addWidget(clear);
            actions->addWidget(reset);
            preview->addWidget(actions);
            preview->addWidget(status);
            cases.append(
                {tr("ModelRulesAndAsyncValidation"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\nauto *form = new "
                     "EForm(preview);\nform->setValidateOnRuleChange(false);\nform->setLabelWidth(100);\nform->"
                     "setLabelPosition(\"left\");\nform->setLabelSuffix(\":\");\nform->setValidateOnChange(true);"
                     "\nform->setModel({{\"profile\", QVariantMap{{\"name\", \"\"}, {\"email\", "
                     "\"\"}}}});\nform->setRules({{\"profile\", QVariantMap{\n    {\"name\", "
                     "QVariantList{QVariantMap{{\"required\", true}, {\"min\", 3}, {\"max\", 20}}}},\n    {\"email\", "
                     "QVariantList{QVariantMap{{\"required\", true}, {\"type\", \"email\"}, {\"trigger\", "
                     "\"blur\"}}}}\n}}});\nauto *nameField = new "
                     "EFormItem(form);\nnameField->setField(\"profile.name\", chinese ? QStringLiteral(\"姓名\") : "
                     "QString(\"Name\"), new EInput(nameField));\nform->addField(nameField);\nauto *emailField = new "
                     "EFormItem(form);\nemailField->setField(\"profile.email\", chinese ? QStringLiteral(\"邮箱\") : "
                     "QString(\"Email\"), new EInput(emailField));\nEFormRule availability;\navailability.options = "
                     "{{\"trigger\", \"blur\"}};\navailability.validator = [form, chinese](const QVariant &value, "
                     "std::function<void(const QVariant &)> done) {\n    QTimer::singleShot(500, form, [value, done, "
                     "chinese] {\n        done(value.toString().compare(\"used@example.com\", Qt::CaseInsensitive) == "
                     "0\n            ? (chinese ? QStringLiteral(\"此邮箱已被占用\") : QString(\"This email is already "
                     "used\")) : QString());\n    "
                     "});\n};\nemailField->setValidationRules({availability});\nform->addField(emailField);\npreview->"
                     "addWidget(form);\nauto *actions = new ESpace(preview);\nauto *submit = new EButton(chinese ? "
                     "QStringLiteral(\"提交\") : QString(\"Submit\"), actions);\nauto *clear = new EButton(chinese ? "
                     "QStringLiteral(\"清除校验\") : QString(\"Clear validation\"), actions);\nauto *reset = new "
                     "EButton(chinese ? QStringLiteral(\"重置姓名\") : QString(\"Reset name\"), actions);\nauto "
                     "*status = new EText(preview);\nQObject::connect(submit, &EButton::clicked, form, "
                     "&EForm::submit);\nQObject::connect(clear, &EButton::clicked, form, [form] { "
                     "form->clearValidate(); });\nQObject::connect(reset, &EButton::clicked, form, [form] { "
                     "form->resetFields({\"profile.name\"}); });\nQObject::connect(form, &EForm::validatingChanged, "
                     "status, [status, chinese](bool busy) {\n    if (busy) status->setText(chinese ? "
                     "QStringLiteral(\"正在校验…\") : QString(\"Validating…\"));\n});\nQObject::connect(form, "
                     "&EForm::submitted, status, [status, chinese](bool valid, const QVariantMap &) {\n    "
                     "status->setText(valid ? (chinese ? QStringLiteral(\"所有字段通过校验\") : QString(\"All fields "
                     "passed\"))\n                         : (chinese ? QStringLiteral(\"请检查表单提示\") : "
                     "QString(\"Check the form "
                     "messages\")));\n});\nactions->addWidget(submit);\nactions->addWidget(clear);\nactions->addWidget("
                     "reset);\npreview->addWidget(actions);\npreview->addWidget(status);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *form    = new EForm(preview);
            form->setModel({{"name", ""}});
            form->setLabelPosition("top");
            auto *field = new EFormItem(form);
            auto *input = new EInput(field);
            input->setPlaceholderText(chinese ? QStringLiteral("项目名称") : QString("Project name"));
            field->setField("name", chinese ? QStringLiteral("项目名称") : QString("Project name"), input);
            field->setRequired(true);
            field->setHelpText(chinese ? QStringLiteral("请输入 3 到 20 个字符") : QString("Use 3 to 20 characters"));
            field->setRules({QVariantMap{
                {"min", 3},
                {"max", 20},
                {"message",
                 chinese ? QStringLiteral("名称需为 3 到 20 个字符") : QString("Enter 3 to 20 characters")}}});
            form->addField(field);
            preview->addWidget(form);
            auto *actions  = new ESpace(preview);
            auto *validate = new EButton(chinese ? QStringLiteral("校验") : QString("Validate"), actions);
            auto *reset    = new EButton(chinese ? QStringLiteral("重置") : QString("Reset"), actions);
            QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
            QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
            actions->addWidget(validate);
            actions->addWidget(reset);
            preview->addWidget(actions);
            cases.append(
                {tr("RequiredValidation"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\nauto *form = new EForm(preview);\nform->setModel({{\"name\", "
                     "\"\"}});\nform->setLabelPosition(\"top\");\nauto *field = new EFormItem(form);\nauto *input = "
                     "new EInput(field);\ninput->setPlaceholderText(chinese ? QStringLiteral(\"项目名称\") : "
                     "QString(\"Project name\"));\nfield->setField(\"name\", chinese ? QStringLiteral(\"项目名称\") : "
                     "QString(\"Project name\"), input);\nfield->setRequired(true);\nfield->setHelpText(chinese ? "
                     "QStringLiteral(\"请输入 3 到 20 个字符\") : QString(\"Use 3 to 20 "
                     "characters\"));\nfield->setRules({QVariantMap{{\"min\", 3}, {\"max\", 20}, {\"message\", chinese "
                     "? QStringLiteral(\"名称需为 3 到 20 个字符\") : QString(\"Enter 3 to 20 "
                     "characters\")}}});\nform->addField(field);\npreview->addWidget(form);\nauto *actions = new "
                     "ESpace(preview);\nauto *validate = new EButton(chinese ? QStringLiteral(\"校验\") : "
                     "QString(\"Validate\"), actions);\nauto *reset = new EButton(chinese ? QStringLiteral(\"重置\") : "
                     "QString(\"Reset\"), actions);\nQObject::connect(validate, &EButton::clicked, form, [form] { "
                     "form->validate(); });\nQObject::connect(reset, &EButton::clicked, form, [form] { "
                     "form->resetFields(); "
                     "});\nactions->addWidget(validate);\nactions->addWidget(reset);\npreview->addWidget(actions);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *form    = new EForm(preview);
            form->setModel({{"name", ""}});
            form->setLabelPosition("left");
            form->setLabelWidth(100);
            auto *field = new EFormItem(form);
            auto *input = new EInput(field);
            input->setPlaceholderText(chinese ? QStringLiteral("项目名称") : QString("Project name"));
            field->setField("name", chinese ? QStringLiteral("项目名称") : QString("Project name"), input);
            field->setRequired(true);
            field->setHelpText(chinese ? QStringLiteral("请输入 3 到 20 个字符") : QString("Use 3 to 20 characters"));
            field->setRules({QVariantMap{
                {"min", 3},
                {"max", 20},
                {"message",
                 chinese ? QStringLiteral("名称需为 3 到 20 个字符") : QString("Enter 3 to 20 characters")}}});
            form->addField(field);
            preview->addWidget(form);
            auto *actions  = new ESpace(preview);
            auto *validate = new EButton(chinese ? QStringLiteral("校验") : QString("Validate"), actions);
            auto *reset    = new EButton(chinese ? QStringLiteral("重置") : QString("Reset"), actions);
            QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
            QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
            actions->addWidget(validate);
            actions->addWidget(reset);
            preview->addWidget(actions);
            cases.append(
                {tr("LabelAlignment"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\nauto *form = new EForm(preview);\nform->setModel({{\"name\", "
                     "\"\"}});\nform->setLabelPosition(\"left\");\nform->setLabelWidth(100);\nauto *field = new "
                     "EFormItem(form);\nauto *input = new EInput(field);\ninput->setPlaceholderText(chinese ? "
                     "QStringLiteral(\"项目名称\") : QString(\"Project name\"));\nfield->setField(\"name\", chinese ? "
                     "QStringLiteral(\"项目名称\") : QString(\"Project name\"), "
                     "input);\nfield->setRequired(true);\nfield->setHelpText(chinese ? QStringLiteral(\"请输入 3 到 20 "
                     "个字符\") : QString(\"Use 3 to 20 characters\"));\nfield->setRules({QVariantMap{{\"min\", 3}, "
                     "{\"max\", 20}, {\"message\", chinese ? QStringLiteral(\"名称需为 3 到 20 个字符\") : "
                     "QString(\"Enter 3 to 20 "
                     "characters\")}}});\nform->addField(field);\npreview->addWidget(form);\nauto *actions = new "
                     "ESpace(preview);\nauto *validate = new EButton(chinese ? QStringLiteral(\"校验\") : "
                     "QString(\"Validate\"), actions);\nauto *reset = new EButton(chinese ? QStringLiteral(\"重置\") : "
                     "QString(\"Reset\"), actions);\nQObject::connect(validate, &EButton::clicked, form, [form] { "
                     "form->validate(); });\nQObject::connect(reset, &EButton::clicked, form, [form] { "
                     "form->resetFields(); "
                     "});\nactions->addWidget(validate);\nactions->addWidget(reset);\npreview->addWidget(actions);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *form    = new EForm(preview);
            form->setModel({{"name", ""}});
            form->setValidateOnChange(true);
            auto *field = new EFormItem(form);
            auto *input = new EInput(field);
            input->setPlaceholderText(chinese ? QStringLiteral("项目名称") : QString("Project name"));
            field->setField("name", chinese ? QStringLiteral("项目名称") : QString("Project name"), input);
            field->setRequired(true);
            field->setHelpText(chinese ? QStringLiteral("请输入 3 到 20 个字符") : QString("Use 3 to 20 characters"));
            field->setRules({QVariantMap{
                {"min", 3},
                {"max", 20},
                {"message",
                 chinese ? QStringLiteral("名称需为 3 到 20 个字符") : QString("Enter 3 to 20 characters")}}});
            form->addField(field);
            preview->addWidget(form);
            auto *actions  = new ESpace(preview);
            auto *validate = new EButton(chinese ? QStringLiteral("校验") : QString("Validate"), actions);
            auto *reset    = new EButton(chinese ? QStringLiteral("重置") : QString("Reset"), actions);
            QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
            QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
            actions->addWidget(validate);
            actions->addWidget(reset);
            preview->addWidget(actions);
            cases.append(
                {tr("ValidationOnChange"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\nauto *form = new EForm(preview);\nform->setModel({{\"name\", "
                     "\"\"}});\nform->setValidateOnChange(true);\nauto *field = new EFormItem(form);\nauto *input = "
                     "new EInput(field);\ninput->setPlaceholderText(chinese ? QStringLiteral(\"项目名称\") : "
                     "QString(\"Project name\"));\nfield->setField(\"name\", chinese ? QStringLiteral(\"项目名称\") : "
                     "QString(\"Project name\"), input);\nfield->setRequired(true);\nfield->setHelpText(chinese ? "
                     "QStringLiteral(\"请输入 3 到 20 个字符\") : QString(\"Use 3 to 20 "
                     "characters\"));\nfield->setRules({QVariantMap{{\"min\", 3}, {\"max\", 20}, {\"message\", chinese "
                     "? QStringLiteral(\"名称需为 3 到 20 个字符\") : QString(\"Enter 3 to 20 "
                     "characters\")}}});\nform->addField(field);\npreview->addWidget(form);\nauto *actions = new "
                     "ESpace(preview);\nauto *validate = new EButton(chinese ? QStringLiteral(\"校验\") : "
                     "QString(\"Validate\"), actions);\nauto *reset = new EButton(chinese ? QStringLiteral(\"重置\") : "
                     "QString(\"Reset\"), actions);\nQObject::connect(validate, &EButton::clicked, form, [form] { "
                     "form->validate(); });\nQObject::connect(reset, &EButton::clicked, form, [form] { "
                     "form->resetFields(); "
                     "});\nactions->addWidget(validate);\nactions->addWidget(reset);\npreview->addWidget(actions);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *form    = new EForm(preview);
            form->setModel({{"name", ""}});
            form->setDisabled(true);
            form->setHideRequiredAsterisk(true);
            auto *field = new EFormItem(form);
            auto *input = new EInput(field);
            input->setPlaceholderText(chinese ? QStringLiteral("项目名称") : QString("Project name"));
            field->setField("name", chinese ? QStringLiteral("项目名称") : QString("Project name"), input);
            field->setRequired(true);
            field->setHelpText(chinese ? QStringLiteral("请输入 3 到 20 个字符") : QString("Use 3 to 20 characters"));
            field->setRules({QVariantMap{
                {"min", 3},
                {"max", 20},
                {"message",
                 chinese ? QStringLiteral("名称需为 3 到 20 个字符") : QString("Enter 3 to 20 characters")}}});
            form->addField(field);
            preview->addWidget(form);
            auto *actions  = new ESpace(preview);
            auto *validate = new EButton(chinese ? QStringLiteral("校验") : QString("Validate"), actions);
            auto *reset    = new EButton(chinese ? QStringLiteral("重置") : QString("Reset"), actions);
            QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
            QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
            actions->addWidget(validate);
            actions->addWidget(reset);
            preview->addWidget(actions);
            cases.append(
                {tr("DisabledForm"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto "
                     "*preview = new EContainer(parent);\nauto *form = new EForm(preview);\nform->setModel({{\"name\", "
                     "\"\"}});\nform->setDisabled(true);\nform->setHideRequiredAsterisk(true);\nauto *field = new "
                     "EFormItem(form);\nauto *input = new EInput(field);\ninput->setPlaceholderText(chinese ? "
                     "QStringLiteral(\"项目名称\") : QString(\"Project name\"));\nfield->setField(\"name\", chinese ? "
                     "QStringLiteral(\"项目名称\") : QString(\"Project name\"), "
                     "input);\nfield->setRequired(true);\nfield->setHelpText(chinese ? QStringLiteral(\"请输入 3 到 20 "
                     "个字符\") : QString(\"Use 3 to 20 characters\"));\nfield->setRules({QVariantMap{{\"min\", 3}, "
                     "{\"max\", 20}, {\"message\", chinese ? QStringLiteral(\"名称需为 3 到 20 个字符\") : "
                     "QString(\"Enter 3 to 20 "
                     "characters\")}}});\nform->addField(field);\npreview->addWidget(form);\nauto *actions = new "
                     "ESpace(preview);\nauto *validate = new EButton(chinese ? QStringLiteral(\"校验\") : "
                     "QString(\"Validate\"), actions);\nauto *reset = new EButton(chinese ? QStringLiteral(\"重置\") : "
                     "QString(\"Reset\"), actions);\nQObject::connect(validate, &EButton::clicked, form, [form] { "
                     "form->validate(); });\nQObject::connect(reset, &EButton::clicked, form, [form] { "
                     "form->resetFields(); "
                     "});\nactions->addWidget(validate);\nactions->addWidget(reset);\npreview->addWidget(actions);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "ESelect")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new ESpace(parent);
            preview->setSpacing(16);
            preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
            auto *select = new ESelect(preview);
            select->setMultiple(true);
            select->setClearable(true);
            select->setFilterable(true);
            select->setAllowCreate(true);
            select->setCollapseTags(true);
            select->setMultipleLimit(3);
            select->setMaximumWidth(320);
            select->setOptions({QVariantMap{{"label", chinese ? QStringLiteral("桌面端") : QString("Desktop")},
                                            {"options",
                                             QVariantList{QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                                                          QVariantMap{{"label", "QML"}, {"value", "qml"}}}}},
                                QVariantMap{{"label", chinese ? QStringLiteral("网页端") : QString("Web")},
                                            {"options",
                                             QVariantList{QVariantMap{{"label", "Vue"}, {"value", "vue"}},
                                                          QVariantMap{{"label", "TypeScript"}, {"value", "ts"}}}}}});
            auto *footer = new EText(chinese ? QStringLiteral("最多选择三项") : QString("Choose up to three items"));
            footer->setMargin(8);
            auto font = footer->font();
            font.setPixelSize(12);
            footer->setFont(font);
            select->setPopupFooter(footer);
            select->setTagDelegate(
                [](const QVariant &, const QString &label, QWidget *owner) -> QWidget *
                {
                    auto *tag = new ETag(owner);
                    tag->setText(label);
                    tag->setSize(ESize::Small);
                    tag->setStyleType(EStyle::Success);
                    tag->setClosable(true);
                    return tag;
                });
            preview->addWidget(select);
            auto *remote = new ESelect(preview);
            remote->setRemote(true);
            remote->setFilterable(true);
            remote->setDebounce(250);
            remote->setMaximumWidth(280);
            remote->setPlaceholderText(chinese ? QStringLiteral("查询本地异步数据源")
                                               : QString("Query a local async source"));
            remote->setRemoteMethod(
                [remote](const QString &query, auto done)
                {
                    QTimer::singleShot(0,
                                       remote,
                                       [query, done]
                                       {
                                           QVariantList options;
                                           for (const auto &label : QStringList{"Qt", "QML", "Vue"})
                                               if (label.contains(query, Qt::CaseInsensitive))
                                                   options.append(
                                                       QVariantMap{{"label", label}, {"value", label.toLower()}});
                                           done(options, QString());
                                       });
                });
            preview->addWidget(remote);
            cases.append({tr("GroupedAndRemoteSelection"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>
#include <QTimer>

using namespace EUI;
const bool chinese = true;

auto *preview = new ESpace(parent);
preview->setSpacing(16);
preview->setAlignment(Qt::AlignLeft | Qt::AlignTop);
auto *select = new ESelect(preview);
select->setMultiple(true);
select->setClearable(true);
select->setFilterable(true);
select->setAllowCreate(true);
select->setCollapseTags(true);
select->setMultipleLimit(3);
select->setMaximumWidth(320);
select->setOptions({QVariantMap{{"label", chinese ? QStringLiteral("桌面端") : QString("Desktop")}, {"options", QVariantList{QVariantMap{{"label", "Qt"}, {"value", "qt"}}, QVariantMap{{"label", "QML"}, {"value", "qml"}}}}}, QVariantMap{{"label", chinese ? QStringLiteral("网页端") : QString("Web")}, {"options", QVariantList{QVariantMap{{"label", "Vue"}, {"value", "vue"}}, QVariantMap{{"label", "TypeScript"}, {"value", "ts"}}}}}});
auto *footer = new EText(chinese ? QStringLiteral("最多选择三项") : QString("Choose up to three items"));
footer->setMargin(8);
auto font = footer->font();
font.setPixelSize(12);
footer->setFont(font);
select->setPopupFooter(footer);
select->setTagDelegate([](const QVariant &, const QString &label, QWidget *owner) -> QWidget * {
    auto *tag = new ETag(owner);
    tag->setText(label);
    tag->setSize(ESize::Small);
    tag->setStyleType(EStyle::Success);
    tag->setClosable(true);
    return tag;
});
preview->addWidget(select);
auto *remote = new ESelect(preview);
remote->setRemote(true);
remote->setFilterable(true);
remote->setDebounce(250);
remote->setMaximumWidth(280);
remote->setPlaceholderText(chinese ? QStringLiteral("查询本地异步数据源") : QString("Query a local async source"));
remote->setRemoteMethod([remote](const QString &query, auto done) {
    QTimer::singleShot(0, remote, [query, done] {
        QVariantList options;
        for (const auto &label : QStringList{"Qt", "QML", "Vue"})
            if (label.contains(query, Qt::CaseInsensitive))
                options.append(QVariantMap{{"label", label}, {"value", label.toLower()}});
        done(options, QString());
    });
});
preview->addWidget(remote);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new ESpace(parent);
            preview->setSpacing(16);
            const QVariantList cities{chinese ? QStringLiteral("北京") : QString("Beijing"),
                                      chinese ? QStringLiteral("上海") : QString("Shanghai"),
                                      chinese ? QStringLiteral("深圳") : QString("Shenzhen")};
            auto *select = new ESelect(preview);
            select->setClearable(true);
            select->setOptions(cities);
            select->setPlaceholderText(chinese ? QStringLiteral("请选择城市") : QString("Select a city"));
            preview->addWidget(select);
            auto *disabled = new ESelect(preview);
            disabled->setOptions(cities);
            disabled->selectValue(cities.at(1));
            disabled->setEnabled(false);
            preview->addWidget(disabled);
            cases.append({tr("SelectionAndClearing"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new ESpace(parent);
preview->setSpacing(16);
const QVariantList cities{chinese ? QStringLiteral("北京") : QString("Beijing"), chinese ? QStringLiteral("上海") : QString("Shanghai"), chinese ? QStringLiteral("深圳") : QString("Shenzhen")};
auto *select = new ESelect(preview);
select->setClearable(true);
select->setOptions(cities);
select->setPlaceholderText(chinese ? QStringLiteral("请选择城市") : QString("Select a city"));
preview->addWidget(select);
auto *disabled = new ESelect(preview);
disabled->setOptions(cities);
disabled->selectValue(cities.at(1));
disabled->setEnabled(false);
preview->addWidget(disabled);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select  = new ESelect(preview);
            select->setClearable(true);
            select->setPlaceholderText(chinese ? QStringLiteral("请选择选项") : QString("Select an option"));
            QVariantList options;
            for (int index = 1; index <= 1000; ++index)
                options.append((chinese ? QStringLiteral("选项 %1") : QString("Option %1")).arg(index));
            select->setOptions(options);
            preview->addWidget(select);
            cases.append({tr("LargeDataSets"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *select = new ESelect(preview);
select->setClearable(true);
select->setPlaceholderText(chinese ? QStringLiteral("请选择选项") : QString("Select an option"));
QVariantList options;
for (int index = 1; index <= 1000; ++index)
    options.append((chinese ? QStringLiteral("选项 %1") : QString("Option %1")).arg(index));
select->setOptions(options);
preview->addWidget(select);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select  = new ESelect(preview);
            select->setMultiple(true);
            select->setClearable(true);
            select->setMultipleLimit(2);
            select->setMaximumWidth(480);
            select->setOptions({QVariantMap{{"label", "QML"}, {"value", "qml"}},
                                QVariantMap{{"label", "Qt"}, {"value", "qt"}},
                                QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
            preview->addWidget(select);
            cases.append({tr("MultipleSelectionLimit"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *select = new ESelect(preview);
select->setMultiple(true);
select->setClearable(true);
select->setMultipleLimit(2);
select->setMaximumWidth(480);
select->setOptions({QVariantMap{{"label", "QML"}, {"value", "qml"}}, QVariantMap{{"label", "Qt"}, {"value", "qt"}}, QVariantMap{{"label", "C++"}, {"value", "cpp"}, {"disabled", true}}});
preview->addWidget(select);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *select  = new ESelect(preview);
            select->setFilterable(true);
            select->setClearable(true);
            select->setAllowCreate(true);
            select->setMaximumWidth(480);
            select->setOptions({"QML", "Qt", "C++"});
            select->setPlaceholderText(chinese ? QStringLiteral("筛选或创建项目")
                                               : QString("Filter or create a project"));
            preview->addWidget(select);
            cases.append({tr("FilterAndCreate"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
auto *select = new ESelect(preview);
select->setFilterable(true);
select->setClearable(true);
select->setAllowCreate(true);
select->setMaximumWidth(480);
select->setOptions({"QML", "Qt", "C++"});
select->setPlaceholderText(chinese ? QStringLiteral("筛选或创建项目") : QString("Filter or create a project"));
preview->addWidget(select);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->setSpacing(16);
            auto *empty = new ESelect(preview);
            empty->setMaximumWidth(480);
            empty->setOptions({});
            empty->setNoDataText(chinese ? QStringLiteral("尚未创建项目") : QString("No projects created yet"));
            preview->addWidget(empty);
            auto *loading = new ESelect(preview);
            loading->setMaximumWidth(480);
            loading->setLoadingText(chinese ? QStringLiteral("正在查询…") : QString("Searching…"));
            loading->setLoading(true);
            preview->addWidget(loading);
            cases.append({tr("EmptyAndLoading"),
                          QString::fromUtf8(R"euiExample(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->setSpacing(16);
auto *empty = new ESelect(preview);
empty->setMaximumWidth(480);
empty->setOptions({});
empty->setNoDataText(chinese ? QStringLiteral("尚未创建项目") : QString("No projects created yet"));
preview->addWidget(empty);
auto *loading = new ESelect(preview);
loading->setMaximumWidth(480);
loading->setLoadingText(chinese ? QStringLiteral("正在查询…") : QString("Searching…"));
loading->setLoading(true);
preview->addWidget(loading);
)euiExample")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        return cases;
    }
    if (name == "EInput")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->setSpacing(16);
            auto *input = new EInput(preview);
            input->setMaximumWidth(360);
            input->setText("$128");
            input->setClearable(true);
            auto *prepend = new EText("USD", input);
            prepend->setMargin(8);
            input->setPrependWidget(prepend);
            auto *append = new EText(galleryText("Month2", chinese), input);
            append->setMargin(8);
            input->setAppendWidget(append);
            input->setParser(
                [](const QString &value)
                {
                    QString result = value;
                    return result.remove('$');
                });
            input->setFormatter([](const QString &value) { return value.isEmpty() ? value : "$" + value; });
            preview->addWidget(input);
            auto *limited = new EInput(preview);
            limited->setMaximumWidth(440);
            limited->setMaxLength(40);
            limited->setShowWordLimit(true);
            limited->setClearable(true);
            auto *prefix = new EIcon(limited);
            prefix->setIconSize(14);
            prefix->setIconSource(int(EIcons::IconType::MAGNIFIER));
            limited->setPrefixWidget(prefix);
            auto *suffix = new EText("QML", limited);
            auto font    = suffix->font();
            font.setPixelSize(12);
            suffix->setFont(font);
            suffix->setFixedWidth(28);
            limited->setSuffixWidget(suffix);
            limited->setPlaceholderText(QString::fromUtf8(chinese ? "最多 40 个字符" : "Up to 40 characters"));
            preview->addWidget(limited);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\npreview->setSpacing(16);\nauto *input = new "
                     "EInput(preview);\ninput->setMaximumWidth(360);\ninput->setText(\"$128\");\ninput->setClearable("
                     "true);\nauto *prepend = new EText(\"USD\", "
                     "input);\nprepend->setMargin(8);\ninput->setPrependWidget(prepend);\nauto *append = new "
                     "EText(QString::fromUtf8(chinese ? \"每月\" : \"/ month\"), "
                     "input);\nappend->setMargin(8);\ninput->setAppendWidget(append);\ninput->setParser(\n    [](const "
                     "QString &value)\n    {\n        QString result = value;\n        return result.remove('$');\n    "
                     "});\ninput->setFormatter([](const QString &value) { return value.isEmpty() ? value : \"$\" + "
                     "value; });\npreview->addWidget(input);\nauto *limited = new "
                     "EInput(preview);\nlimited->setMaximumWidth(440);\nlimited->setMaxLength(40);\nlimited->"
                     "setShowWordLimit(true);\nlimited->setClearable(true);\nauto *prefix = new "
                     "EIcon(limited);\nprefix->setIconSize(14);\nprefix->setIconSource(int(EIcons::IconType::MAGNIFIER)"
                     ");\nlimited->setPrefixWidget(prefix);\nauto *suffix = new EText(\"QML\", limited);\nauto font = "
                     "suffix->font();\nfont.setPixelSize(12);\nsuffix->setFont(font);\nsuffix->setFixedWidth(28);"
                     "\nlimited->setSuffixWidget(suffix)"
                     ";\nlimited->setPlaceholderText(QString::fromUtf8(chinese ? \"最多 40 个字符\" : \"Up to 40 "
                     "characters\"));\npreview->addWidget(limited);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *input   = new EInput(preview);
            input->setPlaceholderText(galleryText("EnterAPassword", chinese));
            input->setMaximumWidth(520);
            preview->addWidget(input);
            auto *clearable = new EInput(preview);
            clearable->setClearable(true);
            clearable->setPrefixIcon(int(EIcons::IconType::AT));
            clearable->setPlaceholderText(galleryText("SmallInput", chinese));
            clearable->setMaximumWidth(520);
            preview->addWidget(clearable);
            auto *password = new EInput(preview);
            password->setPassword(true);
            password->setText("password");
            password->setMaximumWidth(520);
            preview->addWidget(password);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EContainer(parent);\nauto *input   = new "
                     "EInput(preview);\ninput->setPlaceholderText(QString::fromUtf8(chinese ? \"基础输入框\" : \"Enter "
                     "a password\"));\ninput->setMaximumWidth(520);\npreview->addWidget(input);\nauto *clearable = new "
                     "EInput(preview);\nclearable->setClearable(true);\nclearable->setPrefixIcon(int(EIcons::IconType::"
                     "AT));\nclearable->setPlaceholderText(QString::fromUtf8(chinese ? \"可清空\" : \"Small "
                     "input\"));\nclearable->setMaximumWidth(520);\npreview->addWidget(clearable);\nauto *password = "
                     "new "
                     "EInput(preview);\npassword->setPassword(true);\npassword->setText(\"password\");\npassword->"
                     "setMaximumWidth(520);\npreview->addWidget(password);")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new ESpace(parent);
            preview->setSpacing(16);
            for (int size = 0; size < 3; ++size)
            {
                auto *input = new EInput(preview);
                input->setSize(ESize(size));
                input->setText("Qt Quick");
                input->setFixedWidth(220);
                preview->addWidget(input);
            }
            cases.append(
                {tr("ThreeSizes2"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "ESpace(parent);\npreview->setSpacing(16);\nfor (int size = 0; size < 3; ++size)\n{\n    auto "
                     "*input = new EInput(preview);\n    input->setSize(ESize(size));\n    input->setText(\"Qt "
                     "Quick\");\n    input->setFixedWidth(220);\n    preview->addWidget(input);\n}")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new ESpace(parent);
            preview->setSpacing(16);
            for (int i = 0; i < 2; ++i)
            {
                auto *input = new EInput(preview);
                input->setText("Qt Quick");
                input->setReadOnly(i == 0);
                input->setEnabled(i == 0);
                input->setFixedWidth(220);
                preview->addWidget(input);
            }
            cases.append(
                {tr("ReadOnlyAndDisabled"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "ESpace(parent);\npreview->setSpacing(16);\nfor (int i = 0; i < 2; ++i)\n{\n    auto *input = new "
                     "EInput(preview);\n    input->setText(\"Qt Quick\");\n    input->setReadOnly(i == 0);\n    "
                     "input->setEnabled(i == 0);\n    input->setFixedWidth(220);\n    preview->addWidget(input);\n}")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new ESpace(parent);
            preview->setSpacing(16);
            for (int state = 1; state <= 3; ++state)
            {
                auto *input = new EInput(preview);
                input->setText("Qt Quick");
                input->setValidationState(state, QString::fromUtf8(chinese ? "校验信息" : "Validation message"));
                input->setFixedWidth(220);
                preview->addWidget(input);
            }
            cases.append(
                {tr("ValidationStates"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "ESpace(parent);\npreview->setSpacing(16);\nfor (int state = 1; state <= 3; ++state)\n{\n    auto "
                     "*input = new EInput(preview);\n    input->setText(\"Qt Quick\");\n    "
                     "input->setValidationState(state, QString::fromUtf8(chinese ? \"校验信息\" : \"Validation "
                     "message\"));\n    input->setFixedWidth(220);\n    preview->addWidget(input);\n}")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EInput(parent);
            preview->setMaximumWidth(480);
            preview->setClearable(true);
            preview->setText("workspace");
            auto *prefix = new EIcon(preview);
            prefix->setIconSize(16);
            prefix->setIconSource(int(EIcons::IconType::MAGNIFIER));
            preview->setPrefixWidget(prefix);
            preview->setSuffixWidget(new EText(".eui", preview));
            cases.append(
                {tr("PrefixSuffixAndClear"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EInput(parent);\npreview->setMaximumWidth(480);\npreview->setClearable(true);\npreview->setText("
                     "\"workspace\");\nauto *prefix = new "
                     "EIcon(preview);\nprefix->setIconSize(16);\nprefix->setIconSource(int(EIcons::IconType::MAGNIFIER)"
                     ");\npreview->setPrefixWidget(prefix);\npreview->setSuffixWidget(new EText(\".eui\", preview));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *input   = new EInput(parent);
            auto *preview = input;
            input->setMaximumWidth(320);
            input->setPassword(true);
            input->setText("Eui2026!");
            input->setShowPasswordStrength(true);

            cases.append({tr("PrimeInputCase1"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = "
                              "new EInput(parent);\nauto *input = "
                              "preview;\ninput->setMaximumWidth(320);\ninput->setPassword(true);\ninput->"
                              "setText(\"Eui2026!\");\ninput->setShowPasswordStrength(true);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *input   = new EInput(parent);
            auto *preview = input;
            input->setMaximumWidth(320);
            input->setPassword(true);
            input->setShowPasswordStrength(true);
            input->setPasswordRules({QVariantMap{{"label", "Minimum 12 characters"}, {"minLength", 12}},
                                     QVariantMap{{"label", "At least one digit"}, {"pattern", "[0-9]"}}});

            cases.append({tr("PrimeInputCase2"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n\nauto *preview = "
                              "new EInput(parent);\nauto *input = "
                              "preview;\ninput->setMaximumWidth(320);\ninput->setPassword(true);\ninput->"
                              "setShowPasswordStrength(true);\ninput->setPasswordRules({QVariantMap{{\"label\", "
                              "\"Minimum 12 characters\"}, {\"minLength\", 12}},\n    QVariantMap{{\"label\", \"At "
                              "least one digit\"}, {\"pattern\", "
                              "\"[0-9]\"}}});")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        return cases;
    }
    if (name == "EAutocomplete")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EAutocomplete(parent);
            preview->setMinimumWidth(360);
            preview->setClearable(true);
            preview->setSuggestions({"Qt", "QML", "Qt Widgets", "C++", "Python"});
            preview->setPlaceholderText(QString::fromUtf8(chinese ? "输入 Qt 或 QML" : "Type Qt or QML"));
            cases.append(
                {tr("InputSuggestions"),
                 QString::fromUtf8("#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing "
                                   "namespace EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                                   "EAutocomplete(parent);\npreview->setMinimumWidth(360);\npreview->setClearable(true)"
                                   ";\npreview->setSuggestions({\"Qt\", \"QML\", \"Qt Widgets\", \"C++\", "
                                   "\"Python\"});\npreview->setPlaceholderText(QString::fromUtf8(chinese ? \"输入 Qt "
                                   "或 QML\" : \"Type Qt or QML\"));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EAutocomplete(parent);
            preview->setMinimumWidth(420);
            preview->setDebounce(120);
            preview->setShowArrow(true);
            preview->setHeaderWidget(new EText(QString::fromUtf8(chinese ? "城市建议" : "City suggestions"), preview));
            preview->setFooterWidget(new EText(
                QString::fromUtf8(chinese ? "方向键选择，回车确认" : "Arrow keys navigate; Enter selects"), preview));
            preview->setLoadingWidget(
                new EText(QString::fromUtf8(chinese ? "正在搜索城市…" : "Searching cities…"), preview));
            class CityDelegate : public QStyledItemDelegate
            {
            public:
                using QStyledItemDelegate::QStyledItemDelegate;

            protected:
                void initStyleOption(QStyleOptionViewItem *option, const QModelIndex &index) const override
                {
                    QStyledItemDelegate::initStyleOption(option, index);
                    const auto value = index.data(Qt::UserRole).toMap();
                    option->text     = value.value("name").toString() + " · " + value.value("country").toString();
                }
            };
            preview->setOptionDelegate(new CityDelegate(preview));
            preview->setTextRole("name");
            preview->setHighlightFirstItem(true);
            preview->setFetchSuggestions(
                [preview](const QString &query, std::function<void(const QVariantList &)> done)
                {
                    QTimer::singleShot(
                        120,
                        preview,
                        [query, done]
                        {
                            QVariantList items;
                            for (const auto &city : QStringList{"Shanghai", "Singapore", "Seattle"})
                                if (city.contains(query, Qt::CaseInsensitive))
                                    items.append(
                                        QVariantMap{{"name", city}, {"country", city == "Seattle" ? "USA" : "Asia"}});
                            done(items);
                        });
                });
            cases.append(
                {tr("CustomSuggestionsLoadingAndKeyboardNavigation"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EAutocomplete(parent);\npreview->setMinimumWidth(420);\npreview->setDebounce(120);\npreview->"
                     "setShowArrow(true);\npreview->setHeaderWidget(new EText(QString::fromUtf8(chinese ? \"城市建议\" "
                     ": \"City suggestions\"), preview));\npreview->setFooterWidget(new "
                     "EText(QString::fromUtf8(chinese ? \"方向键选择，回车确认\" : \"Arrow keys navigate; Enter "
                     "selects\"), preview));\npreview->setLoadingWidget(new EText(QString::fromUtf8(chinese ? "
                     "\"正在搜索城市…\" : \"Searching cities…\"), preview));\nclass CityDelegate : public "
                     "QStyledItemDelegate {\npublic:\n    using "
                     "QStyledItemDelegate::QStyledItemDelegate;\nprotected:\n    void "
                     "initStyleOption(QStyleOptionViewItem *option, const QModelIndex &index) const override {\n       "
                     " QStyledItemDelegate::initStyleOption(option, index);\n        const auto value = "
                     "index.data(Qt::UserRole).toMap();\n        option->text = value.value(\"name\").toString() + \" "
                     "· \" + value.value(\"country\").toString();\n    }\n};\npreview->setOptionDelegate(new "
                     "CityDelegate(preview));\npreview->setTextRole(\"name\");\npreview->setHighlightFirstItem(true);"
                     "\npreview->setFetchSuggestions([preview](const QString &query, std::function<void(const "
                     "QVariantList &)> done) {\n    QTimer::singleShot(120, preview, [query, done] {\n        "
                     "QVariantList items;\n        for (const auto &city : QStringList{\"Shanghai\", \"Singapore\", "
                     "\"Seattle\"})\n            if (city.contains(query, Qt::CaseInsensitive))\n                "
                     "items.append(QVariantMap{{\"name\", city}, {\"country\", city == \"Seattle\" ? \"USA\" : "
                     "\"Asia\"}});\n        done(items);\n    });\n});")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new ESpace(parent);
            for (int size = 0; size < 3; ++size)
            {
                auto *input = new EAutocomplete(preview);
                input->setSize(ESize(size));
                input->setSuggestions({"Apple", "Banana", "Cherry"});
                input->setMinimumWidth(180);
                preview->addWidget(input);
            }
            cases.append({tr("ThreeSizes2"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                              "EUI;\nconst bool chinese = true;\n\nauto *preview = new ESpace(parent);\nfor (int size "
                              "= 0; size < 3; ++size) {\n    auto *input = new EAutocomplete(preview);\n    "
                              "input->setSize(ESize(size));\n    input->setSuggestions({\"Apple\", \"Banana\", "
                              "\"Cherry\"});\n    input->setMinimumWidth(180);\n    preview->addWidget(input);\n}")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new ESpace(parent);
            for (int i = 0; i < 2; ++i)
            {
                auto *input = new EAutocomplete(preview);
                input->setText("Qt Widgets");
                input->setReadOnly(i == 0);
                input->setEnabled(i == 0);
                input->setMinimumWidth(220);
                preview->addWidget(input);
            }
            cases.append(
                {tr("ReadOnlyAndDisabled"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new ESpace(parent);\nfor (int i = 0; i < 2; "
                     "++i) {\n    auto *input = new EAutocomplete(preview);\n    input->setText(\"Qt Widgets\");\n    "
                     "input->setReadOnly(i == 0);\n    input->setEnabled(i == 0);\n    input->setMinimumWidth(220);\n  "
                     "  preview->addWidget(input);\n}")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            auto *input   = new EAutocomplete(preview);
            input->setModel({QVariantMap{{"label", "Qt"}, {"id", 1}}, QVariantMap{{"label", "C++"}, {"id", 2}}});
            auto *status = new EText(QString::fromUtf8(chinese ? "选择一项建议" : "Select a suggestion"), preview);
            QObject::connect(input,
                             &EAutocomplete::selected,
                             status,
                             [status](const QVariant &item)
                             { status->setText(QString("ID: %1").arg(item.toMap().value("id").toInt())); });
            preview->addWidget(input);
            preview->addWidget(status);
            cases.append({tr("SelectionBinding"),
                          QString::fromUtf8(
                              "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                              "EUI;\nconst bool chinese = true;\n\nauto *preview = new EContainer(parent);\nauto "
                              "*input = new EAutocomplete(preview);\ninput->setModel({QVariantMap{{\"label\", \"Qt\"}, "
                              "{\"id\", 1}}, QVariantMap{{\"label\", \"C++\"}, {\"id\", 2}}});\nauto *status = new "
                              "EText(QString::fromUtf8(chinese ? \"选择一项建议\" : \"Select a suggestion\"), "
                              "preview);\nQObject::connect(input, &EAutocomplete::selected, status, [status](const "
                              "QVariant &item) {\n    status->setText(QString(\"ID: "
                              "%1\").arg(item.toMap().value(\"id\").toInt()));\n});\npreview->addWidget(input);"
                              "\npreview->addWidget(status);")
                              .replace("const bool chinese = true",
                                       chinese ? "const bool chinese = true" : "const bool chinese = false"),
                          preview});
        }
        {
            auto *preview = new EAutocomplete(parent);
            preview->setMinimumWidth(360);
            preview->setTriggerOnFocus(false);
            preview->setLoopNavigation(false);
            preview->setSelectWhenUnmatched(true);
            preview->setSuggestions({"Qt", "QML", "C++"});
            preview->setPlaceholderText(QString::fromUtf8(chinese ? "方向键选择，回车确认自定义文本"
                                                                  : "Arrow keys navigate; Enter accepts custom text"));
            cases.append(
                {tr("KeyboardNavigation"),
                 QString::fromUtf8(
                     "#include <EUI.h>\n#include <QTimer>\n#include <QStyledItemDelegate>\n\nusing namespace "
                     "EUI;\nconst bool chinese = true;\n\nauto *preview = new "
                     "EAutocomplete(parent);\npreview->setMinimumWidth(360);\npreview->setTriggerOnFocus(false);"
                     "\npreview->setLoopNavigation(false);\npreview->setSelectWhenUnmatched(true);\npreview->"
                     "setSuggestions({\"Qt\", \"QML\", "
                     "\"C++\"});\npreview->setPlaceholderText(QString::fromUtf8(chinese ? "
                     "\"方向键选择，回车确认自定义文本\" : \"Arrow keys navigate; Enter accepts custom text\"));")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        return cases;
    }
    if (name == "EFloatLabel")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *label = new EFloatLabel(preview);
            label->setFixedWidth(300);
            label->setLabel(tr("Name2"));
            auto *input = new EInput(label);
            label->setControl(input);
            preview->addWidget(label);
            cases.append({tr("PrimeFloatLabelCase1"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EFloatLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("名称"));
auto *input = new EInput(label);
label->setControl(input);
preview->addWidget(label);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EFloatLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("Name"));
auto *input = new EInput(label);
label->setControl(input);
preview->addWidget(label);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *label = new EFloatLabel(preview);
            label->setFixedWidth(300);
            label->setLabel(tr("Name2"));
            auto *input = new EInput(label);
            input->setText("EUI");
            label->setControl(input);
            preview->addWidget(label);
            cases.append({tr("PrimeFloatLabelCase2"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EFloatLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("名称"));
auto *input = new EInput(label);
input->setText("EUI");
label->setControl(input);
preview->addWidget(label);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EFloatLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("Name"));
auto *input = new EInput(label);
input->setText("EUI");
label->setControl(input);
preview->addWidget(label);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *label = new EFloatLabel(preview);
            label->setFixedWidth(300);
            label->setLabel(tr("Name2"));
            auto *input = new EInput(label);
            input->setPassword(true);
            input->setText("EUI2026!");
            label->setControl(input);
            preview->addWidget(label);
            cases.append({tr("PrimeFloatLabelCase3"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EFloatLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("名称"));
auto *input = new EInput(label);
input->setPassword(true);
input->setText("EUI2026!");
label->setControl(input);
preview->addWidget(label);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EFloatLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("Name"));
auto *input = new EInput(label);
input->setPassword(true);
input->setText("EUI2026!");
label->setControl(input);
preview->addWidget(label);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *label = new EFloatLabel(preview);
            label->setFixedWidth(300);
            label->setLabel(tr("Name2"));
            auto *input = new EInput(label);
            input->setEnabled(false);
            label->setControl(input);
            preview->addWidget(label);
            cases.append({tr("PrimeFloatLabelCase4"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EFloatLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("名称"));
auto *input = new EInput(label);
input->setEnabled(false);
label->setControl(input);
preview->addWidget(label);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EFloatLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("Name"));
auto *input = new EInput(label);
input->setEnabled(false);
label->setControl(input);
preview->addWidget(label);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *label = new EFloatLabel(preview);
            label->setFixedWidth(300);
            label->setLabel(tr("Name2"));
            auto *input = new EInput(label);
            input->setClearable(true);
            input->setText("Clear me");
            label->setControl(input);
            preview->addWidget(label);
            cases.append({tr("PrimeFloatLabelCase5"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EFloatLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("名称"));
auto *input = new EInput(label);
input->setClearable(true);
input->setText("Clear me");
label->setControl(input);
preview->addWidget(label);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EFloatLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("Name"));
auto *input = new EInput(label);
input->setClearable(true);
input->setText("Clear me");
label->setControl(input);
preview->addWidget(label);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "EIftaLabel")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *label = new EIftaLabel(preview);
            label->setFixedWidth(300);
            label->setLabel(tr("Name2"));
            auto *input = new EInput(label);
            label->setControl(input);
            preview->addWidget(label);
            cases.append({tr("PrimeIftaLabelCase1"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EIftaLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("名称"));
auto *input = new EInput(label);
label->setControl(input);
preview->addWidget(label);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EIftaLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("Name"));
auto *input = new EInput(label);
label->setControl(input);
preview->addWidget(label);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *label = new EIftaLabel(preview);
            label->setFixedWidth(300);
            label->setLabel(tr("Name2"));
            auto *input = new EInput(label);
            input->setText("EUI");
            label->setControl(input);
            preview->addWidget(label);
            cases.append({tr("PrimeIftaLabelCase2"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EIftaLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("名称"));
auto *input = new EInput(label);
input->setText("EUI");
label->setControl(input);
preview->addWidget(label);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EIftaLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("Name"));
auto *input = new EInput(label);
input->setText("EUI");
label->setControl(input);
preview->addWidget(label);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *label = new EIftaLabel(preview);
            label->setFixedWidth(300);
            label->setLabel(tr("Name2"));
            auto *input = new EInput(label);
            input->setPassword(true);
            input->setText("EUI2026!");
            label->setControl(input);
            preview->addWidget(label);
            cases.append({tr("PrimeIftaLabelCase3"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EIftaLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("名称"));
auto *input = new EInput(label);
input->setPassword(true);
input->setText("EUI2026!");
label->setControl(input);
preview->addWidget(label);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EIftaLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("Name"));
auto *input = new EInput(label);
input->setPassword(true);
input->setText("EUI2026!");
label->setControl(input);
preview->addWidget(label);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *label = new EIftaLabel(preview);
            label->setFixedWidth(300);
            label->setLabel(tr("Name2"));
            auto *input = new EInput(label);
            input->setEnabled(false);
            label->setControl(input);
            preview->addWidget(label);
            cases.append({tr("PrimeIftaLabelCase4"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EIftaLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("名称"));
auto *input = new EInput(label);
input->setEnabled(false);
label->setControl(input);
preview->addWidget(label);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EIftaLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("Name"));
auto *input = new EInput(label);
input->setEnabled(false);
label->setControl(input);
preview->addWidget(label);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *label = new EIftaLabel(preview);
            label->setFixedWidth(300);
            label->setLabel(tr("Name2"));
            auto *input = new EInput(label);
            input->setClearable(true);
            input->setText("Clear me");
            label->setControl(input);
            preview->addWidget(label);
            cases.append({tr("PrimeIftaLabelCase5"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EIftaLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("名称"));
auto *input = new EInput(label);
input->setClearable(true);
input->setText("Clear me");
label->setControl(input);
preview->addWidget(label);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *label = new EIftaLabel(preview);
label->setFixedWidth(300);
label->setLabel(QStringLiteral("Name"));
auto *input = new EInput(label);
input->setClearable(true);
input->setText("Clear me");
label->setControl(input);
preview->addWidget(label);)CPP"),
                          preview});
        }
        return cases;
    }
    if (name == "ELabel")
    {
        QList<ExampleCase> cases;
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->setSpacing(12);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *label = new ELabel(column);
            label->setText(tr("DemoAccount"));
            column->addWidget(label);
            auto *input = new EInput(column);
            input->setFixedWidth(300);
            label->setTarget(input);
            column->addWidget(input);
            cases.append({tr("PrimeLabelCase1"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->setSpacing(12);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *label = new ELabel(column);
label->setText(QStringLiteral("账户"));
column->addWidget(label);
auto *input = new EInput(column);
input->setFixedWidth(300);
label->setTarget(input);
column->addWidget(input);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->setSpacing(12);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *label = new ELabel(column);
label->setText(QStringLiteral("Account"));
column->addWidget(label);
auto *input = new EInput(column);
input->setFixedWidth(300);
label->setTarget(input);
column->addWidget(input);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->setSpacing(12);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *label = new ELabel(column);
            label->setText(tr("DemoAccount"));
            column->addWidget(label);
            auto *input = new EInput(column);
            input->setFixedWidth(300);
            label->setTarget(input);
            input->setText("EUI");
            column->addWidget(input);
            cases.append({tr("PrimeLabelCase2"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->setSpacing(12);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *label = new ELabel(column);
label->setText(QStringLiteral("账户"));
column->addWidget(label);
auto *input = new EInput(column);
input->setFixedWidth(300);
label->setTarget(input);
input->setText("EUI");
column->addWidget(input);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->setSpacing(12);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *label = new ELabel(column);
label->setText(QStringLiteral("Account"));
column->addWidget(label);
auto *input = new EInput(column);
input->setFixedWidth(300);
label->setTarget(input);
input->setText("EUI");
column->addWidget(input);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->setSpacing(12);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *label = new ELabel(column);
            label->setText(tr("DemoAccount"));
            column->addWidget(label);
            auto *input = new EInput(column);
            input->setFixedWidth(300);
            label->setTarget(input);
            input->setPassword(true);
            column->addWidget(input);
            cases.append({tr("PrimeLabelCase3"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->setSpacing(12);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *label = new ELabel(column);
label->setText(QStringLiteral("账户"));
column->addWidget(label);
auto *input = new EInput(column);
input->setFixedWidth(300);
label->setTarget(input);
input->setPassword(true);
column->addWidget(input);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->setSpacing(12);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *label = new ELabel(column);
label->setText(QStringLiteral("Account"));
column->addWidget(label);
auto *input = new EInput(column);
input->setFixedWidth(300);
label->setTarget(input);
input->setPassword(true);
column->addWidget(input);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->setSpacing(12);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *label = new ELabel(column);
            label->setText(tr("DemoAccount"));
            column->addWidget(label);
            auto *input = new EInput(column);
            input->setFixedWidth(300);
            label->setTarget(input);
            input->setEnabled(false);
            column->addWidget(input);
            cases.append({tr("PrimeLabelCase4"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->setSpacing(12);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *label = new ELabel(column);
label->setText(QStringLiteral("账户"));
column->addWidget(label);
auto *input = new EInput(column);
input->setFixedWidth(300);
label->setTarget(input);
input->setEnabled(false);
column->addWidget(input);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->setSpacing(12);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *label = new ELabel(column);
label->setText(QStringLiteral("Account"));
column->addWidget(label);
auto *input = new EInput(column);
input->setFixedWidth(300);
label->setTarget(input);
input->setEnabled(false);
column->addWidget(input);)CPP"),
                          preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *column = new EContainer(preview);
            column->setSpacing(12);
            column->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->addWidget(column);
            auto *label = new ELabel(column);
            label->setText(tr("DemoAccount"));
            column->addWidget(label);
            auto *input = new EInput(column);
            input->setFixedWidth(300);
            label->setTarget(input);
            input->setClearable(true);
            input->setText(tr("DemoAccount"));
            column->addWidget(input);
            cases.append({tr("PrimeLabelCase5"),
                          chinese ? QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->setSpacing(12);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *label = new ELabel(column);
label->setText(QStringLiteral("账户"));
column->addWidget(label);
auto *input = new EInput(column);
input->setFixedWidth(300);
label->setTarget(input);
input->setClearable(true);
input->setText(QStringLiteral("账户"));
column->addWidget(input);)CPP")
                                  : QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *column = new EContainer(preview);
column->setSpacing(12);
column->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->addWidget(column);
auto *label = new ELabel(column);
label->setText(QStringLiteral("Account"));
column->addWidget(label);
auto *input = new EInput(column);
input->setFixedWidth(300);
label->setTarget(input);
input->setClearable(true);
input->setText(QStringLiteral("Account"));
column->addWidget(input);)CPP"),
                          preview});
        }
        return cases;
    }
    return {};
}
