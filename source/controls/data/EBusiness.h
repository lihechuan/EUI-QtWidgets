#pragma once

#include <QWidget>
#include <QVariantMap>

class QTabBar;
class QComboBox;
class QLineEdit;
class QTableView;
class QListWidget;
class QToolButton;

namespace EUI
{
class ETable;
class SheetModel;

class EDashboardLayout : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(int columns READ columns WRITE setColumns)
    Q_PROPERTY(bool editable READ editable WRITE setEditable)
    Q_PROPERTY(QVariantList panels READ panels NOTIFY layoutChanged)

public:
    explicit EDashboardLayout(QWidget *parent = nullptr);

    int columns() const;
    int rowCount() const;
    bool editable() const;
    QVariantList panels() const;
    void setColumns(int columns);
    QByteArray saveLayout() const;
    void setRowHeight(int height);
    void setEditable(bool enabled);
    QSize sizeHint() const override;
    bool restoreLayout(const QByteArray &json);
    bool setPanels(const QVariantList &panels);
    bool movePanel(const QVariant &id, int x, int y);
    bool setContent(const QVariant &id, QWidget *widget);
    bool resizePanel(const QVariant &id, int width, int height);

signals:
    void layoutChanged();
    void conflict(const QVariant &id);

protected:
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *target, QEvent *event) override;

private:
    void arrange();
    int indexOf(const QVariant &id) const;
    bool valid(const QVariantList &panels) const;
    bool change(const QVariant &id, int a, int b, bool resize);

    QRect m_initial;
    QPoint m_origin;
    int m_active  = -1;
    int m_height  = 68;
    int m_columns = 12;
    QVariantList m_panels;
    bool m_editable = true;
    bool m_resizing = false;
    QList<QWidget *> m_widgets;
};

class EPivotPanel : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(QVariantList rows READ rows WRITE setRows)
    Q_PROPERTY(QString method READ method WRITE setMethod)
    Q_PROPERTY(QStringList fields READ fields WRITE setFields)
    Q_PROPERTY(QVariantMap result READ result NOTIFY configured)

public:
    explicit EPivotPanel(QWidget *parent = nullptr);

    ETable *table() const;
    QString method() const;
    QVariantList rows() const;
    QStringList fields() const;
    QVariantMap result() const;
    void setMethod(const QString &method);
    void setRows(const QVariantList &rows);
    void setFields(const QStringList &fields);
    bool assign(const QString &role, const QString &field);
    bool filter(const QString &field, const QVariant &value = QVariant());

signals:
    void configured();

protected:
    bool eventFilter(QObject *target, QEvent *event) override;

private:
    void refresh();
    void updateFilter();

    ETable *m_table;
    ETable *m_source;
    QComboBox *m_match;
    QToolButton *m_row;
    QComboBox *m_column;
    QComboBox *m_filter;
    QStringList m_group;
    QListWidget *m_list;
    QComboBox *m_method;
    QComboBox *m_metric;
    QVariantList m_rows;
    QStringList m_fields;
    QVariantMap m_result;
    QVariantMap m_filters;
};

class ESpreadsheet : public QWidget
{
    Q_OBJECT

    Q_PROPERTY(int currentSheet READ currentSheet)
    Q_PROPERTY(QString currentCell READ currentCell)
    Q_PROPERTY(bool readOnly READ readOnly WRITE setReadOnly)

public:
    explicit ESpreadsheet(QWidget *parent = nullptr);

    bool readOnly() const;
    int currentSheet() const;
    QString currentCell() const;
    QStringList sheetNames() const;
    void setReadOnly(bool readOnly);
    bool addSheet(const QString &name);
    bool setDimensions(int rows, int columns);
    static QString address(int row, int column);
    bool select(int sheet, const QString &address);
    QString rawValue(const QString &key, int sheet = -1) const;
    QVariant cellValue(const QString &key, int sheet = -1) const;
    bool setCell(const QString &key, const QVariant &value, int sheet = -1);

signals:
    void edited(int sheet, const QString &address, const QString &input);

private:
    void refreshFormula();

    QTabBar *m_tabs;
    SheetModel *m_model;
    QToolButton *m_plus;
    QTableView *m_table;
    QLineEdit *m_formula;
    bool m_readOnly = false;
};
}
