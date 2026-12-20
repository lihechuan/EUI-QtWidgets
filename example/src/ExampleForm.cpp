#include <QTimer>
#include <QApplication>
#include <QStyledItemDelegate>

#include "ExampleCatalog.h"
#include "../../source/EUI.h"
#include "../../source/style/EControlStyle.h"

using namespace EUI;

QList<ExampleCase> formExamples(const QString &name, bool chinese, QWidget *parent)
{
    const auto tr = [chinese](const char *key) { return galleryText(QLatin1String(key), chinese); };
    if (name == "EForm" || name == "EFormItem")
    {
        QList<ExampleCase> cases;
        if (name == "EFormItem")
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(20);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *email = new EFormItem(preview);
            email->setObjectName("galleryFormItem");
            email->setMaximumWidth(560);
            email->setLabelWidth(90);
            email->setLabelPosition("left");
            email->setLabelSuffix(text("Symbol6"));
            email->layout()->setSpacing(8);
            auto *input = new EInput(email);
            input->setClearable(true);
            input->setText("demo@example.com");
            email->setField("email", text("Email"), input);
            email->setSize(ESize::Large);
            email->setRequired(true);
            email->setRequiredMessage(text("EnterYourEmail"));
            email->setHelpText(text("UsedForAccountNotifications"));
            email->setShowSuccessState(true);
            email->setValidateOnChange(true);
            EFormRule format;
            format.validator = [text](const QVariant &value, std::function<void(const QVariant &)> done)
            {
                const bool valid = value.toString().indexOf('@') > 0;
                done(QVariantMap{{"valid", valid}, {"message", text(valid ? "ValidFormat" : "EnterAValidEmailAddress")}});
            };
            email->setValidationRules({format});
            preview->addWidget(email);
            auto *external = new EFormItem(preview);
            external->setMaximumWidth(560);
            external->setLabelWidth(90);
            external->setLabelPosition("left");
            external->setLabelSuffix(text("Symbol6"));
            external->layout()->setSpacing(8);
            auto *invalid = new EInput(external);
            invalid->setText(text("ResetValue"));
            external->setField("error", text("ExternalError"), invalid);
            external->setSize(ESize::Large);
            external->setError(text("ErrorReturnedByTheServer"));
            preview->addWidget(external);
            auto *details = new EDescriptions(preview);
            details->setObjectName("galleryFormFeedback");
            details->setMaximumWidth(560);
            details->setColumns(1);
            preview->addWidget(details);
            auto *actions = new ESpace(preview);
            actions->setSpacing(10);
            auto *validate = new EButton(text("Validate"), actions);
            validate->setObjectName("galleryFormValidate");
            validate->setStyleType(EStyle::Primary);
            auto *reset = new EButton(text("StartOver"), actions);
            reset->setObjectName("galleryFormReset");
            auto *state = new ETag(actions);
            state->setSize(ESize::Large);
            auto *editing = new ETag(actions);
            editing->setSize(ESize::Large);
            editing->setText(text("Edit"));
            editing->hide();
            actions->addWidget(validate);
            actions->addWidget(reset);
            actions->addWidget(state);
            actions->addWidget(editing);
            preview->addWidget(actions);
            const auto update = [email, details, state, text]
            {
                const int result = email->validationState();
                const auto message = email->message().isEmpty() ? text("UsedForAccountNotifications") : email->message();
                details->setModel({QVariantMap{{"label", text("Email")}, {"value", email->value()}},
                                   QVariantMap{{"label", text("Messages")}, {"value", message}}});
                state->setStyleType(result == 3 ? EStyle::Danger : result == 1 ? EStyle::Success : EStyle::Info);
                state->setText(text(result == 3 ? "ValidationFailed" : result == 1 ? "ValidFormat" : "Input"));
            };
            QObject::connect(qApp, &QApplication::focusChanged, editing,
                             [editing, input](QWidget *, QWidget *now) { editing->setVisible(now == input); });
            QObject::connect(email, &EFormItem::validated, details, update);
            QObject::connect(validate, &EButton::clicked, email, [email] { email->validate(); });
            QObject::connect(reset, &EButton::clicked, email, [email, update]
            {
                email->reset();
                update();
            });
            email->validate();
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QApplication>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *email = new EFormItem(preview);
email->setObjectName("galleryFormItem");
email->setMaximumWidth(560);
email->setLabelWidth(90);
email->setLabelPosition("left");
email->setLabelSuffix(text("Symbol6"));
email->layout()->setSpacing(8);
auto *input = new EInput(email);
input->setClearable(true);
input->setText("demo@example.com");
email->setField("email", text("Email"), input);
email->setSize(ESize::Large);
email->setRequired(true);
email->setRequiredMessage(text("EnterYourEmail"));
email->setHelpText(text("UsedForAccountNotifications"));
email->setShowSuccessState(true);
email->setValidateOnChange(true);
EFormRule format;
format.validator = [text](const QVariant &value, std::function<void(const QVariant &)> done)
{
    const bool valid = value.toString().indexOf('@') > 0;
    done(QVariantMap{{"valid", valid}, {"message", text(valid ? "ValidFormat" : "EnterAValidEmailAddress")}});
};
email->setValidationRules({format});
preview->addWidget(email);
auto *external = new EFormItem(preview);
external->setMaximumWidth(560);
external->setLabelWidth(90);
external->setLabelPosition("left");
external->setLabelSuffix(text("Symbol6"));
external->layout()->setSpacing(8);
auto *invalid = new EInput(external);
invalid->setText(text("ResetValue"));
external->setField("error", text("ExternalError"), invalid);
external->setSize(ESize::Large);
external->setError(text("ErrorReturnedByTheServer"));
preview->addWidget(external);
auto *details = new EDescriptions(preview);
details->setObjectName("galleryFormFeedback");
details->setMaximumWidth(560);
details->setColumns(1);
preview->addWidget(details);
auto *actions = new ESpace(preview);
actions->setSpacing(10);
auto *validate = new EButton(text("Validate"), actions);
validate->setObjectName("galleryFormValidate");
validate->setStyleType(EStyle::Primary);
auto *reset = new EButton(text("StartOver"), actions);
reset->setObjectName("galleryFormReset");
auto *state = new ETag(actions);
state->setSize(ESize::Large);
auto *editing = new ETag(actions);
editing->setSize(ESize::Large);
editing->setText(text("Edit"));
editing->hide();
actions->addWidget(validate);
actions->addWidget(reset);
actions->addWidget(state);
actions->addWidget(editing);
preview->addWidget(actions);
const auto update = [email, details, state, text]
{
    const int result = email->validationState();
    const auto message = email->message().isEmpty() ? text("UsedForAccountNotifications") : email->message();
    details->setModel({QVariantMap{{"label", text("Email")}, {"value", email->value()}},
                       QVariantMap{{"label", text("Messages")}, {"value", message}}});
    state->setStyleType(result == 3 ? EStyle::Danger : result == 1 ? EStyle::Success : EStyle::Info);
    state->setText(text(result == 3 ? "ValidationFailed" : result == 1 ? "ValidFormat" : "Input"));
};
QObject::connect(qApp, &QApplication::focusChanged, editing,
                 [editing, input](QWidget *, QWidget *now) { editing->setVisible(now == input); });
QObject::connect(email, &EFormItem::validated, details, update);
QObject::connect(validate, &EButton::clicked, email, [email] { email->validate(); });
QObject::connect(reset, &EButton::clicked, email, [email, update]
{
    email->reset();
    update();
});
email->validate();
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        else
        {
            {
                auto *preview = new EContainer(parent);
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(12);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
                auto *form = new EForm(preview);
                form->setModel({{"amount", 1.25}});
                auto *field  = new EFormItem(form);
                auto *amount = new ESpinBox(field);
                amount->setEditable(true);
                amount->setDecimals(2);
                amount->setRange(0, 10);
                amount->setSingleStep(0.25);
                field->setField("amount", text("Amount"), amount);
                field->setRequired(true);
                field->setRules({QVariantMap{{"type", "number"}, {"min", 0.25}, {"max", 10}}});
                auto *label = new EText(text("Amount"), field);
                auto font   = label->font();
                font.setBold(true);
                label->setFont(font);
                field->setLabelWidget(label);
                auto *error = new EText(field);
                error->setColor(EControlStyle::seed(5));
                field->setMessageWidget(error);
                form->addField(field);
                preview->addWidget(form);
                auto *submit = new EButton(text("ValidateSubmission"), preview);
                auto *status = new EText(preview);
                status->setMinimumHeight(status->fontMetrics().height());
                preview->contentLayout()->addWidget(submit, 0, Qt::AlignLeft);
                preview->addWidget(status);
                QObject::connect(submit, &EButton::clicked, form, &EForm::submit);
                QObject::connect(form, &EForm::submitted, status, [status, text](bool valid, const QVariantMap &)
                {
                    status->setText(text(valid ? "ValidatedSubmittedSignalEmitted" : "CheckTheField"));
                });
                cases.append(
                    {tr("TypedValuesAndCustomContent"),
                     QString::fromUtf8(R"CPP(#include <EUI.h>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *form = new EForm(preview);
form->setModel({{"amount", 1.25}});
auto *field  = new EFormItem(form);
auto *amount = new ESpinBox(field);
amount->setEditable(true);
amount->setDecimals(2);
amount->setRange(0, 10);
amount->setSingleStep(0.25);
field->setField("amount", text("Amount"), amount);
field->setRequired(true);
field->setRules({QVariantMap{{"type", "number"}, {"min", 0.25}, {"max", 10}}});
auto *label = new EText(text("Amount"), field);
auto font   = label->font();
font.setBold(true);
label->setFont(font);
field->setLabelWidget(label);
auto *error = new EText(field);
error->setColor(EControlStyle::seed(5));
field->setMessageWidget(error);
form->addField(field);
preview->addWidget(form);
auto *submit = new EButton(text("ValidateSubmission"), preview);
auto *status = new EText(preview);
status->setMinimumHeight(status->fontMetrics().height());
preview->contentLayout()->addWidget(submit, 0, Qt::AlignLeft);
preview->addWidget(status);
QObject::connect(submit, &EButton::clicked, form, &EForm::submit);
QObject::connect(form, &EForm::submitted, status, [status, text](bool valid, const QVariantMap &)
{
    status->setText(text(valid ? "ValidatedSubmittedSignalEmitted" : "CheckTheField"));
});
)CPP")
                         .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                     preview});
            }
            {
                auto *preview = new EContainer(parent);
                preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
                preview->contentLayout()->setAlignment(Qt::AlignTop);
                preview->setSpacing(20);
                preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
                const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
                auto *form = new EForm(preview);
                form->setSpacing(16);
                form->setMaximumWidth(620);
                form->setLabelWidth(90);
                form->setSize(ESize::Large);
                form->setLabelPosition("left");
                form->setLabelSuffix(text("Symbol6"));
                form->setValidateOnChange(true);
                form->setFocusFirstError(true);
                form->setModel({{"name", ""}, {"email", ""}});
                auto *nameField = new EFormItem(form);
                auto *nameInput = new EInput(nameField);
                nameInput->setClearable(true);
                nameInput->setPlaceholderText(text("NameIsRequired"));
                nameField->setField("name", text("Name2"), nameInput);
                nameField->setRequired(true);
                nameField->setRequiredMessage(text("NameIsRequired"));
                form->addField(nameField);
                auto *emailField = new EFormItem(form);
                auto *emailInput = new EInput(emailField);
                emailInput->setClearable(true);
                emailInput->setPlaceholderText(text("NameExampleCom"));
                emailField->setField("email", text("Email"), emailInput);
                emailField->setRules({QVariantMap{{"type", "email"}, {"message", text("EnterAValidEmailAddress")}}});
                form->addField(emailField);
                preview->addWidget(form);
                auto *actions  = new ESpace(preview);
                auto *validate = new EButton(text("Validate"), actions);
                auto *clear    = new EButton(text("ClearValidation"), actions);
                auto *focus    = new EButton(text("FocusFirstError"), actions);
                actions->setSpacing(10);
                validate->setStyleType(EStyle::Primary);
                actions->addWidget(validate);
                actions->addWidget(clear);
                actions->addWidget(focus);
                actions->setWrap(true);
                auto *status = new EText(actions);
                status->setObjectName("galleryFormStatus");
                status->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
                status->setColor(EControlStyle::tokens().textRegular);
                actions->addWidget(status);
                preview->addWidget(actions);
                const auto update = [form, status, text]
                {
                    status->setText(text(form->validating() ? "Validating" : form->valid() ? "AllFieldsPassedValidation"
                                                                                          : "CheckTheMessagesInTheForm"));
                };
                QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
                QObject::connect(clear, &EButton::clicked, form, [form, update]
                {
                    form->clearValidate();
                    update();
                });
                QObject::connect(focus, &EButton::clicked, form, [form] { form->scrollToField("name"); });
                QObject::connect(form, &EForm::fieldValidated, status, update);
                QObject::connect(form, &EForm::validatingChanged, status, update);
                form->validate();
                update();
                cases.append(
                    {tr("BasicUsage"),
                     QString::fromUtf8(R"CPP(#include <EUI.h>
#include <style/EControlStyle.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(20);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *form = new EForm(preview);
form->setSpacing(16);
form->setMaximumWidth(620);
form->setLabelWidth(90);
form->setSize(ESize::Large);
form->setLabelPosition("left");
form->setLabelSuffix(text("Symbol6"));
form->setValidateOnChange(true);
form->setFocusFirstError(true);
form->setModel({{"name", ""}, {"email", ""}});
auto *nameField = new EFormItem(form);
auto *nameInput = new EInput(nameField);
nameInput->setClearable(true);
nameInput->setPlaceholderText(text("NameIsRequired"));
nameField->setField("name", text("Name2"), nameInput);
nameField->setRequired(true);
nameField->setRequiredMessage(text("NameIsRequired"));
form->addField(nameField);
auto *emailField = new EFormItem(form);
auto *emailInput = new EInput(emailField);
emailInput->setClearable(true);
emailInput->setPlaceholderText(text("NameExampleCom"));
emailField->setField("email", text("Email"), emailInput);
emailField->setRules({QVariantMap{{"type", "email"}, {"message", text("EnterAValidEmailAddress")}}});
form->addField(emailField);
preview->addWidget(form);
auto *actions  = new ESpace(preview);
auto *validate = new EButton(text("Validate"), actions);
auto *clear    = new EButton(text("ClearValidation"), actions);
auto *focus    = new EButton(text("FocusFirstError"), actions);
actions->setSpacing(10);
validate->setStyleType(EStyle::Primary);
actions->addWidget(validate);
actions->addWidget(clear);
actions->addWidget(focus);
actions->setWrap(true);
auto *status = new EText(actions);
status->setObjectName("galleryFormStatus");
status->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
status->setColor(EControlStyle::tokens().textRegular);
actions->addWidget(status);
preview->addWidget(actions);
const auto update = [form, status, text]
{
    status->setText(text(form->validating() ? "Validating" : form->valid() ? "AllFieldsPassedValidation"
                                                                          : "CheckTheMessagesInTheForm"));
};
QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
QObject::connect(clear, &EButton::clicked, form, [form, update]
{
    form->clearValidate();
    update();
});
QObject::connect(focus, &EButton::clicked, form, [form] { form->scrollToField("name"); });
QObject::connect(form, &EForm::fieldValidated, status, update);
QObject::connect(form, &EForm::validatingChanged, status, update);
form->validate();
update();
)CPP")
                         .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                     preview});
            }
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *form = new EForm(preview);
            form->setMaximumWidth(480);
            form->setModel({{"name", ""}});
            form->setLabelPosition("top");
            auto *field = new EFormItem(form);
            auto *input = new EInput(field);
            input->setPlaceholderText(text("ProjectName"));
            field->setField("name", text("ProjectName"), input);
            field->setRequired(true);
            field->setRequiredMessage(text("Value1IsRequired").arg(text("ProjectName")));
            field->setHelpText(text("Use3To20Characters"));
            form->addField(field);
            field->setRules({QVariantMap{{"min", 3}, {"max", 20}, {"message", text("Enter3To20Characters")}}});
            preview->addWidget(form);
            auto *actions  = new ESpace(preview);
            auto *validate = new EButton(text("TableValidate"), actions);
            auto *reset    = new EButton(text("Reset"), actions);
            actions->setSpacing(16);
            validate->setStyleType(EStyle::Primary);
            QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
            QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
            actions->addWidget(validate);
            actions->addWidget(reset);
            preview->addWidget(actions);
            cases.append(
                {tr("RequiredValidation"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *form = new EForm(preview);
form->setMaximumWidth(480);
form->setModel({{"name", ""}});
form->setLabelPosition("top");
auto *field = new EFormItem(form);
auto *input = new EInput(field);
input->setPlaceholderText(text("ProjectName"));
field->setField("name", text("ProjectName"), input);
field->setRequired(true);
field->setRequiredMessage(text("Value1IsRequired").arg(text("ProjectName")));
field->setHelpText(text("Use3To20Characters"));
form->addField(field);
field->setRules({QVariantMap{{"min", 3}, {"max", 20}, {"message", text("Enter3To20Characters")}}});
preview->addWidget(form);
auto *actions  = new ESpace(preview);
auto *validate = new EButton(text("TableValidate"), actions);
auto *reset    = new EButton(text("Reset"), actions);
actions->setSpacing(16);
validate->setStyleType(EStyle::Primary);
QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
actions->addWidget(validate);
actions->addWidget(reset);
preview->addWidget(actions);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *form = new EForm(preview);
            form->setMaximumWidth(480);
            form->setModel({{"name", ""}});
            form->setLabelPosition("left");
            form->setLabelWidth(100);
            auto *field = new EFormItem(form);
            auto *input = new EInput(field);
            input->setPlaceholderText(text("ProjectName"));
            field->setField("name", text("ProjectName"), input);
            field->setRequired(true);
            field->setRequiredMessage(text("Value1IsRequired").arg(text("ProjectName")));
            field->setHelpText(text("Use3To20Characters"));
            form->addField(field);
            field->setRules({QVariantMap{{"min", 3}, {"max", 20}, {"message", text("Enter3To20Characters")}}});
            preview->addWidget(form);
            auto *actions  = new ESpace(preview);
            auto *validate = new EButton(text("TableValidate"), actions);
            auto *reset    = new EButton(text("Reset"), actions);
            actions->setSpacing(16);
            validate->setStyleType(EStyle::Primary);
            QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
            QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
            actions->addWidget(validate);
            actions->addWidget(reset);
            preview->addWidget(actions);
            cases.append(
                {tr("LabelAlignment"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *form = new EForm(preview);
form->setMaximumWidth(480);
form->setModel({{"name", ""}});
form->setLabelPosition("left");
form->setLabelWidth(100);
auto *field = new EFormItem(form);
auto *input = new EInput(field);
input->setPlaceholderText(text("ProjectName"));
field->setField("name", text("ProjectName"), input);
field->setRequired(true);
field->setRequiredMessage(text("Value1IsRequired").arg(text("ProjectName")));
field->setHelpText(text("Use3To20Characters"));
form->addField(field);
field->setRules({QVariantMap{{"min", 3}, {"max", 20}, {"message", text("Enter3To20Characters")}}});
preview->addWidget(form);
auto *actions  = new ESpace(preview);
auto *validate = new EButton(text("TableValidate"), actions);
auto *reset    = new EButton(text("Reset"), actions);
actions->setSpacing(16);
validate->setStyleType(EStyle::Primary);
QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
actions->addWidget(validate);
actions->addWidget(reset);
preview->addWidget(actions);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *form = new EForm(preview);
            form->setMaximumWidth(480);
            form->setModel({{"name", ""}});
            form->setValidateOnChange(true);
            auto *field = new EFormItem(form);
            field->setShowSuccessState(true);
            auto *input = new EInput(field);
            input->setPlaceholderText(text("ProjectName"));
            field->setField("name", text("ProjectName"), input);
            field->setRequired(true);
            field->setRequiredMessage(text("Value1IsRequired").arg(text("ProjectName")));
            field->setHelpText(text("Use3To20Characters"));
            form->addField(field);
            field->setRules({QVariantMap{{"min", 3}, {"max", 20}, {"message", text("Enter3To20Characters")}}});
            preview->addWidget(form);
            auto *actions  = new ESpace(preview);
            auto *validate = new EButton(text("TableValidate"), actions);
            auto *reset    = new EButton(text("Reset"), actions);
            actions->setSpacing(16);
            validate->setStyleType(EStyle::Primary);
            QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
            QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
            actions->addWidget(validate);
            actions->addWidget(reset);
            preview->addWidget(actions);
            cases.append(
                {tr("ValidationOnChange"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *form = new EForm(preview);
form->setMaximumWidth(480);
form->setModel({{"name", ""}});
form->setValidateOnChange(true);
auto *field = new EFormItem(form);
field->setShowSuccessState(true);
auto *input = new EInput(field);
input->setPlaceholderText(text("ProjectName"));
field->setField("name", text("ProjectName"), input);
field->setRequired(true);
field->setRequiredMessage(text("Value1IsRequired").arg(text("ProjectName")));
field->setHelpText(text("Use3To20Characters"));
form->addField(field);
field->setRules({QVariantMap{{"min", 3}, {"max", 20}, {"message", text("Enter3To20Characters")}}});
preview->addWidget(form);
auto *actions  = new ESpace(preview);
auto *validate = new EButton(text("TableValidate"), actions);
auto *reset    = new EButton(text("Reset"), actions);
actions->setSpacing(16);
validate->setStyleType(EStyle::Primary);
QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
actions->addWidget(validate);
actions->addWidget(reset);
preview->addWidget(actions);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *form = new EForm(preview);
            form->setMaximumWidth(480);
            form->setModel({{"name", ""}});
            form->setDisabled(true);
            form->setHideRequiredAsterisk(true);
            auto *field = new EFormItem(form);
            auto *input = new EInput(field);
            input->setPlaceholderText(text("ProjectName"));
            field->setField("name", text("ProjectName"), input);
            field->setRequired(true);
            field->setRequiredMessage(text("Value1IsRequired").arg(text("ProjectName")));
            field->setHelpText(text("Use3To20Characters"));
            form->addField(field);
            field->setRules({QVariantMap{{"min", 3}, {"max", 20}, {"message", text("Enter3To20Characters")}}});
            preview->addWidget(form);
            auto *actions  = new ESpace(preview);
            auto *validate = new EButton(text("TableValidate"), actions);
            auto *reset    = new EButton(text("Reset"), actions);
            actions->setSpacing(16);
            validate->setStyleType(EStyle::Primary);
            QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
            QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
            actions->addWidget(validate);
            actions->addWidget(reset);
            preview->addWidget(actions);
            cases.append(
                {tr("DisabledForm"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *form = new EForm(preview);
form->setMaximumWidth(480);
form->setModel({{"name", ""}});
form->setDisabled(true);
form->setHideRequiredAsterisk(true);
auto *field = new EFormItem(form);
auto *input = new EInput(field);
input->setPlaceholderText(text("ProjectName"));
field->setField("name", text("ProjectName"), input);
field->setRequired(true);
field->setRequiredMessage(text("Value1IsRequired").arg(text("ProjectName")));
field->setHelpText(text("Use3To20Characters"));
form->addField(field);
field->setRules({QVariantMap{{"min", 3}, {"max", 20}, {"message", text("Enter3To20Characters")}}});
preview->addWidget(form);
auto *actions  = new ESpace(preview);
auto *validate = new EButton(text("TableValidate"), actions);
auto *reset    = new EButton(text("Reset"), actions);
actions->setSpacing(16);
validate->setStyleType(EStyle::Primary);
QObject::connect(validate, &EButton::clicked, form, [form] { form->validate(); });
QObject::connect(reset, &EButton::clicked, form, [form] { form->resetFields(); });
actions->addWidget(validate);
actions->addWidget(reset);
preview->addWidget(actions);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        if (name == "EFormItem")
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *item = new EFormItem(preview);
            item->setMaximumWidth(420);
            auto *field = new EInput(item);
            field->setFixedWidth(280);
            field->setPlaceholderText("Click Account to focus");
            item->setField("account", "Account", field);
            preview->addWidget(item);
            cases.append(
                {tr("AssociatedLabelAndFocus"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *item = new EFormItem(preview);
item->setMaximumWidth(420);
auto *field = new EInput(item);
field->setFixedWidth(280);
field->setPlaceholderText("Click Account to focus");
item->setField("account", "Account", field);
preview->addWidget(item);
)CPP"),
                 preview});
        }
        else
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
                     "suffix->font();\nfont.setPixelSize(12);\nsuffix->setFont(font);"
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
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(12);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *field = new EAutocomplete(preview);
            field->setMaximumWidth(400);
            field->setObjectName("webFormAutocomplete");
            field->setDebounce(250);
            field->setHighlightFirstItem(true);
            field->setPlaceholderText(text("TypeQtQMLOrQuick"));
            field->setSuggestions({"Qt", "QML", "Qt Quick", "Qt Creator"});
            preview->addWidget(field);
            cases.append(
                {tr("BasicUsage"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *field = new EAutocomplete(preview);
field->setMaximumWidth(400);
field->setObjectName("webFormAutocomplete");
field->setDebounce(250);
field->setHighlightFirstItem(true);
field->setPlaceholderText(text("TypeQtQMLOrQuick"));
field->setSuggestions({"Qt", "QML", "Qt Quick", "Qt Creator"});
preview->addWidget(field);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(12);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
            auto *field = new EAutocomplete(preview);
            field->setMaximumWidth(420);
            field->setObjectName("webUploadAutocomplete");
            field->setDebounce(120);
            field->setShowArrow(true);
            field->setHeaderWidget(new EText(text("CitySuggestions"), field));
            field->setFooterWidget(new EText(text("CyclesThroughSuggestionsEnterSelects"), field));
            field->setLoadingWidget(new EText(text("SearchingCities"), field));
            field->setPlaceholderText(text("SearchCitiesAndSelectWithArrowKeys"));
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
            field->setOptionDelegate(new CityDelegate(field));
            field->setTextRole("name");
            field->setHighlightFirstItem(true);
            field->setFetchSuggestions(
                [field](const QString &query, std::function<void(const QVariantList &)> done)
                {
                    QTimer::singleShot(0, field, [query, done]
                    {
                        QVariantList items;
                        const auto append = [&](const QString &name, const QString &country)
                        {
                            if (name.contains(query, Qt::CaseInsensitive))
                                items.append(QVariantMap{{"name", name}, {"country", country}});
                        };
                        append("Shanghai", "China");
                        append("Singapore", "Singapore");
                        append("Seattle", "USA");
                        done(items);
                    });
                });
            preview->addWidget(field);
            auto *current = new EText(text("CurrentText"), preview);
            current->setObjectName("galleryCityQuery");
            preview->addWidget(current);
            QObject::connect(field, &EInput::textChanged, current, [current, text](const QString &value)
            {
                current->setText(text("CurrentText") + value);
            });
            cases.append(
                {tr("CustomSuggestionsLoadingAndKeyboardNavigation"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>
#include <QTimer>
#include <QStyledItemDelegate>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(12);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
auto *field = new EAutocomplete(preview);
field->setMaximumWidth(420);
field->setObjectName("webUploadAutocomplete");
field->setDebounce(120);
field->setShowArrow(true);
field->setHeaderWidget(new EText(text("CitySuggestions"), field));
field->setFooterWidget(new EText(text("CyclesThroughSuggestionsEnterSelects"), field));
field->setLoadingWidget(new EText(text("SearchingCities"), field));
field->setPlaceholderText(text("SearchCitiesAndSelectWithArrowKeys"));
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
field->setOptionDelegate(new CityDelegate(field));
field->setTextRole("name");
field->setHighlightFirstItem(true);
field->setFetchSuggestions(
    [field](const QString &query, std::function<void(const QVariantList &)> done)
    {
        QTimer::singleShot(0, field, [query, done]
        {
            QVariantList items;
            const auto append = [&](const QString &name, const QString &country)
            {
                if (name.contains(query, Qt::CaseInsensitive))
                    items.append(QVariantMap{{"name", name}, {"country", country}});
            };
            append("Shanghai", "China");
            append("Singapore", "Singapore");
            append("Seattle", "USA");
            done(items);
        });
    });
preview->addWidget(field);
auto *current = new EText(text("CurrentText"), preview);
current->setObjectName("galleryCityQuery");
preview->addWidget(current);
QObject::connect(field, &EInput::textChanged, current, [current, text](const QString &value)
{
    current->setText(text("CurrentText") + value);
});
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *field = new EAutocomplete(preview);
            field->setMaximumWidth(280);
            field->setClearable(true);
            field->setPlaceholderText(EConfigProvider::textFor(preview, "TypeQtOrQml"));
            field->setSuggestions({"QML", "Qt Quick", "Qt Widgets", "Qt Creator"});
            preview->addWidget(field);
            cases.append(
                {tr("InputSuggestions"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *field = new EAutocomplete(preview);
field->setMaximumWidth(280);
field->setClearable(true);
field->setPlaceholderText(EConfigProvider::textFor(preview, "TypeQtOrQml"));
field->setSuggestions({"QML", "Qt Quick", "Qt Widgets", "Qt Creator"});
preview->addWidget(field);
)CPP")
                     .replace("const bool chinese = true",
                              chinese ? "const bool chinese = true" : "const bool chinese = false"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *field = new EAutocomplete(preview);
            field->setMaximumWidth(480);
            field->setTriggerOnFocus(true);
            field->setHighlightFirstItem(true);
            field->setSuggestions({"QML", "Qt Quick", "Qt Widgets", "C++"});
            preview->addWidget(field);
            cases.append(
                {tr("ReadOnlyAndDisabled"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *field = new EAutocomplete(preview);
field->setMaximumWidth(480);
field->setTriggerOnFocus(true);
field->setHighlightFirstItem(true);
field->setSuggestions({"QML", "Qt Quick", "Qt Widgets", "C++"});
preview->addWidget(field);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            auto *field = new EAutocomplete(preview);
            field->setMaximumWidth(480);
            field->setTextRole("name");
            field->setSelectWhenUnmatched(true);
            field->setModel({QVariantMap{{"name", "Alpha"}, {"id", "a"}}, QVariantMap{{"name", "Beta"}, {"id", "b"}}});
            preview->addWidget(field);
            cases.append(
                {tr("SelectionBinding"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
auto *field = new EAutocomplete(preview);
field->setMaximumWidth(480);
field->setTextRole("name");
field->setSelectWhenUnmatched(true);
field->setModel({QVariantMap{{"name", "Alpha"}, {"id", "a"}}, QVariantMap{{"name", "Beta"}, {"id", "b"}}});
preview->addWidget(field);
)CPP"),
                 preview});
        }
        {
            auto *preview = new EContainer(parent);
            preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
            preview->contentLayout()->setAlignment(Qt::AlignTop);
            preview->setSpacing(16);
            preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
            auto *field = new EAutocomplete(preview);
            field->setMaximumWidth(480);
            field->setDebounce(300);
            field->setPopupWidth(300);
            field->setPopupMaxHeight(120);
            field->setFitInputWidth(false);
            field->setSuggestions({EConfigProvider::textFor(preview, "Design"), "Develop", "Deploy"});
            preview->addWidget(field);
            cases.append(
                {tr("KeyboardNavigation"),
                 QString::fromUtf8(R"CPP(#include <EUI.h>

using namespace EUI;
const bool chinese = true;

auto *preview = new EContainer(parent);
preview->contentLayout()->setContentsMargins(0, 0, 0, 0);
preview->contentLayout()->setAlignment(Qt::AlignTop);
preview->setSpacing(16);
preview->setLocale(chinese ? QLocale(QLocale::Chinese) : QLocale(QLocale::English));
auto *field = new EAutocomplete(preview);
field->setMaximumWidth(480);
field->setDebounce(300);
field->setPopupWidth(300);
field->setPopupMaxHeight(120);
field->setFitInputWidth(false);
field->setSuggestions({EConfigProvider::textFor(preview, "Design"), "Develop", "Deploy"});
preview->addWidget(field);
)CPP")
                     .replace("const bool chinese = true;", chinese ? "const bool chinese = true;" : "const bool chinese = false;"),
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
