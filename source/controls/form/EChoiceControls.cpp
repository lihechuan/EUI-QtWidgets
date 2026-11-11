#include <exception>
#include <QAccessible>
#include <QButtonGroup>

#include "EFormControls.h"
#include "../../style/EControlStyle.h"

namespace EUI
{
void refreshCheckBoxOverflow(QWidget *widget);

namespace
{
bool sameValue(const QVariant &left, const QVariant &right)
{
    const auto number = [](const QVariant &value)
    {
        const auto type = value.userType();
        return type == QMetaType::Int || type == QMetaType::UInt || type == QMetaType::LongLong ||
               type == QMetaType::ULongLong || type == QMetaType::Double || type == QMetaType::Float;
    };
    return (left.userType() == right.userType() || (number(left) && number(right))) && left == right;
}
int valueIndex(const QVariantList &values, const QVariant &value)
{
    for (int index = 0; index < values.size(); ++index)
        if (sameValue(values.at(index), value))
            return index;
    return -1;
}
QVariant optionValue(const QVariant &option, const QVariantMap &props, const QString &role)
{
    if (option.userType() != QMetaType::QVariantMap)
        return role == "disabled" ? QVariant(false) : option;
    const auto key = props.value(role).toString();
    return option.toMap().value(key.isEmpty() ? role : key);
}
QAbstractButton *createChoice(const QVariant &option,
                              QWidget *parent,
                              ESize size,
                              bool radio,
                              bool buttons,
                              const std::function<QAbstractButton *(const QVariant &, QWidget *)> &factory)
{
    QAbstractButton *choice = factory ? factory(option, parent) : nullptr;
    if (!choice && buttons)
    {
        auto *button = radio ? static_cast<ECheckBoxButton *>(new ERadioButton(parent)) : new ECheckBoxButton(parent);
        button->setSize(size);
        button->setRadius(4);
        choice = button;
    }
    if (!choice && radio)
    {
        auto *button = new ERadio(parent);
        button->setSize(size);
        button->setBorderVisible(false);
        choice = button;
    }
    if (!choice)
    {
        auto *button = new ECheckBox(parent);
        button->setSize(size);
        button->setBorderVisible(false);
        choice = button;
    }
    choice->setParent(parent);
    if (radio)
        choice->setProperty("checkable", true);
    else
        choice->setCheckable(true);
    choice->setAutoExclusive(false);
    return choice;
}
bool publishRadioCheckable(QAbstractButton *control)
{
    if (!QAccessible::isActive())
        return true;
    const QPointer<QAbstractButton> guard(control);
    QAccessible::State state;
    state.checkable = true;
    QAccessibleStateChangeEvent event(control, state);
    QAccessible::updateAccessibility(&event);
    return guard;
}
void setRadioChecked(QAbstractButton *control, bool checked)
{
    const QPointer<QAbstractButton> guard(control);
    const bool changed       = control->isChecked() != checked;
    auto *button             = qobject_cast<ERadioButton *>(control);
    const auto previousState = button ? button->checkState() : Qt::Unchecked;
    if (checked && !control->isCheckable())
        control->setCheckable(true);
    if (!guard)
        return;
    const bool exclusive = control->autoExclusive();
    const QPointer<QButtonGroup> group(control->group());
    const bool groupExclusive = group && group->exclusive();
    QList<QPointer<QAbstractButton>> peers;
    if (checked && (group ? groupExclusive : exclusive))
    {
        const auto candidates =
            group ? group->buttons()
            : control->parentWidget()
                ? control->parentWidget()->findChildren<QAbstractButton *>(QString(), Qt::FindDirectChildrenOnly)
                : QList<QAbstractButton *>();
        for (auto *peer : candidates)
            if (peer != control && peer->isChecked() && (group || peer->autoExclusive() && !peer->group()))
                peers.append(peer);
    }
    // Qt 5 accesses accessibility state after toggled, so publish notifications after the native setter returns.
    const bool blocked      = control->blockSignals(true);
    const bool groupBlocked = group ? group->blockSignals(true) : false;
    control->setAutoExclusive(false);
    if (groupExclusive)
        group->setExclusive(false);
    control->QAbstractButton::setChecked(checked);
    if (group && groupExclusive)
        group->setExclusive(true);
    if (group)
        group->blockSignals(groupBlocked);
    if (!guard)
        return;
    control->setAutoExclusive(exclusive);
    control->blockSignals(blocked);
    for (const auto &peer : peers)
    {
        if (!peer)
            continue;
        if (auto *radio = qobject_cast<ERadio *>(peer))
            radio->setChecked(false);
        else if (auto *radioButton = qobject_cast<ERadioButton *>(peer))
            radioButton->setChecked(false);
        else if (auto *check = qobject_cast<ECheckBox *>(peer))
            check->setChecked(false);
        else if (auto *checkButton = qobject_cast<ECheckBoxButton *>(peer))
            checkButton->setChecked(false);
        else
            peer->setChecked(false);
        if (!guard)
            return;
    }
    if (button && previousState != button->checkState())
    {
        emit button->stateChanged(int(button->checkState()));
        if (!guard)
            return;
    }
    if (changed)
    {
        const bool current = control->isChecked();
        emit control->toggled(current);
        if (!guard)
            return;
        const QPointer<QButtonGroup> activeGroup(control->group());
        if (!activeGroup)
            return;
        const int id = activeGroup->id(control);
        emit activeGroup->idToggled(id, current);
        if (!guard || !activeGroup)
            return;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0) && QT_DEPRECATED_SINCE(5, 15)
        QT_WARNING_PUSH
        QT_WARNING_DISABLE_DEPRECATED
        emit activeGroup->buttonToggled(id, current);
        QT_WARNING_POP
        if (!guard || !activeGroup)
            return;
#endif
        emit activeGroup->buttonToggled(control, current);
    }
}

}
QVariant ECheckBox::value() const
{
    return m_value;
}
void ECheckBox::setValue(const QVariant &value)
{
    const QPointer<ECheckBox> guard(this);
    m_value = value;
    if (!m_syncing && value.isValid())
        setChecked(sameValue(value, m_trueValue));
    if (guard)
    {
        const auto current = m_value;
        emit valueChanged(current);
    }
}
void ECheckBox::setTrueValue(const QVariant &value)
{
    m_trueValue = value;
}
void ECheckBox::setFalseValue(const QVariant &value)
{
    m_falseValue = value;
}
QVariant ECheckBox::trueValue() const
{
    return m_trueValue;
}
QVariant ECheckBox::falseValue() const
{
    return m_falseValue;
}
bool ECheckBox::validateEvent() const
{
    return m_validateEvent;
}
bool ECheckBox::borderVisible() const
{
    return m_borderVisible;
}
int ECheckBox::indicatorRadius() const
{
    return m_indicatorRadius;
}
void ECheckBox::setValidateEvent(bool enabled)
{
    m_validateEvent = enabled;
}
Qt::CheckState ECheckBox::checkState() const
{
    return m_checkState;
}
void ECheckBox::toggle()
{
    setChecked(!isChecked());
}
void ECheckBox::setChecked(bool checked)
{
    if (isChecked() == checked)
        return;
    if (checked && !isCheckable())
        setCheckable(true);
    setCheckState(checked ? Qt::Checked : Qt::Unchecked);
}
void ECheckBox::setCheckState(Qt::CheckState state)
{
    if (m_checkState == state)
        return;
    const QPointer<ECheckBox> guard(this);
    const bool checked = isChecked();
    const bool blocked = blockSignals(true);
    const bool exclusive = autoExclusive();
    m_checkState = state;
    m_settingState = true;
    setAutoExclusive(false);
    QAbstractButton::setChecked(state == Qt::Checked);
    if (!guard)
        return;
    setAutoExclusive(exclusive);
    m_settingState = false;
    blockSignals(blocked);
    animateMark();
    if (!guard)
        return;
    emit stateChanged(int(m_checkState));
    if (!guard)
        return;
#if QT_VERSION >= QT_VERSION_CHECK(6, 7, 0)
    emit checkStateChanged(m_checkState);
    if (!guard)
        return;
#endif
    if (checked != isChecked())
        emit toggled(isChecked());
}
void ECheckBox::checkStateSet()
{
    if (m_settingState)
        return;
    const auto state = isChecked() ? Qt::Checked : Qt::Unchecked;
    if (m_checkState == state)
        return;
    m_checkState = state;
    animateMark();
    emit stateChanged(int(state));
}
void ECheckBox::setNextCheckState(std::function<Qt::CheckState()> nextState)
{
    m_nextCheckState = std::move(nextState);
}
void ECheckBox::nextCheckState()
{
    if (m_advancingState)
        return;
    if (m_nextCheckState)
    {
        const QPointer<ECheckBox> guard(this);
        const auto nextState = m_nextCheckState;
        m_advancingState = true;
        try
        {
            const auto state = nextState();
            if (!guard)
                return;
            m_advancingState = false;
            setCheckState(state);
        }
        catch (const std::exception &error)
        {
            if (guard)
            {
                m_advancingState = false;
                emit nextCheckStateFailed(QString::fromUtf8(error.what()));
                if (guard)
                    setCheckState(Qt::Unchecked);
            }
        }
        catch (...)
        {
            if (guard)
            {
                m_advancingState = false;
                emit nextCheckStateFailed(tr("Unable to determine the next check state"));
                if (guard)
                    setCheckState(Qt::Unchecked);
            }
        }
    }
    else if (isTristate())
        setCheckState(Qt::CheckState((int(m_checkState) + 1) % 3));
    else if (isCheckable())
        setChecked(!isChecked());
}

