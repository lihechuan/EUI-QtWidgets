#include <cmath>
#include <QTabBar>
#include <QVector>
#include <QLineEdit>
#include <algorithm>
#include <QBoxLayout>
#include <QTableView>
#include <QHeaderView>
#include <QToolButton>
#include <QSignalBlocker>
#include <QRegularExpression>

#include "EBusiness.h"
#include "../effects/EEffects.h"

namespace EUI
{
namespace
{
QPoint coordinates(const QString &key, int rows, int columns)
{
    static const QRegularExpression address("^([A-Z]{1,3})([1-9][0-9]{0,5})\\z");
    const auto parts = address.match(key);
    if (!parts.hasMatch())
        return {-1, -1};
    int col            = 0;
    const auto letters = parts.captured(1);
    for (const auto letter : letters)
        col = col * 26 + letter.unicode() - 64;
    int row = parts.captured(2).toInt();
    return col <= columns && row <= rows ? QPoint(col - 1, row - 1) : QPoint(-1, -1);
}

struct Worksheet
{
    QString name;
    QHash<QString, QString> cells;
};

struct Book
{
    int rows    = 40;
    int columns = 12;
    int current = 0;
    QList<Worksheet> sheets;
};

class Calculator
{
public:
    explicit Calculator(const Book &book);

    QVariant result(int sheet, const QString &key);

private:
    double sum(int depth);
    double primary(int depth);
    double product(int depth);
    QVariant cell(int sheet, const QString &key);
    QRegularExpressionMatch take(const QRegularExpression &pattern);

