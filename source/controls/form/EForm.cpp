#include <cmath>
#include <QEvent>
#include <QStyle>
#include <memory>
#include <QThread>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QApplication>
#include <QMetaProperty>
#include <QRegularExpression>

#include "EFormControls.h"
#include "../../style/ETheme.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
namespace
{
bool fieldValidationEnabled(const QWidget *control)
{
    const auto enabled = control ? control->property("validateEvent") : QVariant();
    return enabled.userType() != QMetaType::Bool || enabled.toBool();
}

QVariant pathValue(const QVariant &object, const QStringList &segments)
{
    QVariant current = object;
    for (const auto &segment : segments)
    {
        if (current.userType() == QMetaType::QVariantList || current.userType() == QMetaType::QStringList)
        {
            bool ok         = false;
            const int index = segment.toInt(&ok);
            const auto list = current.toList();
            if (!ok || index < 0 || index >= list.size())
                return {};
            current = list.at(index);
        }
        else
            current = current.toMap().value(segment);
    }
    return current;
}
bool writePath(QVariant &object, const QStringList &segments, int depth, const QVariant &value)
{
    if (depth == segments.size())
    {
        object = value;
        return true;
    }
    const auto key    = segments.at(depth);
    bool numeric      = false;
    const int index   = key.toInt(&numeric);
    const bool isList = object.userType() == QMetaType::QVariantList || object.userType() == QMetaType::QStringList;
    if (isList || (!object.isValid() && numeric))
    {
        auto list = object.toList();
        if (!numeric || index < 0 || index > list.size())
            return false;
        if (index == list.size())
            list.append(QVariant());
        if (!writePath(list[index], segments, depth + 1, value))
            return false;
        object = list;
        return true;
    }
    if (object.isValid() && object.userType() != QMetaType::QVariantMap)
        return false;
    auto map       = object.toMap();
    QVariant child = map.value(key);
    if (!writePath(child, segments, depth + 1, value))
        return false;
    map.insert(key, child);
    object = map;
    return true;
}
QVariant lookup(const QVariantMap &object, const QString &key)
{
    return object.contains(key) ? object.value(key) : pathValue(object, key.split('.'));
}
QVariantList ruleList(const QVariant &value)
{
    return value.userType() == QMetaType::QVariantMap ? QVariantList{value} : value.toList();
}
bool emptyValue(const QVariant &value)
{
    return !value.isValid() || value.isNull() || (value.userType() == QMetaType::Bool && !value.toBool()) ||
           (value.userType() == QMetaType::QString && value.toString().trimmed().isEmpty()) ||
           ((value.userType() == QMetaType::QVariantList || value.userType() == QMetaType::QStringList) &&
            value.toList().isEmpty());
}
bool triggerMatches(const QVariantMap &rule, const QString &trigger)
{
    if (trigger.isEmpty() || trigger == "submit" || !rule.contains("trigger"))
        return true;
    const auto triggers = rule.value("trigger");
    return triggers.userType() == QMetaType::QString ? triggers.toString() == trigger
                                                     : triggers.toStringList().contains(trigger);
}
QString ruleError(const QVariantMap &rule, const QVariant &value)
{
    const auto fail = [&rule](const QString &fallback)
    { return rule.value("message").toString().isEmpty() ? fallback : rule.value("message").toString(); };
    if (emptyValue(value))
        return rule.value("required").toBool() ? fail(EFormItem::tr("This field is required")) : QString();
    const int type     = value.userType();
    const bool numeric = type == QMetaType::Int || type == QMetaType::UInt || type == QMetaType::LongLong ||
                         type == QMetaType::ULongLong || type == QMetaType::Double || type == QMetaType::Float;
    const bool array    = type == QMetaType::QVariantList || type == QMetaType::QStringList;
    const auto expected = rule.value("type").toString().toLower();
    bool valid          = true;
    if (expected == "string")
        valid = type == QMetaType::QString;
    else if (expected == "number" || expected == "float" || expected == "integer")
        valid = numeric && std::isfinite(value.toDouble()) &&
                (expected != "integer" || std::floor(value.toDouble()) == value.toDouble());
    else if (expected == "boolean")
        valid = type == QMetaType::Bool;
    else if (expected == "array")
        valid = array;
    else if (expected == "object")
        valid = type == QMetaType::QVariantMap;
    else if (expected == "email")
        valid = type == QMetaType::QString &&
                QRegularExpression("^[^\\s@]+@[^\\s@]+\\.[^\\s@]+$").match(value.toString()).hasMatch();
    else if (expected == "url")
        valid = type == QMetaType::QString &&
                QRegularExpression("^(https?|ftp)://[^\\s]+$", QRegularExpression::CaseInsensitiveOption)
                    .match(value.toString())
                    .hasMatch();
    if (!valid)
        return fail(EFormItem::tr("Invalid value type"));
    if (rule.value("whitespace").toBool() && type == QMetaType::QString && value.toString().trimmed().isEmpty())
        return fail(EFormItem::tr("Value cannot contain only whitespace"));
    const double amount = array                        ? value.toList().size()
                          : type == QMetaType::QString ? value.toString().size()
                                                       : value.toDouble();
    if (rule.contains("len") && amount != rule.value("len").toDouble())
        return fail(EFormItem::tr("Length must be %1").arg(rule.value("len").toString()));
    if (rule.contains("min") && amount < rule.value("min").toDouble())
        return fail(EFormItem::tr("Value or length must be at least %1").arg(rule.value("min").toString()));
    if (rule.contains("max") && amount > rule.value("max").toDouble())
        return fail(EFormItem::tr("Value or length must not exceed %1").arg(rule.value("max").toString()));
    if (rule.contains("pattern"))
    {
        const auto pattern    = rule.value("pattern");
        const auto expression = pattern.userType() == QMetaType::QRegularExpression
                                    ? pattern.value<QRegularExpression>()
                                    : QRegularExpression(pattern.toString());
        if (!expression.isValid())
            return fail(expression.errorString());
        if (!expression.match(value.toString()).hasMatch())
            return fail(EFormItem::tr("Value has an invalid format"));
    }
    const auto allowed = rule.value("enum", rule.value("oneOf"));
    if (allowed.isValid())
    {
        bool matched = false;
        for (const auto &candidate : allowed.toList())
        {
            const bool candidateArray =
                candidate.userType() == QMetaType::QStringList || candidate.userType() == QMetaType::QVariantList;
            const bool strictType = type == QMetaType::Bool || type == QMetaType::QString ||
                                    candidate.userType() == QMetaType::Bool ||
                                    candidate.userType() == QMetaType::QString;
            matched = matched || (strictType                ? type == candidate.userType() && candidate == value
                                  : array && candidateArray ? candidate.toList() == value.toList()
                                                            : candidate == value);
        }
        if (!matched)
            return fail(EFormItem::tr("Value is not allowed"));
    }
    return {};
}
}