QColor ECheckBox::color() const
{
    return m_color;
}
int ECheckBox::indicatorSize() const
{
    return m_indicatorSize < 0 ? EControlStyle::indicatorSize(int(m_size)) : m_indicatorSize;
}
void ECheckBox::setColor(const QColor &color)
{
    m_color = color;
    update();
}
void ECheckBox::setIndicatorSize(int size)
{
    m_indicatorSize = qMax(0, size);
    updateGeometry();
    update();
}
ESize ERadio::controlSize() const
{
    return m_size;
}
EStyle ERadio::styleType() const
{
    return m_style;
}
bool ERadio::borderVisible() const
{
    return m_borderVisible;
}
bool ERadio::validateEvent() const
{
    return m_validateEvent;
}
void ERadio::setValidateEvent(bool enabled)
{
    m_validateEvent = enabled;
}
QColor ERadio::color() const
{
    return m_color;
}
int ERadio::indicatorSize() const
{
    return m_indicatorSize < 0 ? EControlStyle::indicatorSize(int(m_size)) : m_indicatorSize;
}
void ERadio::setColor(const QColor &color)
{
    m_color = color;
    update();
}
void ERadio::setIndicatorSize(int size)
{
    m_indicatorSize = qMax(0, size);
    updateGeometry();
    update();
}
void ECheckBox::setIndicatorRadius(int radius)
{
    m_indicatorRadius = qMax(0, radius);
    update();
}
bool ERadio::isCheckable() const
{
    return m_checkable;
}
void ERadio::setCheckable(bool checkable)
{
    if (m_checkable == checkable)
        return;
    m_checkable = checkable;
    if (publishRadioCheckable(this))
        emit checkableChanged();
}
QVariant ERadio::label() const
{
    return m_label;
}
QVariant ERadio::keyValue() const
{
    return m_key;
}
void ERadio::toggle()
{
    setChecked(!isChecked());
}
void ERadio::setChecked(bool checked)
{
    if (isChecked() == checked)
        return;
    const QPointer<ERadio> guard(this);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    if (checked && !isCheckable())
        setCheckable(true);
    if (!guard)
        return;
#endif
    setRadioChecked(this, checked);
    if (guard && signalsBlocked())
        animateMark();
}
void ERadio::nextCheckState()
{
    const auto *buttons  = group();
    const bool exclusive = buttons ? buttons->exclusive() : autoExclusive();
    if (isCheckable() && (!isChecked() || !exclusive || (buttons && buttons->checkedButton() != this)))
        setChecked(!isChecked());
}
void ERadio::setText(const QString &text)
{
    if (this->text() == text)
        return;
    const QPointer<ERadio> guard(this);
    QRadioButton::setText(text);
    if (!guard)
        return;
    if (!m_key.isValid() && !m_label.isValid())
        emit effectiveValueChanged();
    if (guard)
        emit textChanged();
}
QVariant ERadio::value() const
{
    return m_key.isValid() ? m_key : m_label.isValid() ? m_label : QVariant(text());
}
QVariant ERadio::modelValue() const
{
    return m_modelValue;
}
void ERadio::setValue(const QVariant &value)
{
    const QPointer<ERadio> guard(this);
    m_key = value;
    emit effectiveValueChanged();
    if (guard)
    {
        const auto current = m_key;
        emit valueChanged(current);
    }
}
void ERadio::setLabel(const QVariant &label)
{
    const QPointer<ERadio> guard(this);
    m_label = label;
    if (!m_key.isValid())
        emit effectiveValueChanged();
    if (guard)
    {
        const auto current = m_label;
        emit labelChanged(current);
    }
}
void ERadio::syncChecked()
{
    if (m_modelValue.isValid())
        setChecked(sameValue(m_modelValue, value()));
}
void ERadio::setModelValue(const QVariant &value)
{
    const QPointer<ERadio> guard(this);
    m_modelValue = value;
    if (!m_syncing)
    {
        m_syncing = true;
        setChecked(sameValue(m_modelValue, this->value()));
        if (!guard)
            return;
        m_syncing = false;
    }
    const auto current = m_modelValue;
    emit modelValueChanged(current);
}
void ERadio::updateModel(bool checked)
{
    if (m_syncing || (!checked && !sameValue(m_modelValue, value())))
        return;
    const QPointer<ERadio> guard(this);
    m_syncing = true;
    setModelValue(checked ? value() : QVariant());
    if (!guard)
        return;
    m_syncing          = false;
    const auto current = m_modelValue;
    emit changed(current);
}

