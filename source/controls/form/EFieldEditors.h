#pragma once

#include <QBoxLayout>
#include <functional>
#include <QTreeWidget>
#include <QButtonGroup>
#include <QVariantList>

#include "EFormControls.h"

namespace EUI
{
class EButtonGroup : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(bool exclusive READ exclusive WRITE setExclusive)
    Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation)

public:
    explicit EButtonGroup(QWidget *parent = nullptr);

    bool exclusive() const;
    void setSize(ESize size);
    QButtonGroup *group() const;
    void setExclusive(bool value);
    EButton *checkedButton() const;
    Qt::Orientation orientation() const;
    void setOrientation(Qt::Orientation value);
    void addButton(EButton *button, int id = -1);

signals:
    void clicked(int id);

private:
    QBoxLayout *m_layout;
    QButtonGroup *m_group;
    ESize m_size = ESize::Medium;
};

class ERangeInput : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(bool valid READ valid NOTIFY validationChanged)
    Q_PROPERTY(bool allowEmpty READ allowEmpty WRITE setAllowEmpty)
    Q_PROPERTY(QVariant endValue READ endValue NOTIFY valueChanged)
    Q_PROPERTY(QVariant startValue READ startValue NOTIFY valueChanged)

public:
    explicit ERangeInput(QWidget *parent = nullptr);

    bool clear();
    bool valid() const;
    bool allowEmpty() const;
    QVariant endValue() const;
    QVariant startValue() const;
    void setAllowEmpty(bool allow);
    void setUnit(const QString &unit);
    QString validationMessage() const;
    bool setRange(double minimum, double maximum);
    bool commit(const QVariant &start, const QVariant &end);

signals:
    void valueChanged();
    void validationChanged();

private:
    void acceptInput();
    bool parse(const QVariant &input, QVariant &number) const;

    QVariant m_end;
    EInput *m_left;
    QLabel *m_unit;
    QLabel *m_error;
    EInput *m_right;
    QVariant m_start;
    bool m_allowEmpty = true;
    double m_maximum  = 1.e100;
    double m_minimum  = -1.e100;
};

class ESchemaForm : public EForm
{
    Q_OBJECT

    Q_PROPERTY(QVariantList schema READ schema WRITE setSchema)

public:
    explicit ESchemaForm(QWidget *parent = nullptr);

    QVariantList schema() const;
    void setSchema(const QVariantList &schema);
    QWidget *editorFor(const QString &key) const;
    bool edit(const QString &key, const QVariant &value);
    void setLinkFields(std::function<QVariantMap(const QString &, const QVariant &)> link);
    void setVisibleWhen(const QString &key, std::function<bool(const QVariantMap &)> condition);

signals:
    void edited(const QString &key, const QVariant &value);

private:
    void refreshFields();
    void fieldEdited(const QString &key, const QVariant &value);

    QVariantList m_schema;
    bool m_updating = false;
    QMap<QString, QWidget *> m_controls;
    std::function<QVariantMap(const QString &, const QVariant &)> m_link;
    QMap<QString, std::function<bool(const QVariantMap &)>> m_visibility;
};

class EFormList : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(int itemCount READ itemCount NOTIFY modelChanged)
    Q_PROPERTY(QVariantList model READ model WRITE setModel NOTIFY modelChanged)

public:
    explicit EFormList(QWidget *parent = nullptr);

    bool remove(int row);
    int itemCount() const;
    QVariantList model() const;
    bool move(int from, int to);
    ESchemaForm *itemAt(int row) const;
    void setLimits(int minimum, int maximum);
    void setModel(const QVariantList &model);
    void setFields(const QVariantList &fields);
    bool insert(int row, const QVariantMap &record);
    bool update(int row, const QVariantMap &record);
    bool add(const QVariantMap &record = QVariantMap());

signals:
    void modelChanged();

private:
    void updateActions();
    void createRow(int row, const QVariantMap &record);

    int m_min = 0;
    EButton *m_add;
    int m_max = 1000;
    QVBoxLayout *m_rows;
    QVariantList m_fields;
    QList<ESchemaForm *> m_forms;
};

class EPropertyGrid : public QTreeWidget
{
    Q_OBJECT

    Q_PROPERTY(QVariantList fields READ fields WRITE setFields)
    Q_PROPERTY(QVariantMap object READ object WRITE setObject NOTIFY objectChanged)

public:
    explicit EPropertyGrid(QWidget *parent = nullptr);

    QVariantMap object() const;
    QVariantList fields() const;
    bool resetField(const QString &name);
    bool modified(const QString &name) const;
    void setObject(const QVariantMap &object);
    void setFields(const QVariantList &fields);
    QVariant valueFor(const QString &name) const;
    QWidget *editorFor(const QString &name) const;
    bool setValue(const QString &name, const QVariant &value);

signals:
    void objectChanged();
    void edited(const QString &name, const QVariant &value);

private:
    void rebuild();
    void refresh(const QString &name);

    QVariantMap m_object;
    QVariantList m_fields;
    QVariantMap m_defaults;
    QMap<QString, QVariantMap> m_specs;
    QMap<QString, QTreeWidgetItem *> m_items;
};

class ESettingCard : public QFrame
{
    Q_OBJECT

    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit ESettingCard(QWidget *parent = nullptr);

    QVariant value() const;
    QWidget *editor() const;
    void setTitle(const QString &title);
    void setValue(const QVariant &value);
    void setDescription(const QString &text);
    void setEditorType(const QString &type, const QVariantList &options = QVariantList());

signals:
    void valueChanged(const QVariant &value);

private:
    QLabel *m_title;
    QVariant m_value;
    QLabel *m_description;
    QWidget *m_editor = nullptr;
};
}