    int m_at    = 0;
    int m_sheet = 0;
    int m_steps = 20000;
    QString m_source;
    const Book &m_book;
    QSet<QString> m_visiting;
    QHash<QString, QVariant> m_cache;
};

Calculator::Calculator(const Book &book) : m_book(book)
{
}

QVariant Calculator::result(int sheet, const QString &key)
{
    try
    {
        return cell(sheet, key);
    }
    catch (const char *error)
    {
        return QString::fromLatin1(error);
    }
}

QVariant Calculator::cell(int sheet, const QString &key)
{
    if (sheet < 0 || sheet >= m_book.sheets.size() || coordinates(key, m_book.rows, m_book.columns).x() < 0)
        throw "#REF!";
    const QString tag = QString::number(sheet) + ":" + key;
    if (m_cache.contains(tag))
        return m_cache.value(tag);
    if (m_visiting.contains(tag))
        throw "#CYCLE!";
    if (--m_steps < 0 || m_visiting.size() >= 80)
        throw "#LIMIT!";
    const auto &cells = m_book.sheets.at(sheet).cells;
    const auto input  = cells.value(key);
    if (!input.startsWith('='))
    {
        bool ok          = false;
        const auto value = input.toDouble(&ok);
        if (ok && qIsFinite(value))
            return value;
        return input;
    }
    if (input.size() > 2049)
        throw "#LIMIT!";
    m_visiting.insert(tag);
    const int position = m_at;
    const int previous = m_sheet;
    const auto source  = m_source;
    m_source           = input.mid(1);
    m_at               = 0;
    m_sheet            = sheet;
    const auto value   = sum(0);
    if (!m_source.mid(m_at).trimmed().isEmpty())
        throw "#ERROR!";
    if (!qIsFinite(value))
        throw "#NUM!";
    m_cache.insert(tag, value);
    m_visiting.remove(tag);
    m_at     = position;
    m_sheet  = previous;
    m_source = source;
    return value;
}

QRegularExpressionMatch Calculator::take(const QRegularExpression &pattern)
{
    while (m_at < m_source.size() && m_source.at(m_at).isSpace())
        ++m_at;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const auto mode = QRegularExpression::AnchorAtOffsetMatchOption;
#else
    const auto mode = QRegularExpression::AnchoredMatchOption;
#endif
    const auto token = pattern.match(m_source, m_at, QRegularExpression::NormalMatch, mode);
    if (token.hasMatch())
        m_at = token.capturedEnd();
    return token;
}
double Calculator::sum(int depth)
{
    static const QRegularExpression op("[+-]");
    auto result = product(depth);
    while (true)
    {
        const auto sign = take(op);
        if (!sign.hasMatch())
            return result;
        result += (sign.captured() == "+" ? 1 : -1) * product(depth);
    }
}
double Calculator::product(int depth)
{
    static const QRegularExpression op("[*/]");
    auto result = primary(depth);
    while (true)
    {
        const auto sign = take(op);
        if (!sign.hasMatch())
            return result;
        const auto value = primary(depth);
        if (sign.captured() == "/" && !value)
            throw "#DIV/0!";
        result = sign.captured() == "*" ? result * value : result / value;
    }
}
double Calculator::primary(int depth)
{
    if (depth > 48 || --m_steps < 0)
        throw "#LIMIT!";
    static const QRegularExpression comma(",");
    static const QRegularExpression plus("\\+");
    static const QRegularExpression minus("-");
    static const QRegularExpression open("\\(");
    static const QRegularExpression close("\\)");
    static const QRegularExpression number(R"((?:\d+(?:\.\d*)?|\.\d+)(?:[Ee][+-]?\d+)?)");
    static const QRegularExpression fn(R"((SUM|AVERAGE|MIN|MAX|COUNT|PRODUCT|MEDIAN|ABS|SQRT|ROUND)\s*\()",
                                       QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression ref(R"((?:(?:'((?:[^']|'')+)'|([a-zA-Z_][a-zA-Z_0-9]*))!)?(\$?[a-zA-Z]+\$?\d+))");
    static const QRegularExpression range(ref.pattern() + QStringLiteral(R"(\s*:\s*(\$?[a-zA-Z]+\$?\d+))"));
    const auto addressOf = [](QString token) { return token.remove('$').toUpper(); };
    const auto target    = [this](const QRegularExpressionMatch &match)
    {
        const auto name = match.captured(1).replace("''", "'") + match.captured(2);
        if (name.isEmpty())
            return m_sheet;
        for (int i = 0; i < m_book.sheets.size(); ++i)
            if (m_book.sheets.at(i).name == name)
                return i;
        return -1;
    };
    if (take(plus).hasMatch())
        return primary(depth + 1);
    if (take(minus).hasMatch())
        return -primary(depth + 1);
    if (take(open).hasMatch())
    {
        const auto result = sum(depth + 1);
        if (!take(close).hasMatch())
            throw "#ERROR!";
        return result;
    }
    const auto literal = take(number);
    if (literal.hasMatch())
        return literal.captured().toDouble();
    const auto call = take(fn);
    if (call.hasMatch())
    {
        const auto name = call.captured(1).toUpper();
        if (name == "ABS" || name == "SQRT" || name == "ROUND")
        {
            const double value = sum(depth + 1);
            if (name == "ROUND" && !take(comma).hasMatch())
                throw "#ERROR!";
            const double digits = name == "ROUND" ? sum(depth + 1) : 0;
            if (!take(close).hasMatch())
                throw "#ERROR!";
            if (!qIsFinite(value) || !qIsFinite(digits) || std::trunc(digits) != digits || std::abs(digits) > 15)
                throw "#NUM!";
            if (name == "ABS")
                return std::abs(value);
            if (name == "SQRT")
            {
                if (value < 0)
                    throw "#NUM!";
                return std::sqrt(value);
            }
            const double scale = std::pow(10., digits);
            return std::round(value * scale) / scale;
        }
        QVector<double> values;
        int count          = 0;
        double aggregate   = 0;
        const auto collect = [&](double value)
        {
            if (name == "MEDIAN")
                values.append(value);
            else if (name == "PRODUCT")
                aggregate = count ? aggregate * value : value;
            else if (name == "MIN")
                aggregate = count ? qMin(aggregate, value) : value;
            else if (name == "MAX")
                aggregate = count ? qMax(aggregate, value) : value;
            else
                aggregate += value;
            ++count;
        };
        do
        {
            const auto area = take(range);
            if (!area.hasMatch())
            {
                collect(sum(depth + 1));
                continue;
            }
            const int page = target(area);
            const auto a   = coordinates(addressOf(area.captured(3)), m_book.rows, m_book.columns);
            const auto b   = coordinates(addressOf(area.captured(4)), m_book.rows, m_book.columns);
            if (a.x() < 0 || b.x() < 0)
                throw "#REF!";
            for (int row = qMin(a.y(), b.y()); row <= qMax(a.y(), b.y()); ++row)
                for (int col = qMin(a.x(), b.x()); col <= qMax(a.x(), b.x()); ++col)
                {
                    const auto value = cell(page, ESpreadsheet::address(row, col));
                    if (value.userType() == QMetaType::Double)
                        collect(value.toDouble());
                }
        } while (take(comma).hasMatch());
        if (!take(close).hasMatch())
            throw "#ERROR!";
        if (name == "MEDIAN")
        {
            if (!count)
                throw "#NUM!";
            std::sort(values.begin(), values.end());
            const int mid = count / 2;
            return count % 2 ? values.at(mid) : values.at(mid - 1) / 2 + values.at(mid) / 2;
        }
        if (name == "COUNT")
            return count;
        if (name == "AVERAGE" && !count)
            throw "#DIV/0!";
        return name == "AVERAGE" ? aggregate / count : aggregate;
    }
    const auto reference = take(ref);
    if (!reference.hasMatch())
        throw "#ERROR!";
    const auto result = cell(target(reference), addressOf(reference.captured(3)));
    if (result.userType() == QMetaType::Double)
        return result.toDouble();
    if (result.toString().isEmpty())
        return 0;
    throw "#VALUE!";
}
}

class SheetModel : public QAbstractTableModel
{
public:
    explicit SheetModel(ESpreadsheet *parent);

