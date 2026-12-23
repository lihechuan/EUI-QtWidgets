#include <cmath>
#include <QHeaderView>
#include <QToolButton>
#include <QApplication>
#include <QDoubleSpinBox>
#include <QSignalBlocker>
#include <QKeySequenceEdit>
#include <QScopedValueRollback>

#include "EFieldEditors.h"
#include "../effects/EEffects.h"

namespace EUI
{
namespace
{
bool numeric(const QString &type)
{
    return type == "number" || type == "real" || type == "int";
}

QVariant optionValue(const QVariant &entry)
{
    return entry.toMap().value("value", entry);
}

QWidget *makeEditor(const QVariantMap &spec, QWidget *parent)
{
    const QString type = spec.value("type").toString();
    if (spec.contains("options") || type == "select")
    {
        auto *combo        = new QComboBox(parent);
        const auto options = spec.value("options").toList();
        for (const auto &item : options)
        {
            const auto value = optionValue(item);
            combo->addItem(item.toMap().value("label", value).toString(), value);
        }
        return combo;
    }
    if (type == "boolean" || type == "bool" || type == "switch")
        return new ESwitch(parent);
    if (type == "color")
        return new EColorPicker(parent);
    if (type == "shortcut")
        return new QKeySequenceEdit(parent);
    if (type == "date")
    {
        auto *date = new QDateEdit(QDate::currentDate(), parent);
        date->setCalendarPopup(true);
        return date;
    }
    if (numeric(type))
    {
        auto *number = new QDoubleSpinBox(parent);
        number->setDecimals(type == "int" ? 0 : qBound(0, spec.value("precision", 3).toInt(), 12));
        number->setRange(spec.value("min", -1.e100).toDouble(), spec.value("max", 1.e100).toDouble());
        number->setKeyboardTracking(false);
        number->setSingleStep(spec.value("step", 1.).toDouble());
        return number;
    }
    auto *field = new EInput(parent);
    field->setPlaceholderText(spec.value("placeholder").toString());
    return field;
}

void setEditorValue(QWidget *editor, const QVariant &value)
{
    const QSignalBlocker guard(editor);
    if (auto *combo = qobject_cast<QComboBox *>(editor))
        combo->setCurrentIndex(combo->findData(value));
    else if (auto *toggle = qobject_cast<ESwitch *>(editor))
        toggle->setChecked(value.toBool());
    else if (auto *picker = qobject_cast<EColorPicker *>(editor))
        picker->setColor(value.value<QColor>());
    else if (auto *shortcut = qobject_cast<QKeySequenceEdit *>(editor))
        shortcut->setKeySequence(QKeySequence(value.toString()));
    else if (auto *date = qobject_cast<QDateEdit *>(editor))
        date->setDate(value.toDate());
    else if (auto *number = qobject_cast<QDoubleSpinBox *>(editor))
        number->setValue(value.toDouble());
    else if (auto *field = qobject_cast<QLineEdit *>(editor))
        field->setText(value.toString());
}

void watchEditor(QWidget *editor, const std::function<void(const QVariant &)> &commit)
{
    if (auto *combo = qobject_cast<QComboBox *>(editor))
        QObject::connect(combo,
                         qOverload<int>(&QComboBox::currentIndexChanged),
                         editor,
                         [combo, commit] { commit(combo->currentData()); });
    else if (auto *toggle = qobject_cast<ESwitch *>(editor))
        QObject::connect(toggle, &QCheckBox::toggled, editor, commit);
    else if (auto *picker = qobject_cast<EColorPicker *>(editor))
        QObject::connect(picker, &EColorPicker::colorChanged, editor, commit);
    else if (auto *shortcut = qobject_cast<QKeySequenceEdit *>(editor))
        QObject::connect(shortcut,
                         &QKeySequenceEdit::keySequenceChanged,
                         editor,
                         [commit](const QKeySequence &key) { commit(key.toString()); });
    else if (auto *date = qobject_cast<QDateEdit *>(editor))
        QObject::connect(date, &QDateEdit::dateChanged, editor, commit);
    else if (auto *number = qobject_cast<QDoubleSpinBox *>(editor))
        QObject::connect(number, qOverload<double>(&QDoubleSpinBox::valueChanged), editor, commit);
    else if (auto *field = qobject_cast<QLineEdit *>(editor))
        QObject::connect(field, &QLineEdit::editingFinished, editor, [field, commit] { commit(field->text()); });
}
}

EButtonGroup::EButtonGroup(QWidget *parent) : QWidget(parent)
{
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
    m_layout->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    m_group = new QButtonGroup(this);
    m_group->setExclusive(false);
    connect(m_group, &QButtonGroup::idClicked, this, &EButtonGroup::clicked);
}
QButtonGroup *EButtonGroup::group() const
{
    return m_group;
}
EButton *EButtonGroup::checkedButton() const
{
    return qobject_cast<EButton *>(m_group->checkedButton());
}
bool EButtonGroup::exclusive() const
{
    return m_group->exclusive();
}
Qt::Orientation EButtonGroup::orientation() const
{
    return m_layout->direction() == QBoxLayout::TopToBottom ? Qt::Vertical : Qt::Horizontal;
}
void EButtonGroup::setOrientation(Qt::Orientation value)
{
    m_layout->setDirection(value == Qt::Vertical ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
}
void EButtonGroup::setSize(ESize size)
{
    m_size             = size;
    const auto buttons = m_group->buttons();
    for (auto *button : buttons)
        if (auto *item = qobject_cast<EButton *>(button))
            item->setSize(size);
}
void EButtonGroup::addButton(EButton *button, int id)
{
    if (!button || m_group->buttons().contains(button))
        return;
    button->setSize(m_size);
    m_group->addButton(button, id);
    m_layout->addWidget(button);
}
void EButtonGroup::setExclusive(bool value)
{
    if (value && !exclusive())
    {
        auto *active       = m_group->checkedButton();
        const auto buttons = m_group->buttons();
        for (auto *button : buttons)
            if (button != active && button->isChecked())
                button->setChecked(false);
    }
    m_group->setExclusive(value);
}

ERangeInput::ERangeInput(QWidget *parent) : QWidget(parent)
{
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    auto *row = new QHBoxLayout;
    box->addLayout(row);
    m_left  = new EInput(this);
    m_right = new EInput(this);
    m_left->setPlaceholderText(EConfigProvider::textFor(this, "LowerLimit"));
    m_right->setPlaceholderText(EConfigProvider::textFor(this, "UpperLimit"));
    m_unit  = new QLabel(this);
    m_error = new QLabel(this);
    m_error->setStyleSheet("color:#e45656");
    m_error->hide();
    row->addWidget(m_left, 1);
    row->addWidget(new QLabel(QStringLiteral("–"), this));
    row->addWidget(m_right, 1);
    row->addWidget(m_unit);
    auto *reset = new QToolButton(this);
    reset->setText(QStringLiteral("×"));
    reset->setToolTip(EConfigProvider::textFor(this, "Clear"));
    row->addWidget(reset);
    box->addWidget(m_error);
    connect(reset, &QToolButton::clicked, this, &ERangeInput::clear);
    connect(m_left, &QLineEdit::returnPressed, m_right, qOverload<>(&QWidget::setFocus));
    connect(m_left, &QLineEdit::editingFinished, this, &ERangeInput::acceptInput);
    connect(m_right, &QLineEdit::editingFinished, this, &ERangeInput::acceptInput);
}
QVariant ERangeInput::startValue() const
{
    return m_start;
}
QVariant ERangeInput::endValue() const
{
    return m_end;
}
QString ERangeInput::validationMessage() const
{
    return m_error->text();
}
bool ERangeInput::valid() const
{
    return m_error->text().isEmpty();
}
bool ERangeInput::allowEmpty() const
{
    return m_allowEmpty;
}
void ERangeInput::setUnit(const QString &text)
{
    m_unit->setText(text);
}
void ERangeInput::setAllowEmpty(bool allow)
{
    m_allowEmpty = allow;
    acceptInput();
}
bool ERangeInput::setRange(double minimum, double maximum)
{
    if (!qIsFinite(minimum) || !qIsFinite(maximum) || minimum > maximum)
        return false;
    m_minimum = minimum;
    m_maximum = maximum;
    acceptInput();
    return true;
}
void ERangeInput::acceptInput()
{
    commit(m_left->text(), m_right->text());
}
bool ERangeInput::parse(const QVariant &input, QVariant &number) const
{
    if (!input.isValid() || input.isNull() || input.toString().trimmed().isEmpty())
        return m_allowEmpty;
    if (input.userType() == QMetaType::Bool)
        return false;
    bool ok            = false;
    const double value = input.toDouble(&ok);
    if (!ok || !qIsFinite(value) || value < m_minimum || value > m_maximum)
        return false;
    number = value;
    return true;
}
bool ERangeInput::clear()
{
    return commit({}, {});
}
bool ERangeInput::commit(const QVariant &start, const QVariant &end)
{
    if (!isEnabled())
        return false;
    QVariant a, b;
    QString error;
    if (!parse(start, a) || !parse(end, b))
        error = EConfigProvider::textFor(this, "InvalidRange");
    else if (a.isValid() && b.isValid() && a.toDouble() > b.toDouble())
        error = EConfigProvider::textFor(this, "RangeOrderError");
    const bool changed = error != validationMessage();
    m_error->setText(error);
    m_error->setVisible(!error.isEmpty());
    if (changed)
        emit validationChanged();
    if (!error.isEmpty())
        return false;
    m_left->setText(a.toString());
    m_right->setText(b.toString());
    if (a == m_start && b == m_end)
        return true;
    m_start = a;
    m_end   = b;
    emit valueChanged();
    return true;
}

ESchemaForm::ESchemaForm(QWidget *parent) : EForm(parent)
{
    setValidateOnRuleChange(false);
    connect(this, &EForm::modelChanged, this, &ESchemaForm::refreshFields);
}
QVariantList ESchemaForm::schema() const
{
    return m_schema;
}
QWidget *ESchemaForm::editorFor(const QString &key) const
{
    return m_controls.value(key);
}
void ESchemaForm::setSchema(const QVariantList &schema)
{
    const QScopedValueRollback<bool> lock(m_updating, true);
    const auto previous = findChildren<EFormItem *>(QString(), Qt::FindDirectChildrenOnly);
    for (auto *item : previous)
        delete item;
    m_controls.clear();
    m_schema.clear();
    for (const auto &entry : schema)
    {
        const auto spec = entry.toMap();
        const auto key  = spec.value("prop").toString();
        if (key.trimmed().isEmpty() || m_controls.contains(key) || key.split('.').contains(QString()))
            continue;
        auto *item    = new EFormItem(this);
        auto *control = makeEditor(spec, item);
        m_controls.insert(key, control);
        m_schema.append(entry);
        item->setField(key, spec.value("label", key).toString(), control);
        if (qobject_cast<QDateEdit *>(control))
            item->setValueProperty("date");
        if (qobject_cast<ESwitch *>(control))
            item->setValueProperty("checked");
        if (spec.contains("defaultValue"))
            item->setValue(spec.value("defaultValue"));
        addField(item);
        connect(item, &EFormItem::valueChanged, this, [this, key](const QVariant &value) { fieldEdited(key, value); });
    }
    refreshFields();
}

void ESchemaForm::setLinkFields(std::function<QVariantMap(const QString &, const QVariant &)> link)
{
    m_link = std::move(link);
}
void ESchemaForm::setVisibleWhen(const QString &key, std::function<bool(const QVariantMap &)> condition)
{
    if (condition)
        m_visibility[key] = std::move(condition);
    else
        m_visibility.remove(key);
    refreshFields();
}
void ESchemaForm::refreshFields()
{
    const auto values = model();
    for (const auto &entry : m_schema)
    {
        const auto spec = entry.toMap();
        const auto key  = spec.value("prop").toString();
        auto *item      = getField(key);
        if (!item)
            continue;
        const bool visible =
            spec.value("visible", true).toBool() && (!m_visibility.contains(key) || m_visibility.value(key)(values));
        item->setEnabled(!spec.value("disabled").toBool());
        if (item->property("schemaVisible").isValid() && item->property("schemaVisible").toBool() == visible)
            continue;
        item->setProperty("schemaVisible", visible);
        item->setVisible(visible);
        item->setRules(visible ? spec.value("rules").toList() : QVariantList());
        item->setRequired(visible && spec.value("required").toBool());
        if (!visible)
            item->clearValidation();
    }
}
bool ESchemaForm::edit(const QString &key, const QVariant &value)
{
    auto *item = getField(key);
    if (!item || !item->isEnabled() || item->isHidden())
        return false;
    item->setValue(value);
    return true;
}
void ESchemaForm::fieldEdited(const QString &key, const QVariant &value)
{
    if (m_updating)
        return;
    {
        const QScopedValueRollback<bool> lock(m_updating, true);
        if (m_link)
        {
            const auto updates = m_link(key, value);
            for (auto it = updates.cbegin(); it != updates.cend(); ++it)
                if (m_controls.contains(it.key()))
                    setModelValue(it.key(), it.value());
        }
    }
    emit edited(key, value);
}

EFormList::EFormList(QWidget *parent) : QWidget(parent)
{
    m_rows = new QVBoxLayout(this);
    m_rows->setContentsMargins(0, 0, 0, 0);
    m_add = new EButton("+", this);
    m_add->setSize(ESize::Small);
    m_rows->addWidget(m_add, 0, Qt::AlignLeft);
    connect(m_add, &EButton::clicked, this, [this] { add(); });
    m_fields.append(QVariantMap{{"prop", "value"}, {"label", ""}});
}

void EFormList::setLimits(int minimum, int maximum)
{
    if (minimum < 0 || maximum < minimum)
        return;
    m_min = minimum;
    m_max = maximum;
    while (itemCount() < m_min)
        createRow(itemCount(), {});
    updateActions();
    emit modelChanged();
}

void EFormList::setFields(const QVariantList &fields)
{
    m_fields = fields;
    for (auto *form : m_forms)
        form->setSchema(fields);
}
void EFormList::setModel(const QVariantList &values)
{
    QSignalBlocker block(this);
    for (auto *form : m_forms)
        delete form->parentWidget();
    m_forms.clear();
    for (const auto &value : values)
        createRow(itemCount(), value.toMap());
    while (itemCount() < m_min)
        createRow(itemCount(), {});
    updateActions();
    block.unblock();
    emit modelChanged();
}
QVariantList EFormList::model() const
{
    QVariantList values;
    for (auto *form : m_forms)
        values.append(form->model());
    return values;
}
int EFormList::itemCount() const
{
    return m_forms.size();
}
ESchemaForm *EFormList::itemAt(int index) const
{
    return m_forms.value(index);
}
void EFormList::createRow(int row, const QVariantMap &record)
{
    auto *container = new QWidget(this);
    auto *layout    = new QHBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    auto *form = new ESchemaForm(container);
    form->setInline(true);
    form->setModel(record);
    form->setSchema(m_fields);
    layout->addWidget(form, 1);
    m_rows->insertWidget(row, container);
    m_forms.insert(row, form);
    connect(form, &EForm::modelChanged, this, &EFormList::modelChanged);
    for (const auto &text : {QStringLiteral("↑"), QStringLiteral("↓"), QStringLiteral("×")})
    {
        auto *button = new QToolButton(container);
        button->setText(text);
        layout->addWidget(button);
        connect(button,
                &QToolButton::clicked,
                this,
                [this, form, text]
                {
                    const auto index = m_forms.indexOf(form);
                    if (text == QStringLiteral("×"))
                        remove(index);
                    else
                        move(index, index + (text == QStringLiteral("↑") ? -1 : 1));
                });
    }
}
void EFormList::updateActions()
{
    m_add->setEnabled(itemCount() < m_max);
    for (int i = 0; i < itemCount(); ++i)
    {
        auto *layout = itemAt(i)->parentWidget()->layout();
        layout->itemAt(1)->widget()->setEnabled(i > 0);
        layout->itemAt(2)->widget()->setEnabled(i + 1 < itemCount());
        layout->itemAt(3)->widget()->setEnabled(itemCount() > m_min);
    }
}
bool EFormList::add(const QVariantMap &record)
{
    return insert(itemCount(), record);
}
bool EFormList::insert(int row, const QVariantMap &record)
{
    if (!isEnabled() || itemCount() >= m_max || row < 0 || row > itemCount())
        return false;
    createRow(row, record);
    updateActions();
    emit modelChanged();
    return true;
}
bool EFormList::remove(int row)
{
    if (!isEnabled() || !itemAt(row) || itemCount() <= m_min)
        return false;
    auto *container = m_forms.takeAt(row)->parentWidget();
    m_rows->removeWidget(container);
    container->hide();
    container->deleteLater();
    updateActions();
    emit modelChanged();
    return true;
}
bool EFormList::move(int from, int to)
{
    if (!isEnabled() || !itemAt(from) || !itemAt(to))
        return false;
    if (from == to)
        return true;
    auto *container = itemAt(from)->parentWidget();
    m_forms.move(from, to);
    m_rows->removeWidget(container);
    m_rows->insertWidget(to, container);
    updateActions();
    emit modelChanged();
    return true;
}
bool EFormList::update(int row, const QVariantMap &record)
{
    if (!isEnabled() || !itemAt(row))
        return false;
    itemAt(row)->setModel(record);
    return true;
}

EPropertyGrid::EPropertyGrid(QWidget *parent) : QTreeWidget(parent)
{
    setColumnCount(3);
    setHeaderHidden(true);
    setSelectionMode(NoSelection);
    setAlternatingRowColors(true);
    header()->setStretchLastSection(false);
    header()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    header()->setSectionResizeMode(1, QHeaderView::Stretch);
    header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
}
QVariantMap EPropertyGrid::object() const
{
    return m_object;
}
QVariantList EPropertyGrid::fields() const
{
    return m_fields;
}
QVariant EPropertyGrid::valueFor(const QString &name) const
{
    return m_object.value(name);
}
bool EPropertyGrid::modified(const QString &name) const
{
    return m_specs.contains(name) && valueFor(name) != m_defaults.value(name);
}
QWidget *EPropertyGrid::editorFor(const QString &name) const
{
    return m_items.contains(name) ? itemWidget(m_items.value(name), 1) : nullptr;
}
void EPropertyGrid::setFields(const QVariantList &fields)
{
    m_fields = fields;
    rebuild();
}
void EPropertyGrid::setObject(const QVariantMap &object)
{
    m_object = object;
    rebuild();
    emit objectChanged();
}
void EPropertyGrid::rebuild()
{
    m_items.clear();
    m_specs.clear();
    clear();
    m_defaults = m_object;
    QMap<QString, QTreeWidgetItem *> groups;
    QVariantList list = m_fields;
    if (list.isEmpty())
        for (auto it = m_object.cbegin(); it != m_object.cend(); ++it)
            list.append(QVariantMap{{"name", it.key()}});
    for (const auto &entry : list)
    {
        auto spec       = entry.toMap();
        const auto name = spec.value("name").toString();
        if (name.isEmpty() || m_specs.contains(name))
            continue;
        if (spec.contains("defaultValue"))
            m_defaults[name] = spec.value("defaultValue");
        if (!spec.contains("type"))
        {
            const auto type = valueFor(name).userType();
            if (type == QMetaType::Bool)
                spec["type"] = "bool";
            else if (type == QMetaType::QColor)
                spec["type"] = "color";
            else if (type == QMetaType::Int || type == QMetaType::Double)
                spec["type"] = "number";
        }
        m_specs[name]    = spec;
        const auto group = spec.value("group").toString();
        if (!group.isEmpty() && !groups.contains(group))
        {
            auto *title   = new QTreeWidgetItem(this, {group});
            groups[group] = title;
            title->setFirstColumnSpanned(true);
            title->setExpanded(true);
        }
        auto *item    = new QTreeWidgetItem(groups.value(group, invisibleRootItem()));
        m_items[name] = item;
        item->setText(0, spec.value("label", name).toString());
        auto *editor = makeEditor(spec, this);
        editor->setEnabled(!spec.value("readOnly").toBool());
        if (auto *toggle = qobject_cast<ESwitch *>(editor))
            toggle->setFixedSize(toggle->sizeHint());
        setItemWidget(item, 1, editor);
        auto *reset = new QToolButton(this);
        reset->setText(QStringLiteral("↶"));
        reset->setToolTip(EConfigProvider::textFor(this, "ResetValue"));
        setItemWidget(item, 2, reset);
        refresh(name);
        connect(reset, &QToolButton::clicked, this, [this, name] { resetField(name); });
        watchEditor(editor,
                    [this, name, editor](const QVariant &value)
                    {
                        if (editor == editorFor(name) && !setValue(name, value))
                            refresh(name);
                    });
    }
}
void EPropertyGrid::refresh(const QString &name)
{
    auto *item = m_items.value(name);
    if (!item)
        return;
    setEditorValue(editorFor(name), valueFor(name));
    auto font = item->font(0);
    font.setBold(modified(name));
    item->setFont(0, font);
    itemWidget(item, 2)->setEnabled(modified(name) && editorFor(name)->isEnabled());
}
bool EPropertyGrid::resetField(const QString &name)
{
    return setValue(name, m_defaults.value(name));
}
bool EPropertyGrid::setValue(const QString &name, const QVariant &input)
{
    const auto spec = m_specs.value(name);
    if (!isEnabled() || spec.isEmpty() || spec.value("readOnly").toBool() || !input.isValid())
        return false;
    const auto type = spec.value("type").toString();
    QVariant value  = input;
    if (numeric(type))
    {
        bool ok        = false;
        const auto num = input.toDouble(&ok);
        if (!ok || input.userType() == QMetaType::Bool || !qIsFinite(num) ||
            (type == "int" && std::floor(num) != num) || num < spec.value("min", -1.e100).toDouble() ||
            num > spec.value("max", 1.e100).toDouble())
            return false;
        value = num;
    }
    else if ((type == "bool" || type == "boolean" || type == "switch") && input.userType() != QMetaType::Bool)
        return false;
    else if (type == "color")
    {
        const auto color = input.value<QColor>();
        if (!color.isValid())
            return false;
        value = color;
    }
    if (spec.contains("options"))
    {
        bool found         = false;
        const auto options = spec.value("options").toList();
        for (const auto &entry : options)
            if (optionValue(entry).userType() == value.userType() && optionValue(entry) == value)
                found = true;
        if (!found)
            return false;
    }
    if (m_object.value(name).userType() == value.userType() && m_object.value(name) == value)
        return true;
    m_object[name] = value;
    refresh(name);
    emit edited(name, value);
    emit objectChanged();
    return true;
}

ESettingCard::ESettingCard(QWidget *parent) : QFrame(parent)
{
    auto *row     = new QHBoxLayout(this);
    auto *text    = new QVBoxLayout;
    m_title       = new QLabel(this);
    m_description = new QLabel(this);
    m_title->setTextFormat(Qt::PlainText);
    m_description->setTextFormat(Qt::PlainText);
    m_description->setWordWrap(true);
    auto heading = font();
    heading.setBold(true);
    m_title->setFont(heading);
    text->addWidget(m_title);
    text->addWidget(m_description);
    row->addLayout(text, 1);
    setEditorType("switch");
}
void ESettingCard::setTitle(const QString &title)
{
    m_title->setText(title);
}
void ESettingCard::setDescription(const QString &text)
{
    m_description->setText(text);
}
QWidget *ESettingCard::editor() const
{
    return m_editor;
}
QVariant ESettingCard::value() const
{
    return m_value;
}
void ESettingCard::setValue(const QVariant &value)
{
    if (m_value.userType() == value.userType() && m_value == value)
        return;
    m_value = value;
    setEditorValue(m_editor, value);
    emit valueChanged(value);
}
void ESettingCard::setEditorType(const QString &type, const QVariantList &options)
{
    QVariantMap spec{{"type", type}};
    if (!options.isEmpty())
        spec["options"] = options;
    delete m_editor;
    m_editor = makeEditor(spec, this);
    layout()->addWidget(m_editor);
    setEditorValue(m_editor, m_value);
    watchEditor(m_editor, [this](const QVariant &value) { setValue(value); });
}
}