EFormItem::EFormItem(QWidget *parent) : QWidget(parent), m_error(new EText(this)), m_label(new ELabel(this))
{
    auto *grid = new QGridLayout(this);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(6);
    auto *labelRow = new QWidget(this);
    labelRow->setObjectName("formItemLabelRow");
    auto *labelLayout = new QHBoxLayout(labelRow);
    labelLayout->setContentsMargins(0, 0, 0, 0);
    labelLayout->setSpacing(2);
    labelLayout->setAlignment(Qt::AlignLeading | Qt::AlignVCenter);
    auto *required = new EText("*", labelRow);
    required->setObjectName("formItemRequired");
    required->setColor(QColor("#f56c6c"));
    m_label->setParent(labelRow);
    m_label->setTextFormat(Qt::PlainText);
    m_error->setWordWrap(true);
    m_error->setObjectName("formItemMessage");
    connect(ETheme::instance(), &ETheme::changed, this, &EFormItem::refreshValidation);
    connect(qApp,
            &QApplication::focusChanged,
            this,
            [this](QWidget *old, QWidget *now)
            {
                if (m_control && old && (old == m_control || m_control->isAncestorOf(old)) &&
                    (!now || (now != m_control && !m_control->isAncestorOf(now))) && m_validateEvent)
                    scheduleValidation("blur");
            });
    rebuildLayout();
}
EFormItem::~EFormItem()
{
    cancelValidation();
}
QString EFormItem::key() const
{
    return m_key;
}
bool EFormItem::validating() const
{
    return m_validating;
}
int EFormItem::validationState() const
{
    return m_validationState;
}
void EFormItem::setSize(ESize size)
{
    const QPointer<EFormItem> guard(this);
    m_size = size;
    m_label->setFont(EControlStyle::font(int(size)));
    if (!guard)
        return;
    QFont messageFont = EControlStyle::font(int(size));
    messageFont.setPixelSize(qMax(10, messageFont.pixelSize() - 2));
    m_error->setFont(messageFont);
    if (!guard)
        return;
    if (m_control)
    {
        const auto control  = m_control;
        const auto applying = control->property("euiApplyingConfig");
        control->setProperty("euiApplyingConfig", true);
        if (!guard || !control || control != m_control)
            return;
        EControlStyle::applySize(control, int(size));
        if (!guard || !control || control != m_control)
            return;
        control->setProperty("euiApplyingConfig", applying);
        if (!guard || !control || control != m_control)
            return;
    }
    rebuildLayout();
}
QString EFormItem::message() const
{
    return m_message;
}
void EFormItem::setRequired(bool required)
{
    m_required = required;
    rebuildLayout();
}
void EFormItem::setResettable(bool enabled)
{
    m_resettable = enabled;
}
void EFormItem::setShowMessage(bool enabled)
{
    m_showMessage = enabled;
    refreshValidation();
}
void EFormItem::setInlineMessage(bool enabled)
{
    m_inlineMessage = enabled;
    rebuildLayout();
}
void EFormItem::setLabelWidth(int width)
{
    m_labelWidth = qMax(0, width);
    rebuildLayout();
}
void EFormItem::setLabelPosition(const QString &position)
{
    if (position != "top" && position != "left" && position != "right")
        return;
    m_labelPosition = position;
    rebuildLayout();
}
void EFormItem::setLabelSuffix(const QString &suffix)
{
    m_labelSuffix = suffix;
    rebuildLayout();
}
void EFormItem::setRequiredAsteriskPosition(const QString &position)
{
    m_asteriskPosition = position == "right" ? "right" : "left";
    rebuildLayout();
}
void EFormItem::setHideRequiredAsterisk(bool hidden)
{
    m_hideRequiredAsterisk = hidden;
    rebuildLayout();
}
void EFormItem::setHelpText(const QString &text)
{
    m_helpText = text;
    refreshValidation();
}
void EFormItem::setRequiredMessage(const QString &message)
{
    m_requiredMessage = message;
}
void EFormItem::setError(const QString &message)
{
    if (!cancelValidation())
        return;
    m_errorText       = message;
    m_message         = message;
    m_valid           = message.isEmpty();
    m_validationState = message.isEmpty() ? 0 : 3;
    refreshValidation();
}
void EFormItem::setValidateEvent(bool enabled)
{
    m_validateEvent = enabled;
}
void EFormItem::setShowSuccessState(bool enabled)
{
    m_showSuccessState = enabled;
}
void EFormItem::setValidateOnChange(bool enabled)
{
    m_validateOnChange = enabled;
}
void EFormItem::setInheritFormConfig(bool enabled)
{
    m_inheritFormConfig = enabled;
    if (enabled && m_form)
        m_form->syncFields();
}
void EFormItem::setValueProperty(const QByteArray &property)
{
    m_valueProperty = property;
    if (m_control)
    {
        const auto name  = m_key;
        const auto label = m_labelText;
        setField(name, label, m_control);
    }
}
void EFormItem::setValidator(std::function<QString(const QVariant &)> validator)
{
    m_validator = std::move(validator);
}
void EFormItem::setRules(const QVariantList &rules)
{
    QList<EFormRule> converted;
    for (const auto &rule : rules)
        converted.append({rule.toMap(), {}, {}});
    setValidationRules(converted);
}
void EFormItem::setValidationRules(const QList<EFormRule> &rules)
{
    if (!cancelValidation())
        return;
    m_rules = rules;
    rebuildLayout();
    if (m_form && m_form->m_validateOnRuleChange)
        scheduleValidation(QString());
}
void EFormItem::setLabelWidget(QWidget *widget)
{
    if (m_labelWidget && m_labelWidget != widget)
    {
        layout()->removeWidget(m_labelWidget);
        m_labelWidget->setParent(nullptr);
    }
    m_labelWidget = widget;
    rebuildLayout();
}
void EFormItem::setMessageWidget(QWidget *widget)
{
    if (m_messageWidget && m_messageWidget != widget)
    {
        layout()->removeWidget(m_messageWidget);
        m_messageWidget->setParent(nullptr);
    }
    m_messageWidget = widget;
    rebuildLayout();
}
QByteArray EFormItem::valueProperty() const
{
    if (!m_control)
        return {};
    if (!m_valueProperty.isEmpty())
        return m_valueProperty;
    if (qobject_cast<QTextEdit *>(m_control))
        return "plainText";
    for (const auto *name : {"modelValue", "numberValue", "value", "checked", "text"})
        if (m_control->metaObject()->indexOfProperty(name) >= 0)
            return name;
    return m_control->metaObject()->userProperty().name();
}
QVariant EFormItem::value() const
{
    if (!m_control)
        return {};
    if (auto *select = qobject_cast<ESelect *>(m_control); select && m_valueProperty.isEmpty())
        return select->value();
    if (auto *combo = qobject_cast<QComboBox *>(m_control); combo && m_valueProperty.isEmpty())
        return combo->currentData().isValid() ? combo->currentData() : QVariant(combo->currentText());
    if (auto *group = qobject_cast<ECheckBoxGroup *>(m_control))
        return group->selectedValues();
    if (auto *group = qobject_cast<ERadioGroup *>(m_control))
        return group->selectedValue();
    return m_control->property(valueProperty());
}
void EFormItem::setValue(const QVariant &value)
{
    if (!m_control)
        return;
    if (auto *select = qobject_cast<ESelect *>(m_control); select && m_valueProperty.isEmpty())
        select->setValue(value);
    else if (auto *combo = qobject_cast<QComboBox *>(m_control); combo && m_valueProperty.isEmpty())
    {
        int index = combo->findData(value);
        if (index < 0)
            index = combo->findText(value.toString());
        combo->setCurrentIndex(index);
        if (index < 0 && combo->isEditable())
            combo->setEditText(value.toString());
    }
    else if (auto *group = qobject_cast<ECheckBoxGroup *>(m_control))
        group->setSelectedValues(value.toList());
    else if (auto *radioGroup = qobject_cast<ERadioGroup *>(m_control))
        radioGroup->setSelectedValue(value);
    else
        m_control->setProperty(valueProperty(), value);
    fieldChanged();
}
void EFormItem::setField(const QString &key, const QString &label, QWidget *control)
{
    if (!control)
        return;
    if (!cancelValidation())
        return;
    for (const auto &connection : m_connections)
        disconnect(connection);
    m_connections.clear();
    if (m_control)
    {
        m_control->removeEventFilter(this);
        if (m_control != control)
        {
            layout()->removeWidget(m_control);
            m_control->setParent(nullptr);
        }
    }
    m_key       = key;
    m_labelText = label;
    m_control   = control;
    m_label->setBuddy(control);
    control->installEventFilter(this);
    const auto property = control->metaObject()->property(control->metaObject()->indexOfProperty(valueProperty()));
    const auto slot     = metaObject()->method(metaObject()->indexOfSlot("observedValueChanged()"));
    if (property.hasNotifySignal())
        m_connections.append(connect(control, property.notifySignal(), this, slot));
    if (auto *edit = qobject_cast<QTextEdit *>(control))
        m_connections.append(connect(edit, &QTextEdit::textChanged, this, &EFormItem::fieldChanged));
    if (auto *combo = qobject_cast<QComboBox *>(control))
    {
        m_connections.append(
            connect(combo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &EFormItem::fieldChanged));
        m_connections.append(connect(combo, &QComboBox::editTextChanged, this, &EFormItem::fieldChanged));
    }
    if (auto *group = qobject_cast<ECheckBoxGroup *>(control))
        m_connections.append(connect(group, &ECheckBoxGroup::changed, this, &EFormItem::fieldChanged));
    if (auto *group = qobject_cast<ERadioGroup *>(control))
        m_connections.append(connect(group, &ERadioGroup::changed, this, &EFormItem::fieldChanged));
    captureInitialValue();
    setSize(m_size);
}
void EFormItem::observedValueChanged()
{
    fieldChanged();
}
void EFormItem::fieldChanged()
{
    const auto current = value();
    if (current == m_observedValue)
        return;
    m_observedValue = current;
    const QPointer<EFormItem> guard(this);
    if (!cancelValidation())
        return;
    if (!guard)
        return;
    emit valueChanged(current);
    if (!guard)
        return;
    if (!m_resetting && m_validateEvent)
        scheduleValidation("change");
}
void EFormItem::captureInitialValue()
{
    m_initial       = value();
    m_observedValue = m_initial;
}
void EFormItem::setInitialValue(const QVariant &value)
{
    m_initial = value;
}
void EFormItem::reset()
{
    if (!cancelValidation())
        return;
    m_resetting = true;
    if (m_resettable)
        setValue(m_initial);
    m_resetting = false;
    clearValidation();
}
void EFormItem::clearValidation()
{
    if (!cancelValidation())
        return;
    m_message.clear();
    m_valid           = true;
    m_validationState = 0;
    refreshValidation();
}
bool EFormItem::cancelValidation()
{
    const auto revision = ++m_revision;
    const QPointer<EFormItem> guard(this);
    const auto callback      = std::move(m_pending);
    const bool wasValidating = m_validating;
    m_validating             = false;
    if (wasValidating)
        emit validatingChanged(false);
    if (callback)
        callback(false, QString(), true);
    return guard && revision == m_revision;
}
void EFormItem::focusControl()
{
    if (m_control)
        m_control->setFocus();
}
bool EFormItem::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_control && event->type() == QEvent::FocusOut && m_validateEvent)
        scheduleValidation("blur");
    return QWidget::eventFilter(object, event);
}
void EFormItem::scheduleValidation(const QString &trigger)
{
    const auto rules = effectiveRules();
    bool matches     = trigger.isEmpty() || m_validateOnChange;
    for (const auto &rule : rules)
        matches = matches || triggerMatches(rule.options, trigger);
    if (!matches || !m_validateEvent || !fieldValidationEnabled(m_control))
        return;
    const auto revision = m_revision;
    QTimer::singleShot(0,
                       this,
                       [this, revision, trigger]
                       {
                           if (revision == m_revision && !m_resetting && m_validateEvent &&
                               fieldValidationEnabled(m_control))
                               validateAsync({}, trigger);
                       });
}