    void refresh();
    void changeDimensions(int rows, int columns);
    int rowCount(const QModelIndex &parent) const override;
    int columnCount(const QModelIndex &parent) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    Book book;

private:
    ESpreadsheet *m_editor;
};

SheetModel::SheetModel(ESpreadsheet *parent) : QAbstractTableModel(parent), m_editor(parent)
{
    book.sheets.append(Worksheet{"Sheet1", {}});
}
int SheetModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : book.rows;
}
int SheetModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : book.columns;
}
QVariant SheetModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return {};
    if (orientation == Qt::Vertical)
        return section + 1;
    auto label = ESpreadsheet::address(0, section);
    label.chop(1);
    return label;
}
QVariant SheetModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || (role != Qt::EditRole && role != Qt::DisplayRole))
        return {};
    const auto key = ESpreadsheet::address(index.row(), index.column());
    if (role == Qt::EditRole)
        return m_editor->rawValue(key);
    if (!book.sheets.at(book.current).cells.contains(key))
        return {};
    return m_editor->cellValue(key);
}
bool SheetModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    return index.isValid() && role == Qt::EditRole &&
           m_editor->setCell(ESpreadsheet::address(index.row(), index.column()), value);
}
Qt::ItemFlags SheetModel::flags(const QModelIndex &index) const
{
    auto flags = QAbstractTableModel::flags(index);
    if (index.isValid() && !m_editor->readOnly())
        flags |= Qt::ItemIsEditable;
    return flags;
}
void SheetModel::refresh()
{
    emit dataChanged(index(0, 0), index(book.rows - 1, book.columns - 1), {Qt::EditRole, Qt::DisplayRole});
}
void SheetModel::changeDimensions(int rows, int columns)
{
    beginResetModel();
    book.rows    = rows;
    book.columns = columns;
    endResetModel();
}