bool ERadioButton::isCheckable() const
{
    return m_checkable;
}
void ERadioButton::setCheckable(bool checkable)
{
    if (m_checkable == checkable)
        return;
    m_checkable = checkable;
    if (publishRadioCheckable(this))
        emit checkableChanged();
}
QVariant ERadioButton::label() const
{
    return m_label;
}
QVariant ERadioButton::keyValue() const
{
    return m_key;
}
void ERadioButton::toggle()
{
    setChecked(!isChecked());
}
void ERadioButton::setChecked(bool checked)
{
    if (isChecked() == checked)
        return;
    const QPointer<ERadioButton> guard(this);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    if (checked && !isCheckable())
        setCheckable(true);
    if (!guard)
        return;
#endif
    setRadioChecked(this, checked);
}
void ERadioButton::nextCheckState()
{
    const auto *buttons  = group();
    const bool exclusive = buttons ? buttons->exclusive() : autoExclusive();
    if (isCheckable() && (!isChecked() || !exclusive || (buttons && buttons->checkedButton() != this)))
        setChecked(!isChecked());
}
void ERadioButton::setText(const QString &text)
{
    if (this->text() == text)
        return;
    const QPointer<ERadioButton> guard(this);
    ECheckBoxButton::setText(text);
    if (!guard)
        return;
    if (!m_key.isValid() && !m_label.isValid())
        emit effectiveValueChanged();
    if (guard)
        emit textChanged();
}
QVariant ERadioButton::value() const
{
    return m_key.isValid() ? m_key : m_label.isValid() ? m_label : QVariant(text());
}
QVariant ERadioButton::modelValue() const
{
    return m_modelValue;
}
void ERadioButton::setValue(const QVariant &value)
{
    const QPointer<ERadioButton> guard(this);
    m_key = value;
    emit effectiveValueChanged();
    if (guard)
    {
        const auto current = m_key;
        emit valueChanged(current);
    }
}
void ERadioButton::setLabel(const QVariant &label)
{
    const QPointer<ERadioButton> guard(this);
    m_label = label;
    if (!m_key.isValid())
        emit effectiveValueChanged();
    if (guard)
    {
        const auto current = m_label;
        emit labelChanged(current);
    }
}
void ERadioButton::syncChecked()
{
    if (m_modelValue.isValid())
        setChecked(sameValue(m_modelValue, value()));
}
void ERadioButton::setModelValue(const QVariant &value)
{
    const QPointer<ERadioButton> guard(this);
    m_modelValue = value;
    if (!m_syncing)
    {
        m_syncing = true;
        setChecked(sameValue(m_modelValue, this->value()));
        if (!guard)
            return;
        m_syncing = false;
    }
    const auto current = m_modelValue;
    emit modelValueChanged(current);
}
void ERadioButton::updateModel(bool checked)
{
    if (m_syncing || (!checked && !sameValue(m_modelValue, value())))
        return;
    const QPointer<ERadioButton> guard(this);
    m_syncing = true;
    setModelValue(checked ? value() : QVariant());
    if (!guard)
        return;
    m_syncing          = false;
    const auto current = m_modelValue;
    emit changed(current);
}
QVariant ECheckBoxButton::value() const
{
    return m_value;
}
void ECheckBoxButton::setValue(const QVariant &value)
{
    const QPointer<ECheckBoxButton> guard(this);
    m_value = value;
    if (!m_syncing && value.isValid())
        setChecked(sameValue(value, m_trueValue));
    if (guard)
    {
        const auto current = m_value;
        emit valueChanged(current);
    }
}
void ECheckBoxButton::setTrueValue(const QVariant &value)
{
    m_trueValue = value;
}
void ECheckBoxButton::setFalseValue(const QVariant &value)
{
    m_falseValue = value;
}
QVariant ECheckBoxButton::trueValue() const
{
    return m_trueValue;
}
QVariant ECheckBoxButton::falseValue() const
{
    return m_falseValue;
}
bool ECheckBoxButton::validateEvent() const
{
    return m_validateEvent;
}
bool ECheckBoxButton::borderVisible() const
{
    return m_borderVisible;
}
int ECheckBoxButton::indicatorRadius() const
{
    return m_indicatorRadius;
}
void ECheckBoxButton::setValidateEvent(bool enabled)
{
    m_validateEvent = enabled;
}
Qt::CheckState ECheckBoxButton::checkState() const
{
    return m_checkState;
}
void ECheckBoxButton::toggle()
{
    setChecked(!isChecked());
}
void ECheckBoxButton::setChecked(bool checked)
{
    if (isChecked() == checked)
        return;
    if (checked && !isCheckable())
        setCheckable(true);
    setCheckState(checked ? Qt::Checked : Qt::Unchecked);
}
void ECheckBoxButton::setCheckState(Qt::CheckState state)
{
    if (m_checkState == state)
        return;
    const QPointer<ECheckBoxButton> guard(this);
    const bool checked = isChecked();
    const bool blocked = blockSignals(true);
    const bool exclusive = autoExclusive();
    m_checkState = state;
    m_settingState = true;
    setAutoExclusive(false);
    QAbstractButton::setChecked(state == Qt::Checked);
    if (!guard)
        return;
    setAutoExclusive(exclusive);
    m_settingState = false;
    blockSignals(blocked);
    update();
    if (!guard)
        return;
    emit stateChanged(int(m_checkState));
    if (!guard)
        return;
    if (checked != isChecked())
        emit toggled(isChecked());
}
void ECheckBoxButton::checkStateSet()
{
    if (m_settingState)
        return;
    const auto state = isChecked() ? Qt::Checked : Qt::Unchecked;
    if (m_checkState == state)
        return;
    m_checkState = state;
    update();
    emit stateChanged(int(state));
}
void ECheckBoxButton::setNextCheckState(std::function<Qt::CheckState()> nextState)
{
    m_nextCheckState = std::move(nextState);
}
void ECheckBoxButton::nextCheckState()
{
    if (m_advancingState)
        return;
    if (m_nextCheckState)
    {
        const QPointer<ECheckBoxButton> guard(this);
        const auto nextState = m_nextCheckState;
        m_advancingState = true;
        try
        {
            const auto state = nextState();
            if (!guard)
                return;
            m_advancingState = false;
            setCheckState(state);
        }
        catch (const std::exception &error)
        {
            if (guard)
            {
                m_advancingState = false;
                emit nextCheckStateFailed(QString::fromUtf8(error.what()));
                if (guard)
                    setCheckState(Qt::Unchecked);
            }
        }
        catch (...)
        {
            if (guard)
            {
                m_advancingState = false;
                emit nextCheckStateFailed(tr("Unable to determine the next check state"));
                if (guard)
                    setCheckState(Qt::Unchecked);
            }
        }
    }
    else if (isTristate())
        setCheckState(Qt::CheckState((int(m_checkState) + 1) % 3));
    else if (isCheckable())
        setChecked(!isChecked());
}