QList<EFormRule> EFormItem::effectiveRules() const
{
    QList<EFormRule> result;
    if (m_form)
        for (const auto &rule : ruleList(lookup(m_form->m_rules, m_key)))
            result.append({rule.toMap(), {}, {}});
    result.append(m_rules);
    bool requiredRule = false;
    for (const auto &rule : result)
        requiredRule = requiredRule || rule.options.value("required").toBool();
    if (m_required && !requiredRule)
        result.prepend({{{"required", true},
                         {"message", m_requiredMessage.isEmpty() ? tr("This field is required") : m_requiredMessage}},
                        {},
                        {}});
    if (m_validator)
    {
        const auto validator = m_validator;
        result.append({{}, {}, [validator](const QVariant &value, std::function<void(const QVariant &)> done) {
                           done(validator(value));
                       }});
    }
    return result;
}
bool EFormItem::validate()
{
    return validateAsync({}, "submit");
}
bool EFormItem::validateAsync(std::function<void(bool, const QString &, bool)> callback, const QString &trigger)
{
    const QPointer<EFormItem> guard(this);
    const quint64 revision = m_revision + 1;
    cancelValidation();
    if (!guard || m_revision != revision)
    {
        if (callback)
            callback(false, QString(), true);
        return false;
    }
    m_pending      = std::move(callback);
    m_successState = 0;
    m_successMessage.clear();
    m_activeRules.clear();
    for (const auto &rule : effectiveRules())
        if (triggerMatches(rule.options, trigger))
            m_activeRules.append(rule);
    if (!m_control || !m_errorText.isEmpty())
    {
        finishValidation(revision, false, m_control ? m_errorText : tr("No input control"));
        return false;
    }
    if (m_activeRules.isEmpty() && !trigger.isEmpty() && trigger != "submit")
    {
        const auto done = std::move(m_pending);
        if (done)
            done(true, QString(), false);
        return true;
    }
    m_validating = true;
    emit validatingChanged(true);
    if (!guard || revision != m_revision)
        return false;
    runRule(0, revision, value());
    return guard && !m_validating && m_valid;
}
void EFormItem::runRule(int index, quint64 revision, const QVariant &value)
{
    if (m_revision != revision)
        return;
    if (index >= m_activeRules.size())
    {
        finishValidation(revision, true, m_successMessage, m_successState);
        return;
    }
    const auto rule = m_activeRules.at(index);
    const QPointer<EFormItem> guard(this);
    try
    {
        const QVariant current = rule.transform ? rule.transform(value) : value;
        if (!guard || revision != m_revision)
            return;
        const auto error = ruleError(rule.options, current);
        if (!error.isEmpty())
        {
            finishValidation(revision, false, error);
            return;
        }
        if (!rule.validator)
        {
            runRule(index + 1, revision, value);
            return;
        }
        auto completed = std::make_shared<bool>(false);
        rule.validator(current,
                       [guard, completed, index, revision, value, rule](const QVariant &result)
                       {
                           if (!guard)
                               return;
                           const auto deliver = [guard, completed, index, revision, value, rule, result]
                           {
                               if (!guard || *completed || revision != guard->m_revision)
                                   return;
                               *completed = true;
                               bool valid = true;
                               int state  = 0;
                               QString message;
                               if (result.userType() == QMetaType::Bool)
                                   valid = result.toBool();
                               else if (result.userType() == QMetaType::QString)
                               {
                                   message = result.toString();
                                   valid   = message.isEmpty();
                               }
                               else if (result.userType() == QMetaType::QVariantMap)
                               {
                                   const auto map = result.toMap();
                                   valid          = map.value("valid").toBool();
                                   state          = qBound(0, map.value("state").toInt(), 3);
                                   message        = map.value("message").toString();
                               }
                               if (valid)
                               {
                                   if (state != 0 || !message.isEmpty())
                                   {
                                       guard->m_successState   = state;
                                       guard->m_successMessage = message;
                                   }
                                   guard->runRule(index + 1, revision, value);
                               }
                               else
                               {
                                   if (message.isEmpty())
                                       message =
                                           rule.options.value("message", EFormItem::tr("Validation failed")).toString();
                                   guard->finishValidation(revision, false, message, state);
                               }
                           };
                           if (QThread::currentThread() == guard->thread())
                               deliver();
                           else
                               QMetaObject::invokeMethod(guard, deliver, Qt::QueuedConnection);
                       });
    }
    catch (const std::exception &error)
    {
        if (guard)
            guard->finishValidation(revision, false, QString::fromUtf8(error.what()));
    }
    catch (...)
    {
        if (guard)
            guard->finishValidation(revision, false, tr("Validation failed"));
    }
}
void EFormItem::finishValidation(quint64 revision, bool valid, const QString &message, int state)
{
    if (revision != m_revision)
        return;
    ++m_revision;
    const auto callback = std::move(m_pending);
    m_message           = message;
    m_validating        = false;
    m_valid             = valid;
    m_validationState   = state ? state : valid ? m_showSuccessState ? 1 : 0 : 3;
    const QPointer<EFormItem> guard(this);
    refreshValidation();
    if (!guard)
        return;
    if (m_revision != revision + 1)
    {
        if (callback)
            callback(false, QString(), true);
        return;
    }
    emit validatingChanged(false);
    if (!guard)
        return;
    emit validated(valid, message);
    if (callback)
        callback(valid, message, false);
}
void EFormItem::refreshValidation()
{
    const QPointer<EFormItem> guard(this);
    const auto revision = m_revision;
    const auto message  = m_validationState != 0 && !m_message.isEmpty() ? m_message : m_helpText;
    m_error->setText(message);
    m_error->setVisible(m_showMessage && !message.isEmpty() && !m_messageWidget);
    const QColor color = m_validationState == 1   ? QColor("#67c23a")
                         : m_validationState == 2 ? QColor("#e6a23c")
                         : m_validationState == 3 ? QColor("#f56c6c")
                                                  : QColor("#a8abb2");
    static_cast<EText *>(m_error)->setColor(color);
    setAccessibleDescription(message);
    if (m_messageWidget)
    {
        const auto widget = m_messageWidget;
        widget->setProperty("message", message);
        if (!guard || revision != m_revision || widget != m_messageWidget)
            return;
        if (auto *label = qobject_cast<QLabel *>(widget))
            label->setText(message);
        if (!guard || revision != m_revision || widget != m_messageWidget)
            return;
        if (widget)
            widget->setVisible(m_showMessage && !message.isEmpty());
        if (!guard || revision != m_revision)
            return;
    }
    if (m_control)
    {
        const auto control = m_control;
        control->setProperty("euiInvalid", m_validationState == 3);
        if (!guard || !control || revision != m_revision || control != m_control)
            return;
        if (auto *input = qobject_cast<EInput *>(control))
            input->setValidationState(m_validationState, m_message);
        else if (auto *select = qobject_cast<ESelect *>(control))
            select->setValidationState(m_validationState, m_message);
        if (!guard || !control || revision != m_revision || control != m_control)
            return;
        control->style()->unpolish(control);
        if (!guard || !control || revision != m_revision || control != m_control)
            return;
        control->style()->polish(control);
        if (guard && control && revision == m_revision && control == m_control)
            control->update();
    }
}

