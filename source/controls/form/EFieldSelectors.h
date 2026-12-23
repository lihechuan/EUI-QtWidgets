#pragma once

#include <QComboBox>
#include <functional>
#include <QTreeWidget>
#include <QVariantMap>

class QLabel;
class QSpinBox;
class QListWidget;
class QFontComboBox;
class QStandardItemModel;
class QSortFilterProxyModel;

namespace EUI
{
class ESwitch;
class ECascader;

class ECascaderPanel : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit ECascaderPanel(QWidget *parent = nullptr);

    void clearSelection();
    QVariant value() const;
    ECascader *controller() const;
    void setMultiple(bool multiple);
    void setValue(const QVariant &value);
    bool selectLevel(int level, int index);
    bool commitPath(const QVariantList &path);
    void setOptions(const QVariantList &options);
    int checkedState(const QVariantList &path) const;
    bool checkPath(const QVariantList &path, bool checked);

signals:
    void valueChanged(const QVariant &value);

private:
    ECascader *m_cascader;
};

class EFontPicker : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QFont value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit EFontPicker(QWidget *parent = nullptr);

    QFont value() const;
    QLabel *preview() const;
    void setValue(const QFont &font);
    void setSample(const QString &text);
    bool choose(const QString &family, int points, int weight, bool italic = false);

signals:
    void valueChanged(const QFont &font);

private:
    void refresh();

    QLabel *m_sample;
    QSpinBox *m_size;
    ESwitch *m_italic;
    QComboBox *m_weight;
    QFontComboBox *m_family;
};

class EMultiColumnSelect : public QComboBox
{
    Q_OBJECT

    Q_PROPERTY(QVariantList rows READ rows WRITE setRows)
    Q_PROPERTY(QVariantList columns READ columns WRITE setColumns)
    Q_PROPERTY(QVariant value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit EMultiColumnSelect(QWidget *parent = nullptr);

    QVariant value() const;
    QVariantList rows() const;
    bool selectRow(int index);
    void showPopup() override;
    QVariantList columns() const;
    QVariantMap currentRow() const;
    void setQuery(const QString &query);
    void setValue(const QVariant &value);
    void setLabelRole(const QString &role);
    void setRows(const QVariantList &rows);
    void setValueRole(const QString &role);
    void setColumns(const QVariantList &columns);

signals:
    void valueChanged(const QVariant &value);

private:
    void rebuild();

    QVariantMap m_row;
    QVariantList m_rows;
    QString m_key = "id";
    QVariantList m_columns;
    QString m_label = "label";
    QStandardItemModel *m_source;
    QSortFilterProxyModel *m_filter;
};

class EWheelPicker : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QVariantList value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit EWheelPicker(QWidget *parent = nullptr);

    QVariantList value() const;
    bool select(int column, int row);
    bool step(int column, int delta);
    void setValue(const QVariantList &value);
    void setColumns(const QVariantList &columns);
    void setColumnSource(int column, std::function<QVariantList(const QVariantList &)> source);

signals:
    void valueChanged(const QVariantList &value);

protected:
    bool eventFilter(QObject *target, QEvent *event) override;

private:
    void resolve(const QVariantList &requested);

    QVariantList m_value;
    QVariantList m_columns;
    QList<QListWidget *> m_lists;
    QMap<int, std::function<QVariantList(const QVariantList &)>> m_sources;
};

class EFilterBuilder : public QTreeWidget
{
    Q_OBJECT

    Q_PROPERTY(QVariantMap rules READ rules NOTIFY rulesEdited)

public:
    explicit EFilterBuilder(QWidget *parent = nullptr);

    QVariantMap rules() const;
    QByteArray toJSON() const;
    bool restore(const QByteArray &json);
    bool removeRule(const QList<int> &path);
    void setFields(const QStringList &fields);
    bool matches(const QVariantMap &record) const;
    bool addGroup(const QString &mode, const QList<int> &parent = QList<int>());
    bool updateRule(const QList<int> &path, const QString &key, const QVariant &value);
    bool
    addRule(const QString &field, const QString &op, const QVariant &value, const QList<int> &parent = QList<int>());

signals:
    void rulesEdited(const QVariantMap &tree);

private:
    void rebuild();
    bool valid(const QVariantMap &node, int depth) const;
    bool editNode(const QList<int> &path, const QString &action, const QVariant &value);
    void addNode(QTreeWidgetItem *parent, const QVariantMap &node, const QList<int> &path);

    QVariantMap m_tree;
    QStringList m_fields;
};
}
