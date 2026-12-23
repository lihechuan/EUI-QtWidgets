#include <QTimer>
#include <QHeaderView>
#include <QToolButton>
#include <QJsonDocument>

#include "EFormControls.h"
#include "EFieldSelectors.h"
#include "../effects/EEffects.h"

namespace EUI
{
namespace
{
const QStringList Operators = {"equals", "notEqual", "contains", "greater", "less", "empty"};
const QStringList Labels    = {"FilterEq", "FilterNe", "FilterContains", "FilterGt", "FilterLt", "FilterEmpty"};

QVariantMap group(const QString &mode)
{
    return {{"conjunction", mode}, {"rules", QVariantList()}};
}

bool testNode(const QVariantMap &node, const QVariantMap &record)
{
    if (node.contains("rules"))
    {
        const auto rules = node.value("rules").toList();
        const bool any   = node.value("conjunction") == "or";
        for (const auto &child : rules)
            if (testNode(child.toMap(), record) == any)
                return any;
        return rules.isEmpty() || !any;
    }
    const auto value  = record.value(node.value("field").toString());
    const auto target = node.value("value");
    const auto op     = node.value("operator").toString();
    if (op == "empty")
        return value.isNull() || value.toString().isEmpty();
    if (value.isNull() || target.isNull())
        return op == "equals" ? value.isNull() && target.isNull()
                              : op == "notEqual" && value.isNull() != target.isNull();
    if (op == "contains")
        return value.toString().contains(target.toString(), Qt::CaseInsensitive);
    if (op == "greater" || op == "less")
    {
        bool a = false, b = false;
        const auto left  = value.toDouble(&a);
        const auto right = target.toDouble(&b);
        return a && b && qIsFinite(left) && qIsFinite(right) && (op == "greater" ? left > right : left < right);
    }
    return op == "equals" ? value.toString() == target.toString() : value.toString() != target.toString();
}

bool changeRule(QVariantMap &node, const QList<int> &path, int depth, const QString &action, const QVariant &value)
{
    const bool branch = node.contains("rules");
    auto rules        = node.value("rules").toList();
    if (depth == path.size())
    {
        if (branch && action == "append")
            rules.append(value);
        else if (branch && action == "conjunction")
            node[action] = value;
        else if (!branch && (action == "field" || action == "operator" || action == "value"))
        {
            node[action] = value;
            return true;
        }
        else
            return false;
    }
    else
    {
        const int index = path.at(depth);
        if (index < 0 || index >= rules.size())
            return false;
        if (action == "remove" && depth + 1 == path.size())
            rules.removeAt(index);
        else
        {
            auto child = rules.at(index).toMap();
            if (!changeRule(child, path, depth + 1, action, value))
                return false;
            rules[index] = child;
        }
    }
    node["rules"] = rules;
    return true;
}
}

EFilterBuilder::EFilterBuilder(QWidget *parent) : QTreeWidget(parent)
{
    setColumnCount(4);
    setHeaderHidden(true);
    setSelectionMode(NoSelection);
    header()->setStretchLastSection(false);
    header()->setSectionResizeMode(0, QHeaderView::Stretch);
    header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    header()->setSectionResizeMode(2, QHeaderView::Stretch);
    header()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_tree = group("and");
    rebuild();
}
void EFilterBuilder::setFields(const QStringList &fields)
{
    m_fields = fields;
    m_fields.removeAll({});
    m_fields.removeDuplicates();
    if (!valid(m_tree, 0))
        m_tree = group("and");
    rebuild();
}
QVariantMap EFilterBuilder::rules() const
{
    return m_tree;
}
QByteArray EFilterBuilder::toJSON() const
{
    return QJsonDocument::fromVariant(m_tree).toJson(QJsonDocument::Compact);
}
bool EFilterBuilder::restore(const QByteArray &json)
{
    const auto doc = QJsonDocument::fromJson(json);
    if (!doc.isObject())
        return false;
    const auto tree = doc.toVariant().toMap();
    if (!tree.contains("rules") || !valid(tree, 0))
        return false;
    m_tree = tree;
    rebuild();
    emit rulesEdited(m_tree);
    return true;
}
bool EFilterBuilder::valid(const QVariantMap &node, int depth) const
{
    if (depth > 12)
        return false;
    if (node.contains("rules"))
    {
        if (node.value("rules").userType() != QMetaType::QVariantList)
            return false;
        const auto conjunction = node.value("conjunction").toString();
        if (conjunction != "and" && conjunction != "or")
            return false;
        const auto rules = node.value("rules").toList();
        for (const auto &child : rules)
            if (!valid(child.toMap(), depth + 1))
                return false;
        return true;
    }
    if (!m_fields.contains(node.value("field").toString()) || !Operators.contains(node.value("operator").toString()) ||
        !node.contains("value"))
        return false;
    const auto value  = node.value("value");
    bool ok           = false;
    const auto number = value.toDouble(&ok);
    return value.isNull() || value.userType() == QMetaType::QString || value.userType() == QMetaType::Bool ||
           (ok && qIsFinite(number));
}
bool EFilterBuilder::matches(const QVariantMap &record) const
{
    return valid(m_tree, 0) && testNode(m_tree, record);
}
bool EFilterBuilder::addGroup(const QString &mode, const QList<int> &parent)
{
    return editNode(parent, "append", group(mode));
}
bool EFilterBuilder::addRule(const QString &field, const QString &op, const QVariant &value, const QList<int> &parent)
{
    return editNode(parent, "append", QVariantMap{{"field", field}, {"operator", op}, {"value", value}});
}
bool EFilterBuilder::removeRule(const QList<int> &path)
{
    return editNode(path, "remove", {});
}
bool EFilterBuilder::updateRule(const QList<int> &path, const QString &key, const QVariant &value)
{
    if (key != "field" && key != "value" && key != "conjunction" && key != "operator")
        return false;
    return editNode(path, key, value);
}
bool EFilterBuilder::editNode(const QList<int> &path, const QString &action, const QVariant &value)
{
    if (!isEnabled() || path.size() > 12)
        return false;
    auto next = m_tree;
    if (!changeRule(next, path, 0, action, value) || !valid(next, 0))
        return false;
    m_tree = next;
    rebuild();
    emit rulesEdited(m_tree);
    return true;
}
void EFilterBuilder::rebuild()
{
    clear();
    addNode(invisibleRootItem(), m_tree, {});
    expandAll();
}
void EFilterBuilder::addNode(QTreeWidgetItem *parent, const QVariantMap &node, const QList<int> &path)
{
    auto *item = new QTreeWidgetItem(parent);
    if (node.contains("rules"))
    {
        auto *combo = new QComboBox;
        combo->addItem(EConfigProvider::textFor(this, "FilterAll"), "and");
        combo->addItem(EConfigProvider::textFor(this, "FilterAny"), "or");
        combo->setCurrentIndex(combo->findData(node.value("conjunction")));
        setItemWidget(item, 0, combo);
        connect(combo,
                qOverload<int>(&QComboBox::activated),
                this,
                [this, path, combo] { updateRule(path, "conjunction", combo->currentData()); });
        auto *add    = new QToolButton;
        auto *branch = new QToolButton;
        add->setText("+ " + EConfigProvider::textFor(this, "FilterRule"));
        branch->setText("+ " + EConfigProvider::textFor(this, "FilterGroup"));
        add->setEnabled(!m_fields.isEmpty() && path.size() < 12);
        branch->setEnabled(path.size() < 12);
        setItemWidget(item, 1, add);
        setItemWidget(item, 2, branch);
        connect(add, &QToolButton::clicked, this, [this, path] { addRule(m_fields.value(0), "equals", "", path); });
        connect(branch, &QToolButton::clicked, this, [this, path] { addGroup("or", path); });
        const auto list = node.value("rules").toList();
        for (int i = 0; i < list.size(); ++i)
            addNode(item, list.at(i).toMap(), path + QList<int>{i});
    }
    else
    {
        auto *field = new QComboBox;
        field->addItems(m_fields);
        field->setCurrentText(node.value("field").toString());
        auto *op = new QComboBox;
        for (int i = 0; i < Operators.size(); ++i)
            op->addItem(EConfigProvider::textFor(this, Labels.at(i)), Operators.at(i));
        op->setCurrentIndex(op->findData(node.value("operator")));
        auto *value = new EInput;
        value->setText(node.value("value").toString());
        value->setEnabled(op->currentData() != "empty");
        setItemWidget(item, 0, field);
        setItemWidget(item, 1, op);
        setItemWidget(item, 2, value);
        connect(field,
                qOverload<int>(&QComboBox::activated),
                this,
                [this, path, field] { updateRule(path, "field", field->currentText()); });
        connect(op,
                qOverload<int>(&QComboBox::activated),
                this,
                [this, path, op] { updateRule(path, "operator", op->currentData()); });
        connect(value,
                &QLineEdit::textEdited,
                this,
                [this, path](const QString &text)
                {
                    if (changeRule(m_tree, path, 0, "value", text))
                        emit rulesEdited(m_tree);
                });
    }
    if (!path.isEmpty())
    {
        auto *remove = new QToolButton;
        remove->setText(QStringLiteral("×"));
        remove->setToolTip(EConfigProvider::textFor(this, "RemoveItem"));
        setItemWidget(item, 3, remove);
        connect(remove, &QToolButton::clicked, this, [this, path] { removeRule(path); });
    }
}
}