void EFormItem::rebuildLayout()
{
    auto *grid = qobject_cast<QGridLayout *>(layout());
    while (auto *item = grid->takeAt(0))
        delete item;
    for (int column = 0; column < 4; ++column)
        grid->setColumnStretch(column, 0);
    const auto rules = effectiveRules();
    bool required    = m_required;
    for (const auto &rule : rules)
        required = required || rule.options.value("required").toBool();
    auto *labelRow      = m_label->parentWidget();
    auto *labelLayout   = static_cast<QHBoxLayout *>(labelRow->layout());
    auto *requiredLabel = labelRow->findChild<EText *>("formItemRequired");
    while (auto *item = labelLayout->takeAt(0))
        delete item;
    requiredLabel->setFont(m_label->font());
    requiredLabel->setVisible(required && !m_hideRequiredAsterisk);
    m_label->setText(m_labelText + m_labelSuffix);
    m_label->setVisible(!m_labelWidget);
    const int labelWidth =
        m_labelWidth > 0 ? qMax(0, m_labelWidth - 2 - (required ? m_label->sizeHint().height() : 0)) : QWIDGETSIZE_MAX;
    m_label->setMinimumWidth(labelWidth == QWIDGETSIZE_MAX ? 0 : labelWidth);
    m_label->setMaximumWidth(labelWidth);
    m_label->setAlignment(m_labelPosition == "right" ? Qt::AlignRight | Qt::AlignTop : Qt::AlignLeft | Qt::AlignTop);
    labelLayout->setDirection(m_asteriskPosition == "right" ? QBoxLayout::RightToLeft : QBoxLayout::LeftToRight);
    labelLayout->addWidget(requiredLabel, 0, Qt::AlignVCenter);
    labelLayout->addWidget(m_labelWidget ? m_labelWidget.data() : m_label, 0, Qt::AlignVCenter);
    if (m_labelWidget)
        m_labelWidget->show();
    labelRow->setVisible(!m_labelText.isEmpty() || required || m_labelWidget);
    const int rowWidth = m_labelPosition == "top" || m_labelWidth == 0 ? labelRow->sizeHint().width() : m_labelWidth;
    labelRow->setFixedWidth(rowWidth);
    grid->addWidget(labelRow, 0, 0, Qt::AlignLeft);
    const int row    = m_labelPosition == "top" ? 1 : 0;
    const int column = m_labelPosition == "top" ? 0 : 1;
    if (m_control)
    {
        Qt::Alignment alignment = Qt::AlignTop;
        if (m_control->maximumWidth() < QWIDGETSIZE_MAX ||
            !(m_control->sizePolicy().horizontalPolicy() & QSizePolicy::ExpandFlag))
            alignment |= Qt::AlignLeft;
        grid->addWidget(m_control, row, column, alignment);
    }
    grid->addWidget(m_messageWidget ? m_messageWidget.data() : m_error,
                    m_inlineMessage ? row : row + 1,
                    m_inlineMessage ? column + 1 : column);
    grid->setColumnStretch(column, 1);
    refreshValidation();
}