ESpreadsheet::ESpreadsheet(QWidget *parent) : QWidget(parent)
{
    auto *box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    m_formula = new QLineEdit(this);
    m_formula->setPlaceholderText("fx");
    box->addWidget(m_formula);
    m_table = new QTableView(this);
    m_model = new SheetModel(this);
    m_table->setModel(m_model);
    m_table->horizontalHeader()->setDefaultSectionSize(100);
    m_table->verticalHeader()->setDefaultSectionSize(32);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    box->addWidget(m_table, 1);
    auto *tabs = new QHBoxLayout;
    m_tabs     = new QTabBar(this);
    m_tabs->setExpanding(false);
    m_tabs->addTab("Sheet1");
    m_plus = new QToolButton(this);
    m_plus->setText("+");
    m_plus->setToolTip(EConfigProvider::textFor(this, "AddSheet"));
    tabs->addWidget(m_tabs, 1);
    tabs->addWidget(m_plus);
    box->addLayout(tabs);
    connect(m_formula, &QLineEdit::returnPressed, this, [this] { setCell(currentCell(), m_formula->text()); });
    connect(m_table->selectionModel(), &QItemSelectionModel::currentChanged, this, &ESpreadsheet::refreshFormula);
    connect(m_tabs, &QTabBar::currentChanged, this, [this](int index) { select(index, "A1"); });
    connect(m_plus,
            &QToolButton::clicked,
            this,
            [this]
            {
                const auto names = sheetNames();
                int index        = names.size() + 1;
                while (names.contains(QString("Sheet%1").arg(index)))
                    ++index;
                addSheet(QString("Sheet%1").arg(index));
            });
    select(0, "A1");
}
bool ESpreadsheet::readOnly() const
{
    return m_readOnly;
}
void ESpreadsheet::setReadOnly(bool readOnly)
{
    m_readOnly = readOnly;
    m_formula->setReadOnly(readOnly);
    m_plus->setEnabled(!readOnly);
    m_model->refresh();
}
QString ESpreadsheet::address(int row, int column)
{
    if (row < 0 || column < 0 || column > 511 || row >= 100000)
        return {};
    QString label;
    for (int n = column + 1; n > 0; n = (n - 1) / 26)
        label.prepend(QChar(65 + (n - 1) % 26));
    return label + QString::number(row + 1);
}
QString ESpreadsheet::currentCell() const
{
    const auto index = m_table->currentIndex();
    return address(index.row(), index.column());
}
int ESpreadsheet::currentSheet() const
{
    return m_model->book.current;
}
QStringList ESpreadsheet::sheetNames() const
{
    QStringList names;
    for (const auto &page : m_model->book.sheets)
        names.append(page.name);
    return names;
}
void ESpreadsheet::refreshFormula()
{
    m_formula->setText(rawValue(currentCell()));
    m_formula->setToolTip(currentCell());
}
bool ESpreadsheet::setDimensions(int rows, int columns)
{
    if (rows < 1 || rows > 100000 || columns < 1 || columns > 512)
        return false;
    const auto current = currentCell();
    m_model->changeDimensions(rows, columns);
    return select(currentSheet(), coordinates(current, rows, columns).x() < 0 ? "A1" : current);
}
bool ESpreadsheet::addSheet(const QString &name)
{
    static const QRegularExpression invalid(R"([\\/?*\[\]:!])");
    if (!isEnabled() || m_readOnly || name.trimmed().isEmpty() || invalid.match(name).hasMatch() ||
        sheetNames().contains(name))
        return false;
    m_model->book.sheets.append(Worksheet{name, {}});
    m_tabs->addTab(name);
    return select(m_tabs->count() - 1, "A1");
}
bool ESpreadsheet::select(int sheet, const QString &key)
{
    auto &book       = m_model->book;
    const auto point = coordinates(key, book.rows, book.columns);
    if (!isEnabled() || point.x() < 0 || sheet < 0 || sheet >= book.sheets.size())
        return false;
    const QSignalBlocker block(m_tabs);
    book.current = sheet;
    m_tabs->setCurrentIndex(sheet);
    m_model->refresh();
    const auto index = m_model->index(point.y(), point.x());
    m_table->setCurrentIndex(index);
    if (m_table->isVisible())
        m_table->scrollTo(index);
    refreshFormula();
    return true;
}
QString ESpreadsheet::rawValue(const QString &key, int sheet) const
{
    const auto &book = m_model->book;
    const int page   = sheet == -1 ? book.current : sheet;
    if (page < 0 || page >= book.sheets.size())
        return {};
    return book.sheets.at(page).cells.value(key);
}
QVariant ESpreadsheet::cellValue(const QString &key, int sheet) const
{
    const auto &book = m_model->book;
    return Calculator(book).result(sheet == -1 ? book.current : sheet, key);
}
bool ESpreadsheet::setCell(const QString &key, const QVariant &value, int sheet)
{
    auto &book     = m_model->book;
    const int page = sheet == -1 ? book.current : sheet;
    if (!isEnabled() || m_readOnly || page < 0 || page >= book.sheets.size() ||
        coordinates(key, book.rows, book.columns).x() < 0)
        return false;
    if (value.userType() != QMetaType::QString)
    {
        bool ok           = false;
        const auto number = value.toDouble(&ok);
        if (!ok || !qIsFinite(number) || value.userType() == QMetaType::Bool)
            return false;
    }
    auto &cells        = book.sheets[page].cells;
    const QString text = value.toString();
    if (text.isEmpty())
        cells.remove(key);
    else
        cells.insert(key, text);
    m_model->refresh();
    if (currentSheet() == page && currentCell() == key)
        refreshFormula();
    emit edited(page, key, text);
    return true;
}
}