int ECheckBoxButton::radius() const
{
    return m_radius;
}
int ECheckBoxButton::borderWidth() const
{
    return m_borderWidth;
}
bool ECheckBoxButton::isTristate() const
{
    return m_tristate;
}
void ECheckBoxButton::setTristate(bool tristate)
{
    m_tristate = tristate;
}
int ECheckBoxButton::indicatorSize() const
{
    return m_indicatorSize < 0 ? EControlStyle::indicatorSize(int(controlSize())) : m_indicatorSize;
}
void ECheckBoxButton::setIndicatorSize(int size)
{
    m_indicatorSize = qMax(0, size);
}
void ECheckBoxButton::setIndicatorRadius(int radius)
{
    m_indicatorRadius = qMax(0, radius);
}
void ECheckBoxButton::setBorderVisible(bool visible)
{
    m_borderVisible = visible;
}
ESize ECheckBox::controlSize() const
{
    return m_size;
}
EStyle ECheckBox::styleType() const
{
    return m_style;
}
ECheckBoxGroup::ECheckBoxGroup(QWidget *parent) : ESpace(parent)
{
    qRegisterMetaType<ESize>("ESize");
    m_props = {{"value", "value"}, {"label", "label"}, {"disabled", "disabled"}};
    ESpace::setSize(12);
    refreshCheckBoxOverflow(this);
}
ESize ECheckBoxGroup::controlSize() const
{
    return m_size;
}
bool ECheckBoxGroup::validateEvent() const
{
    return m_validateEvent;
}
void ECheckBoxGroup::setValidateEvent(bool enabled)
{
    m_validateEvent = enabled;
}
QSize ECheckBoxGroup::sizeHint() const
{
    const int limit = testAttribute(Qt::WA_Resized) ? width() : QWIDGETSIZE_MAX;
    const int gap = contentLayout()->spacing();
    int lineWidth = 0;
    int lineHeight = 0;
    int maximumWidth = 0;
    int height = 0;
    for (auto *choice : m_choices)
    {
        const auto hint = choice->sizeHint();
        if (lineWidth > 0 && lineWidth + gap + hint.width() > limit)
        {
            maximumWidth = qMax(maximumWidth, lineWidth);
            height += lineHeight + gap;
            lineWidth = 0;
            lineHeight = 0;
        }
        lineWidth += hint.width() + (lineWidth > 0 ? gap : 0);
        lineHeight = qMax(lineHeight, hint.height());
    }
    return QSize(qMax(maximumWidth, lineWidth), height + lineHeight);
}
QVariantList ECheckBoxGroup::model() const
{
    return m_options;
}
QVariantMap ECheckBoxGroup::props() const
{
    return m_props;
}
bool ECheckBoxGroup::buttonStyle() const
{
    return m_buttons;
}
QList<QAbstractButton *> ECheckBoxGroup::optionButtons() const
{
    return m_choices;
}
void ECheckBoxGroup::setOptions(const QStringList &options)
{
    QVariantList model;
    for (const auto &option : options)
        model.append(option);
    setModel(model);
}
void ECheckBoxGroup::setModel(const QVariantList &options)
{
    m_options.clear();
    for (const auto &option : options)
        if (option.isValid() && !option.isNull())
            m_options.append(option);
    rebuild();
}
void ECheckBoxGroup::setProps(const QVariantMap &props)
{
    m_props = props;
    rebuild();
}
void ECheckBoxGroup::setSize(ESize size)
{
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    m_size = size;
    rebuild();
}
void ECheckBoxGroup::setButtonStyle(bool buttons)
{
    if (m_buttons != buttons)
    {
        m_buttons = buttons;
        rebuild();
    }
}
void ECheckBoxGroup::setOptionFactory(std::function<QAbstractButton *(const QVariant &, QWidget *)> factory)
{
    m_factory = std::move(factory);
    rebuild();
}
void ECheckBoxGroup::rebuild()
{
    const QPointer<ECheckBoxGroup> guard(this);
    const auto revision = ++m_rebuildRevision;
    QList<QPointer<QAbstractButton>> previous;
    for (auto *choice : m_choices)
        previous.append(choice);
    m_choices.clear();
    for (const auto &choice : previous)
    {
        if (!choice || m_choices.contains(choice))
            continue;
        contentLayout()->removeWidget(choice);
        choice->setParent(nullptr);
        if (!guard)
            return;
        delete choice.data();
        if (!guard)
            return;
    }
    if (revision != m_rebuildRevision)
        return;
    const auto options = m_options;
    const auto factory = m_factory;
    for (const auto &option : options)
    {
        QPointer<QAbstractButton> choice;
        try
        {
            if (factory)
                choice = factory(option, this);
        }
        catch (const std::exception &error)
        {
            if (guard)
                emit optionFactoryFailed(QString::fromUtf8(error.what()));
        }
        catch (...)
        {
            if (guard)
                emit optionFactoryFailed(tr("Unable to create an option"));
        }
        if (!guard)
            return;
        if (revision != m_rebuildRevision)
        {
            if (choice && choice->parentWidget() == this && !m_choices.contains(choice))
                delete choice.data();
            return;
        }
        if (choice && (static_cast<QWidget *>(choice.data()) == this || choice->isAncestorOf(this) ||
                       m_choices.contains(choice)))
        {
            choice = nullptr;
            emit optionFactoryFailed(tr("An option cannot be the group or its ancestor"));
            if (!guard || revision != m_rebuildRevision)
                return;
        }
        if (!choice)
            choice = createChoice(option, this, m_size, false, m_buttons, {});
        else
        {
            choice->setParent(this);
            if (!guard || !choice || revision != m_rebuildRevision)
                return;
            choice->setCheckable(true);
            choice->setAutoExclusive(false);
        }
        if (!guard || !choice || revision != m_rebuildRevision)
            return;
        connect(choice.data(), &QObject::destroyed, this, [this, raw = choice.data()] { m_choices.removeAll(raw); });
        choice->setProperty("euiChoiceValue", optionValue(option, m_props, "value"));
        if (!guard || !choice || revision != m_rebuildRevision)
            return;
        choice->setText(optionValue(option, m_props, "label").toString());
        if (!guard || !choice || revision != m_rebuildRevision)
            return;
        choice->setEnabled(!optionValue(option, m_props, "disabled").toBool());
        if (!guard || !choice || revision != m_rebuildRevision)
            return;
        m_choices.append(choice);
        addWidget(choice);
        if (!guard || !choice || revision != m_rebuildRevision)
            return;
        connect(choice.data(),
                &QAbstractButton::clicked,
                this,
                [this, choice](bool selected)
                {
                    const QPointer<ECheckBoxGroup> guard(this);
                    toggle(choice->property("euiChoiceValue"), selected);
                    if (guard)
                        synchronize();
                });
    }
    synchronize();
}
void ECheckBoxGroup::synchronize()
{
    const QPointer<ECheckBoxGroup> guard(this);
    const auto revision = m_rebuildRevision;
    QList<QPointer<QAbstractButton>> choices;
    for (auto *choice : m_choices)
        choices.append(choice);
    for (const auto &choice : choices)
    {
        if (!choice)
            continue;
        const bool selected = valueIndex(m_values, choice->property("euiChoiceValue")) >= 0;
        if (auto *check = qobject_cast<ECheckBox *>(choice))
            check->setChecked(selected);
        else if (auto *button = qobject_cast<ECheckBoxButton *>(choice))
            button->setChecked(selected);
        else
            choice->setChecked(selected);
        if (!guard || revision != m_rebuildRevision)
            return;
    }
}
int ECheckBoxGroup::minimum() const
{
    return m_minimum;
}
int ECheckBoxGroup::maximum() const
{
    return m_maximum;
}
void ECheckBoxGroup::setMinimum(int minimum)
{
    m_minimum = minimum;
}
void ECheckBoxGroup::setMaximum(int maximum)
{
    m_maximum = maximum;
}
QStringList ECheckBoxGroup::values() const
{
    QStringList result;
    for (const auto &value : m_values)
        result.append(value.toString());
    return result;
}
QVariantList ECheckBoxGroup::selectedValues() const
{
    return m_values;
}
void ECheckBoxGroup::setValues(const QStringList &values)
{
    QVariantList selected;
    for (const auto &value : values)
        selected.append(value);
    setSelectedValues(selected);
}
void ECheckBoxGroup::setSelectedValues(const QVariantList &values)
{
    const QPointer<ECheckBoxGroup> guard(this);
    m_values = values;
    synchronize();
    if (guard)
    {
        const auto current = m_values;
        emit valueChanged(current);
    }
}
bool ECheckBoxGroup::toggle(const QVariant &value, bool selected)
{
    bool allowed = false;
    for (const auto &option : m_options)
        if (sameValue(optionValue(option, m_props, "value"), value))
        {
            allowed = !optionValue(option, m_props, "disabled").toBool();
            break;
        }
    const int index = valueIndex(m_values, value);
    allowed = isEnabled() && allowed && !(selected && index < 0 && m_maximum > 0 && m_values.size() >= m_maximum) &&
              !(!selected && index >= 0 && m_values.size() <= m_minimum);
    if (!allowed)
    {
        const QPointer<ECheckBoxGroup> guard(this);
        synchronize();
        if (guard)
            emit selectionRejected(value);
        return false;
    }
    auto values = m_values;
    if (selected && index < 0)
        values.append(value);
    else if (!selected && index >= 0)
        values.removeAt(index);
    const QPointer<ECheckBoxGroup> guard(this);
    setSelectedValues(values);
    if (guard)
    {
        const auto current = m_values;
        emit changed(current);
    }
    return true;
}
ERadioGroup::ERadioGroup(QWidget *parent) : ESpace(parent)
{
    qRegisterMetaType<ESize>("ESize");
    m_props = {{"value", "value"}, {"label", "label"}, {"disabled", "disabled"}};
    ESpace::setSize(12);
    refreshCheckBoxOverflow(this);
}
ESize ERadioGroup::controlSize() const
{
    return m_size;
}
bool ERadioGroup::validateEvent() const
{
    return m_validateEvent;
}
void ERadioGroup::setValidateEvent(bool enabled)
{
    m_validateEvent = enabled;
}
QSize ERadioGroup::sizeHint() const
{
    const QPointer<const ERadioGroup> guard(this);
    const auto revision = m_rebuildRevision;
    const int limit     = testAttribute(Qt::WA_Resized) ? width() : 0;
    const int gap       = contentLayout()->spacing();
    int lineWidth       = 0;
    int lineHeight      = 0;
    int maximumWidth    = 0;
    int height          = 0;
    QList<QPointer<QAbstractButton>> choices;
    for (auto *choice : m_choices)
        choices.append(choice);
    for (const auto &choice : choices)
    {
        if (!choice)
            continue;
        const auto hint = choice->sizeHint();
        if (!guard || revision != m_rebuildRevision)
            return {};
        if (!choice)
            continue;
        if (lineWidth > 0 && lineWidth + gap + hint.width() > limit)
        {
            maximumWidth = qMax(maximumWidth, lineWidth);
            height += lineHeight + gap;
            lineWidth  = 0;
            lineHeight = 0;
        }
        lineWidth += hint.width() + (lineWidth > 0 ? gap : 0);
        lineHeight = qMax(lineHeight, hint.height());
    }
    return QSize(qMax(maximumWidth, lineWidth), height + lineHeight);
}
QVariantList ERadioGroup::model() const
{
    QVariantList options;
    for (const auto &option : m_options)
        if (option.isValid() && !option.isNull())
            options.append(option);
    return options;
}
QVariantList ERadioGroup::options() const
{
    return m_options;
}
QVariantMap ERadioGroup::props() const
{
    return m_props;
}
bool ERadioGroup::buttonStyle() const
{
    return m_buttons;
}
QList<QAbstractButton *> ERadioGroup::optionButtons() const
{
    return m_choices;
}
void ERadioGroup::setOptions(const QStringList &options)
{
    QVariantList model;
    for (const auto &option : options)
        model.append(option);
    setModel(model);
}
void ERadioGroup::setModel(const QVariantList &options)
{
    m_options = options;
    rebuild();
}
void ERadioGroup::setProps(const QVariantMap &props)
{
    m_props = props;
    rebuild();
}
void ERadioGroup::setSize(ESize size)
{
    const QPointer<ERadioGroup> guard(this);
    if (!property("euiApplyingConfig").toBool())
        setProperty("euiOwnSize", int(size));
    if (!guard)
        return;
    m_size = size;
    rebuild();
}
void ERadioGroup::setButtonStyle(bool buttons)
{
    if (m_buttons != buttons)
    {
        m_buttons = buttons;
        rebuild();
    }
}
void ERadioGroup::setOptionFactory(std::function<QAbstractButton *(const QVariant &, QWidget *)> factory)
{
    m_factory = std::move(factory);
    rebuild();
}
void ERadioGroup::rebuild()
{
    const QPointer<ERadioGroup> guard(this);
    const auto revision = ++m_rebuildRevision;
    QList<QPointer<QAbstractButton>> previous;
    for (auto *choice : m_choices)
        previous.append(choice);
    m_choices.clear();
    for (const auto &choice : previous)
    {
        if (!choice || m_choices.contains(choice))
            continue;
        contentLayout()->removeWidget(choice);
        choice->setParent(nullptr);
        if (!guard)
            return;
        delete choice.data();
        if (!guard)
            return;
    }
    if (revision != m_rebuildRevision)
        return;
    const auto options = model();
    const auto factory = m_factory;
    for (const auto &option : options)
    {
        QPointer<QAbstractButton> choice;
        try
        {
            if (factory)
                choice = factory(option, this);
        }
        catch (const std::exception &error)
        {
            if (guard)
                emit optionFactoryFailed(QString::fromUtf8(error.what()));
        }
        catch (...)
        {
            if (guard)
                emit optionFactoryFailed(tr("Unable to create an option"));
        }
        if (!guard)
            return;
        if (revision != m_rebuildRevision)
        {
            if (choice && choice->parentWidget() == this && !m_choices.contains(choice))
                delete choice.data();
            return;
        }
        if (choice &&
            (static_cast<QWidget *>(choice.data()) == this || choice->isAncestorOf(this) || m_choices.contains(choice)))
        {
            choice = nullptr;
            emit optionFactoryFailed(tr("An option cannot be the group or its ancestor"));
            if (!guard || revision != m_rebuildRevision)
                return;
        }
        if (!choice)
            choice = createChoice(option, this, m_size, true, m_buttons, {});
        else
        {
            choice->setParent(this);
            if (!guard || !choice || revision != m_rebuildRevision)
                return;
            choice->setProperty("checkable", true);
            if (!guard || !choice || revision != m_rebuildRevision)
                return;
            choice->setAutoExclusive(false);
        }
        if (!guard || !choice || revision != m_rebuildRevision)
            return;
        connect(choice.data(), &QObject::destroyed, this, [this, raw = choice.data()] { m_choices.removeAll(raw); });
        choice->setProperty("euiChoiceValue", optionValue(option, m_props, "value"));
        if (!guard || !choice || revision != m_rebuildRevision)
            return;
        choice->setText(optionValue(option, m_props, "label").toString());
        if (!guard || !choice || revision != m_rebuildRevision)
            return;
        choice->setEnabled(!optionValue(option, m_props, "disabled").toBool());
        if (!guard || !choice || revision != m_rebuildRevision)
            return;
        m_choices.append(choice);
        addWidget(choice);
        if (!guard || !choice || revision != m_rebuildRevision)
            return;
        connect(choice.data(),
                &QAbstractButton::clicked,
                this,
                [this, choice](bool)
                {
                    const QPointer<ERadioGroup> guard(this);
                    if (!choice)
                        return;
                    select(choice->property("euiChoiceValue"));
                    if (guard)
                        synchronize();
                });
    }
    synchronize();
}
void ERadioGroup::synchronize()
{
    const QPointer<ERadioGroup> guard(this);
    const auto revision = m_rebuildRevision;
    QList<QPointer<QAbstractButton>> choices;
    for (auto *choice : m_choices)
        choices.append(choice);
    for (const auto &choice : choices)
    {
        if (!choice)
            continue;
        const bool selected = sameValue(m_value, choice->property("euiChoiceValue"));
        if (auto *radio = qobject_cast<ERadio *>(choice))
            radio->setChecked(selected);
        else if (auto *button = qobject_cast<ERadioButton *>(choice))
            button->setChecked(selected);
        else
            choice->setChecked(selected);
        if (!guard || revision != m_rebuildRevision)
            return;
    }
}
QString ERadioGroup::value() const
{
    return m_value.toString();
}
QVariant ERadioGroup::selectedValue() const
{
    return m_value;
}
void ERadioGroup::setValue(const QString &value)
{
    setSelectedValue(value);
}
void ERadioGroup::setSelectedValue(const QVariant &value)
{
    const QPointer<ERadioGroup> guard(this);
    m_value = value;
    synchronize();
    if (guard)
    {
        const auto current = m_value;
        emit valueChanged(current);
    }
}
bool ERadioGroup::select(const QVariant &value)
{
    bool allowed = false;
    for (const auto &option : model())
        if (sameValue(optionValue(option, m_props, "value"), value))
        {
            allowed = !optionValue(option, m_props, "disabled").toBool();
            break;
        }
    if (!isEnabled() || !allowed)
    {
        const QPointer<ERadioGroup> guard(this);
        synchronize();
        if (guard)
            emit selectionRejected(value);
        return false;
    }
    const QPointer<ERadioGroup> guard(this);
    setSelectedValue(value);
    if (guard)
    {
        const auto current = m_value;
        emit changed(current);
    }
    return true;
}

}