EForm::EForm(QWidget *parent) : EContainer(parent)
{
    contentLayout()->setContentsMargins(0, 0, 0, 0);
    setSpacing(18);
}
EForm::~EForm()
{
    cancelValidation();
    for (auto *field : fields())
    {
        disconnect(field, nullptr, this, nullptr);
        field->m_form.clear();
    }
}
QList<EFormItem *> EForm::fields(const QStringList &keys) const
{
    QList<EFormItem *> result;
    for (auto *field : findChildren<EFormItem *>(QString(), Qt::FindDirectChildrenOnly))
        if (keys.isEmpty() || keys.contains(field->key()))
            result.append(field);
    return result;
}
void EForm::addField(EFormItem *field)
{
    if (!field || fields().contains(field) && field->m_form == this)
        return;
    if (!cancelValidation())
        return;
    if (field->m_form && field->m_form != this)
    {
        field->m_form->cancelValidation();
        disconnect(field, nullptr, field->m_form, nullptr);
    }
    field->m_form = this;
    addWidget(field);
    const auto initial = lookup(m_model, field->key());
    if (initial.isValid())
    {
        field->m_resetting = true;
        field->setValue(initial);
        field->m_resetting = false;
        field->captureInitialValue();
    }
    connect(field,
            &EFormItem::valueChanged,
            this,
            [this, field](const QVariant &value)
            {
                cancelValidation();
                setModelValue(field->key(), value);
            });
    connect(field,
            &EFormItem::validated,
            this,
            [this, field](bool valid, const QString &message) { emit fieldValidated(field->key(), valid, message); });
    connect(field, &QObject::destroyed, this, [this] { cancelValidation(); });
    syncFields();
}
QVariantMap EForm::model() const
{
    QVariantMap result = m_model;
    for (auto *field : fields())
    {
        if (field->key().isEmpty())
            continue;
        if (result.contains(field->key()))
            result.insert(field->key(), field->value());
        else
        {
            QVariant tree = result;
            if (writePath(tree, field->key().split('.'), 0, field->value()))
                result = tree.toMap();
        }
    }
    return result;
}
void EForm::setModel(const QVariantMap &model)
{
    if (!cancelValidation())
        return;
    m_model = model;
    for (auto *field : fields())
    {
        const auto value = lookup(model, field->key());
        if (value.isValid())
        {
            field->m_resetting = true;
            field->setValue(value);
            field->m_resetting = false;
            field->captureInitialValue();
        }
    }
    emit modelChanged(this->model());
}
QVariant EForm::modelValue(const QString &key) const
{
    return lookup(model(), key);
}
void EForm::setModelValue(const QString &key, const QVariant &value)
{
    if (key.isEmpty())
        return;
    if (m_model.contains(key))
        m_model.insert(key, value);
    else
    {
        QVariant tree = m_model;
        if (!writePath(tree, key.split('.'), 0, value))
            return;
        m_model = tree.toMap();
    }
    if (auto *field = getField(key); field && field->value() != value)
        field->setValue(value);
    emit modelChanged(model());
}
EFormItem *EForm::getField(const QString &key) const
{
    const auto matches = fields({key});
    return matches.isEmpty() ? nullptr : matches.first();
}
EFormItem *EForm::firstInvalidItem() const
{
    return m_firstInvalid;
}
bool EForm::valid() const
{
    return m_valid;
}
bool EForm::validating() const
{
    return m_validating;
}
void EForm::setRules(const QVariantMap &rules)
{
    if (!cancelValidation())
        return;
    m_rules = rules;
    for (auto *field : fields())
    {
        field->cancelValidation();
        field->rebuildLayout();
    }
    if (m_validateOnRuleChange)
    {
        const auto revision = m_revision;
        QTimer::singleShot(0,
                           this,
                           [this, revision]
                           {
                               if (revision == m_revision)
                                   validate();
                           });
    }
}
void EForm::setInline(bool enabled)
{
    setOrientation(enabled ? Qt::Horizontal : Qt::Vertical);
}
void EForm::setSize(ESize size)
{
    m_size = size;
    syncFields();
}
void EForm::setLabelWidth(int width)
{
    m_labelWidth = qMax(0, width);
    syncFields();
}
void EForm::setShowMessage(bool enabled)
{
    m_showMessage = enabled;
    syncFields();
}
void EForm::setInlineMessage(bool enabled)
{
    m_inlineMessage = enabled;
    syncFields();
}
void EForm::setFocusFirstError(bool enabled)
{
    m_focusFirstError = enabled;
}
void EForm::setValidateOnChange(bool enabled)
{
    m_validateOnChange = enabled;
    syncFields();
}
void EForm::setValidateOnRuleChange(bool enabled)
{
    m_validateOnRuleChange = enabled;
}
void EForm::setHideRequiredAsterisk(bool hidden)
{
    m_hideRequiredAsterisk = hidden;
    syncFields();
}
void EForm::setLabelSuffix(const QString &suffix)
{
    m_labelSuffix = suffix;
    syncFields();
}
void EForm::setLabelPosition(const QString &position)
{
    if (position != "top" && position != "left" && position != "right")
        return;
    m_labelPosition = position;
    syncFields();
}
void EForm::setRequiredAsteriskPosition(const QString &position)
{
    m_asteriskPosition = position == "right" ? "right" : "left";
    syncFields();
}
void EForm::syncFields()
{
    const QPointer<EForm> guard(this);
    QList<QPointer<EFormItem>> items;
    for (auto *field : fields())
        items.append(field);
    for (const auto &field : items)
    {
        if (!field || !field->m_inheritFormConfig)
            continue;
        field->setSize(m_size);
        if (!guard)
            return;
        if (!field)
            continue;
        field->m_labelWidth           = m_labelWidth;
        field->m_showMessage          = m_showMessage;
        field->m_labelSuffix          = m_labelSuffix;
        field->m_labelPosition        = m_labelPosition;
        field->m_inlineMessage        = m_inlineMessage;
        field->m_validateOnChange     = m_validateOnChange;
        field->m_asteriskPosition     = m_asteriskPosition;
        field->m_hideRequiredAsterisk = m_hideRequiredAsterisk;
        field->rebuildLayout();
        if (!guard)
            return;
    }
}
bool EForm::validate()
{
    return validateAsync({});
}
bool EForm::validateAsync(std::function<void(bool, const QVariantMap &)> callback)
{
    return runValidation({}, "submit", std::move(callback), true);
}
bool EForm::validateField(const QStringList &keys,
                          std::function<void(bool, const QVariantMap &)> callback,
                          const QString &trigger)
{
    return runValidation(keys, trigger, std::move(callback), false);
}
bool EForm::cancelValidation()
{
    const auto revision = ++m_revision;
    const QPointer<EForm> guard(this);
    const auto cancel = std::move(m_cancel);
    if (cancel)
        cancel();
    return guard && revision == m_revision;
}
bool EForm::runValidation(const QStringList &keys,
                          const QString &trigger,
                          std::function<void(bool, const QVariantMap &)> callback,
                          bool updateState)
{
    const QPointer<EForm> guard(this);
    const quint64 revision = m_revision + 1;
    cancelValidation();
    if (!guard || revision != m_revision)
    {
        if (callback)
            callback(false, {});
        return false;
    }
    struct Run
    {
        int remaining  = 0;
        bool valid     = true;
        bool launching = true;
        bool completed = false;
        QVariantMap errors;
        QList<QPointer<EFormItem>> items;
    };
    const auto state  = std::make_shared<Run>();
    const auto finish = [guard, state, callback, updateState](bool cancelled)
    {
        if (state->completed || (!cancelled && (state->launching || state->remaining > 0)))
            return;
        state->completed = true;
        state->valid     = state->valid && !cancelled;
        if (guard)
        {
            guard->m_cancel     = {};
            guard->m_validating = false;
            emit guard->validatingChanged(false);
            if (!guard)
                return;
            if (updateState)
            {
                guard->m_valid = state->valid;
                guard->m_firstInvalid.clear();
                for (const auto &item : state->items)
                    if (item && state->errors.contains(item->key()))
                    {
                        guard->m_firstInvalid = item;
                        break;
                    }
                if (guard->m_focusFirstError && guard->m_firstInvalid && !cancelled)
                    guard->scrollToField(guard->m_firstInvalid->key());
                emit guard->validationFinished(state->valid, guard->m_firstInvalid);
            }
        }
        if (callback)
            callback(state->valid, cancelled ? QVariantMap() : state->errors);
    };
    for (auto *field : fields(keys))
        state->items.append(field);
    state->remaining = state->items.size();
    m_cancel         = [finish] { finish(true); };
    m_validating     = state->remaining > 0;
    emit validatingChanged(m_validating);
    for (const auto &item : state->items)
    {
        if (state->completed || !guard || guard->m_revision != revision)
            break;
        if (!item)
        {
            finish(true);
            break;
        }
        const QString key = item->key();
        item->validateAsync(
            [guard, state, finish, revision, key](bool valid, const QString &message, bool cancelled)
            {
                if (!guard || state->completed || revision != guard->m_revision)
                    return;
                if (cancelled)
                {
                    finish(true);
                    return;
                }
                state->valid = state->valid && valid;
                if (!valid)
                    state->errors.insert(key, message);
                --state->remaining;
                finish(false);
            },
            trigger);
    }
    state->launching = false;
    finish(false);
    return state->completed && state->valid;
}
bool EForm::submit()
{
    const QPointer<EForm> guard(this);
    return validateAsync(
        [guard](bool valid, const QVariantMap &)
        {
            if (guard)
                emit guard->submitted(valid, guard->model());
        });
}
void EForm::resetFields(const QStringList &keys)
{
    if (!cancelValidation())
        return;
    for (auto *field : fields(keys))
        field->reset();
    if (keys.isEmpty())
        m_valid = true;
    if (keys.isEmpty() || (m_firstInvalid && keys.contains(m_firstInvalid->key())))
        m_firstInvalid.clear();
}
void EForm::clearValidate(const QStringList &keys)
{
    if (!cancelValidation())
        return;
    for (auto *field : fields(keys))
        field->clearValidation();
    if (keys.isEmpty())
        m_valid = true;
    if (keys.isEmpty() || (m_firstInvalid && keys.contains(m_firstInvalid->key())))
        m_firstInvalid.clear();
}
void EForm::captureInitialValues(const QStringList &keys)
{
    for (auto *field : fields(keys))
        field->captureInitialValue();
}
void EForm::setInitialValues(const QVariantMap &values)
{
    for (auto *field : fields())
    {
        const auto initial = lookup(values, field->key());
        if (initial.isValid())
            field->setInitialValue(initial);
    }
}
bool EForm::scrollToField(const QString &key)
{
    auto *field = getField(key);
    if (!field)
        return false;
    for (auto *ancestor = field->parentWidget(); ancestor; ancestor = ancestor->parentWidget())
        if (auto *area = qobject_cast<QScrollArea *>(ancestor))
            area->ensureWidgetVisible(field);
    field->focusControl();
    return true;
}
}
